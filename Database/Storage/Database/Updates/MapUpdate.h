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
RootSet=UINT(EntryUpdateId::COUNT)
};


//============
// Map-Update
//============

template <class key_t, class value_t>
class MapUpdate: public EntryUpdate
{
public:
	// Using
	using map_t=Map<key_t, value_t>;

	// Friends
	friend EntryUpdate;
	friend map_t;

	// Common
	static inline SIZE_T ReadFromStream(map_t* Map, InputStream* Stream)
		{
		return EntryUpdate::ReadUpdates<map_t, MapUpdate, MapUpdateId>(Map, Stream);
		}
};

}