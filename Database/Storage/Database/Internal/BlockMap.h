//============
// BlockMap.h
//============

#pragma once


//=======
// Using
//=======

#include "Collections/index.hpp"
#include "Storage/Database/Map.h"
#include "Storage/Encoding/Unsigned.h"
#include "Handle.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//===========
// Block-Map
//===========

class BlockMap
{
public:
	// Using
	using BlockIndex=Collections::index<UINT>;
	using Unsigned=Storage::Encoding::Unsigned;

	// Friends
	friend Database;
	
	// Common
	UINT Allocate(UINT Count);
	VOID Free(UINT Block, UINT Count);
	VOID FreeCache();

private:
	// Using
	using MapFree=Map<Unsigned, Unsigned>;

	// Con-/Destructors
	BlockMap(Database* Database);
	
	// Common
	VOID FreeToMap(UINT Block, UINT Count);
	BlockIndex m_BlockIndex;
	Database* m_Database;
	Handle<MapFree> m_MapFree;
};

}