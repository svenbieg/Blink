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
#include "Storage/Database/Internal/MapGroup.h"
#include "Storage/Database/Internal/MapItem.h"
#include "Storage/Database/Internal/MapItemGroup.h"
#include "Storage/Database/Internal/MapParentGroup.h"
#include "Storage/Database/Internal/MapUpdate.h"
#include "Storage/Database/Database.h"
#include "Storage/Encoding/Unsigned.h"


//===========
// Namespace
//===========

namespace Storage::Database {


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
	using _map_item_t=Internal::MapItem<_key_t, _value_t>;
	using _map_item_group_t=Internal::MapItemGroup<_key_t, _value_t>;
	using _map_group_t=Internal::MapGroup<_key_t, _value_t>;
	using _map_parent_group_t=Internal::MapParentGroup<_key_t, _value_t>;
	using _map_update_t=Internal::MapUpdate<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using ReadLock=Concurrency::ReadLock;
	using WriteLock=Concurrency::WriteLock;
	using Unsigned=Storage::Encoding::Unsigned;

	// Friends
	friend _map_group_t;
	friend _map_item_t;
	friend _map_item_group_t;
	friend _map_parent_group_t;
	friend Object;

	// Con-/Destructors
	static inline Handle<Map> Create(Database* Database, UINT Id)
		{
		return Entry::Create<Map>(Database, Id);
		}
	static inline Handle<Map> Create(Editor* Editor)
		{
		return Object::Create<Map>(Editor);
		}

	// Modification
	BOOL Remove(_key_t const& Key, _value_t* Value=nullptr);
	BOOL Remove(Editor* Editor, _key_t const& Key, _value_t* Value=nullptr);
	BOOL Set(_key_t const& Key, _value_t const& Value);
	BOOL Set(Editor* Editor, _key_t const& Key, _value_t const& Value);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Using
	using _item_map_t=Collections::map<_key_t, Handle<_map_item_t>, WORD, GROUP_SIZE>;
	using _group_map_t=Collections::map<_key_t, Handle<_map_group_t>, WORD, GROUP_SIZE>;

	// Con-/Destructors
	Map(Database* Database, UINT Id);
	Map(Editor* Editor);

	// Common
	_key_t const& FirstKey();
	WORD GetChildCount();
	_key_t const& LastKey();
	static VOID Remove(_map_t* Map, UINT Sequence);
	static Status Remove(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t* Value=nullptr);
	static Status Set(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Again=false);
	VOID SetLevel(WORD Level);
	_item_map_t m_Items;
	_group_map_t m_Groups;
	WORD m_Level;
	UINT m_Sequence;
};

}


//======================
// Forward-Declarations
//======================

#include "Storage/Database/Internal/Map.hpp"
