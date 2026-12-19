//===========
// Entry.cpp
//===========

// Database entry collecting updates.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#include "Entry.h"


//=======
// Using
//=======

#include "Storage/Database/Database.h"
#include "Storage/Database/Editor.h"
#include "Storage/Encoding/Dwarf.h"

using namespace Concurrency;
using namespace Storage::Database::Updates;
using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage::Database {


//==================
// Con-/Destructors
//==================

Entry::~Entry()
{
m_Updates.Delete();
}


//========
// Common
//========

UINT Entry::GetSize()const
{
if(!m_Record)
	return 0;
return m_Record->GetPosition();
}


//============================
// Con-/Destructors Protected
//============================

Entry::Entry(Database* database, UINT block, UINT id):
m_Block(block),
m_Database(database),
m_Id(id),
m_Parent(0),
m_Volume(database->m_Volume)
{}


//==================
// Common Protected
//==================

VOID Entry::Invalidate(Editor* editor)
{
editor->m_ChangedEntries.add(this);
}

SIZE_T Entry::ReadFromStream(StreamReader& reader)
{
SIZE_T size=0;
UINT id=0;
size+=reader.Read(&id, sizeof(UINT));
if(m_Id!=id)
	throw InvalidArgumentException();
auto stream=reader.GetStream();
size+=Dwarf::Read(stream, &m_Parent);
return size;
}

UINT Entry::Release()noexcept
{
WriteLock lock(m_Database->m_EntriesMutex);
if(m_ReferenceCount==1)
	m_Database->m_Entries.remove(m_Block);
return Object::Release();
}

SIZE_T Entry::WriteToStream(StreamWriter& writer)
{
SIZE_T size=0;
size+=writer.Write(&m_Id, sizeof(UINT));
auto stream=writer.GetStream();
size+=Dwarf::Write(stream, m_Parent);
return size;
}


//================
// Common Private
//================

Mutex& Entry::GetEntriesMutex(Database* database)
{
return database->m_EntriesMutex;
}

Entry* Entry::GetEntry(Database* database, UINT id)
{
Entry* entry=nullptr;
database->m_Entries.try_get(id, &entry);
return entry;
}

VOID Entry::SetEntry(Database* database, UINT id, Entry* entry)
{
database->m_Entries.set(id, entry);
}

}