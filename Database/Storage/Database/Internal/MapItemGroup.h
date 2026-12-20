//================
// MapItemGroup.h
//================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//==============
// Modification
//==============

template <class _key_t, class _value_t>
Status Map<_key_t, _value_t>::ItemGroup::Remove(Editor* editor, Map* map, _key_t const& key)
{
Handle<Item> item;
if(!map->m_Items.remove(key, &item))
	return Status::NotFound;
if(m_Record)
	new Updates::MapUpdateRemove<_key_t, _value_t>(map, item->Sequence);
Invalidate(editor);
return Status::Success;
}

template <class _key_t, class _value_t>
Status Map<_key_t, _value_t>::ItemGroup::Set(Editor* editor, Map* map, _key_t const& key, _value_t const& value)
{
WORD item_count=map->m_Items.get_count();
if(item_count==GROUP_SIZE)
	return Status::Overflow;
Handle<Item> item;
if(map->m_Items.try_get(key, &item))
	{
	if(item->Value==value)
		return Status::AlreadyExists;
	item->Value=value;
	if(m_Record)
		new Updates::MapUpdateSet<_key_t, _value_t>(map, item->Sequence, value);
	}
else
	{
	item=Item::Create();
	item->Key=key;
	item->Sequence=map->m_Sequence++;
	item->Value=value;
	map->m_Items.set(key, item);
	if(m_Record)
		new Updates::MapUpdateAdd<_key_t, _value_t>(map, item->Sequence, key, value);
	}
Invalidate(editor);
return Status::Success;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ItemGroup::ReadFromStream(Map* map, InputStream* stream)
{
SIZE_T size=0;
WORD item_count=0;
size+=Dwarf::Read(stream, &item_count);
for(WORD pos=0; pos<item_count; pos++)
	{
	auto item=Item::Create();
	item->Sequence=pos;
	size+=item->Key.ReadFromStream(stream);
	size+=item->Value.ReadFromStream(stream);
	map->m_Items.set(key, item);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ItemGroup::WriteToStream(Map* map, OutputStream* stream)
{
SIZE_T size=0;
WORD item_count=map->m_Items.get_count();
size+=Dwarf::Write(stream, item_count);
for(auto item: map->m_Items)
	{
	size+=item->Key.WriteToStream(stream);
	size+=item->Value.WriteToStream(stream);
	}
return size;
}

}