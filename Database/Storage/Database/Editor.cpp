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

using namespace Collections;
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
if(!count)
	throw InvalidArgumentException();
for(auto it=m_OffsetMap.begin(); it.has_current(); it.move_next())
	{
	UINT size=it.get_value();
	if(size<count)
		continue;
	UINT pos=it.get_key();
	if(size>count)
		{
		UINT free=size-count;
		it.set_value(free);
		pos+=free;
		}
	else
		{
		it.remove_current();
		}
	return pos;
	}
UINT block=m_MapFree->GetBlock(this, count);
if(block)
	return block;
block=m_Used;
m_Used+=count;
if(!m_Volume->SetSize(m_Used))
	throw OutOfMemoryException();
return block;
}

VOID Editor::Free(UINT block, UINT count)
{
if(!block||!count)
	throw InvalidArgumentException();
auto it=m_OffsetMap.find(block, find_func::below);
if(it.has_current())
	{
	UINT pos=it.get_key();
	UINT size=it.get_value();
	if(pos+size==block)
		{
		it.remove_current();
		block-=size;
		count+=size;
		}
	}
it.find(block, find_func::above);
if(it.has_current())
	{
	UINT pos=it.get_key();
	UINT size=it.get_value();
	if(block+count==pos)
		{
		it.remove_current();
		count+=size;
		}
	}
it.end();
m_OffsetMap.set(block, count);
}

VOID Editor::Save()
{
throw NotImplementedException();
}


//==========================
// Con-/Destructors Private
//==========================

Editor::Editor(Database* database):
m_Database(database),
m_MapFree(database->m_MapFree),
m_Used(0),
m_Volume(database->m_Volume)
{
m_Database->m_Mutex.Lock();
m_Used=m_Database->m_Used;
}


//================
// Common Private
//================

UINT Editor::AllocateEntry()
{
UINT id=0;
if(m_FreeEntries.remove_at(0, &id))
	return id;
return Allocate(1);
}

VOID Editor::FreeEntry(UINT id)
{
m_FreeEntries.add(id);
}

}