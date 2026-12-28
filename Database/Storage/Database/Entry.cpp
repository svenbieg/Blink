//===========
// Entry.cpp
//===========

// Database entry update collection.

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
if(m_Parent)
	m_Parent->OnChildReleased(this);
}


//========
// Common
//========

SIZE_T Entry::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT type=0;
size+=stream->Read(&type, sizeof(UINT));
if(type==ENTRY_TYPE_NONE)
	return 0;
if(m_Type!=type)
	throw InvalidArgumentException();
size+=Dwarf::Read(stream, &m_ParentId);
return size;
}

SIZE_T Entry::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, &m_Type, sizeof(UINT));
size+=Dwarf::Write(stream, m_ParentId);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Entry::Entry():
m_Id(0),
m_ParentId(0),
m_Type(ENTRY_TYPE_NONE),
m_Volume(nullptr)
{}

Entry::Entry(Database* database, UINT id, UINT type):
m_Database(database),
m_Id(id),
m_ParentId(0),
m_Type(type),
m_Volume(database->m_Volume)
{}

Entry::Entry(Editor* editor, Entry* parent, UINT type):
m_Database(editor->m_Database),
m_Id(0),
m_Parent(parent),
m_ParentId(parent->GetId()),
m_Type(type),
m_Volume(m_Database->m_Volume)
{
Invalidate(editor);
}


//==================
// Common Protected
//==================

VOID Entry::Destroy(Editor* editor)
{
editor->m_ChangedEntries.remove(this);
if(m_Id)
	editor->Free(m_Id);
m_Id=0;
m_Parent=nullptr;
m_ParentId=0;
m_Record=nullptr;
m_Type=ENTRY_TYPE_NONE;
}

VOID Entry::Flush()
{
if(m_Record->IsEmpty())
	{
	Initialize();
	return;
	}
auto update=m_Updates.First();
if(!update)
	return;
while(update)
	{
	SIZE_T written=update->WriteToStream(m_Record);
	if(written==Record::RECORD_END)
		{
		m_Record->Clear();
		Initialize();
		return;
		}
	}
m_Record->Flush();
}

VOID Entry::Initialize()
{
m_Updates.Clear();
WriteToStream(m_Record);
m_Record->Flush();
}

VOID Entry::Invalidate(Editor* editor)
{
if(editor)
	editor->m_ChangedEntries.add(this);
}

VOID Entry::SetParent(UINT parent)
{
m_ParentId=parent;
}

}