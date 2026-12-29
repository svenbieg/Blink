//============
// MapGroup.h
//============

#pragma once


//=======
// Using
//=======

#include "Storage/Encoding/Dwarf.h"
#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"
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
template <class _key_t, class _value_t> class MapParentGroup;
template <class _key_t, class _value_t> class MapUpdate;
template <class _key_t, class _value_t> class MapUpdateAddChild;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//===========
// Map-Group
//===========

template <class _key_t, class _value_t>
class MapGroup: public Object
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_parent_group_t=MapParentGroup<_key_t, _value_t>;
	using _map_update_t=MapUpdate<_key_t, _value_t>;
	using _map_update_add_child_t=MapUpdateAddChild<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _map_parent_group_t;
	friend _map_update_t;
	friend Object;

	// Common
	_map_t* Child;
	_key_t First;
	Handle<_map_t> Get();
	UINT Id;
	UINT64 ItemCount;
	_key_t Last;
	UINT Sequence;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream);
	SIZE_T WriteToStream(OutputStream* Stream);

private:
	// Con-/Destructors
	MapGroup(_map_t* Map);
	MapGroup(_map_t* Map, _map_t* Child);
	MapGroup(_map_t* Map, _map_update_add_child_t* Update);
	static inline Handle<MapGroup> Create(_map_t* Map)
		{
		return Object::Create<MapGroup>(Map);
		}
	static inline Handle<MapGroup> Create(_map_t* Map, _map_t* Child)
		{
		return Object::Create<MapGroup>(Map, Child);
		}
	static inline Handle<MapGroup> Create(_map_t* Map, _map_update_add_child_t* Update)
		{
		return Object::Create<MapGroup>(Map, Update);
		}

	// Common
	Handle<_map_t> m_Child;
	_map_t* m_Map;
};

}