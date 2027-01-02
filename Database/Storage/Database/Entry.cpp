//===========
// Entry.cpp
//===========

// Database entry update collection.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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

VOID Entry::Destroy(Editor* editor)
{
editor->m_ChangedEntries.remove(this);
editor->FreeEntry(m_Id);
m_Id=0;
m_Parent=nullptr;
m_ParentId=0;
m_Record=nullptr;
m_Type=ENTRY_TYPE_NONE;
}


//=======
// Entry
//=======

SIZE_T Entry::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT type=0;
size+=stream->Read(&type, sizeof(UINT));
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

Entry::Entry(Database* database, UINT id, UINT type):
m_Database(database),
m_Id(id),
m_ParentId(0),
m_Type(type),
m_Volume(database->m_Volume)
{}

Entry::Entry(Editor* editor, UINT type):
m_Database(editor->m_Database),
m_Id(0),
m_ParentId(0),
m_Type(type),
m_Volume(editor->m_Volume)
{
m_Id=editor->AllocateEntry();
editor->m_ChangedEntries.add(this);
}

Entry::Entry(Editor* editor, UINT id, UINT type):
m_Database(editor->m_Database),
m_Id(id),
m_ParentId(0),
m_Type(type),
m_Volume(editor->m_Volume)
{}


//==================
// Common Protected
//==================

VOID Entry::Flush()
{
UpdateRecord();
if(!m_Record)
	{
	m_Record=Record::Create(m_Volume, m_Id, FileCreateMode::CreateAlways);
	WriteToStream(m_Record);
	}
m_Record->Flush();
}

VOID Entry::Invalidate(Editor* editor)
{
if(editor)
	editor->m_ChangedEntries.add(this);
}

VOID Entry::OnChildReleased(Entry* child)
{
}

VOID Entry::SetParent(UINT parent)
{
m_ParentId=parent;
}

Record* Entry::UpdateRecord()
{
if(!m_Record)
	return nullptr;
auto update=m_Updates.First();
assert(update);
m_Record->BeginUpdate();
BOOL retry=true;
while(update)
	{
	SIZE_T written=update->WriteToStream(m_Record);
	if(written==Record::PAGE_END)
		{
		if(!retry)
			throw OverflowException();
		update=m_Updates.First();
		retry=false;
		continue;
		}
	if(written==Record::RECORD_END)
		{
		m_Record=nullptr;
		m_Updates.Clear();
		break;
		}
	update=m_Updates.Next(update);
	}
return m_Record;
}

}