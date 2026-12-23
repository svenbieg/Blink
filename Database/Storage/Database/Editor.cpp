//============
// Editor.cpp
//============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Editor.h"


//=======
// Using
//=======

#include "Concurrency/WriteLock.h"
#include "Storage/Database/Database.h"

using namespace Concurrency;


//===========
// Namespace
//===========

namespace Storage::Database {


//==================
// Con-/Destructors
//==================

Editor::~Editor()
{
for(auto entry: m_ChangedEntries)
	{
	if(entry->GetReferenceCount()>1)
		entry->Reset();
	}
m_Database->m_Mutex.Unlock();
}


//========
// Common
//========

UINT Editor::Allocate(UINT count)
{
return m_Database->m_BlockMap.Allocate(count);
}

VOID Editor::Free(Entry* entry)
{
if(!entry)
	throw InvalidArgumentException();
UINT id=entry->GetId();
if(id)
	m_Database->m_BlockMap.Free(id, 1);
}

VOID Editor::Free(UINT block, UINT count)
{
if(!block||!count)
	throw InvalidArgumentException();
m_Database->m_BlockMap.Free(block, count);
}

VOID Editor::Save()
{
m_Database->m_BlockMap.FreeCache();
throw NotImplementedException();
}


//==========================
// Con-/Destructors Private
//==========================

Editor::Editor(Database* database):
m_Database(database)
{
m_Database->m_Mutex.Lock();
}

}