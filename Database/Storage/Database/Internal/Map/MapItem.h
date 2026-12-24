//===========
// MapItem.h
//===========

#pragma once


//=======
// Using
//=======

#include "Handle.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
template <class _key_t, class _value_t> class Map;
}

namespace Storage::Database::Internal::Map
{
template <class _key_t, class _value_t> class MapItemGroup;
template <class _key_t, class _value_t> class MapUpdate;
template <class _key_t, class _value_t> class MapUpdateAdd;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//==========
// Map-Item
//==========

template <class _key_t, class _value_t>
class MapItem: public Object
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_item_group_t=MapItemGroup<_key_t, _value_t>;
	using _map_update_t=MapUpdate<_key_t, _value_t>;
	using _map_update_add_t=MapUpdateAdd<_key_t, _value_t>;

	// Friends
	friend _map_item_group_t;
	friend _map_update_t;
	friend Object;

	// Common
	_key_t Key;
	UINT Sequence;
	_value_t Value;

private:
	// Con-/Destructors
	MapItem(_map_t* Map);
	MapItem(_map_t* Map, _map_update_add_t* Update);
	MapItem(_map_t* Map, _key_t const& Key, _value_t const& Value);
	static inline Handle<MapItem> Create(_map_t* Map)
		{
		return Object::Create<MapItem>(Map);
		}
	static inline Handle<MapItem> Create(_map_t* Map, _map_update_add_t* Update)
		{
		return Object::Create<MapItem>(Map, Update);
		}
	static inline Handle<MapItem> Create(_map_t* Map, _key_t const& Key, _value_t const& Value)
		{
		return Object::Create<MapItem>(Map, Key, Value);
		}
};

}