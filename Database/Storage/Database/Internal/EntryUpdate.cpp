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

namespace Storage::Database::Internal {


//========
// Update
//========

EntryUpdate::EntryUpdate(Entry* entry):
m_Entry(entry),
m_Next(nullptr)
{}

VOID EntryUpdate::AppendUpdate(Entry* entry, EntryUpdate* update)
{
entry->m_Updates.Append(update);
}

VOID EntryUpdate::ClearUpdates(Entry* entry)
{
entry->m_Updates.Delete();
}

EntryUpdate* EntryUpdate::DeleteUpdate(Entry* entry, EntryUpdate* update)
{
return entry->m_Updates.Delete(update);
}

EntryUpdate* EntryUpdate::GetUpdate(Entry* entry)
{
return entry->m_Updates.First();
}

EntryUpdate* EntryUpdate::NextUpdate(Entry* entry, EntryUpdate* update)
{
return entry->m_Updates.Next(update);
}

SIZE_T EntryUpdate::ReadUpdate(Entry* entry, InputStream* stream, EntryUpdateType type)
{
switch(type)
	{
	case EntryUpdateType::ParentSet:
		{
		auto update=new EntryUpdateParentSet(entry);
		SIZE_T size=update->ReadFromStream(stream);
		entry->SetParent(update->Parent);
		AppendUpdate(entry, update);
		return size;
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

EntryUpdateParentSet::EntryUpdateParentSet(Entry* entry, UINT parent):
EntryUpdate(entry),
Parent(parent)
{}

VOID EntryUpdateParentSet::Create(Entry* entry, UINT parent)
{
auto update=GetUpdate(entry);
while(update)
	{
	auto parent_set=dynamic_cast<EntryUpdateParentSet*>(update);
	if(parent_set)
		{
		DeleteUpdate(entry, update);
		break;
		}
	update=NextUpdate(entry, update);
	}
update=new EntryUpdateParentSet(entry, parent);
AppendUpdate(entry, update);
}

SIZE_T EntryUpdateParentSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
Dwarf::Read(stream, &Parent);
return size;
}

SIZE_T EntryUpdateParentSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
BYTE id=BYTE(EntryUpdateType::ParentSet);
size+=OutputStream::Write(stream, &id, sizeof(BYTE));
size+=Dwarf::Write(stream, Parent);
return size;
}

}