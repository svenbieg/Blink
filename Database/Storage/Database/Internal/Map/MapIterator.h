//===============
// MapIterator.h
//===============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapItem.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
template <class _key_t, class _value_t> class Map;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//======
// Base
//======

template <class _key_t, class _value_t>
class MapIteratorBase: public Object
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_item_t=MapItem<_key_t, _value_t>;
	using find_func=Collections::find_func;

	// Access
	_key_t const& GetKey()const;
	_value_t const& GetValue()const;
	BOOL HasCurrent()const;

	// Navigation
	BOOL Begin();
	BOOL End();
	BOOL Find(_key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
	BOOL MoveNext();
	BOOL MovePrevious();

protected:
	// Settings
	static const UINT POS_AFTER=-2;
	static const UINT POS_BEFORE=-1;

	// Con-/Destructors
	MapIteratorBase(_map_t* Map);

	// Common
	Handle<_map_item_t> m_Current;
	Handle<_map_t> m_Map;
};


//==========
// Iterator
//==========

template <class _key_t, class _value_t>
class MapIterator: public MapIteratorBase<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapIteratorBase<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;

	// Friends
	friend _map_t;
	friend Object;

	// Modification
	BOOL RemoveCurrent();
	BOOL SetValue(_value_t const& Value);

private:
	// Con-/Destructors
	MapIterator(Editor* Editor, _map_t* Map);
	static inline Handle<MapIterator> Create(Editor* Editor, _map_t* Map)
		{
		return Object::Create<MapIterator>(Editor, Map);
		}

	// Common
	Handle<Editor> m_Editor;
};


//================
// Const Iterator
//================

template <class _key_t, class _value_t>
class MapConstIterator: public MapIteratorBase<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapIteratorBase<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using AccessMode=Concurrency::AccessMode;

	// Friends
	friend _map_t;
	friend Object;

	// Con-/Destructors
	~MapConstIterator();

private:
	// Con-/Destructors
	MapConstIterator(_map_t* Map);
	static inline Handle<MapConstIterator> Create(_map_t* Map)
		{
		return Object::Create<MapConstIterator>(Map);
		}
};

}