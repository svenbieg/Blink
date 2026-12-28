//=======
// Map.h
//=======

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Collections/map.hpp"
#include "Concurrency/ReadLock.h"
#include "Concurrency/WriteLock.h"
#include "Storage/Database/Internal/Map/MapGroup.h"
#include "Storage/Database/Internal/Map/MapItem.h"
#include "Storage/Database/Internal/Map/MapItemGroup.h"
#include "Storage/Database/Internal/Map/MapParentGroup.h"
#include "Storage/Database/Internal/Map/MapUpdate.h"
#include "Storage/Database/Entry.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//======================
// Forward-Declarations
//======================

template <class _key_t, class _value_t> class MapIterator;
template <class _key_t, class _value_t> class MapConstIterator;


//======
// Find
//======

enum class MapFindMode
{
Above,
AboveOrEqual,
Any,
Below,
BelowOrEqual,
Equal
};


//=====
// Map
//=====

template <class _key_t, class _value_t>
class Map: public Entry
{
public:
	// Settings
	static const WORD GROUP_SIZE=10;
	static const UINT MAP_TYPE=ENTRY_TYPE('MAP');

	// Using
	using _map_t=Map<_key_t, _value_t>;
	using _map_const_iterator_t=MapConstIterator<_key_t, _value_t>;
	using _map_item_t=Internal::Map::MapItem<_key_t, _value_t>;
	using _map_item_group_t=Internal::Map::MapItemGroup<_key_t, _value_t>;
	using _map_group_t=Internal::Map::MapGroup<_key_t, _value_t>;
	using _map_iterator_t=MapIterator<_key_t, _value_t>;
	using _map_parent_group_t=Internal::Map::MapParentGroup<_key_t, _value_t>;
	using _map_update_t=Internal::Map::MapUpdate<_key_t, _value_t>;
	using _map_update_add_t=Internal::Map::MapUpdateAdd<_key_t, _value_t>;
	using _map_update_add_child_t=Internal::Map::MapUpdateAddChild<_key_t, _value_t>;
	using _map_update_level_t=Internal::Map::MapUpdateLevel<_key_t, _value_t>;
	using AccessMode=Concurrency::AccessMode;
	using Dwarf=Storage::Encoding::Dwarf;
	using ReadLock=Concurrency::ReadLock;
	using WriteLock=Concurrency::WriteLock;

	// Friends
	friend _map_const_iterator_t;
	friend _map_group_t;
	friend _map_item_t;
	friend _map_item_group_t;
	friend _map_iterator_t;
	friend _map_parent_group_t;
	friend _map_update_t;
	friend Database;
	friend Object;

	// Con-/Destructors
	static inline Handle<Map> Create(Editor* Editor, Entry* Parent)
		{
		return Object::Create<Map>(Editor, Parent);
		}

	// Access
	Handle<_map_iterator_t> Begin();
	Handle<_map_const_iterator_t> Begin(AccessMode Access);
	_value_t Get(_key_t const& Key);
	UINT64 GetCount();
	BOOL TryGet(_key_t const& Key, _value_t* Value);

	// Modification
	BOOL Add(_key_t const& Key, _value_t const& Value);
	BOOL Add(Editor* Editor, _key_t const& Key, _value_t const& Value);
	BOOL Remove(_key_t const& Key, _value_t* Value=nullptr);
	BOOL Remove(Editor* Editor, _key_t const& Key, _value_t* Value=nullptr);
	BOOL Set(_key_t const& Key, _value_t const& Value);
	BOOL Set(Editor* Editor, _key_t const& Key, _value_t const& Value);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

protected:
	// Using
	using _item_map_t=Collections::map<_key_t, Handle<_map_item_t>, WORD, GROUP_SIZE>;
	using _group_map_t=Collections::map<_key_t, Handle<_map_group_t>, WORD, GROUP_SIZE>;

	// Con-/Destructors
	Map(Database* Database, UINT Id);
	Map(Editor* Editor, Entry* Parent);
	static inline Handle<Map> Create(Database* Database, UINT Id)
		{
		return Object::Create<Map>(Database, Id);
		}

	// Common
	VOID ClearInternal();
	VOID Destroy(Editor* Editor)override;
	_key_t const& FirstKey();
	WORD GetChildCount();
	_key_t const& LastKey();
	VOID LiftRoot(Editor* Editor);
	VOID OnChildReleased(Entry* Child)override;
	static VOID Remove(_map_t* Map, UINT Sequence);
	static Status Remove(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t* Value=nullptr);
	VOID Reset()override;
	static Status Set(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Overwrite, BOOL* Created, BOOL Again);
	VOID SetLevel(WORD Level);
	static BOOL TryGet(_map_t* Map, _key_t const& Key, _value_t* Value);
	_group_map_t m_Groups;
	UINT64 m_ItemCount;
	_item_map_t m_Items;
	WORD m_Level;
	UINT m_Sequence;
};


//==========
// Iterator
//==========

template <class _key_t, class _value_t>
class MapIterator: public Object
{
public:
	// Using
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _map_t;
	friend Object;

	// Con-/Destructors
	~MapIterator();

private:
	// Con-/Destructors
	MapIterator(_map_t* Map);
	static inline Handle<MapIterator> Create(_map_t* Map)
		{
		return Object::Create<MapIterator>(Map);
		}

	// Common
	Handle<_map_t> m_Map;
};


//================
// Const Iterator
//================

template <class _key_t, class _value_t>
class MapConstIterator: public Object
{
public:
	// Using
	using _map_t=Map<_key_t, _value_t>;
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

	// Common
	Handle<_map_t> m_Map;
};

}