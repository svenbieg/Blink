//==========
// Editor.h
//==========

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Collections/list.hpp"
#include "Collections/index.hpp"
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
	using BlockMap=Internal::BlockMap;

	// Friends
	friend Database;
	friend Entry;
	friend Object;

	// Con-/Destructors
	~Editor();

	// Common
	UINT Allocate(UINT Count=1);
	VOID Free(Entry* Entry);
	VOID Free(UINT Block, UINT Count=1);
	VOID Save();

private:
	// Using
	using BlockList=Collections::list<UINT>;
	using EntryIndex=Collections::index<Handle<Entry>>;

	// Con-/Destructors
	Editor(Database* Database);
	static inline Handle<Editor> Create(Database* Database) { return Object::Create<Editor>(Database); }

	// Common
	UINT AllocateEntry();
	EntryIndex m_ChangedEntries;
	BlockList m_FreeBlocks;
	Handle<Database> m_Database;
	Handle<BlockMap> m_MapFree;
	UINT m_Used;
};

}