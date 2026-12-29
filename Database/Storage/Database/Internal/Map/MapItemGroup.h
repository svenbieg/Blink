//================
// MapItemGroup.h
//================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapItem.h"
#include "Storage/Encoding/Dwarf.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Editor;
template <class _key_t, class _value_t> class Map;
}

namespace Storage::Database::Internal::Map
{
template <class _key_t, class _value_t> class MapUpdate;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//============
// Item-Group
//============

template <class _key_t, class _value_t>
class MapItemGroup
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_item_t=MapItem<_key_t, _value_t>;
	using _map_update_t=MapUpdate<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using find_func=Collections::find_func;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _map_t;
	friend _map_update_t;

protected:
	// Access
	static Handle<_map_item_t> Find(_map_t* Map, _key_t const& Key, MapFindMode Mode);
	static BOOL TryGet(_map_t* Map, _key_t const& Key, _value_t* Value);

	// Modification
	static VOID Add(Editor* Editor, _map_t* Map, _map_item_t* Item);
	static VOID Remove(_map_t* Map, UINT Sequence);
	static Handle<_map_item_t> Remove(Editor* Editor, _map_t* Map, WORD Position);
	static Status Remove(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t* Value);
	static VOID Set(_map_t* Map, UINT Sequence, _value_t const& Value);
	static Status Set(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Overwrite, BOOL* Created);

	// Entry
	static SIZE_T ReadFromStream(_map_t* Map, InputStream* Stream);
	static SIZE_T WriteToStream(_map_t* Map, OutputStream* Stream);
};

}