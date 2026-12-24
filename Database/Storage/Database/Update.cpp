//============
// Update.cpp
//============

// Updates for database entries.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#include "Update.h"


//=======
// Using
//=======

#include "Storage/Database/Entry.h"
#include "Storage/Encoding/Dwarf.h"

using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage::Database {


//========
// Update
//========

Update::Update(Entry* entry):
m_Entry(entry),
m_Next(nullptr)
{}

VOID Update::AppendUpdate(Entry* entry, Update* update)
{
entry->m_Updates.Append(update);
}

VOID Update::ClearUpdates(Entry* entry)
{
entry->m_Updates.Delete();
}

Update* Update::DeleteUpdate(Entry* entry, Update* update)
{
return entry->m_Updates.Delete(update);
}

Update* Update::GetUpdate(Entry* entry)
{
return entry->m_Updates.First();
}

Update* Update::NextUpdate(Entry* entry, Update* update)
{
return entry->m_Updates.Next(update);
}

SIZE_T Update::ReadUpdate(Entry* entry, InputStream* stream, UpdateType type)
{
switch(type)
	{
	case UpdateType::ParentSet:
		{
		auto update=new UpdateParentSet(entry);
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

SIZE_T Update::WriteToStream(Entry* entry, OutputStream* stream)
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

UpdateParentSet::UpdateParentSet(Entry* entry, UINT parent):
Update(entry),
Parent(parent)
{}

VOID UpdateParentSet::Create(Entry* entry, UINT parent)
{
auto update=GetUpdate(entry);
while(update)
	{
	auto parent_set=dynamic_cast<UpdateParentSet*>(update);
	if(parent_set)
		{
		DeleteUpdate(entry, update);
		break;
		}
	update=NextUpdate(entry, update);
	}
update=new UpdateParentSet(entry, parent);
AppendUpdate(entry, update);
}

SIZE_T UpdateParentSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
Dwarf::Read(stream, &Parent);
return size;
}

SIZE_T UpdateParentSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Write(stream, Type);
size+=Dwarf::Write(stream, Parent);
return size;
}

}