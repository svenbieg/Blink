//==============
// BlockMap.cpp
//==============

#include "BlockMap.h"


//=======
// Using
//=======

#include "Storage/Database/Map.hpp"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//========
// Common
//========

VOID BlockMap::AddBlock(UINT block, UINT count)
{
throw NotImplementedException();
}

UINT BlockMap::GetBlock(UINT count)
{
throw NotImplementedException();
}


//==================
// Con-/Destructors
//==================

BlockMap::BlockMap(Database* database, UINT id):
Map(database, id, MapFlags::None)
{}

}