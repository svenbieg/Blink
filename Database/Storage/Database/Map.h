//=======
// Map.h
//=======

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Updates/MapUpdate.h"
#include "Storage/Database/Entry.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//=====
// Map
//=====

template <class key_t, class value_t>
class Map: public Entry
{
public:
	// Settings
	static const WORD GROUP_SIZE=10;
	static const UINT MAP_ID=ENTRY_ID('MAP');

	// Using
	using map_t=Map<key_t, value_t>;
	using ReadLock=Concurrency::ReadLock;
	using WriteLock=Concurrency::WriteLock;
	using update_t=Updates::MapUpdate<key_t, value_t>;

	// Friends
	friend Entry;
	friend Object;

	// Con-/Destructors
	static inline Handle<Map> Create(Database* Database)
		{
		return Entry::Create<Map>(Database, 0);
		}

	// Common
	BOOL Set(key_t const& Key, value_t const& Value);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	Map(Database* Database, UINT Block);

	// Common
	WORD m_Level;
};


//=======
// Entry
//=======

template <class key_t, class value_t>
SIZE_T Map<key_t, value_t>::ReadFromStream(InputStream* stream)
{
WriteLock lock(m_Mutex);
StreamReader reader(stream);
SIZE_T size=0;
size+=Entry::ReadFromStream(reader);
throw NotImplementedException();
return size;
}

template <class key_t, class value_t>
SIZE_T Map<key_t, value_t>::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
StreamWriter writer(stream);
SIZE_T size=0;
size+=Entry::WriteToStream(writer);
throw NotImplementedException();
return size;
}


//==========================
// Con-/Destructors Private
//==========================

template <class key_t, class value_t>
Map<key_t, value_t>::Map(Database* database, UINT block):
Entry(database, block, MAP_ID),
m_Level(-1)
{
if(!m_Block)
	return;
m_Record=Record::Create(m_Volume, m_Block);
ReadFromStream(m_Record);
m_Record->SkipUpdates();
update_t::ReadFromStream(this, m_Record);
}

}