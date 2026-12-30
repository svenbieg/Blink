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
m_OffsetMap->Set(editor, block, count);
AddOffset(editor, count, block);
}

UINT BlockMap::GetBlock(Editor* editor, UINT count)
{
auto it=m_SizeMap->FindInternal(editor, count, MapFindMode::AboveOrEqual);
if(!it.HasCurrent())
	return 0;
UINT size=it.GetKey();
UINT entry=it.GetValue();
BOOL is_index=BitHelper::Get(entry, INDEX_BIT);
UINT id=entry>>1;
if(is_index)
	{
	auto index=OffsetIndex::Create(m_Database, id, IndexFlags::None);
	id=index->GetLastId();
	index->RemoveInternal(editor, id);
	auto remaining=index->GetCount();
	if(remaining==0)
		{
		index->Destroy(editor);
		it.RemoveCurrent();
		}
	else if(remaining==1)
		{
		UINT single=index->GetFirstId();
		index->Destroy(editor);
		it.SetValue(single<<1);
		}
	}
else
	{
	it.RemoveCurrent();
	}
m_OffsetMap->RemoveInternal(editor, id);
if(size>count)
	editor->Free(id+count, size-count);
return id;
}


//==================
// Con-/Destructors
//==================

BlockMap::BlockMap(Database* database, UINT id, FileCreateMode create):
m_Database(database)
{
if(create==FileCreateMode::CreateAlways)
	{
	auto volume=m_Database->m_Volume;
	volume->Erase(id, BLOCK_COUNT);
	}
m_OffsetMap=OffsetMap::Create(database, id, MapFlags::None);
m_SizeMap=SizeMap::Create(database, id+1, MapFlags::None);
}


//================
// Common Private
//================

VOID BlockMap::AddOffset(Editor* editor, UINT size, UINT add)
{
Unsigned value=0;
if(!m_SizeMap->TryGet(size, &value))
	{
	m_SizeMap->Set(editor, size, add<<1);
	return;
	}
UINT entry=value;
BOOL is_index=BitHelper::Get(entry, INDEX_BIT);
UINT id=entry>>1;
if(is_index)
	{
	auto index=OffsetIndex::Create(m_Database, id, IndexFlags::None);
	index->Add(editor, add);
	return;
	}
auto index=OffsetIndex::Create(editor, IndexFlags::None);
index->Add(editor, add);
UINT index_id=index->GetId();
if(id!=index_id)
	index->Add(editor, id);
entry=index_id<<1;
BitHelper::Set(entry, INDEX_BIT);
m_SizeMap->Set(editor, size, entry);
}

VOID BlockMap::RemoveOffset(Editor* editor, UINT size, UINT remove)
{
auto it=m_SizeMap->Find(editor, size);
assert(it.HasCurrent());
UINT entry=it.GetValue();
BOOL is_index=BitHelper::Get(entry, INDEX_BIT);
UINT id=entry>>1;
if(is_index)
	{
	auto index=OffsetIndex::Create(m_Database, id, IndexFlags::None);
	BOOL removed=index->Remove(editor, remove);
	assert(removed);
	auto remaining=index->GetCount();
	if(remaining==0)
		{
		index->Destroy(editor);
		it.RemoveCurrent();
		}
	else if(remaining==1)
		{
		UINT single=index->GetFirstId();
		index->Destroy(editor);
		it.SetValue(single<<1);
		}
	}
else
	{
	assert(id==remove);
	it.RemoveCurrent();
	}
}

}