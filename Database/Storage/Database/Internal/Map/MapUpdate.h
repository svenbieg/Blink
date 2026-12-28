//=============
// MapUpdate.h
//=============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapGroup.h"
#include "Storage/Database/Internal/Map/MapItem.h"
#include "Storage/Database/Internal/Map/MapItemGroup.h"
#include "Storage/Database/Internal/Map/MapParentGroup.h"
#include "Storage/Database/Update.h"
#include "Storage/Encoding/Dwarf.h"
#include "Handle.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
template <class key_t, class value_t> class Map;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//======
// Type
//======

enum class MapUpdateType: BYTE
{
Add=BYTE(UpdateType::COUNT),
AddChild,
Level,
Remove,
Set,
SetCount,
SetFirst,
SetLast
};


//========
// Update
//========

template <class _key_t, class _value_t>
class MapUpdate: public Update
{
public:
	// Using
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_group_t=MapGroup<_key_t, _value_t>;
	using _map_item_t=MapItem<_key_t, _value_t>;
	using _map_item_group_t=MapItemGroup<_key_t, _value_t>;
	using _map_parent_group_t=MapParentGroup<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;

	// Friends
	friend _map_t;

protected:
	// Con-/Destructors
	MapUpdate(_map_t* Map): Update(Map), m_Map(Map) {}

	// Common
	static SIZE_T ReadFromStream(_map_t* Map, InputStream* Stream);
	static SIZE_T ReadUpdate(_map_t* Map, InputStream* Stream, MapUpdateType Type);
	_map_t* m_Map;
};


//=====
// Add
//=====

template <class _key_t, class _value_t>
class MapUpdateAdd: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_item_t=MapItem<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	_key_t Key;
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::Add);
	_value_t Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateAdd(_map_t* Map);
	MapUpdateAdd(_map_t* Map, _map_item_t* Item);
	static VOID Create(_map_t* Map, _map_item_t* Item);
};


//===========
// Add Child
//===========

template <class _key_t, class _value_t>
class MapUpdateAddChild: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using _map_group_t=MapGroup<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	Handle<Entry> Child;
	_key_t First;
	UINT Id;
	UINT64 ItemCount;
	_key_t Last;
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::AddChild);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateAddChild(_map_t* Map);
	MapUpdateAddChild(_map_t* Map, _map_group_t* Group);
	static VOID Create(_map_t* Map, _map_group_t* Group);
};


//=======
// Level
//=======

template <class _key_t, class _value_t>
class MapUpdateLevel: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	WORD Level;
	static const BYTE Type=BYTE(MapUpdateType::Level);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateLevel(_map_t* Map, WORD Level=-1);
	static VOID Create(_map_t* Map, WORD Level);
};


//========
// Remove
//========

template <class _key_t, class _value_t>
class MapUpdateRemove: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::Remove);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateRemove(_map_t* Map, UINT Sequence=-1);
	static VOID Create(_map_t* Map, UINT Sequence);
};


//=====
// Set
//=====

template <class _key_t, class _value_t>
class MapUpdateSet: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::Set);
	_value_t Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateSet(_map_t* Map);
	MapUpdateSet(_map_t* Map, UINT Sequence, _value_t const& Value);
	static VOID Create(_map_t* Map, UINT Sequence, _value_t const& Value);
};


//===========
// Set Count
//===========

template <class _key_t, class _value_t>
class MapUpdateSetCount: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	UINT64 ItemCount;
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::SetCount);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateSetCount(_map_t* Map);
	MapUpdateSetCount(_map_t* Map, UINT Sequence, UINT64 ItemCount);
	static VOID Create(_map_t* Map, UINT Sequence, UINT64 ItemCount);
};


//===========
// Set First
//===========

template <class _key_t, class _value_t>
class MapUpdateSetFirst: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	_key_t Key;
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::SetFirst);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateSetFirst(_map_t* Map);
	MapUpdateSetFirst(_map_t* Map, UINT Sequence, _key_t const& Key);
	static VOID Create(_map_t* Map, UINT Sequence, _key_t const& Key);
};


//==========
// Set Last
//==========

template <class _key_t, class _value_t>
class MapUpdateSetLast: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Storage::Database::Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;
	friend Object;

	// Common
	_key_t Key;
	UINT Sequence;
	static const BYTE Type=BYTE(MapUpdateType::SetLast);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	MapUpdateSetLast(_map_t* Map);
	MapUpdateSetLast(_map_t* Map, UINT Sequence, _key_t const& Key);
	static VOID Create(_map_t* Map, UINT Sequence, _key_t const& Key);
};

}