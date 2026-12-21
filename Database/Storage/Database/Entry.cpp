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
using namespace Storage::Database::Internal;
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

SIZE_T Entry::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT type=0;
size+=stream->Read(&type, sizeof(UINT));
if(m_Type!=type)
	throw InvalidArgumentException();
size+=Dwarf::Read(stream, &m_Parent);
return size;
}

SIZE_T Entry::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, &m_Type, sizeof(UINT));
size+=Dwarf::Write(stream, m_Parent);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Entry::Entry(Database* database, UINT id, UINT type):
m_Database(database),
m_Id(id),
m_Parent(0),
m_Type(type),
m_Volume(database->m_Volume)
{}

Entry::Entry(Editor* editor, UINT type):
m_Database(editor->m_Database),
m_Id(0),
m_Parent(0),
m_Type(type),
m_Volume(m_Database->m_Volume)
{
Invalidate(editor);
}


//==================
// Common Protected
//==================

VOID Entry::Invalidate(Editor* editor)
{
editor->m_ChangedEntries.add(this);
}

UINT Entry::Release()noexcept
{
WriteLock lock(m_Database->m_EntriesMutex);
if(m_ReferenceCount==1)
	m_Database->m_Entries.remove(m_Id);
return Object::Release();
}

VOID Entry::SetParent(UINT parent)
{
m_Parent=parent;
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