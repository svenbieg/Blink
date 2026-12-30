//====================
// MapParentGroup.hpp
//====================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Editor.h"
#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Map {


//========
// Access
//========

template <class _key_t, class _value_t>
Handle<MapItem<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::Find(_map_t* map, _key_t const& key, MapFindMode mode)
{
WORD pos=FindInternal(map, key, mode);
if(pos==_map_t::GROUP_SIZE)
	return nullptr;
auto group=map->m_Groups[pos];
auto child=group->Get();
return _map_t::Find(child, key, mode);
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::TryGet(_map_t* map, _key_t const& key, _value_t* value_ptr)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, true);
if(count!=1)
	return false;
auto child=GetChild(map, pos);
return _map_t::TryGet(child, key, value_ptr);
}


//==============
// Modification
//==============

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::Remove(_map_t* map, UINT seq)
{
for(auto it=map->m_Groups.begin(); it.has_current(); it.move_next())
	{
	auto group=it.get_value();
	if(group->Sequence==seq)
		{
		it.remove_current();
		return;
		}
	}
throw NotFoundException();
}

template <class _key_t, class _value_t>
Status MapParentGroup<_key_t, _value_t>::Remove(Editor* editor, _map_t* map, _key_t const& key, _value_t* value_ptr)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, true);
if(count!=1)
	return Status::NotFound;
auto child=GetChild(map, pos);
Status status=_map_t::Remove(editor, child, key, value_ptr);
if(status==Status::Success)
	{
	UpdateBounds(editor, map, pos);
	if(FlagHelper::Get(map->m_Flags, MapFlags::Count))
		{
		auto group=map->m_Groups[pos];
		group->ItemCount--;
		if(map->m_Record)
			MapUpdateSetCount<_key_t, _value_t>::Create(map, group->Sequence, group->ItemCount);
		map->m_ItemCount--;
		}
	if(FlagHelper::Get(map->m_Flags, RecursionFlags::Locked))
		{
		FlagHelper::Set(map->m_Flags, RecursionFlags::Dirty);
		}
	else
		{
		CombineChildren(editor, map, pos);
		}
	}
return status;
}

template <class _key_t, class _value_t>
Status MapParentGroup<_key_t, _value_t>::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL overwrite, BOOL* created_ptr, BOOL again)
{
FlagHelper::Set(map->m_Flags, RecursionFlags::Locked);
WORD pos=0;
Status status=SetInternal(editor, map, key, value, overwrite, created_ptr, &pos, again);
if(*created_ptr)
	{
	UpdateBounds(editor, map, pos);
	if(FlagHelper::Get(map->m_Flags, MapFlags::Count))
		{
		auto group=map->m_Groups[pos];
		group->ItemCount++;
		if(map->m_Record)
			MapUpdateSetCount<_key_t, _value_t>::Create(map, group->Sequence, group->ItemCount);
		map->m_ItemCount++;
		}
	if(FlagHelper::Get(map->m_Flags, RecursionFlags::Dirty))
		{
		WORD child_count=map->m_Groups.get_count();
		for(WORD pos=0; pos<child_count; )
			{
			auto group=map->m_Groups[pos];
			auto child=group->Child;
			if(!child)
				continue;
			if(CombineChildren(editor, map, pos))
				{
				child_count--;
				continue;
				}
			pos++;
			}
		FlagHelper::Clear(map->m_Flags, RecursionFlags::Dirty);
		}
	}
FlagHelper::Clear(map->m_Flags, RecursionFlags::Locked);
return status;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T MapParentGroup<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
WORD child_count=0;
size+=Dwarf::Read(stream, &child_count);
for(WORD pos=0; pos<child_count; pos++)
	{
	auto group=_map_group_t::Create(map);
	size+=group->ReadFromStream(stream);
	map->m_Groups.add(group->First, group);
	if(FlagHelper::Get(map->m_Flags, MapFlags::Count))
		map->m_ItemCount+=group->ItemCount;
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapParentGroup<_key_t, _value_t>::WriteToStream(_map_t* map, OutputStream* stream)
{
SIZE_T size=0;
WORD child_count=map->m_Groups.get_count();
size+=Dwarf::Write(stream, child_count);
for(auto group: map->m_Groups)
	size+=group->WriteToStream(stream);
return size;
}


//================
// Common Private
//================

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::AddChild(Editor* editor, _map_t* map, _map_t* child)
{
auto group=_map_group_t::Create(map, child);
if(map->m_Record)
	MapUpdateAddChild<_key_t, _value_t>::Create(map, group);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::AddChild(Editor* editor, _map_t* map, _map_group_t* group)
{
group->Sequence=map->m_Sequence++;
map->m_Groups.add(group->First, group);
if(map->m_Record)
	MapUpdateAddChild<_key_t, _value_t>::Create(map, group);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::CombineChildren(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=group->Child;
assert(child);
WORD count=child->GetChildCount();
if(count==0)
	{
	DeleteChild(editor, map, pos);
	return true;
	}
if(pos>0)
	{
	auto before=GetChild(map, pos-1);
	WORD before_count=before->GetChildCount();
	if(count+before_count<=_map_t::GROUP_SIZE)
		{
		MoveChildren(editor, map, pos, pos-1, count);
		DeleteChild(editor, map, pos);
		return true;
		}
	}
WORD child_count=map->GetChildCount();
if(pos+1<child_count)
	{
	auto after=GetChild(map, pos+1);
	WORD after_count=after->GetChildCount();
	if(count+after_count<=_map_t::GROUP_SIZE)
		{
		MoveChildren(editor, map, pos+1, pos, after_count);
		DeleteChild(editor, map, pos+1);
		return true;
		}
	}
return false;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::DeleteChild(Editor* editor, _map_t* map, WORD pos)
{
auto group=RemoveChild(editor, map, pos);
auto child=group->Get();
child->Destroy(editor);
}

template <class _key_t, class _value_t>
WORD MapParentGroup<_key_t, _value_t>::FindInternal(_map_t* map, _key_t const& key, MapFindMode mode)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, false);
if(count==2)
	{
	switch(mode)
		{
		case MapFindMode::Above:
		case MapFindMode::AboveOrEqual:
			return pos+1;
		case MapFindMode::Equal:
			return _map_t::GROUP_SIZE;
		default:
			break;
		}
	return pos;
	}
switch(mode)
	{
	case MapFindMode::Above:
		{
		auto group=map->m_Groups[pos];
		if(group->Last==key)
			{
			if(pos+1>=map->m_Groups.get_count())
				return _map_t::GROUP_SIZE;
			return pos+1;
			}
		break;
		}
	case MapFindMode::Below:
		{
		auto group=map->m_Groups[pos];
		if(group->First==key)
			{
			if(pos==0)
				return _map_t::GROUP_SIZE;
			return pos-1;
			}
		break;
		}
	default:
		break;
	}
return pos;
}

template <class _key_t, class _value_t>
Handle<Storage::Database::Map<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::GetChild(_map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
return group->Get();
}

template <class _key_t, class _value_t>
Handle<MapItem<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::GetFirstItem(_map_t* map)
{
auto group=map->m_Groups[0];
auto child=group->Get();
return child->GetFirstItem();
}

template <class _key_t, class _value_t>
WORD MapParentGroup<_key_t, _value_t>::GetItemPosition(_map_t* map, _key_t const& key, WORD* pos_ptr, BOOL must_exist)
{
WORD child_count=map->m_Groups.get_count();
WORD start=0;
WORD end=child_count;
while(start<end)
	{
	WORD pos=(WORD)(start+(end-start)/2);
	auto group=map->m_Groups[pos];
	if(group->First>key)
		{
		end=pos;
		continue;
		}
	if(group->Last<key)
		{
		start=(WORD)(pos+1);
		continue;
		}
	*pos_ptr=pos;
	return 1;
	}
if(must_exist)
	return 0;
if(start>=child_count)
	start=(WORD)(child_count-1);
*pos_ptr=start;
if(start>0)
	{
	auto group=map->m_Groups[start];
	if(group->First>key)
		{
		*pos_ptr=(WORD)(start-1);
		return 2;
		}
	}
if(start+1<child_count)
	{
	auto group=map->m_Groups[start];
	if(group->Last<key)
		return 2;
	}
return 1;
}

template <class _key_t, class _value_t>
Handle<MapItem<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::GetLastItem(_map_t* map)
{
WORD count=map->m_Groups.get_count();
auto group=map->m_Groups[count-1];
auto child=group->Get();
return child->GetLastItem();
}

template <class _key_t, class _value_t>
WORD MapParentGroup<_key_t, _value_t>::GetNearestSpace(_map_t* map, WORD pos)
{
WORD child_count=map->m_Groups.get_count();
SHORT before=(SHORT)(pos-1);
WORD after=(WORD)(pos+1);
while(before>=0||after<child_count)
	{
	if(before>=0)
		{
		auto child=GetChild(map, before);
		if(child->GetChildCount()<_map_t::GROUP_SIZE)
			return before;
		before--;
		}
	if(after<child_count)
		{
		auto child=GetChild(map, after);
		if(child->GetChildCount()<_map_t::GROUP_SIZE)
			return after;
		after++;
		}
	}
return _map_t::GROUP_SIZE;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::MoveChildren(Editor* editor, _map_t* map, WORD from, WORD to, WORD count)
{
if(count==0)
	return;
auto src=GetChild(map, from);
auto dst=GetChild(map, to);
if(map->m_Level>1)
	{
	if(from>to)
		{
		for(WORD u=0; u<count; u++)
			{
			auto group=_map_parent_group_t::RemoveChild(editor, src, 0);
			_map_parent_group_t::AddChild(editor, dst, group);
			}
		}
	else
		{
		WORD src_count=src->m_Groups.get_count();
		for(WORD u=0; u<count; u++)
			{
			auto group=_map_parent_group_t::RemoveChild(editor, src, src_count-1);
			_map_parent_group_t::AddChild(editor, dst, group);
			src_count--;
			}
		}
	}
else
	{
	if(from>to)
		{
		for(WORD u=0; u<count; u++)
			{
			auto item=_map_item_group_t::Remove(editor, src, 0);
			_map_item_group_t::Add(editor, dst, item);
			}
		}
	else
		{
		WORD src_count=src->m_Items.get_count();
		for(WORD u=0; u<count; u++)
			{
			auto item=_map_item_group_t::Remove(editor, src, src_count-1);
			_map_item_group_t::Add(editor, dst, item);
			src_count--;
			}
		}
	}
UpdateBounds(editor, map, from);
UpdateBounds(editor, map, to);
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::MoveEmptySlot(Editor* editor, _map_t* map, WORD src, WORD dst)
{
if(src<dst)
	{
	for(WORD u=src; u<dst; u++)
		MoveChildren(editor, map, u+1, u, 1);
	}
else
	{
	for(WORD u=src; u>dst; u--)
		MoveChildren(editor, map, u-1, u, 1);
	}
}

template <class _key_t, class _value_t>
Handle<MapGroup<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::RemoveChild(Editor* editor, _map_t* map, WORD pos)
{
Collections::map_item<_key_t, Handle<_map_group_t>> item;
map->m_Groups.remove_at(pos, &item);
auto group=item.get_value();
if(map->m_Record)
	MapUpdateRemove<_key_t, _value_t>::Create(map, group->Sequence);
map->Invalidate(editor);
return group;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::SetCount(_map_t* map, UINT seq, UINT64 item_count)
{
for(auto it=map->m_Groups.begin(); it.has_current(); it.move_next())
	{
	auto group=it.get_value();
	if(group->Sequence==seq)
		{
		map->m_ItemCount-=group->ItemCount;
		group->ItemCount=item_count;
		map->m_ItemCount+=item_count;
		return;
		}
	}
throw NotFoundException();
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::SetFirst(_map_t* map, UINT seq, _key_t const& key)
{
Handle<_map_group_t> found;
for(auto it=map->m_Groups.begin(); it.has_current(); it.move_next())
	{
	auto group=it.get_value();
	if(group->Sequence==seq)
		{
		found=group;
		it.remove_current();
		break;
		}
	}
if(!found)
	throw NotFoundException();
found->First=key;
map->m_Groups.add(key, found);
}

template <class _key_t, class _value_t>
Status MapParentGroup<_key_t, _value_t>::SetInternal(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL overwrite, BOOL* created_ptr, WORD* pos_ptr, BOOL again)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, false);
if(!again)
	{
	for(WORD u=0; u<count; u++)
		{
		auto child=GetChild(map, pos+u);
		Status status=_map_t::Set(editor, child, key, value, overwrite, created_ptr, false);
		if(status!=Status::Overflow)
			{
			*pos_ptr=pos+u;
			return status;
			}
		}
	if(ShiftChildren(editor, map, pos, count))
		{
		count=GetItemPosition(map, key, &pos, false);
		for(WORD u=0; u<count; u++)
			{
			auto child=GetChild(map, pos+u);
			Status status=_map_t::Set(editor, child, key, value, overwrite, created_ptr, false);
			if(status!=Status::Overflow)
				{
				*pos_ptr=pos+u;
				return status;
				}
			}
		}
	}
if(!SplitChild(editor, map, pos))
	return Status::Overflow;
count=GetItemPosition(map, key, &pos, false);
for(WORD u=0; u<count; u++)
	{
	auto child=GetChild(map, pos+u);
	Status status=_map_t::Set(editor, child, key, value, overwrite, created_ptr, again);
	if(status!=Status::Overflow)
		{
		*pos_ptr=pos+u;
		return status;
		}
	}
return Status::Overflow;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::SetLast(_map_t* map, UINT seq, _key_t const& key)
{
for(auto it=map->m_Groups.begin(); it.has_current(); it.move_next())
	{
	auto group=it.get_value();
	if(group->Sequence==seq)
		{
		group->Last=key;
		return;
		}
	}
throw NotFoundException();
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::ShiftChildren(Editor* editor, _map_t* map, WORD pos, WORD count)
{
WORD empty=GetNearestSpace(map, pos);
if(empty==_map_t::GROUP_SIZE)
	return false;
if(count>1&&empty>pos)
	pos++;
MoveEmptySlot(editor, map, empty, pos);
return true;
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::SplitChild(Editor* editor, _map_t* map, WORD pos)
{
WORD child_count=map->m_Groups.get_count();
if(child_count==_map_t::GROUP_SIZE)
	return false;
auto split=GetChild(map, pos);
auto create=_map_t::Create(editor, map->m_Flags);
WORD level=map->m_Level;
if(level>1)
	{
	create->m_Level=level-1;
	WORD split_count=split->m_Groups.get_count();
	auto group=_map_parent_group_t::RemoveChild(editor, split, split_count-1);
	UpdateLast(editor, map, pos);
	_map_parent_group_t::AddChild(editor, create, group);
	}
else
	{
	WORD split_count=split->m_Items.get_count();
	auto item=_map_item_group_t::Remove(editor, split, split_count-1);
	UpdateLast(editor, map, pos);
	_map_item_group_t::Add(editor, create, item);
	}
auto group=_map_group_t::Create(map, create);
AddChild(editor, map, group);
return true;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::UpdateBounds(Editor* editor, _map_t* map, WORD pos)
{
UpdateFirst(editor, map, pos);
UpdateLast(editor, map, pos);
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::UpdateFirst(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=group->Child;
assert(child);
auto key=child->GetFirstKey();
if(group->First==key)
	return;
map->m_Groups.remove_at(pos);
group->First=key;
map->m_Groups.add(key, group);
if(map->m_Record)
	MapUpdateSetFirst<_key_t, _value_t>::Create(map, group->Sequence, group->First);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::UpdateLast(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=group->Child;
assert(child);
auto key=child->GetLastKey();
if(group->Last==key)
	return;
group->Last=key;
if(map->m_Record)
	MapUpdateSetLast<_key_t, _value_t>::Create(map, group->Sequence, group->Last);
map->Invalidate(editor);
}

}