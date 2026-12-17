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
#include "Storage/Block.h"

using namespace Concurrency;
using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {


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

SIZE_T Entry::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT id=0;
size+=stream->Read(&id, sizeof(UINT));
if(m_Id!=id)
	throw NotFoundException();
size+=Dwarf::Read(stream, &m_Parent);
return size;
}

SIZE_T Entry::WriteToBlock(UINT block_id)
{
m_Volume->Erase(block_id);
auto block=Block::Create(m_Volume, block_id);
SIZE_T size=WriteToStream(block);
block->Flush();
return size;
}

SIZE_T Entry::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=stream->Write(&m_Id, sizeof(UINT));
size+=Dwarf::Write(stream, m_Parent);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Entry::Entry(Database* database, UINT block, UINT id):
m_Block(block),
m_Database(database),
m_Id(id),
m_Parent(0),
m_Size(0),
m_Volume(database->m_Volume)
{}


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
	m_Database->m_Entries.remove(m_Block);
return Object::Release();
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

}}