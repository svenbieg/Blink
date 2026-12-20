//=============
// MapUpdate.h
//=============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Updates/EntryUpdate.h"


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

namespace Storage::Database::Updates {


//=========
// Updates
//=========

enum class MapUpdateId: BYTE
{
None=0,
Add=BYTE(EntryUpdateId::COUNT),
AddChild,
LevelDown,
LevelUp,
Remove,
Set,
SetFirst,
SetLast
};


//============
// Map-Update
//============

template <class _key_t, class _value_t>
class MapUpdate: public EntryUpdate
{
public:
	// Using
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _map_t;
	friend EntryUpdate;

protected:
	// Con-/Destructors
	MapUpdate(_map_t* Map): EntryUpdate(Map), m_Map(Map) {}

	// Common
	static SIZE_T ReadFromStream(_map_t* Map, InputStream* Stream);
	static SIZE_T ReadUpdate(_map_t* Map, InputStream* Stream, MapUpdateId Id);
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

private:
	// Con-/Destructors
	MapUpdateAdd(_map_t* Map): _base_t(Map)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateAdd(_map_t* Map, UINT Sequence, _key_t const& Key, _value_t const& Value):
		_base_t(Map), m_Key(Key), m_Sequence(Sequence), m_Value(Value)
		{
		EntryUpdate::AppendUpdate(this);
		}

	// Common
	_key_t m_Key;
	UINT m_Sequence;
	_value_t m_Value;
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

private:
	// Con-/Destructors
	MapUpdateAddChild(_map_t* Map): _base_t(Map), m_Sequence(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateAddChild(_map_t* Map, UINT Sequence, _map_t* Child):
		_base_t(Map), m_Child(Child), m_Sequence(Sequence)
		{
		EntryUpdate::AppendUpdate(this);
		}

	// Common
	Handle<_map_t> m_Child;
	UINT m_Sequence;
};


//============
// Level Down
//============

template <class _key_t, class _value_t>
class MapUpdateLevelDown: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

private:
	// Con-/Destructors
	MapUpdateLevelDown(_map_t* Map): _base_t(Map), m_Level(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateLevelDown(_map_t* Map, WORD Level): _base_t(Map), m_Level(Level)
		{
		EntryUpdate::ClearUpdates();
		EntryUpdate::AppendUpdate(this);
		}

	// Common
	WORD m_Level;
};


//==========
// Level Up
//==========

template <class _key_t, class _value_t>
class MapUpdateLevelUp: public MapUpdate<_key_t, _value_t>
{
public:
	// Using
	using _base_t=MapUpdate<_key_t, _value_t>;
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

private:
	// Con-/Destructors
	MapUpdateLevelUp(_map_t* Map): _base_t(Map), m_ChildId(0), m_Level(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateLevelUp(_map_t* Map, WORD Level, Entry* Child):
		_base_t(Map), m_Child(Child), m_ChildId(0), m_Level(Level)
		{
		EntryUpdate::ClearUpdates();
		EntryUpdate::AppendUpdate(this);
		}

	// Common
	Handle<Entry> m_Child;
	UINT m_ChildId;
	WORD m_Level;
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	inline UINT GetSequence()const { return m_Sequence; }

private:
	// Con-/Destructors
	MapUpdateRemove(_map_t* Map): _base_t(Map), m_Sequence(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateRemove(_map_t* Map, UINT Sequence);

	// Common
	UINT m_Sequence;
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	inline UINT GetSequence()const { return m_Sequence; }

private:
	// Con-/Destructors
	MapUpdateSet(_map_t* Map): _base_t(Map), m_Sequence(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateSet(_map_t* Map, UINT Sequence, _value_t const& Value);

	// Common
	UINT m_Sequence;
	_value_t m_Value;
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	inline UINT GetSequence()const { return m_Sequence; }

private:
	// Con-/Destructors
	MapUpdateSetFirst(_map_t* Map): _base_t(Map), m_Sequence(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateSetFirst(_map_t* Map, UINT Sequence, _key_t const& Key);

	// Common
	_key_t m_Key;
	UINT m_Sequence;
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
	using _map_t=Map<_key_t, _value_t>;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	inline UINT GetSequence()const { return m_Sequence; }

private:
	// Con-/Destructors
	MapUpdateSetLast(_map_t* Map): _base_t(Map), m_Sequence(-1)
		{
		EntryUpdate::AppendUpdate(this);
		}
	MapUpdateSetLast(_map_t* Map, UINT Sequence, _key_t const& Key);

	// Common
	_key_t m_Key;
	UINT m_Sequence;
};


//========
// Update
//========

template <class _key_t, class _value_t>
SIZE_T MapUpdate<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
auto id=MapUpdateId::None;
while(stream->Available())
	{
	size+=stream->Read(&id, sizeof(MapUpdateId));
	if(id==MapUpdateId::None)
		break;
	size+=ReadUpdate(map, stream, id);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdate<_key_t, _value_t>::ReadUpdate(_map_t* map, InputStream* stream, MapUpdateId id)
{
switch(id)
	{
	case MapUpdateId::LevelDown:
		{
		auto update=new MapUpdateLevelDown<_key_t, _value_t>(map);
		return update->ReadFromStream(stream);
		}
	case MapUpdateId::LevelUp:
		{
		auto update=new MapUpdateLevelUp<_key_t, _value_t>(map);
		return update->ReadFromStream(stream);
		}
	case MapUpdateId::Remove:
		{
		auto update=new MapUpdateRemove<_key_t, _value_t>(map);
		return update->ReadFromStream(stream);
		}
	case MapUpdateId::Set:
		{
		auto update=new MapUpdateSet<_key_t, _value_t>(map);
		return update->ReadFromStream(stream);
		}
	default:
		{
		return EntryUpdate::ReadUpdate(map, stream, (EntryUpdateId)id);
		}
	}
}


//=======================
// Implementation Remove
//=======================

template <class _key_t, class _value_t>
MapUpdateRemove<_key_t, _value_t>::MapUpdateRemove(_map_t* map, UINT seq):
_base_t(map),
m_Sequence(seq)
{
auto update=EntryUpdate::GetUpdate();
while(update)
	{
	auto set=dynamic_cast<MapUpdateSet*>(update);
	if(set)
		{
		if(set->GetSequence()==seq)
			{
			EntryUpdate::DeleteUpdate(update);
			break;
			}
		}
	update=EntryUpdate::NextUpdate(update);
	}
EntryUpdate::AppendUpdate(this);
}


//====================
// Implementation Set
//====================

template <class _key_t, class _value_t>
MapUpdateSet<_key_t, _value_t>::MapUpdateSet(_map_t* map, UINT seq, _value_t const& value):
_base_t(map),
m_Sequence(seq),
m_Value(value)
{
auto update=EntryUpdate::GetUpdate();
while(update)
	{
	auto set=dynamic_cast<MapUpdateSet*>(update);
	if(set)
		{
		if(set->GetSequence()==seq)
			{
			EntryUpdate::DeleteUpdate(update);
			break;
			}
		}
	auto remove=dynamic_cast<MapUpdateRemove*>(update);
	if(remove)
		{
		if(remove->GetSequence()==seq)
			{
			EntryUpdate::DeleteUpdate(update);
			break;
			}
		}
	update=EntryUpdate::NextUpdate(update);
	}
EntryUpdate::AppendUpdate(this);
}

}