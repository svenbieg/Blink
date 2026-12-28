//==============
// MapGroup.hpp
//==============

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
// Common
//========

template <class _key_t, class _value_t>
Handle<Storage::Database::Map<_key_t, _value_t>> MapGroup<_key_t, _value_t>::Get()
{
if(!Child)
	Child=_map_t::Create(m_Map->m_Database, Id);
return Child;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T MapGroup<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Id);
size+=Dwarf::Read(stream, &ItemCount);
size+=First.ReadFromStream(stream);
size+=Last.ReadFromStream(stream);
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapGroup<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Write(stream, Id);
size+=Dwarf::Write(stream, ItemCount);
size+=First.WriteToStream(stream);
size+=Last.WriteToStream(stream);
return size;
}


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map):
Child(nullptr),
Id(0),
ItemCount(0),
Sequence(map->m_Sequence++),
m_Map(map)
{}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_t* child):
Child(child),
First(child->FirstKey()),
Id(child->GetId()),
ItemCount(child->GetItemCount()),
Last(child->LastKey()),
Sequence(map->m_Sequence++),
m_Child(child),
m_Map(map)
{
map->m_Groups.add(First, this);
}

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* map, _map_update_add_child_t* update):
Child(nullptr),
First(update->First),
Id(update->Id),
ItemCount(update->ItemCount),
Last(update->Last),
Sequence(update->Sequence),
m_Map(map)
{
map->m_Groups.add(First, this);
}

}