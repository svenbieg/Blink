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

namespace Storage::Database::Internal {


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map):
Id(0),
Sequence(map->m_Sequence++)
{}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_t* child):
Entry(child),
First(child->FirstKey()),
Id(0),
Last(child->LastKey()),
Sequence(map->m_Sequence++)
{
map->m_Groups.set(First, this);
}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_update_add_child_t* update):
First(update->First),
Id(update->Id),
Last(update->Last),
Sequence(update->Sequence)
{
map->m_Groups.set(First, this);
}

}