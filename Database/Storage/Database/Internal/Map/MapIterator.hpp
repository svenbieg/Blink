//=================
// MapIterator.hpp
//=================

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Database.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//========
// Access
//========

template <class _key_t, class _value_t>
_key_t const& MapIteratorBase<_key_t, _value_t>::GetKey()const
{
if(!m_Current)
	throw OutOfRangeException();
return m_Current->Key;
}

template <class _key_t, class _value_t>
_value_t const& MapIteratorBase<_key_t, _value_t>::GetValue()const
{
if(!m_Current)
	throw OutOfRangeException();
return m_Current->Value;
}

template <class _key_t, class _value_t>
BOOL MapIteratorBase<_key_t, _value_t>::HasCurrent()const
{
return m_Current!=nullptr;
}


//============
// Navigation
//============

template <class _key_t, class _value_t>
BOOL MapIteratorBase<_key_t, _value_t>::Begin()
{
Lock();
m_Current=m_Map->GetFirstItem();
if(!m_Current)
	{
	Unlock();
	return false;
	}
return true;
}

template <class _key_t, class _value_t>
VOID MapIteratorBase<_key_t, _value_t>::End()
{
m_Current=nullptr;
Unlock();
}

template <class _key_t, class _value_t>
BOOL MapIteratorBase<_key_t, _value_t>::Find(_key_t const& key, MapFindMode mode)
{
Lock();
m_Current=_map_t::Find(m_Map, key, mode);
if(!m_Current)
	{
	Unlock();
	return false;
	}
return true;
}

template <class _key_t, class _value_t>
BOOL MapIteratorBase<_key_t, _value_t>::MoveNext()
{
if(!m_Current)
	return false;
auto map=m_Current->Parent;
auto const& key=m_Current->Key;
auto it=map->m_Items.find(key, find_func::above);
if(it.has_current())
	{
	m_Current=it.get_value();
	return true;
	}
while(map)
	{
	auto parent=dynamic_cast<_map_t*>(map->m_Parent.Get());
	if(!parent)
		break;
	auto it=parent->m_Groups.find(key, find_func::above);
	if(it.has_current())
		{
		auto child=it->Get();
		m_Current=child->GetFirstItem();
		return true;
		}
	map=parent;
	}
m_Current=nullptr;
Unlock();
return false;
}

template <class _key_t, class _value_t>
BOOL MapIteratorBase<_key_t, _value_t>::MovePrevious()
{
if(!m_Current)
	return false;
auto map=m_Current->Parent;
auto const& key=m_Current->Key;
auto it=map->m_Items.find(key, find_func::below);
if(it.has_current())
	{
	m_Current=it.get_value();
	return true;
	}
while(map)
	{
	auto parent=dynamic_cast<_map_t*>(map->m_Parent.Get());
	if(!parent)
		break;
	auto it=parent->m_Groups.find(key, find_func::below);
	if(it.has_current())
		{
		auto child=it->Get();
		m_Current=child->GetLastItem();
		return true;
		}
	map=parent;
	}
m_Current=nullptr;
Unlock();
return false;
}


//================
// Base Protected
//================

template <class _key_t, class _value_t>
MapIteratorBase<_key_t, _value_t>::MapIteratorBase(_map_t* map):
m_Map(map)
{}


//==========
// Iterator
//==========

template <class _key_t, class _value_t>
MapIterator<_key_t, _value_t>::~MapIterator()
{
Unlock();
}

template <class _key_t, class _value_t>
BOOL MapIterator<_key_t, _value_t>::RemoveCurrent(_value_t* value_ptr)
{
if(!_base_t::m_Current)
	throw OutOfRangeException();
auto map=_base_t::m_Map;
auto key=_base_t::m_Current->Key;
BOOL next=_base_t::MoveNext();
map->RemoveInternal(m_Editor, key, value_ptr);
return next;
}

template <class _key_t, class _value_t>
BOOL MapIterator<_key_t, _value_t>::SetValue(_value_t const& value)
{
if(!_base_t::m_Current)
	throw OutOfRangeException();
auto map=_base_t::m_Current->Parent;
auto key=_base_t::m_Current->Key;
BOOL created=false;
Status status=_map_t::Set(m_Editor, map, key, value, true, &created, false);
return status==Status::Success;
}


//====================
// Iterator Protected
//====================

template <class _key_t, class _value_t>
MapIterator<_key_t, _value_t>::MapIterator(Editor* editor, _map_t* map):
_base_t(map),
m_Editor(editor),
m_Locked(false)
{}

template <class _key_t, class _value_t>
VOID MapIterator<_key_t, _value_t>::Lock()
{
if(!m_Locked)
	{
	_base_t::m_Map->m_Mutex.Lock();
	m_Locked=true;
	}
}

template <class _key_t, class _value_t>
VOID MapIterator<_key_t, _value_t>::Unlock()
{
if(m_Locked)
	{
	_base_t::m_Map->m_Mutex.Unlock();
	m_Locked=false;
	}
}


//================
// Const Iterator
//================

template <class _key_t, class _value_t>
MapConstIterator<_key_t, _value_t>::~MapConstIterator()
{
Unlock();
}


//==========================
// Const Iterator Protected
//==========================

template <class _key_t, class _value_t>
MapConstIterator<_key_t, _value_t>::MapConstIterator(_map_t* map):
_base_t(map),
m_Locked(false)
{}

template <class _key_t, class _value_t>
VOID MapConstIterator<_key_t, _value_t>::Lock()
{
if(!m_Locked)
	{
	_base_t::m_Map->m_Mutex.Lock(AccessMode::ReadOnly);
	m_Locked=true;
	}
}

template <class _key_t, class _value_t>
VOID MapConstIterator<_key_t, _value_t>::Unlock()
{
if(m_Locked)
	{
	_base_t::m_Map->m_Mutex.Unlock(AccessMode::ReadOnly);
	m_Locked=false;
	}
}


//===================
// Internal Iterator
//===================

template <class _key_t, class _value_t>
MapInternalIterator<_key_t, _value_t>::MapInternalIterator(Editor* editor, _map_t* map):
_base_t(editor, map)
{}

template <class _key_t, class _value_t>
VOID MapInternalIterator<_key_t, _value_t>::Lock()
{}

template <class _key_t, class _value_t>
VOID MapInternalIterator<_key_t, _value_t>::Unlock()
{}

}