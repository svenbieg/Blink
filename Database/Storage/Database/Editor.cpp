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
using namespace Storage::Database::Internal;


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
if(m_MapFree)
	{
	UINT block=m_MapFree->GetBlock(count);
	if(block)
		return block;
	}
auto volume=m_Database->m_Volume;
if(!volume->SetSize(m_Used+count))
	throw OutOfMemoryException();
UINT block=m_Used;
m_Used+=count;
return block;
}

VOID Editor::Free(Entry* entry)
{
if(!entry)
	throw InvalidArgumentException();
UINT id=entry->GetId();
m_ChangedEntries.remove(entry);
if(id)
	m_FreeBlocks.append(id);
}

VOID Editor::Free(UINT block, UINT count)
{
if(!block||!count)
	throw InvalidArgumentException();
if(count==1)
	{
	m_FreeBlocks.append(block);
	return;
	}
if(!m_MapFree)
	m_MapFree=BlockMap::Create(m_Database, 0);
m_MapFree->AddBlock(block, count);
}

VOID Editor::Save()
{
throw NotImplementedException();
}


//==========================
// Con-/Destructors Private
//==========================

Editor::Editor(Database* database):
m_Database(database)
{
m_Database->m_Mutex.Lock();
m_MapFree=m_Database->m_MapFree;
m_Used=m_Database->m_Used;
}


//================
// Common Private
//================

UINT Editor::AllocateEntry()
{
UINT free_count=m_FreeBlocks.get_count();
if(free_count)
	{
	UINT block=0;
	m_FreeBlocks.remove_at(free_count-1, &block);
	return block;
	}
return Allocate();
}

}