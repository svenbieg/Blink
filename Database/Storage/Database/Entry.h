//=========
// Entry.h
//=========

// Database entry collecting updates.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#pragma once


//=======
// Using
//=======

#include "Collections/ForwardList.h"
#include "Concurrency/WriteLock.h"
#include "Storage/Database/Internal/EntryUpdate.h"
#include "Storage/Record.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//======================
// Forward-Declarations
//======================

class Database;
class Editor;


//======
// Type
//======

const UINT ENTRY_TYPE_NONE=-1;

constexpr UINT ENTRY_TYPE(UINT Value)
{
UINT value=TypeHelper::BigEndian(Value);
while((value&0xFF)==0)
value>>=8;
return value;
}


//=======
// Entry
//=======

class Entry: public virtual Object
{
public:
	// Using
	using EntryUpdate=Storage::Database::Internal::EntryUpdate;
	using InputStream=Storage::Streams::InputStream;
	using Mutex=Concurrency::Mutex;
	using OutputStream=Storage::Streams::OutputStream;
	using WriteLock=Concurrency::WriteLock;

	// Friends
	friend Database;
	friend Editor;
	friend EntryUpdate;

	// Con-/Destructors
	~Entry();

	// Common
	inline UINT GetId()const { return m_Id; }
	UINT GetSize()const;
	virtual SIZE_T ReadFromStream(InputStream* Stream);
	virtual SIZE_T WriteToStream(OutputStream* Stream);

protected:
	// Updates
	using EntryUpdateList=FORWARD_LIST(EntryUpdate, m_Next);

	// Con-/Destructors
	Entry(Database* Database, UINT Id, UINT Type);
	Entry(Editor* Editor, UINT Type);
	template <class entry_t> static Handle<entry_t> Create(Database* Database, UINT Id)
		{
		assert(Id!=0);
		auto& mutex=GetEntriesMutex(Database);
		WriteLock lock(mutex);
		auto open=GetEntry(Database, Id);
		if(open)
			{
			auto entry=dynamic_cast<entry_t*>(open);
			if(!entry)
				throw InvalidArgumentException();
			return entry;
			}
		auto entry=Object::Create<entry_t>(Database, Id);
		SetEntry(Database, Id, entry);
		return entry;
		}

	// Common
	VOID Invalidate(Editor* Editor);
	UINT Release()noexcept override;
	virtual VOID SetParent(UINT Parent);
	Handle<Database> m_Database;
	UINT m_Id;
	Mutex m_Mutex;
	UINT m_Parent;
	Handle<Record> m_Record;
	UINT m_Type;
	EntryUpdateList m_Updates;
	Volume* m_Volume;

private:
	// Common
	static Mutex& GetEntriesMutex(Database* Database);
	static Entry* GetEntry(Database* Database, UINT Id);
	static VOID SetEntry(Database* Database, UINT Id, Entry* Entry);
};

}