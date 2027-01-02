//============
// Update.cpp
//============

// Base-class for entry-updates.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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

namespace Storage::Database::Internal {


//========
// Update
//========

Update::Update(Entry* entry):
m_Entry(entry)
{}

VOID Update::AppendUpdate(Entry* entry, Update* update)
{
entry->m_Updates.Append(update);
}

VOID Update::ClearUpdates(Entry* entry)
{
entry->m_Updates.Clear();
}

Handle<Update> Update::GetUpdate(Entry* entry)
{
return entry->m_Updates.First();
}

Handle<Update> Update::NextUpdate(Entry* entry, Update* update)
{
return entry->m_Updates.Next(update);
}

SIZE_T Update::ReadUpdate(Entry* entry, InputStream* stream, UpdateType type)
{
switch(type)
	{
	case UpdateType::ParentSet:
		{
		auto update=Object::Create<UpdateParentSet>(entry);
		SIZE_T size=update->ReadFromStream(stream);
		entry->SetParent(update->Parent);
		AppendUpdate(entry, update);
		return size;
		}
	default:
		{
		throw InvalidArgumentException();
		}
	}
return 0;
}

Handle<Update> Update::RemoveUpdate(Entry* entry, Update* update)
{
return entry->m_Updates.Remove(update);
}

SIZE_T Update::WriteToStream(Entry* entry, OutputStream* stream)
{
SIZE_T size=0;
for(auto update: entry->m_Updates)
	size+=update->WriteToStream(stream);
UpdateType type=UpdateType::None;
size+=OutputStream::Write(stream, &type, sizeof(UpdateType));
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
	auto parent_set=update.As<UpdateParentSet>();
	if(parent_set)
		{
		RemoveUpdate(entry, update);
		break;
		}
	update=NextUpdate(entry, update);
	}
update=Object::Create<UpdateParentSet>(entry, parent);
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
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Parent);
return size;
}

}