//=================
// EntryUpdate.cpp
//=================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#include "EntryUpdate.h"


//=======
// Using
//=======

#include "Storage/Database/Entry.h"
#include "Storage/Encoding/Dwarf.h"

using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {
		namespace Updates {


//========
// Update
//========

EntryUpdate::EntryUpdate(Entry* entry):
Next(nullptr),
m_Entry(entry)
{}

VOID EntryUpdate::AppendUpdate(EntryUpdate* update)
{
m_Entry->m_Updates.Append(update);
}

EntryUpdate* EntryUpdate::DeleteUpdate(EntryUpdate* update)
{
return m_Entry->m_Updates.Delete(update);
}

EntryUpdate* EntryUpdate::GetUpdate()
{
return m_Entry->m_Updates.First();
}

EntryUpdate* EntryUpdate::NextUpdate(EntryUpdate* update)
{
return m_Entry->m_Updates.Next(update);
}

SIZE_T EntryUpdate::ReadFromStream(Entry* entry, InputStream* stream)
{
SIZE_T size=0;
auto id=EntryUpdateId::None;
while(stream->Available())
	{
	size+=stream->Read(&id, sizeof(EntryUpdateId));
	if(id==EntryUpdateId::None)
		break;
	switch(id)
		{
		case EntryUpdateId::ParentSet:
			{
			auto update=new EntryUpdateParentSet(entry);
			size+=update->ReadFromStream(stream);
			break;
			}
		default:
			{
			throw InvalidArgumentException();
			}
		}
	}
return size;
}

SIZE_T EntryUpdate::WriteToStream(Entry* entry, OutputStream* stream)
{
SIZE_T size=0;
auto& updates=entry->m_Updates;
auto update=updates.First();
while(update)
	{
	size+=update->WriteToStream(stream);
	update=updates.Next(update);
	}
return size;
}


//============
// Parent Set
//============

EntryUpdateParentSet::EntryUpdateParentSet(Entry* entry):
EntryUpdate(entry),
m_Parent(-1)
{
AppendUpdate(this);
}

EntryUpdateParentSet::EntryUpdateParentSet(Entry* entry, UINT parent):
EntryUpdate(entry),
m_Parent(parent)
{
auto update=GetUpdate();
while(update)
	{
	auto parent_set=dynamic_cast<EntryUpdateParentSet*>(update);
	if(parent_set)
		{
		DeleteUpdate(update);
		break;
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T EntryUpdateParentSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
Dwarf::Read(stream, &m_Parent);
return size;
}

SIZE_T EntryUpdateParentSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
BYTE id=BYTE(EntryUpdateId::ParentSet);
size+=OutputStream::Write(stream, &id, sizeof(BYTE));
size+=Dwarf::Write(stream, m_Parent);
return size;
}

}}}