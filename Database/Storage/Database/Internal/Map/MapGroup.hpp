//==============
// MapGroup.hpp
//==============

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
// Common
//========

template <class _key_t, class _value_t>
Handle<Storage::Database::Map<_key_t, _value_t>> MapGroup<_key_t, _value_t>::Get(_map_t* map)
{
if(!Child)
	Child=_map_t::Create(map->m_Database, Id);
return Child;
}


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map):
Child(nullptr),
Id(0),
Sequence(map->m_Sequence++)
{}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_t* child):
Child(child),
First(child->FirstKey()),
Id(child->GetId()),
Last(child->LastKey()),
Sequence(map->m_Sequence++),
m_Child(child)
{
map->m_Groups.add(First, this);
}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_update_add_child_t* update):
Child(nullptr),
First(update->First),
Id(update->Id),
Last(update->Last),
Sequence(update->Sequence)
{
map->m_Groups.add(First, this);
}

}