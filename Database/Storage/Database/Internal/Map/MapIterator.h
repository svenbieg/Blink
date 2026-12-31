//===============
// MapIterator.h
//===============

#pragma once


//=======
// Using
//=======

#include "Concurrency/Mutex.h"
#include "Storage/Database/Internal/Map/MapItem.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Editor;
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
class MapIteratorBase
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
	VOID End();
	BOOL Find(_key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
	BOOL MoveNext();
	BOOL MovePrevious();

protected:
	// Con-/Destructors
	MapIteratorBase(_map_t* Map);

	// Common
	virtual VOID Lock()=0;
	virtual VOID Unlock()=0;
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

	// Con-/Destructors
	~MapIterator();

	// Modification
	BOOL RemoveCurrent(_value_t* Value=nullptr);
	BOOL SetValue(_value_t const& Value);

protected:
	// Con-/Destructors
	MapIterator(Editor* Editor, _map_t* Map);

	// Common
	VOID Lock()override;
	VOID Unlock()override;
	Handle<Editor> m_Editor;
	BOOL m_Locked;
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

	// Con-/Destructors
	~MapConstIterator();

protected:
	// Con-/Destructors
	MapConstIterator(_map_t* Map);

	// Common
	VOID Lock()override;
	VOID Unlock()override;
	BOOL m_Locked;
};


//===================
// Internal Iterator
//===================

template <class _key_t, class _value_t>
class MapInternalIterator: public MapIterator<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapIterator<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;

	// Friends
	friend _map_t;

protected:
	// Con-/Destructors
	MapInternalIterator(Editor* Editor, _map_t* Map);

	// Common
	VOID Lock()override;
	VOID Unlock()override;
};

}