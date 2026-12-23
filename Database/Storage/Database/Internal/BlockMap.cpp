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

UINT BlockMap::Allocate(UINT count)
{
if(count==1)
	{
	if(m_BlockIndex.get_count())
		{
		UINT block=0;
		m_BlockIndex.remove_at(0, &block);
		return block;
		}
	}
throw NotImplementedException();
}

VOID BlockMap::Free(UINT block, UINT count)
{
if(count==1)
	{
	m_BlockIndex.add(block);
	}
else
	{
	FreeToMap(block, count);
	}
}

VOID BlockMap::FreeCache()
{
while(UINT index_count=m_BlockIndex.get_count())
	{
	UINT block=0;
	m_BlockIndex.remove_at(index_count-1, &block);
	FreeToMap(block, 1);
	}
}


//==========================
// Con-/Destructors Private
//==========================

BlockMap::BlockMap(Database* database):
m_Database(database)
{}


//================
// Common Private
//================

VOID BlockMap::FreeToMap(UINT block, UINT count)
{
throw NotImplementedException();
}

}