//============
// BlockMap.h
//============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"
#include "Storage/Encoding/Unsigned.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
class Editor;
}

namespace Storage::Database::Internal
{
using Unsigned=Storage::Encoding::Unsigned;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//===========
// Block-Map
//===========

class BlockMap: public Storage::Database::Map<Unsigned, Unsigned>
{
public:
	// Using
	using Unsigned=Storage::Encoding::Unsigned;

	// Friends
	friend Database;
	friend Editor;
	friend Object;

	// Common
	VOID AddBlock(UINT Block, UINT Count);
	UINT GetBlock(UINT Count);

private:
	// Con-/Destructors
	BlockMap(Database* Database, UINT Id);
	static inline Handle<BlockMap> Create(Database* Database, UINT Id)
		{
		return Object::Create<BlockMap>(Database, Id);
		}
};

}