//====================
// MapParentGroup.hpp
//====================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/MapGroup.hpp"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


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
Status MapParentGroup<_key_t, _value_t>::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL again)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, false);
if(!again)
	{
	for(WORD u=0; u<count; u++)
		{
		auto child=GetChild(map, pos+u);
		Status status=_map_t::Set(editor, child, key, value);
		if(status==Status::Success)
			return status;
		}
	if(ShiftChildren(map, pos, count))
		{
		count=GetItemPosition(map, key, &pos, false);
		for(WORD u=0; u<count; u++)
			{
			auto child=GetChild(map, pos+u);
			Status status=_map_t::Set(editor, child, key, value);
			if(status==Status::Success)
				return status;
			}
		}
	}
if(!SplitChild(editor, map, pos))
	return Status::Overflow;
count=GetItemPosition(map, key, &pos, false);
for(WORD u=0; u<count; u++)
	{
	auto child=GetChild(map, pos+u);
	Status status=_map_t::Set(editor, child, key, value);
	if(status==Status::Success)
		return status;
	}
return Status::Overflow;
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


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T MapParentGroup<_key_t, _value_t>::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
WORD group_count=0;
size+=Dwarf::Read(stream, &group_count);
for(WORD pos=0; pos<group_count; pos++)
	{
	auto group=_map_group_t::Create(map);
	size+=Dwarf::Read(stream, &group->Id);
	size+=group->First.ReadFromStream(stream);
	size+=group->Last.ReadFromStream(stream);
	map->m_Groups.add(group->First, group);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T MapParentGroup<_key_t, _value_t>::WriteToStream(_map_t* map, OutputStream* stream)
{
SIZE_T size=0;
WORD group_count=map->m_Groups.get_count();
size+=Dwarf::Write(stream, group_count);
for(auto it: map->m_Groups)
	{
	auto group=it.get_value();
	size+=Dwarf::Write(stream, group->Id);
	size+=group->First.WriteToStream(stream);
	size+=group->Last.WriteToStream(stream);
	}
return size;
}


//================
// Common Private
//================

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::AddChild(Editor* editor, _map_t* map, _map_t* child)
{
auto group=_map_group_t::Create();
group->Entry=child;
group->First=child->FirstKey();
group->Last=child->LastKey();
group->Sequence=map->m_Sequence++;
map->m_Groups.add(group->First, group);
if(map->m_Record)
	MapUpdateAddChild<_key_t, _value_t>::Create(map, group->Sequence, child);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
Handle<Map<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::GetChild(_map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
if(!group->Entry)
	group->Entry=_map_t::Create(map->m_Database, group->Id);
return group->Entry;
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
auto src=GetChild(map, from);
auto dst=GetChild(map, to);
if(map->m_Level>1)
	{
	if(from>to)
		{
		for(WORD u=0; u<count; u++)
			{
			auto group=src->m_Groups[0];
			dst->m_Groups.add(group->First, group);
			src->m_Groups.remove_at(0);
			}
		}
	else
		{
		WORD src_count=src->m_Groups.get_count();
		for(WORD u=0; u<count; u++)
			{
			auto group=src->m_Groups[src_count-1];
			dst->m_Groups.add(group->First, group);
			src->m_Groups.remove_at(src_count-1);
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
			auto item=src->m_Items[0];
			dst->m_Items.add(item->Key, item);
			src->m_Items.remove_at(0);
			}
		}
	else
		{
		WORD src_count=src->m_Items.get_count();
		for(WORD u=0; u<count; u++)
			{
			auto item=src->m_Items[src_count-1];
			dst->m_Items.add(item->Key, item);
			src->m_Items.remove_at(src_count-1);
			src_count--;
			}
		}
	}
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::MoveEmptySlot(Editor* editor, _map_t* map, WORD src, WORD dst)
{
if(src<dst)
	{
	for(WORD u=src; u<dst; u++)
		MoveChildren(u+1, u, 1);
	}
else
	{
	for(WORD u=src; u>dst; u--)
		MoveChildren(u-1, u, 1);
	}
}

template <class _key_t, class _value_t>
Handle<MapGroup<_key_t, _value_t>> MapParentGroup<_key_t, _value_t>::RemoveChild(Editor* editor, _map_t* map, WORD pos)
{
Handle<_map_group_t> group;
map->m_Groups.remove_at(pos, &group);
if(map->m_Record)
	MapUpdateRemove<_key_t, _value_t>::Create(map, group->Sequence);
map->Invalidate(editor);
return group;
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::ShiftChildren(Editor* editor, _map_t* map, WORD pos, WORD count)
{
WORD empty=GetNearestSpace(map, pos);
if(empty==_map_t::GROUP_SIZE)
	return false;
if(count>1&&empty>pos)
	pos++;
MoveEmptySlot(empty, pos);
return true;
}

template <class _key_t, class _value_t>
BOOL MapParentGroup<_key_t, _value_t>::SplitChild(Editor* editor, _map_t* map, WORD pos)
{
WORD child_count=map->m_Groups.get_count();
if(child_count==_map_t::GROUP_SIZE)
	return false;
auto split=GetChild(map, pos);
auto create=_map_t::Create(editor);
WORD level=map->m_Level;
if(level>1)
	{
	WORD split_count=split->m_Groups.get_count();
	auto group=_map_parent_group_t::RemoveChild(editor, split, split_count-1);
	UpdateLast(editor, map, pos);
	group->Sequence=create->m_Sequence++;
	create->m_Groups.add(group->First, group);
	create->m_Level=level-1;
	}
else
	{
	WORD split_count=split->m_Items.get_count();
	auto item=_map_item_group_t::RemoveItem(editor, split, split_count-1);
	UpdateLast(editor, map, pos);
	item->Sequence=create->m_Sequence++;
	create->m_Items.add(item->Key, item);
	}
AddChild(editor, map, create);
return true;
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::UpdateFirst(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=GetChild(map, pos);
auto key=child->FirstKey();
map->m_Groups.remove(key);
group->First=key;
map->m_Groups.add(key, group);
if(map->m_Record)
	MapUpdateSetLast<_key_t, _value_t>::Create(map, group->Sequence, group->Last);
map->Invalidate(editor);
}

template <class _key_t, class _value_t>
VOID MapParentGroup<_key_t, _value_t>::UpdateLast(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=GetChild(map, pos);
group->Last=child->LastKey();
if(map->m_Record)
	MapUpdateSetLast<_key_t, _value_t>::Create(map, group->Sequence, group->Last);
map->Invalidate(editor);
}

}