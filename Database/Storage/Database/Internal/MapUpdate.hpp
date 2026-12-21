//===============
// MapUpdate.hpp
//===============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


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
		_map_item_t::Create(map, update);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::AddChild:
		{
		auto update=new MapUpdateAddChild<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_group_t::Create(map, update);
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
		map->Remove(map, update->Sequence);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Set:
		{
		auto update=new MapUpdateSet<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_item_group_t::Set(map, update->Sequence, update->Value);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetFirst:
		{
		auto update=new MapUpdateSetFirst<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_parent_group_t::SetFirst(map, update->Sequence, update->Key);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetLast:
		{
		auto update=new MapUpdateSetLast<_key_t, _value_t>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_parent_group_t::SetLast(map, update->Sequence, update->Key);
		EntryUpdate::AppendUpdate(map, update);
		return size;
		}
	default:
		{
		return EntryUpdate::ReadUpdate(map, stream, (EntryUpdateType)type);
		}
	}
}


//=====
// Add
//=====

template <class _key_t, class _value_t>
MapUpdateAdd<_key_t, _value_t>::MapUpdateAdd(_map_t* map):
_base_t(map),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateAdd<_key_t, _value_t>::MapUpdateAdd(_map_t* map, UINT seq, _key_t const& key, _value_t const& value):
_base_t(map),
Key(key),
Sequence(seq),
Value(value)
{}

template <class _key_t, class _value_t>
VOID MapUpdateAdd<_key_t, _value_t>::Create(_map_t* map, UINT seq, _key_t const& key, _value_t const& value)
{
auto update=new MapUpdateAdd(map, seq, key, value);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAdd<_key_t, _value_t>::ReadFromStream(InputStream* Stream)
{
SIZE_T size=0;
size+=Dwarf::Read(Stream, &Sequence);
size+=Key.ReadFromStream(Stream);
size+=Value.ReadFromStream(Stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAdd<_key_t, _value_t>::WriteToStream(OutputStream* Stream)
{
SIZE_T size=0;
auto type=MapUpdateType::Add;
size+=OutputStream::Write(Stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(Stream, Sequence);
size+=Key.WriteToStream(Stream);
size+=Value.WriteToStream(Stream);
return size;
}


//===========
// Add Child
//===========

template <class _key_t, class _value_t>
MapUpdateAddChild<_key_t, _value_t>::MapUpdateAddChild(_map_t* map):
_base_t(map),
Id(0),
Sequence(-1)
{}

//template <class _key_t, class _value_t>
//VOID MapUpdateAddChild<_key_t, _value_t>::Create(_map_t* map, UINT seq, Entry* child)
//{
//auto update=new MapUpdateAddChild(map, seq, child);
//EntryUpdate::AppendUpdate(map, update);
//}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAddChild<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Dwarf::Read(stream, &Id);
size+=First.ReadFromStream(stream);
size+=Last.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAddChild<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::AddChild;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Dwarf::Write(stream, Id);
size+=First.WriteToStream(stream);
size+=Last.WriteToStream(stream);
return size;
}


//=======
// Level
//=======

template <class _key_t, class _value_t>
MapUpdateLevel<_key_t, _value_t>::MapUpdateLevel(_map_t* map, WORD level):
_base_t(map),
Level(level)
{}

template <class _key_t, class _value_t>
static VOID MapUpdateLevel<_key_t, _value_t>::Create(_map_t* map, WORD level)
{
EntryUpdate::ClearUpdates(map);
auto update=new MapUpdateLevel(map, level);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateLevel<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Level);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateLevel<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::Level;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(Stream, Level);
return size;
}


//========
// Remove
//========

template <class _key_t, class _value_t>
MapUpdateRemove<_key_t, _value_t>::MapUpdateRemove(_map_t* map, UINT seq):
_base_t(map),
Sequence(seq)
{}

template <class _key_t, class _value_t>
VOID MapUpdateRemove<_key_t, _value_t>::Create(_map_t* map, UINT seq)
{
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto add=dynamic_cast<MapUpdateAdd<_key_t, _value_t>*>(update);
	if(add)
		{
		if(add->Sequence==seq)
			{
			EntryUpdate::DeleteUpdate(map, update);
			return;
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
update=new MapUpdateRemove(map, seq);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateRemove<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateRemove<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::Remove;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(stream, Sequence);
return size;
}


//=====
// Set
//=====

template <class _key_t, class _value_t>
MapUpdateSet<_key_t, _value_t>::MapUpdateSet(_map_t* map):
_base_t(map),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateSet<_key_t, _value_t>::MapUpdateSet(_map_t* map, UINT seq, _value_t const& value):
_base_t(map),
Sequence(seq),
Value(value)
{}

template <class _key_t, class _value_t>
VOID MapUpdateSet<_key_t, _value_t>::Create(_map_t* map, UINT seq, _value_t const& value)
{
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto add=dynamic_cast<MapUpdateAdd<_key_t, _value_t>*>(update);
	if(add)
		{
		if(add->Sequence==seq)
			{
			add->Value=value;
			return;
			}
		}
	auto set=dynamic_cast<MapUpdateSet*>(update);
	if(set)
		{
		if(set->Sequence==seq)
			{
			set->Value=value;
			return;
			}
		}
	update=EntryUpdate::NextUpdate(map, update);
	}
update=new MapUpdateSet(map, seq, value);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSet<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Value.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSet<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::Set;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Value.WriteToStream(stream);
return size;
}


//===========
// Set First
//===========

template <class _key_t, class _value_t>
MapUpdateSetFirst<_key_t, _value_t>::MapUpdateSetFirst(_map_t* map):
_base_t(map),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateSetFirst<_key_t, _value_t>::MapUpdateSetFirst(_map_t* map, UINT seq, _key_t const& key):
_base_t(map),
Key(key),
Sequence(seq)
{}

template <class _key_t, class _value_t>
VOID MapUpdateSetFirst<_key_t, _value_t>::Create(_map_t* map, UINT seq, _key_t const& key)
{
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto set_first=dynamic_cast<MapUpdateSetFirst<_key_t, _value_t>*>(update);
	if(set_first)
		{
		if(set_first->Sequence==seq)
			{
			set_first->Key=key;
			return;
			}
		}
	update=EntryUpdate::NextUpdate(map, update);
	}
update=new MapUpdateSetFirst(map, seq, key);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetFirst<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Key.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetFirst<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::SetFirst;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Key.WriteToStream(stream);
return size;
}


//==========
// Set Last
//==========

template <class _key_t, class _value_t>
MapUpdateSetLast<_key_t, _value_t>::MapUpdateSetLast(_map_t* map):
_base_t(map),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateSetLast<_key_t, _value_t>::MapUpdateSetLast(_map_t* map, UINT seq, _key_t const& key):
_base_t(map),
Key(key),
Sequence(seq)
{}

template <class _key_t, class _value_t>
VOID MapUpdateSetLast<_key_t, _value_t>::Create(_map_t* map, UINT seq, _key_t const& key)
{
auto update=EntryUpdate::GetUpdate(map);
while(update)
	{
	auto set_last=dynamic_cast<MapUpdateSetLast<_key_t, _value_t>*>(update);
	if(set_last)
		{
		if(set_last->Sequence==seq)
			{
			set_last->Key=key;
			return;
			}
		}
	update=EntryUpdate::NextUpdate(map, update);
	}
update=new MapUpdateSetLast(map, seq, key);
EntryUpdate::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetLast<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Key.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetLast<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=MapUpdateType::SetLast;
size+=OutputStream::Write(stream, &type, sizeof(MapUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Key.WriteToStream(stream);
return size;
}

}