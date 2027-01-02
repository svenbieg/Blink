//==========
// Editor.h
//==========

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Collections/map.hpp"
#include "Storage/Database/Internal/Backup/Backup.h"
#include "Storage/Database/Internal/BlockMap.h"
#include "Storage/Database/Entry.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//======================
// Forward-Declarations
//======================

class Database;


//========
// Editor
//========

class Editor: public Object
{
public:
	// Using
	using Backup=Internal::Backup::Backup;
	using BlockMap=Internal::BlockMap;
	using ChangedEntryIndex=Collections::index<Handle<Entry>>;
	using FreeEntryIndex=Collections::index<UINT>;
	using OffsetMap=Collections::map<UINT, UINT>;

	// Friends
	friend Backup;
	friend Database;
	friend Entry;
	friend Object;

	// Con-/Destructors
	~Editor();

	// Common
	UINT Allocate(UINT Count);
	VOID Free(UINT Block, UINT Count);
	VOID Save();

private:
	// Con-/Destructors
	Editor(Database* Database);
	static inline Handle<Editor> Create(Database* Database) { return Object::Create<Editor>(Database); }

	// Common
	UINT AllocateEntry();
	VOID FreeEntry(UINT Id);
	ChangedEntryIndex m_ChangedEntries;
	Handle<Database> m_Database;
	FreeEntryIndex m_FreeEntries;
	OffsetMap m_OffsetMap;
	UINT m_Used;
	Volume* m_Volume;
};

}