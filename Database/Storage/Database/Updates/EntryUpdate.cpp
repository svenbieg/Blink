//=================
// EntryUpdate.cpp
//=================

// Updates for database entries.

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

namespace Storage::Database::Updates {


//========
// Update
//========

EntryUpdate::EntryUpdate(Entry* entry):
m_Entry(entry),
m_Next(nullptr)
{}

VOID EntryUpdate::AppendUpdate(EntryUpdate* update)
{
m_Entry->m_Updates.Append(update);
}

VOID EntryUpdate::ClearUpdates()
{
m_Entry->m_Updates.Delete();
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

SIZE_T EntryUpdate::ReadUpdate(Entry* entry, InputStream* stream, EntryUpdateId id)
{
switch(id)
	{
	case EntryUpdateId::ParentSet:
		{
		auto update=new EntryUpdateParentSet(entry);
		return update->ReadFromStream(stream);
		}
	default:
		{
		break;
		}
	}
return 0;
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

}