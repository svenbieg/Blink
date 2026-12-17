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

#include "Concurrency/WriteLock.h"
#include "Storage/Database/Updates/EntryUpdate.h"
#include "Storage/Block.h"


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {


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
	using EntryUpdateList=Storage::Database::Updates::EntryUpdateList;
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
	virtual SIZE_T ReadFromStream(InputStream* Stream);
	SIZE_T WriteToBlock(UINT Block);
	virtual SIZE_T WriteToStream(OutputStream* Stream);

protected:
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
	UINT Release()noexcept override;
	UINT m_Block;
	Handle<Database> m_Database;
	UINT m_Id;
	Mutex m_Mutex;
	UINT m_Parent;
	UINT m_Size;
	EntryUpdateList m_Updates;
	Volume* m_Volume;

private:
	// Common
	static Mutex& GetEntriesMutex(Database* Database);
	static Entry* GetEntry(Database* Database, UINT Id);
	static VOID SetEntry(Database* Database, UINT Id, Entry* Entry);
};

}}