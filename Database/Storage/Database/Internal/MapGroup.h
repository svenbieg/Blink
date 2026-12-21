//============
// MapGroup.h
//============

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
template <class _key_t, class _value_t> class MapParentGroup;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//===========
// Map-Group
//===========

template <class _key_t, class _value_t>
class MapGroup: public Object
{
public:
	// Using
	using _map_t=Map<_key_t, _value_t>;
	using _map_parent_group_t=MapParentGroup<_key_t, _value_t>;

	// Friends
	friend _map_parent_group_t;
	friend Object;

	// Common
	Handle<_map_t> Entry;
	_key_t First;
	UINT Id;
	_key_t Last;
	UINT Sequence;

private:
	// Con-/Destructors
	MapGroup(): Id(0), Sequence(-1) {}
	static inline Handle<MapGroup> Create() { return Object::Create<MapGroup>(); }
};

}