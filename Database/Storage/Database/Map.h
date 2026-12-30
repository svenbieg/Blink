//=======
// Map.h
//=======

// Collection of sorted key value pairs.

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
#include "Storage/Database/Internal/Map/MapIterator.h"
#include "Storage/Database/Internal/Map/MapParentGroup.h"
#include "Storage/Database/Internal/Map/MapUpdate.h"
#include "Storage/Database/Entry.h"
#include "FlagHelper.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database::Internal
{
class BlockMap;
}


//===========
// Namespace
//===========

namespace Storage::Database {


//=======
// Flags
//=======

enum class MapFlags: UINT
{
None=0,
Count=1
};


//=====
// Map
//=====

template <class _key_t, class _value_t>
class Map: public virtual Entry
{
public:
	// Settings
	static const WORD GROUP_SIZE=10;
	static const UINT MAP_TYPE=ENTRY_TYPE('MAP');

	// Using
	using _map_t=Map<_key_t, _value_t>;
	using _map_const_iterator_t=Internal::Map::MapConstIterator<_key_t, _value_t>;
	using _map_item_t=Internal::Map::MapItem<_key_t, _value_t>;
	using _map_item_group_t=Internal::Map::MapItemGroup<_key_t, _value_t>;
	using _map_group_t=Internal::Map::MapGroup<_key_t, _value_t>;
	using _map_iterator_base_t=Internal::Map::MapIteratorBase<_key_t, _value_t>;
	using _map_iterator_t=Internal::Map::MapIterator<_key_t, _value_t>;
	using _map_parent_group_t=Internal::Map::MapParentGroup<_key_t, _value_t>;
	using _map_recursion_t=Internal::Map::MapRecursion<_key_t, _value_t>;
	using _map_update_t=Internal::Map::MapUpdate<_key_t, _value_t>;
	using _map_update_add_t=Internal::Map::MapUpdateAdd<_key_t, _value_t>;
	using _map_update_add_child_t=Internal::Map::MapUpdateAddChild<_key_t, _value_t>;
	using _map_update_level_t=Internal::Map::MapUpdateLevel<_key_t, _value_t>;
	using BlockMap=Internal::BlockMap;
	using Dwarf=Storage::Encoding::Dwarf;
	using ReadLock=Concurrency::ReadLock;
	using WriteLock=Concurrency::WriteLock;

	// Friends
	friend _map_const_iterator_t;
	friend _map_group_t;
	friend _map_item_t;
	friend _map_item_group_t;
	friend _map_iterator_t;
	friend _map_iterator_base_t;
	friend _map_parent_group_t;
	friend _map_recursion_t;
	friend _map_update_t;
	friend BlockMap;
	friend Object;

	// Con-/Destructors
	static inline Handle<Map> Create(Database* Database, UINT Id, MapFlags Flags=MapFlags::Count)
		{
		return Object::Create<Map>(Database, Id, Flags);
		}
	static inline Handle<Map> Create(Editor* Editor, MapFlags Flags=MapFlags::Count)
		{
		return Object::Create<Map>(Editor, Flags);
		}

	// Common
	VOID Destroy(Editor* Editor)override;

	// Access
	_map_const_iterator_t Begin();
	_map_iterator_t Begin(Editor* Editor);
	_map_const_iterator_t Find(_key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
	_map_iterator_t Find(Editor* Editor, _key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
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

	// Flags
	enum class RecursionFlags
		{
		Dirty=UINT(MapFlags::Count)<<1,
		Locked=UINT(MapFlags::Count)<<2
		};

	// Con-/Destructors
	Map(Database* Database, UINT Id, MapFlags Flags);
	Map(Editor* Editor, MapFlags Flags);

	// Common
	VOID ClearInternal();
	VOID DropRoot(Editor* Editor);
	static Handle<_map_item_t> Find(_map_t* Map, _key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
	_map_recursion_t FindInternal(Editor* Editor, _key_t const& Key, MapFindMode Mode=MapFindMode::Equal);
	WORD GetChildCount();
	Handle<_map_item_t> GetFirstItem();
	_key_t const& GetFirstKey();
	Handle<_map_item_t> GetLastItem();
	_key_t const& GetLastKey();
	VOID LiftRoot(Editor* Editor);
	VOID OnChildReleased(Entry* Child)override;
	static VOID Remove(_map_t* Map, UINT Sequence);
	static Status Remove(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t* Value);
	BOOL RemoveInternal(Editor* Editor, _key_t const& Key, _value_t* Value=nullptr);
	VOID Reset()override;
	static Status Set(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Overwrite, BOOL* Created, BOOL Again);
	VOID SetLevel(WORD Level);
	static BOOL TryGet(_map_t* Map, _key_t const& Key, _value_t* Value);
	MapFlags m_Flags;
	_group_map_t m_Groups;
	UINT64 m_ItemCount;
	_item_map_t m_Items;
	WORD m_Level;
	UINT m_Sequence;
};

}