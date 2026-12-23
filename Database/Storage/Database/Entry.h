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
	Entry();
	Entry(Database* Database, UINT Id, UINT Type);
	Entry(Editor* Editor, Entry* Parent, UINT Type);

	// Common
	template <class _parent_t> Handle<_parent_t> GetParent()
		{
		auto parent=dynamic_cast<_parent_t*>(m_Parent);
		return parent;
		}
	VOID Invalidate(Editor* Editor);
	virtual VOID OnChildReleased(Entry* Child)=0;
	virtual VOID Reset()=0;
	virtual VOID SetParent(UINT Parent);
	Handle<Database> m_Database;
	UINT m_Id;
	Mutex m_Mutex;
	Handle<Entry> m_Parent;
	UINT m_ParentId;
	Handle<Record> m_Record;
	UINT m_Type;
	EntryUpdateList m_Updates;
	Volume* m_Volume;
};

}