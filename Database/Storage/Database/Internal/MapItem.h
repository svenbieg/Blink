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

namespace Storage::Database::Internal
{
template <class _key_t, class _value_t> class MapItemGroup;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//==========
// Map-Item
//==========

template <class _key_t, class _value_t>
class MapItem: public Object
{
public:
	// Using
	using _map_t=Map<_key_t, _value_t>;
	using _map_item_group_t=MapItemGroup<_key_t, _value_t>;

	// Friends
	friend _map_item_group_t;
	friend Object;

	// Common
	_key_t Key;
	UINT Sequence;
	_value_t Value;

private:
	// Con-/Destructors
	MapItem(): Sequence(-1) {}
	static inline Handle<MapItem> Create() { return Object::Create<MapItem>(); }
};

}