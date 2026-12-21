//=========
// Map.hpp
//=========

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/MapItemGroup.hpp"
#include "Storage/Database/Internal/MapParentGroup.hpp"


//===========
// Namespace
//===========

namespace Storage::Database {


//========
// Common
//========

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Remove(_key_t const& key)
{
auto editor=m_Database->Edit();
BOOL removed=Remove(editor, key);
if(removed)
	editor->Save();
return removed;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::Remove(Editor* editor, _key_t const& key)
{
throw NotImplementedException();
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
if(m_Level==0)
	{
	Status status=_map_item_group_t::Set(editor, this, key, value);
	if(status==Status::Overflow)
		{
		auto child=_map_t::Create(editor);
		for(auto item: m_Items)
			_map_item_group_t::Set(editor, child, item->Key, item->Value);
		auto group=_map_group_t::Create();
		group->First=child->FirstKey();
		group->Last=child->LastKey();
		group->Map=child;
		group->Sequence=m_Sequence++;
		m_Groups.set(group->First, group);
		m_Items.clear();
		m_Level=1;
		if(m_Record)
			{
			Internal::MapUpdateLevel<_key_t, _value_t>::Create(this, m_Level);
			Internal::MapUpdateAddChild<_key_t, _value_t>::Create(this, child);
			}
		Entry::Invalidate(editor);
		return true;
		}
	return status==Status::Success;
	}
Status status=_map_parent_group_t::Set(editor, this, key, value);
throw NotImplementedException();
return false;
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


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
Map<_key_t, _value_t>::Map(Database* database, UINT id):
Entry(database, id, MAP_TYPE),
m_Level(-1),
m_Sequence(0)
{
m_Record=Record::Create(m_Volume, m_Id);
ReadFromStream(m_Record);
m_Record->SkipUpdates();
_map_update_t::ReadFromStream(this, m_Record);
}

template <class _key_t, class _value_t>
Map<_key_t, _value_t>::Map(Editor* editor):
Entry(editor, MAP_TYPE),
m_Level(0),
m_Sequence(0)
{}


//================
// Common Private
//================

template <class _key_t, class _value_t>
_key_t const& Map<_key_t, _value_t>::FirstKey()
{
if(m_Level==0)
	return m_Items[0]->Key;
return m_Groups[0]->First;
}

template <class _key_t, class _value_t>
WORD Map<_key_t, _value_t>::GetChildCount()
{
if(m_Level==0)
	return m_Items.get_count();
return m_Groups.get_count();
}

template <class _key_t, class _value_t>
_key_t const& Map<_key_t, _value_t>::LastKey()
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
Status Map<_key_t, _value_t>::SetInternal(Editor* Editor, _key_t const& Key, _value_t const& Value)
{
if(m_Level==0)
	return _map_item_group_t::Set(Editor, Key, Value);
return _map_parent_group_t::Set(Editor, Key, Value);
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::SetLevel(WORD Level)
{
m_Items.clear();
m_Groups.clear();
m_Level=Level;
}

}