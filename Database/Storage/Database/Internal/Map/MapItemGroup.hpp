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

namespace Storage::Database::Internal::Map {


//========
// Access
//========

template <class _key_t, class _value_t>
Handle<MapItem<_key_t, _value_t>> MapItemGroup<_key_t, _value_t>::Find(_map_t* map, _key_t const& key, MapFindMode mode)
{
auto it=map->m_Items.find(key, find_func(mode));
if(it.has_current())
	return it.get_value();
return nullptr;
}

template <class _key_t, class _value_t>
BOOL MapItemGroup<_key_t, _value_t>::TryGet(_map_t* map, _key_t const& key, _value_t* value_ptr)
{
Handle<_map_item_t> item;
if(!map->m_Items.try_get(key, &item))
	return false;
*value_ptr=item->Value;
return true;
}


//==============
// Modification
//==============

template <class _key_t, class _value_t>
VOID MapItemGroup<_key_t, _value_t>::Add(Editor* editor, _map_t* map, _map_item_t* item)
{
item->Sequence=map->m_Sequence++;
map->m_Items.add(item->Key, item);
if(map->m_Record)
	MapUpdateAdd<_key_t, _value_t>::Create(map, item);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
VOID MapItemGroup<_key_t, _value_t>::Remove(_map_t* map, UINT seq)
{
for(auto it=map->m_Items.begin(); it.has_current(); it.move_next())
	{
	auto item=it.get_value();
	if(item->Sequence==seq)
		{
		it.remove_current();
		return;
		}
	}
throw NotFoundException();
}

template <class _key_t, class _value_t>
Handle<MapItem<_key_t, _value_t>> MapItemGroup<_key_t, _value_t>::Remove(Editor* editor, _map_t* map, WORD pos)
{
Collections::map_item<_key_t, Handle<_map_item_t>> map_item;
map->m_Items.remove_at(pos, &map_item);
auto item=map_item.get_value();
if(map->m_Record)
	MapUpdateRemove<_key_t, _value_t>::Create(map, item->Sequence);
map->Invalidate(editor);
return item;
}

template <class _key_t, class _value_t>
Status MapItemGroup<_key_t, _value_t>::Remove(Editor* editor, _map_t* map, _key_t const& key, _value_t* value_ptr)
{
Handle<_map_item_t> item;
if(!map->m_Items.remove(key, &item))
	return Status::NotFound;
if(FlagHelper::Get(map->m_Flags, MapFlags::Count))
	map->m_ItemCount--;
if(map->m_Record)
	MapUpdateRemove<_key_t, _value_t>::Create(map, item->Sequence);
map->Invalidate(editor);
if(value_ptr)
	*value_ptr=item->Value;
return Status::Success;
}

template <class _key_t, class _value_t>
VOID MapItemGroup<_key_t, _value_t>::Set(_map_t* map, UINT seq, _value_t const& value)
{
for(auto it: map->m_Items)
	{
	auto item=it.get_value();
	if(item->Sequence==seq)
		{
		item->Value=value;
		return;
		}
	}
throw NotFoundException();
}

template <class _key_t, class _value_t>
Status MapItemGroup<_key_t, _value_t>::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL overwrite, BOOL* created_ptr)
{
Handle<_map_item_t> item;
if(map->m_Items.try_get(key, &item))
	{
	if(!overwrite)
		return Status::AlreadyExists;
	if(item->Value==value)
		return Status::AlreadyExists;
	item->Value=value;
	if(map->m_Record)
		MapUpdateSet<_key_t, _value_t>::Create(map, item->Sequence, value);
	}
else
	{
	WORD item_count=map->m_Items.get_count();
	if(item_count==_map_t::GROUP_SIZE)
		return Status::Overflow;
	item=_map_item_t::Create(map, key, value);
	if(FlagHelper::Get(map->m_Flags, MapFlags::Count))
		map->m_ItemCount++;
	if(map->m_Record)
		MapUpdateAdd<_key_t, _value_t>::Create(map, item);
	*created_ptr=true;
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
WORD child_count=0;
size+=Dwarf::Read(stream, &child_count);
for(WORD pos=0; pos<child_count; pos++)
	{
	auto item=_map_item_t::Create(map);
	size+=item->ReadFromStream(stream);
	map->m_Items.add(item->Key, item);
	}
map->m_ItemCount=child_count;
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapItemGroup<_key_t, _value_t>::WriteToStream(_map_t* map, OutputStream* stream)
{
SIZE_T size=0;
WORD child_count=map->m_Items.get_count();
size+=Dwarf::Write(stream, child_count);
for(auto item: map->m_Items)
	size+=item->WriteToStream(stream);
return size;
}

}