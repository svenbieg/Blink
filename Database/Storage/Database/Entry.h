//=========
// Entry.h
//=========

// Database entry update collection.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#pragma once


//=======
// Using
//=======

#include "Collections/LinkedList.h"
#include "Concurrency/WriteLock.h"
#include "Storage/Database/Internal/Update.h"
#include "Storage/Record.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
class Editor;
}

namespace Storage::Database::Internal::Backup
{
class Backup;
}


//===========
// Namespace
//===========

namespace Storage::Database {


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
	using Backup=Internal::Backup::Backup;
	using InputStream=Storage::Streams::InputStream;
	using Mutex=Concurrency::Mutex;
	using OutputStream=Storage::Streams::OutputStream;
	using Update=Internal::Update;

	// Friends
	friend Backup;
	friend Database;
	friend Editor;
	friend Update;

	// Con-/Destructors
	~Entry();

	// Common
	virtual VOID Destroy(Editor* Editor);
	inline UINT GetId()const { return m_Id; }

	// Entry
	virtual SIZE_T ReadFromStream(InputStream* Stream);
	virtual SIZE_T WriteToStream(OutputStream* Stream);

protected:
	// Updates
	using EntryUpdateList=Collections::LinkedList<Update, offsetof(Update, m_Next)>;

	// Con-/Destructors
	Entry(Database* Database, UINT Id, UINT Type);
	Entry(Editor* Editor, UINT Type);
	Entry(Editor* Editor, UINT Id, UINT Type);

	// Common
	virtual VOID Flush();
	VOID Invalidate(Editor* Editor);
	virtual VOID OnChildReleased(Entry* Child);
	virtual VOID Reset()=0;
	virtual VOID SetParent(UINT Parent);
	Record* UpdateRecord();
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