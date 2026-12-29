//============
// BlockMap.h
//============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Index.h"
#include "Storage/Database/Map.h"
#include "Storage/Encoding/Unsigned.h"
#include "Storage/File.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
class Editor;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//===========
// Block-Map
//===========

class BlockMap: public Object
{
public:
	// Settings
	static const UINT BLOCK_COUNT=2;

	// Using
	using Unsigned=Storage::Encoding::Unsigned;

	// Friends
	friend Database;
	friend Editor;
	friend Object;

	// Common
	VOID AddBlock(Editor* Editor, UINT Block, UINT Count);
	UINT GetBlock(Editor* Editor, UINT Count);

private:
	// Using
	using OffsetIndex=Storage::Database::Index<Unsigned>;
	using OffsetMap=Storage::Database::Map<Unsigned, Unsigned>;
	using SizeMap=Storage::Database::Map<Unsigned, Unsigned>;

	// Con-/Destructors
	BlockMap(Database* Database, UINT Id, FileCreateMode Create);
	static inline Handle<BlockMap> Create(Database* Database, UINT Id, FileCreateMode Create=FileCreateMode::OpenExisting)
		{
		return Object::Create<BlockMap>(Database, Id, Create);
		}

	// Common
	VOID AddOffset(Editor* Editor, UINT Size, UINT Offset);
	VOID RemoveOffset(Editor* Editor, UINT Size, UINT Offset);
	Database* m_Database;
	Handle<OffsetMap> m_OffsetMap;
	Handle<SizeMap> m_SizeMap;
};

}