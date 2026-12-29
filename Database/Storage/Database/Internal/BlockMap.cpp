//==============
// BlockMap.cpp
//==============

#include "BlockMap.h"


//=======
// Using
//=======

#include "Storage/Database/Index.hpp"
#include "Storage/Database/Map.hpp"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//==========
// Settings
//==========

const UINT INDEX_BIT=1;


//========
// Common
//========

VOID BlockMap::AddBlock(Editor* editor, UINT block, UINT count)
{
auto it=m_OffsetMap->Find(editor, block, MapFindMode::Below);
if(it.HasCurrent())
	{
	UINT pos=it.GetKey();
	UINT size=it.GetValue();
	if(pos+size==block)
		{
		it.RemoveCurrent();
		RemoveOffset(editor, size, pos);
		block-=size;
		count+=size;
		}
	}
it.Find(block, MapFindMode::Above);
if(it.HasCurrent())
	{
	UINT pos=it.GetKey();
	UINT size=it.GetValue();
	if(block+count==pos)
		{
		it.RemoveCurrent();
		RemoveOffset(editor, size, pos);
		count+=size;
		}
	}
it.End();
m_OffsetMap->Set(block, count);
AddOffset(editor, count, block);
}

UINT BlockMap::GetBlock(Editor* editor, UINT count)
{
throw NotImplementedException();
}


//==================
// Con-/Destructors
//==================

BlockMap::BlockMap(Database* database, UINT id, FileCreateMode create):
m_Database(database)
{
m_OffsetMap=OffsetMap::Create(database, id, create, MapFlags::None);
m_SizeMap=SizeMap::Create(database, id+1, create, MapFlags::None);
}


//================
// Common Private
//================

VOID BlockMap::AddOffset(Editor* editor, UINT size, UINT add)
{
auto it=m_SizeMap->Find(editor, size);
if(it.HasCurrent())
	{
	UINT offset=it.GetValue();
	BOOL is_index=BitHelper::Get(offset, INDEX_BIT);
	offset>>=1;
	if(is_index)
		{
		auto index=OffsetIndex::Create(m_Database, offset, FileCreateMode::OpenExisting, IndexFlags::None);
		index->Add(add);
		}
	else
		{
		throw NotImplementedException();
		}
	}
else
	{
	throw NotImplementedException();
	}
}

VOID BlockMap::RemoveOffset(Editor* editor, UINT size, UINT remove)
{
auto it=m_SizeMap->Find(editor, size);
assert(it.HasCurrent());
UINT offset=it.GetValue();
BOOL is_index=BitHelper::Get(offset, INDEX_BIT);
offset>>=1;
if(is_index)
	{
	auto index=OffsetIndex::Create(m_Database, offset, FileCreateMode::OpenExisting, IndexFlags::None);
	index->Remove(editor, remove);
	UINT64 count=index->GetCount();
	if(count==1)
		{
		UINT single=index->GetFirstKey();
		index->Destroy(editor);
		single<<=1;
		it.SetValue(single);
		}
	}
else
	{
	assert(offset==remove);
	it.RemoveCurrent();
	}
}

}