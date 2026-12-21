//==================
// MapItemGroup.hpp
//==================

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

namespace Storage::Database::Internal {


//==============
// Modification
//==============

template <class _key_t, class _value_t>
Status MapItemGroup<_key_t, _value_t>::Remove(Editor* editor, _map_t* map, _key_t const& key)
{
Handle<_map_item_t> item;
if(!map->m_Items.remove(key, &item))
	return Status::NotFound;
if(map->m_Record)
	MapUpdateRemove<_key_t, _value_t>::Create(map, item->Sequence);
map->Invalidate(editor);
return Status::Success;
}

template <class _key_t, class _value_t>
Status MapItemGroup<_key_t, _value_t>::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value)
{
WORD item_count=map->m_Items.get_count();
if(item_count==_map_t::GROUP_SIZE)
	return Status::Overflow;
Handle<_map_item_t> item;
if(map->m_Items.try_get(key, &item))
	{
	if(item->Value==value)
		return Status::AlreadyExists;
	item->Value=value;
	if(map->m_Record)
		MapUpdateSet<_key_t, _value_t>::Create(map, item->Sequence, value);
	}
else
	{
	item=_map_item_t::Create();
	item->Key=key;
	item->Sequence=map->m_Sequence++;
	item->Value=value;
	map->m_Items.set(key, item);
	if(map->m_Record)
		MapUpdateAdd<_key_t, _value_t>::Create(map, item->Sequence, key, value);
	}
map->Invalidate(editor);
return Status::Success;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T MapItemGroup<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
WORD item_count=0;
size+=Dwarf::Read(stream, &item_count);
for(WORD pos=0; pos<item_count; pos++)
	{
	auto item=_map_item_t::Create();
	item->Sequence=pos;
	size+=item->Key.ReadFromStream(stream);
	size+=item->Value.ReadFromStream(stream);
	map->m_Items.set(item->Key, item);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapItemGroup<_key_t, _value_t>::WriteToStream(_map_t* map, OutputStream* stream)
{
SIZE_T size=0;
WORD item_count=map->m_Items.get_count();
size+=Dwarf::Write(stream, item_count);
for(auto it: map->m_Items)
	{
	auto item=it.get_value();
	size+=item->Key.WriteToStream(stream);
	size+=item->Value.WriteToStream(stream);
	}
return size;
}

}