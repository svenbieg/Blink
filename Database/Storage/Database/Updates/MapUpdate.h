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
template <class key_t, class value_t, class size_t, WORD GROUP_SIZE> class Map;
}


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {
		namespace Updates {


//=========
// Updates
//=========

enum class MapUpdateId: BYTE
{
None=0,
RootSet=UINT(EntryUpdateId::COUNT)
};


//============
// Map-Update
//============

template <class key_t, class value_t, class size_t, WORD GROUP_SIZE>
class MapUpdate: public EntryUpdate
{
public:
	// Using
	using map_t=Map<key_t, value_t, size_t, GROUP_SIZE>;

	// Friends
	friend map_t;

	// Common
	static SIZE_T ReadFromStream(map_t* Map, InputStream* Stream)
		{
		return 0;
		}
};

}}}