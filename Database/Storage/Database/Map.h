//=======
// Map.h
//=======

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Concurrency/ReadLock.h"
#include "Concurrency/WriteLock.h"
#include "Storage/Database/Updates/MapUpdate.h"
#include "Storage/Database/Entry.h"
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
	static const UINT MAP_ID=ENTRY_ID('MAP');

	// Forward-Declarations
	class ItemGroup;
	class ParentGroup;

	// Using
	using Dwarf=Storage::Encoding::Dwarf;
	using ReadLock=Concurrency::ReadLock;
	using WriteLock=Concurrency::WriteLock;
	using MapUpdate=Updates::MapUpdate<_key_t, _value_t>;
	using Unsigned=Storage::Encoding::Unsigned;

	// Friends
	friend Entry;
	friend ItemGroup;
	friend Object;
	friend ParentGroup;

	// Con-/Destructors
	static inline Handle<Map> Create(Database* Database)
		{
		return Entry::Create<Map>(Database, 0);
		}

	// Common
	BOOL Set(_key_t const& Key, _value_t const& Value);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Item
	typedef struct
		{
		_key_t Key;
		_value_t Value;
		}ITEM;

	// Group
	typedef struct
		{
		Unsigned Block;
		_key_t First;
		_key_t Last;
		}GROUP;

	// Item-Group
	class ItemGroup
		{
		public:
			// Common
			static SIZE_T ReadFromStream(Map* Map, InputStream* Stream);
			static SIZE_T WriteToStream(Map* Map, OutputStream* Stream);
		};

	// Parent-Group
	class ParentGroup
		{
		public:
			// Common
			static SIZE_T ReadFromStream(Map* Map, InputStream* Stream);
			static SIZE_T WriteToStream(Map* Map, OutputStream* Stream);
		};

	// Con-/Destructors
	Map(Database* Database, UINT Block);

	// Common
	WORD m_ItemCount;
	ITEM m_Items[GROUP_SIZE];
	WORD m_GroupCount;
	GROUP m_Groups[GROUP_SIZE];
	WORD m_Level;
};


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ReadFromStream(InputStream* stream)
{
WriteLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::ReadFromStream(stream);
size+=Dwarf::Read(stream, &m_Level);
if(m_Level==0)
	{
	size+=ItemGroup::ReadFromStream(this, stream);
	}
else
	{
	size+=ParentGroup::ReadFromStream(this, stream);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::WriteToStream(stream);
size+=Dwarf::Write(stream, m_Level);
if(m_Level==0)
	{
	size+=ItemGroup::WriteToStream(this, stream);
	}
else
	{
	size+=ParentGroup::WriteToStream(this, stream);
	}
return size;
}


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
Map<_key_t, _value_t>::Map(Database* database, UINT block):
Entry(database, block, MAP_ID),
m_ItemCount(0),
m_GroupCount(0),
m_Level(-1)
{
if(!m_Block)
	return;
m_Record=Record::Create(m_Volume, m_Block);
ReadFromStream(m_Record);
m_Record->SkipUpdates();
MapUpdate::ReadFromStream(this, m_Record);
}


//============
// Item-Group
//============

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ItemGroup::ReadFromStream(Map* map, InputStream* stream)
{
SIZE_T size=0;
WORD item_count=0;
size+=Dwarf::Read(stream, &item_count);
for(WORD item=0; item<item_count; item++)
	{
	size+=map->m_Items[item].Key.ReadFromStream(stream);
	size+=map->m_Items[item].Value.ReadFromStream(stream);
	}
map->m_ItemCount=item_count;
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ItemGroup::WriteToStream(Map* map, OutputStream* stream)
{
SIZE_T size=0;
WORD item_count=map->m_ItemCount;
size+=Dwarf::Write(stream, item_count);
for(WORD item=0; item<item_count; item++)
	{
	size+=map->m_Items[item].Key.WriteToStream(stream);
	size+=map->m_Items[item].Value.WriteToStream(stream);
	}
return size;
}


//==============
// Parent-Group
//==============

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ParentGroup::ReadFromStream(Map* map, InputStream* stream)
{
SIZE_T size=0;
WORD group_count=0;
size+=Dwarf::Read(stream, &group_count);
for(WORD group=0; group<group_count; group++)
	{
	size+=map->m_Groups[group].Block.ReadFromStream(stream);
	size+=map->m_Groups[group].First.ReadFromStream(stream);
	size+=map->m_Groups[group].Last.ReadFromStream(stream);
	}
map->m_GroupCount=group_count;
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ParentGroup::WriteToStream(Map* map, OutputStream* stream)
{
SIZE_T size=0;
WORD group_count=map->m_GroupCount;
size+=Dwarf::Write(stream, group_count);
for(WORD group=0; group<group_count; group++)
	{
	size+=map->m_Groups[group].Block.WriteToStream(stream);
	size+=map->m_Groups[group].First.WriteToStream(stream);
	size+=map->m_Groups[group].Last.WriteToStream(stream);
	}
map->m_GroupCount=group_count;
return size;
}

}