//=============
// MapUpdate.h
//=============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/EntryUpdate.h"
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

namespace Storage::Database::Internal {


//=========
// Updates
//=========

enum class MapUpdateType: BYTE
{
None=0,
Add=BYTE(EntryUpdateType::COUNT),
AddChild,
Level,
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
	using InputStream=Storage::Streams::InputStream;

	// Friends
	friend _map_t;
	friend EntryUpdate;

protected:
	// Con-/Destructors
	MapUpdate(_map_t* Map): EntryUpdate(Map), m_Map(Map) {}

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
	using _map_t=Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	_key_t Key;
	UINT Sequence;
	_value_t Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		size+=Key.ReadFromStream(Stream);
		size+=Value.ReadFromStream(Stream);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::Add;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		size+=Key.WriteToStream(Stream);
		size+=Value.WriteToStream(Stream);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateAdd(_map_t* Map): _base_t(Map), Sequence(-1) {}
	MapUpdateAdd(_map_t* Map, UINT Sequence, _key_t const& Key, _value_t const& Value):
		_base_t(Map), Key(Key), Sequence(-1), Value(Value) {}
	static VOID Create(_map_t* Map, UINT Sequence, _key_t const& Key, _value_t const& Value)
		{
		auto update=new MapUpdateAdd(Map, Sequence, Key, Value);
		EntryUpdate::AppendUpdate(Map, update);
		}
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
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	Handle<Entry> Child;
	UINT Id;
	UINT Sequence;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		size+=Dwarf::Read(Stream, &Id);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		if(Child)
			Id=Child->GetId();
		assert(Id);
		SIZE_T size=0;
		auto type=MapUpdateType::AddChild;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		size+=Dwarf::Write(Stream, Id);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateAddChild(_map_t* Map, UINT Sequence=-1, Entry* Child=nullptr):
		_base_t(Map), Child(Child), Id(0), Sequence(Sequence) {}
	static VOID Create(_map_t* Map, UINT Sequence, Entry* Child)
		{
		auto update=new MapUpdateAddChild(Map, Sequence, Child);
		EntryUpdate::AppendUpdate(Map, update);
		}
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
	using _map_t=Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	WORD Level;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Level);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::Level;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Level);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateLevel(_map_t* Map, WORD Level=-1): _base_t(Map), Level(Level) {}
	static VOID Create(_map_t* Map, WORD Level)
		{
		EntryUpdate::ClearUpdates(Map);
		auto update=new MapUpdateLevel(Map, Level);
		EntryUpdate::AppendUpdate(Map, update);
		}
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
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	UINT Sequence;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::Remove;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateRemove(_map_t* Map, UINT Sequence=-1): _base_t(Map), Sequence(Sequence) {}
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
	using _map_t=Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	UINT Sequence;
	_value_t Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		size+=Value.ReadFromStream(Stream);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::Set;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		size+=Value.WriteToStream(Stream);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateSet(_map_t* Map): _base_t(Map), Sequence(-1) {}
	MapUpdateSet(_map_t* Map, UINT Sequence, _value_t const& Value):
		_base_t(Map), Sequence(Sequence), Value(Value) {}
	static VOID Create(_map_t* Map, UINT Sequence, _value_t const& Value);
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
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	_key_t Key;
	UINT Sequence;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		size+=Key.ReadFromStream(Stream);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::SetFirst;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		size+=Key.WriteToStream(Stream);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateSetFirst(_map_t* Map): _base_t(Map), Sequence(-1) {}
	MapUpdateSetFirst(_map_t* Map, UINT Sequence, _key_t const& Key):
		_base_t(Map), Key(Key), Sequence(Sequence) {}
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
	using _map_t=Map<_key_t, _value_t>;
	using Dwarf=Storage::Encoding::Dwarf;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend _base_t;
	friend _map_t;

	// Common
	_key_t Key;
	UINT Sequence;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override
		{
		SIZE_T size=0;
		size+=Dwarf::Read(Stream, &Sequence);
		size+=Key.ReadFromStream(Stream);
		return size;
		}
	SIZE_T WriteToStream(OutputStream* Stream)override
		{
		SIZE_T size=0;
		auto type=MapUpdateType::SetLast;
		size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
		size+=Dwarf::Write(Stream, Sequence);
		size+=Key.WriteToStream(Stream);
		return size;
		}

private:
	// Con-/Destructors
	MapUpdateSetLast(_map_t* Map): _base_t(Map), Sequence(-1) {}
	MapUpdateSetLast(_map_t* Map, UINT Sequence, _key_t const& Key):
		_base_t(Map), Key(Key), Sequence(Sequence) {}
	static VOID Create(_map_t* Map, UINT Sequence, _key_t const& Key);
};


//========
// Update
//========

template <class _key_t, class _value_t>
SIZE_T MapUpdate<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::None;
while(stream->Available())
	{
	size+=stream->Read(&type, sizeof(MapUpdateType));
	if(type==MapUpdateType::None)
		break;
	size+=ReadUpdate(map, stream, type);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdate<_key_t, _value_t>::ReadUpdate(_map_t* map, InputStream* stream, MapUpdateType type)
{
switch(type)
	{
	case MapUpdateType::Add:
		{
		auto update=new MapUpdateAdd<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::AddChild:
		{
		auto update=new MapUpdateAddChild<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Level:
		{
		auto update=new MapUpdateLevel<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		map->SetLevel(update->Level);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Remove:
		{
		auto update=new MapUpdateRemove<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Set:
		{
		auto update=new MapUpdateSet<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetFirst:
		{
		auto update=new MapUpdateSetFirst<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetLast:
		{
		auto update=new MapUpdateSetLast<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		throw NotImplementedException();
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	default:
		{
		return EntryUpdate::ReadUpdate(map, stream, (EntryUpdateType)type);
		}
	}
}


//=======================
// Implementation Remove
//=======================

template <class _key_t, class _value_t>
VOID MapUpdateRemove<_key_t, _value_t>::Create(_map_t* map, UINT seq)
{
BOOL skip=false;
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto add=dynamic_cast<MapUpdateAdd<_key_t, _value_t>*>(update);
	if(add)
		{
		if(add->Sequence==seq)
			{
			EntryUpdate::DeleteUpdate(map, update);
			skip=true;
			break;
			}
		}
	auto set=dynamic_cast<MapUpdateSet<_key_t, _value_t>*>(update);
	if(set)
		{
		if(set->Sequence==seq)
			{
			EntryUpdate::DeleteUpdate(map, update);
			break;
			}
		}
	update=EntryUpdate::NextUpdate(map, update);
	}
if(!skip)
	{
	update=new MapUpdateRemove(map, seq);
	EntryUpdate::AppendUpdate(map, update);
	}
}


//====================
// Implementation Set
//====================

template <class _key_t, class _value_t>
VOID MapUpdateSet<_key_t, _value_t>::Create(_map_t* map, UINT seq, _value_t const& value)
{
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto set=dynamic_cast<MapUpdateSet*>(update);
	if(set)
		{
		if(set->Sequence==seq)
			{
			EntryUpdate::DeleteUpdate(map, update);
			break;
			}
		}
	auto remove=dynamic_cast<MapUpdateRemove<_key_t, _value_t>*>(update);
	if(remove)
		{
		if(remove->Sequence==seq)
			{
			EntryUpdate::DeleteUpdate(map, update);
			break;
			}
		}
	update=EntryUpdate::NextUpdate(map, update);
	}
update=new MapUpdateSet(map, seq, value);
EntryUpdate::AppendUpdate(map, update);
}

}