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
#include "Storage/Database/Updates/EntryUpdate.h"
#include "Storage/Streams/StreamReader.h"
#include "Storage/Streams/StreamWriter.h"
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


//====
// Id
//====

const UINT ENTRY_ID_NONE=-1;

constexpr UINT ENTRY_ID(UINT Value)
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
	using EntryUpdate=Storage::Database::Updates::EntryUpdate;
	using InputStream=Storage::Streams::InputStream;
	using Mutex=Concurrency::Mutex;
	using OutputStream=Storage::Streams::OutputStream;
	using StreamReader=Storage::Streams::StreamReader;
	using StreamWriter=Storage::Streams::StreamWriter;
	using WriteLock=Concurrency::WriteLock;

	// Friends
	friend Database;
	friend Editor;
	friend EntryUpdate;

	// Con-/Destructors
	~Entry();

	// Common
	UINT GetSize()const;
	virtual SIZE_T ReadFromStream(InputStream* Stream)=0;
	virtual SIZE_T WriteToStream(OutputStream* Stream)=0;

protected:
	// Updates
	using EntryUpdateList=FORWARD_LIST(EntryUpdate, m_Next);

	// Con-/Destructors
	Entry(Database* Database, UINT Block, UINT Id);
	template <class entry_t> static Handle<entry_t> Create(Database* Database, UINT Block)
		{
		auto& mutex=GetEntriesMutex(Database);
		WriteLock lock(mutex);
		auto open=GetEntry(Database, Block);
		if(open)
			{
			auto entry=dynamic_cast<entry_t*>(open);
			if(!entry)
				throw InvalidArgumentException();
			return entry;
			}
		auto entry=Object::Create<entry_t>(Database, Block);
		SetEntry(Database, Block, entry);
		return entry;
		}

	// Common
	VOID Invalidate(Editor* Editor);
	SIZE_T ReadFromStream(StreamReader& Reader);
	SIZE_T WriteToStream(StreamWriter& Writer);
	UINT Release()noexcept override;
	UINT m_Block;
	Handle<Database> m_Database;
	UINT m_Id;
	Mutex m_Mutex;
	UINT m_Parent;
	Handle<Record> m_Record;
	EntryUpdateList m_Updates;
	Volume* m_Volume;

private:
	// Common
	static Mutex& GetEntriesMutex(Database* Database);
	static Entry* GetEntry(Database* Database, UINT Id);
	static VOID SetEntry(Database* Database, UINT Id, Entry* Entry);
};

}