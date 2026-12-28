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

namespace Storage::Database::Internal::Map {


//========
// Update
//========

template <class _key_t, class _value_t>
SIZE_T MapUpdate<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
UpdateType type=UpdateType::None;
while(stream->Available())
	{
	size+=stream->Read(&type, sizeof(UpdateType));
	if(type==UpdateType::None)
		break;
	size+=ReadUpdate(map, stream, MapUpdateType(type));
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
		auto update=Object::Create<MapUpdateAdd<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_item_t::Create(map, update);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::AddChild:
		{
		auto update=Object::Create<MapUpdateAddChild<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_group_t::Create(map, update);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Level:
		{
		auto update=Object::Create<MapUpdateLevel<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		map->SetLevel(update->Level);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Remove:
		{
		auto update=Object::Create<MapUpdateRemove<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		map->Remove(map, update->Sequence);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::Set:
		{
		auto update=Object::Create<MapUpdateSet<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_item_group_t::Set(map, update->Sequence, update->Value);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetCount:
		{
		auto update=Object::Create<MapUpdateSetCount<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_parent_group_t::SetCount(map, update->Sequence, update->ItemCount);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetFirst:
		{
		auto update=Object::Create<MapUpdateSetFirst<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_parent_group_t::SetFirst(map, update->Sequence, update->Key);
		Update::AppendUpdate(map, update);
		return size;
		}
	case MapUpdateType::SetLast:
		{
		auto update=Object::Create<MapUpdateSetLast<_key_t, _value_t>>(map);
		SIZE_T size=update->ReadFromStream(stream);
		_map_parent_group_t::SetLast(map, update->Sequence, update->Key);
		Update::AppendUpdate(map, update);
		return size;
		}
	default:
		{
		return Update::ReadUpdate(map, stream, UpdateType(type));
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
MapUpdateAdd<_key_t, _value_t>::MapUpdateAdd(_map_t* map, _map_item_t* item):
_base_t(map),
Key(item->Key),
Sequence(item->Sequence),
Value(item->Value)
{}

template <class _key_t, class _value_t>
VOID MapUpdateAdd<_key_t, _value_t>::Create(_map_t* map, _map_item_t* item)
{
auto update=Object::Create<MapUpdateAdd>(map, item);
Update::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAdd<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Key.ReadFromStream(stream);
size+=Value.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAdd<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Sequence);
size+=Key.WriteToStream(stream);
size+=Value.WriteToStream(stream);
return size;
}


//===========
// Add Child
//===========

template <class _key_t, class _value_t>
MapUpdateAddChild<_key_t, _value_t>::MapUpdateAddChild(_map_t* map):
_base_t(map),
Id(0),
ItemCount(0),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateAddChild<_key_t, _value_t>::MapUpdateAddChild(_map_t* map, _map_group_t* group):
_base_t(map),
Child(group->Entry),
First(group->First),
Id(0),
ItemCount(group->ItemCount),
Last(group->Last),
Sequence(group->Sequence)
{}

template <class _key_t, class _value_t>
VOID MapUpdateAddChild<_key_t, _value_t>::Create(_map_t* map, _map_group_t* group)
{
auto update=Object::Create<MapUpdateAddChild>(map, group);
Update::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAddChild<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Dwarf::Read(stream, &Id);
size+=Dwarf::Read(stream, &ItemCount);
size+=First.ReadFromStream(stream);
size+=Last.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateAddChild<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Sequence);
size+=Dwarf::Write(stream, Id);
size+=Dwarf::Write(stream, ItemCount);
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
VOID MapUpdateLevel<_key_t, _value_t>::Create(_map_t* map, WORD level)
{
Update::ClearUpdates(map);
auto update=Object::Create<MapUpdateLevel>(map, level);
Update::AppendUpdate(map, update);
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
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Level);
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
Handle<Update> update=Update::GetUpdate(map);
while(update)
	{
	auto add=update.As<MapUpdateAdd<_key_t, _value_t>>();
	if(add)
		{
		if(add->Sequence==seq)
			{
			Update::RemoveUpdate(map, update);
			return;
			}
		}
	auto set=update.As<MapUpdateSet<_key_t, _value_t>>();
	if(set)
		{
		if(set->Sequence==seq)
			{
			Update::RemoveUpdate(map, update);
			break;
			}
		}
	update=Update::NextUpdate(map, update);
	}
update=Object::Create<MapUpdateRemove>(map, seq);
Update::AppendUpdate(map, update);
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
size+=OutputStream::Write(stream, Type);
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
Handle<Update> update=Update::GetUpdate(map);
while(update)
	{
	auto add=update.As<MapUpdateAdd<_key_t, _value_t>>();
	if(add)
		{
		if(add->Sequence==seq)
			{
			add->Value=value;
			return;
			}
		}
	auto set=update.As<MapUpdateSet>();
	if(set)
		{
		if(set->Sequence==seq)
			{
			set->Value=value;
			return;
			}
		}
	update=Update::NextUpdate(map, update);
	}
update=Object::Create<MapUpdateSet>(map, seq, value);
Update::AppendUpdate(map, update);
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
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Sequence);
size+=Value.WriteToStream(stream);
return size;
}


//===========
// Set Count
//===========

template <class _key_t, class _value_t>
MapUpdateSetCount<_key_t, _value_t>::MapUpdateSetCount(_map_t* map):
_base_t(map),
ItemCount(0),
Sequence(-1)
{}

template <class _key_t, class _value_t>
MapUpdateSetCount<_key_t, _value_t>::MapUpdateSetCount(_map_t* map, UINT seq, UINT64 item_count):
_base_t(map),
ItemCount(item_count),
Sequence(seq)
{}

template <class _key_t, class _value_t>
VOID MapUpdateSetCount<_key_t, _value_t>::Create(_map_t* map, UINT seq, UINT64 item_count)
{
Handle<Update> update=Update::GetUpdate(map);
while(update)
	{
	auto set_count=update.As<MapUpdateSetCount>();
	if(set_count)
		{
		if(set_count->Sequence==seq)
			{
			set_count->ItemCount=item_count;
			return;
			}
		}
	update=Update::NextUpdate(map, update);
	}
update=Object::Create<MapUpdateSetCount>(map, seq, item_count);
Update::AppendUpdate(map, update);
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetCount<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Dwarf::Read(stream, &ItemCount);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapUpdateSetCount<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Sequence);
size+=Dwarf::Write(stream, ItemCount);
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
Handle<Update> update=Update::GetUpdate(map);
while(update)
	{
	auto set_first=update.As<MapUpdateSetFirst<_key_t, _value_t>>();
	if(set_first)
		{
		if(set_first->Sequence==seq)
			{
			set_first->Key=key;
			return;
			}
		}
	update=Update::NextUpdate(map, update);
	}
update=Object::Create<MapUpdateSetFirst>(map, seq, key);
Update::AppendUpdate(map, update);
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
size+=OutputStream::Write(stream, Type);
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
Handle<Update> update=Update::GetUpdate(map);
while(update)
	{
	auto set_last=update.As<MapUpdateSetLast<_key_t, _value_t>>();
	if(set_last)
		{
		if(set_last->Sequence==seq)
			{
			set_last->Key=key;
			return;
			}
		}
	update=Update::NextUpdate(map, update);
	}
update=Object::Create<MapUpdateSetLast>(map, seq, key);
Update::AppendUpdate(map, update);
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
size+=OutputStream::Write(stream, Type);
size+=Dwarf::Write(stream, Sequence);
size+=Key.WriteToStream(stream);
return size;
}

}