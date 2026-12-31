//=========
// Map.hpp
//=========

// Collection of sorted key value pairs.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapGroup.hpp"
#include "Storage/Database/Internal/Map/MapItem.hpp"
#include "Storage/Database/Internal/Map/MapItemGroup.hpp"
#include "Storage/Database/Internal/Map/MapIterator.hpp"
#include "Storage/Database/Internal/Map/MapParentGroup.hpp"
#include "Storage/Database/Internal/Map/MapUpdate.hpp"
#include "Storage/Database/Database.h"
#include <utility>


//===========
// Namespace
//===========

namespace Storage::Database {


//========
// Common
//========

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::Destroy(Editor* editor)
{
WriteLock lock(m_Mutex);
Entry::Destroy(editor);
for(auto it=m_Groups.begin(); it.has_current(); it.move_next())
	{
	auto group=it.get_value();
	auto child=group->Get();
	child->Destroy(editor);
	}
ClearInternal();
m_Flags=MapFlags::None;
}


//========
// Access
//========

template <class _key_t, class _value_t>
Internal::Map::MapConstIterator<_key_t, _value_t> Map<_key_t, _value_t>::Begin()
{
_map_const_iterator_t it(this);
it.Begin();
return it;
}

template <class _key_t, class _value_t>
Internal::Map::MapIterator<_key_t, _value_t> Map<_key_t, _value_t>::Begin(Editor* editor)
{
_map_iterator_t it(editor, this);
it.Begin();
return it;
}

template <class _key_t, class _value_t>
Internal::Map::MapConstIterator<_key_t, _value_t> Map<_key_t, _value_t>::Find(_key_t const& key, MapFindMode mode)
{
_map_const_iterator_t it(this);
it.Find(key, mode);
return it;
}

template <class _key_t, class _value_t>
Internal::Map::MapIterator<_key_t, _value_t> Map<_key_t, _value_t>::Find(Editor* editor, _key_t const& key, MapFindMode mode)
{
_map_iterator_t it(editor, this);
it.Find(key, mode);
return it;
}

template <class _key_t, class _value_t>
_value_t Map<_key_t, _value_t>::Get(_key_t const& key)
{
_value_t value;
if(!TryGet(key, &value))
	throw NotFoundException();
return value;
}

template <class _key_t, class _value_t>
UINT64 Map<_key_t, _value_t>::GetCount()
{
ReadLock lock(Entry::m_Mutex);
if(FlagHelper::Get(m_Flags, MapFlags::Count))
	return m_ItemCount;
if(m_Level==0)
	return m_Items.get_count();
return GROUP_SIZE;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::TryGet(_key_t const& key, _value_t* value_ptr)
{
ReadLock lock(Entry::m_Mutex);
return TryGet(this, key, value_ptr);
}


//==============
// Modification
//==============

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Add(_key_t const& key, _value_t const& value)
{
auto editor=m_Database->Edit();
BOOL added=Add(editor, key, value);
if(added)
	editor->Save();
return added;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Add(Editor* editor, _key_t const& key, _value_t const& value)
{
WriteLock lock(m_Mutex);
BOOL created=false;
Status status=Set(editor, this, key, value, false, &created, false);
if(status==Status::Overflow)
	{
	LiftRoot(editor);
	status=Set(editor, this, key, value, false, &created, true);
	assert(status==Status::Success);
	return true;
	}
return status==Status::Success;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Remove(_key_t const& key, _value_t* value_ptr)
{
auto editor=m_Database->Edit();
BOOL removed=Remove(editor, key, value_ptr);
if(removed)
	editor->Save();
return removed;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Remove(Editor* editor, _key_t const& key, _value_t* value_ptr)
{
WriteLock lock(m_Mutex);
return RemoveInternal(editor, key, value_ptr);
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Set(_key_t const& key, _value_t const& value)
{
auto editor=m_Database->Edit();
BOOL set=Set(editor, key, value);
if(set)
	editor->Save();
return set;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Set(Editor* editor, _key_t const& key, _value_t const& value)
{
WriteLock lock(m_Mutex);
BOOL created=false;
Status status=Set(editor, this, key, value, true, &created, false);
if(status==Status::Overflow)
	{
	LiftRoot(editor);
	status=Set(editor, this, key, value, true, &created, true);
	assert(status==Status::Success);
	}
return status==Status::Success;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
WriteLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::ReadFromStream(stream);
if(size==0)
	return 0;
UINT flags=0;
size+=Dwarf::Read(stream, &flags);
assert(MapFlags(flags)==m_Flags);
size+=Dwarf::Read(stream, &m_Level);
if(m_Level==0)
	{
	size+=_map_item_group_t::ReadFromStream(this, stream);
	}
else
	{
	size+=_map_parent_group_t::ReadFromStream(this, stream);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::WriteToStream(stream);
size+=Dwarf::Write(stream, UINT(m_Flags));
size+=Dwarf::Write(stream, m_Level);
if(m_Level==0)
	{
	size+=_map_item_group_t::WriteToStream(this, stream);
	}
else
	{
	size+=_map_parent_group_t::WriteToStream(this, stream);
	}
return size;
}


//============================
// Con-/Destructors Protected
//============================

template <class _key_t, class _value_t>
Map<_key_t, _value_t>::Map(Database* database, UINT id, MapFlags flags):
Entry(database, id, MAP_TYPE),
m_Flags(flags),
m_ItemCount(0),
m_Level(0),
m_Sequence(0)
{
Reset();
}

template <class _key_t, class _value_t>
Map<_key_t, _value_t>::Map(Editor* editor, MapFlags flags):
Entry(editor, MAP_TYPE),
m_Flags(flags),
m_ItemCount(0),
m_Level(0),
m_Sequence(0)
{}


//==================
// Common Protected
//==================

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::ClearInternal()
{
m_Items.clear();
m_Groups.clear();
m_Level=0;
m_Sequence=0;
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::DropRoot(Editor* editor)
{
if(m_Level==0)
	return;
if(m_Groups.get_count()>1)
	return;
auto child=_map_parent_group_t::GetChild(this, 0);
if(m_Level>1)
	{
	m_Groups=std::move(child->m_Groups);
	}
else
	{
	m_Groups.clear();
	m_Items=std::move(child->m_Items);
	}
child->Destroy(editor);
m_Level--;
if(m_Record)
	{
	_map_update_level_t::Create(this, m_Level);
	if(m_Level>0)
		{
		for(auto it: m_Groups)
			{
			auto group=it.get_value();
			_map_update_add_child_t::Create(this, group);
			}
		}
	else
		{
		for(auto it: m_Items)
			{
			auto item=it.get_value();
			_map_update_add_t::Create(this, item);
			}
		}
	}
Entry::Invalidate(editor);
}

template <class _key_t, class _value_t>
Handle<Internal::Map::MapItem<_key_t, _value_t>> Map<_key_t, _value_t>::Find(_map_t* map, _key_t const& key, MapFindMode mode)
{
if(map->m_Level==0)
	return _map_item_group_t::Find(map, key, mode);
return _map_parent_group_t::Find(map, key, mode);
}

template <class _key_t, class _value_t>
Internal::Map::MapInternalIterator<_key_t, _value_t> Map<_key_t, _value_t>::FindInternal(Editor* editor, _key_t const& key, MapFindMode mode)
{
_map_internal_iterator_t it(editor, this);
it.Find(key, mode);
return it;
}

template <class _key_t, class _value_t>
WORD Map<_key_t, _value_t>::GetChildCount()
{
if(m_Level==0)
	return m_Items.get_count();
return m_Groups.get_count();
}

template <class _key_t, class _value_t>
Handle<Internal::Map::MapItem<_key_t, _value_t>> Map<_key_t, _value_t>::GetFirstItem()
{
if(m_Level==0)
	{
	if(m_Items.get_count()==0)
		return nullptr;
	return m_Items[0];
	}
return _map_parent_group_t::GetFirstItem(this);
}

template <class _key_t, class _value_t>
_key_t const& Map<_key_t, _value_t>::GetFirstKey()
{
if(m_Level==0)
	return m_Items[0]->Key;
return m_Groups[0]->First;
}

template <class _key_t, class _value_t>
Handle<Internal::Map::MapItem<_key_t, _value_t>> Map<_key_t, _value_t>::GetLastItem()
{
if(m_Level==0)
	{
	WORD count=m_Items.get_count();
	if(count==0)
		return nullptr;
	return m_Items[count-1];
	}
return _map_parent_group_t::GetLastItem(this);
}

template <class _key_t, class _value_t>
_key_t const& Map<_key_t, _value_t>::GetLastKey()
{
if(m_Level==0)
	{
	WORD child_count=m_Items.get_count();
	return m_Items[child_count-1]->Key;
	}
WORD child_count=m_Groups.get_count();
return m_Groups[child_count-1]->Last;
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::LiftRoot(Editor* editor)
{
FlagHelper::Set(m_Flags, RecursionFlags::Locked);
auto child=_map_t::Create(editor, m_Flags);
if(m_Level==0)
	{
	child->m_Items=std::move(m_Items);
	}
else
	{
	child->m_Groups=std::move(m_Groups);
	child->m_Level=m_Level;
	}
m_Level++;
auto group=_map_group_t::Create(this, child);
if(m_Record)
	{
	_map_update_level_t::Create(this, m_Level);
	_map_update_add_child_t::Create(this, group);
	}
FlagHelper::Clear(m_Flags, RecursionFlags::Locked);
Entry::Invalidate(editor);
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::OnChildReleased(Entry* child)
{
for(auto it: m_Groups)
	{
	auto group=it.get_value();
	if(group->Child==child)
		{
		group->Child=nullptr;
		break;
		}
	}
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::Remove(_map_t* map, UINT seq)
{
if(map->m_Level==0)
	return _map_item_group_t::Remove(map, seq);
return _map_parent_group_t::Remove(map, seq);
}

template <class _key_t, class _value_t>
Status Map<_key_t, _value_t>::Remove(Editor* editor, _map_t* map, _key_t const& key, _value_t* value_ptr)
{
if(map->m_Level==0)
	return _map_item_group_t::Remove(editor, map, key, value_ptr);
return _map_parent_group_t::Remove(editor, map, key, value_ptr);
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::RemoveInternal(Editor* editor, _key_t const& key, _value_t* value_ptr)
{
Status status=Remove(editor, this, key, value_ptr);
if(status==Status::NotFound)
	return false;
if(!FlagHelper::Get(m_Flags, RecursionFlags::Locked))
	DropRoot(editor);
return true;
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::Reset()
{
WriteLock lock(m_Mutex);
ClearInternal();
m_Record=nullptr;
m_Updates.Clear();
if(m_Id)
	{
	m_Record=Record::Create(m_Volume, m_Id);
	SIZE_T size=ReadFromStream(m_Record);
	if(!size)
		{
		m_Record->Begin();
		return;
		}
	if(!m_Record->SkipUpdates())
		return;
	_map_update_t::ReadFromStream(this, m_Record);
	}
}

template <class _key_t, class _value_t>
Status Map<_key_t, _value_t>::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL overwrite, BOOL* created_ptr, BOOL again)
{
if(map->m_Level==0)
	return _map_item_group_t::Set(editor, map, key, value, overwrite, created_ptr);
return _map_parent_group_t::Set(editor, map, key, value, overwrite, created_ptr, again);
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::SetLevel(WORD Level)
{
m_Items.clear();
m_Groups.clear();
m_Level=Level;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::TryGet(_map_t* map, _key_t const& key, _value_t* value_ptr)
{
if(map->m_Level==0)
	return _map_item_group_t::TryGet(map, key, value_ptr);
return _map_parent_group_t::TryGet(map, key, value_ptr);
}

}