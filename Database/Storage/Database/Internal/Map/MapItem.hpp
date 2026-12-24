//=============
// MapItem.hpp
//=============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
MapItem<_key_t, _value_t>::MapItem(_map_t* map):
Sequence(map->m_Sequence++)
{}

template <class _key_t, class _value_t>
MapItem<_key_t, _value_t>::MapItem(_map_t* map, _map_update_add_t* update):
Key(update->Key),
Sequence(update->Sequence),
Value(update->Value)
{
map->m_Items.set(Key, this);
}

template <class _key_t, class _value_t>
MapItem<_key_t, _value_t>::MapItem(_map_t* map, _key_t const& key, _value_t const& value):
Key(key),
Sequence(map->m_Sequence++),
Value(value)
{
map->m_Items.set(Key, this);
}

}