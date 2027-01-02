//==================
// MapParentGroup.h
//==================

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapGroup.h"
#include "Storage/Database/Internal/Map/MapItemGroup.h"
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


//==============
// Parent-Group
//==============

template <class _key_t, class _value_t>
class MapParentGroup
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_group_t=MapGroup<_key_t, _value_t>;
	using _map_item_t=MapItem<_key_t, _value_t>;
	using _map_item_group_t=MapItemGroup<_key_t, _value_t>;
	using _map_parent_group_t=MapParentGroup<_key_t, _value_t>;
	using _map_update_t=MapUpdate<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;
	using RecursionFlags=_map_t::RecursionFlags;

	// Friends
	friend _map_t;
	friend _map_update_t;

	// Access
	static Handle<_map_item_t> Find(_map_t* Map, _key_t const& Key, MapFindMode Mode);
	static BOOL TryGet(_map_t* Map, _key_t const& Key, _value_t* Value);

	// Modification
	static VOID Remove(_map_t* Map, UINT Sequence);
	static Status Remove(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t* Value);
	static Status Set(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Overwrite, BOOL* Created, BOOL Again);

	// Entry
	static SIZE_T ReadFromStream(_map_t* Map, InputStream* Stream);
	static SIZE_T WriteToStream(_map_t* Map, OutputStream* Stream);

private:
	// Common
	static VOID AddChild(Editor* Editor, _map_t* Map, _map_t* Child);
	static VOID AddChild(Editor* Editor, _map_t* Map, _map_group_t* Group);
	static BOOL CombineChildren(Editor* Editor, _map_t* Map, WORD Position);
	static VOID DeleteChild(Editor* Editor, _map_t* Map, WORD Position);
	static WORD FindInternal(_map_t* Map, _key_t const& Key, MapFindMode Mode);
	static Handle<_map_t> GetChild(_map_t* Map, WORD Position);
	static Handle<_map_item_t> GetFirstItem(_map_t* Map);
	static WORD GetItemPosition(_map_t* Map, _key_t const& Key, WORD* Position, BOOL MustExist);
	static Handle<_map_item_t> GetLastItem(_map_t* Map);
	static WORD GetNearestSpace(_map_t* Map, WORD Group);
	static VOID MoveChildren(Editor* Editor, _map_t* Map, WORD Source, WORD Destination, WORD Count);
	static VOID MoveEmptySlot(Editor* Editor, _map_t* Map, WORD Source, WORD Destination);
	static Handle<_map_group_t> RemoveChild(Editor* Editor, _map_t* Map, WORD Position);
	static BOOL ShiftChildren(Editor* Editor, _map_t* Map, WORD Position, WORD Count);
	static VOID SetCount(_map_t* Map, UINT Sequence, UINT64 ItemCount);
	static VOID SetFirst(_map_t* Map, UINT Sequence, _key_t const& Key);
	static Status SetInternal(Editor* Editor, _map_t* Map, _key_t const& Key, _value_t const& Value, BOOL Overwrite, BOOL* Created, WORD* Position, BOOL Again);
	static VOID SetLast(_map_t* Map, UINT Sequence, _key_t const& Key);
	static BOOL SplitChild(Editor* Editor, _map_t* Map, WORD Position);
	static VOID UpdateBounds(Editor* Editor, _map_t* Map, WORD Position);
	static VOID UpdateFirst(Editor* Editor, _map_t* Map, WORD Position);
	static VOID UpdateLast(Editor* Editor, _map_t* Map, WORD Position);
};

}