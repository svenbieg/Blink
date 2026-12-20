//==================
// MapParentGroup.h
//==================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//========
// Common
//========

template <class _key_t, class _value_t>
Status Map<_key_t, _value_t>::ParentGroup::Set(Editor* editor, _map_t* map, _key_t const& key, _value_t const& value, BOOL again)
{
WORD pos=0;
WORD count=GetItemPosition(map, key, &pos, false);
if(!again)
	{
	for(WORD u=0; u<count; u++)
		{
		auto child=GetChild(map, pos+u);
		Status status=child->SetInternal(editor, key, value);
		if(status==Status::Success)
			return status;
		}
	if(ShiftChildren(map, pos, count))
		{
		count=GetItemPosition(map, key, &pos, false);
		for(WORD u=0; u<count; u++)
			{
			auto child=GetChild(map, pos+u);
			Status status=child->SetInternal(editor, key, value);
			if(status==Status::Success)
				return status;
			}
		}
	}
throw NotImplementedException();
return Status::Success;
}


//=======
// Entry
//=======

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ParentGroup::ReadFromStream(_map_t* map, InputStream* stream)
{
SIZE_T size=0;
WORD group_count=0;
size+=Dwarf::Read(stream, &group_count);
for(WORD pos=0; pos<group_count; pos++)
	{
	auto group=Group::Create();
	group->Sequence=pos;
	size+=Dwarf::Read(stream, &group->Id);
	size+=group->First.ReadFromStream(stream);
	size+=group->Last.ReadFromStream(stream);
	map->m_Groups.add(group->First, group);
	}
return size;
}

template <class _key_t, class _value_t>
SIZE_T Map<_key_t, _value_t>::ParentGroup::WriteToStream(_map_t* map, OutputStream* stream)
{
SIZE_T size=0;
WORD group_count=map->m_Groups.get_count();
size+=Dwarf::Write(stream, group_count);
for(auto group: map->m_Groups)
	{
	size+=Dwarf::Write(stream, &group->Id);
	size+=group->First.WriteToStream(stream);
	size+=group->Last.WriteToStream(stream);
	}
return size;
}


//================
// Common Private
//================

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::ParentGroup::AddChild(Editor* editor, _map_t* map, _map_t* child)
{
auto group=Group::Create();
group->Entry=child;
group->First=child->FirstKey();
group->Last=child->LastKey();
group->Sequence=map->m_Sequence++;
map->m_Groups.add(group->First, group);
if(m_Record)
	new Updates::MapUpdateAddChild<_key_t, _value_t>(map, group->Sequence, child);
Invalidate(editor);
}

template <class _key_t, class _value_t>
Handle<Map<_key_t, _value_t>> Map<_key_t, _value_t>::ParentGroup::GetChild(_map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
if(!group->Entry)
	group->Entry=Map::Create(map->m_Database, group->Id);
return group->Entry;
}

template <class _key_t, class _value_t>
WORD Map<_key_t, _value_t>::ParentGroup::GetItemPosition(_map_t* map, _key_t const& key, WORD* pos_ptr, BOOL must_exist)
{
WORD child_count=map->m_Groups.get_count();
WORD start=0;
WORD end=child_count;
while(start<end)
	{
	WORD pos=(WORD)(start+(end-start)/2);
	auto group=map->m_Groups[pos];
	if(group->First>item)
		{
		end=pos;
		continue;
		}
	if(group->Last<item)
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
	if(group->First>item)
		{
		*pos_ptr=(WORD)(start-1);
		return 2;
		}
	}
if(start+1<child_count)
	{
	auto group=map->m_Groups[start];
	if(group->Last<item)
		return 2;
	}
return 1;
}

template <class _key_t, class _value_t>
WORD Map<_key_t, _value_t>::ParentGroup::GetNearestSpace(_map_t* map, WORD pos)
{
WORD child_count=map->m_Groups.get_count();
SHORT before=(SHORT)(pos-1);
WORD after=(WORD)(pos+1);
while(before>=0||after<child_count)
	{
	if(before>=0)
		{
		auto child=GetChild(map, before);
		if(child->GetChildCount()<GROUP_SIZE)
			return before;
		before--;
		}
	if(after<child_count)
		{
		auto child=GetChild(map, after);
		if(child->GetChildCount()<GROUP_SIZE)
			return after;
		after++;
		}
	}
return GROUP_SIZE;
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::ParentGroup::MoveChildren(Editor* editor, _map_t* map, WORD from, WORD to, WORD count)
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
VOID Map<_key_t, _value_t>::ParentGroup::MoveEmptySlot(Editor* editor, _map_t* map, WORD src, WORD dst)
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
VOID Map<_key_t, _value_t>::ParentGroup::RemoveChild(Editor* editor, _map_t* map, _key_t const& key)
{
Handle<Group> group;
BOOL removed=map->m_Groups.remove(key, &group);
assert(removed);
if(m_Record)
	new Updates::MapUpdateRemove<_key_t, _value_t>(map, group->Sequence);
Invalidate(editor);
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::ParentGroup::ShiftChildren(Editor* editor, _map_t* map, WORD pos, WORD count)
{
WORD empty=GetNearestSpace(map, pos);
if(empty==GROUP_SIZE)
	return false;
if(count>1&&empty>pos)
	pos++;
MoveEmptySlot(empty, pos);
return true;
}

template <class _key_t, class _value_t>
BOOL Map<_key_t, _value_t>::ParentGroup::SplitChild(Editor* editor, _map_t* map, WORD pos)
{
WORD child_count=map->m_Groups.get_count();
if(child_count==GROUP_SIZE)
	return false;
auto split=GetChild(map, pos);
auto create=Map::Create(editor);
WORD level=map->m_Level;
if(level>1)
	{
	WORD split_count=split->m_Groups.get_count();
	auto group=split->m_Groups[split_count-1];
	ParentGroup::RemoveChild(editor, split, group->First);
	UpdateLast(editor, map, pos);
	group->Sequence=create->m_Sequence++;
	create->m_Groups.add(group->First, group);
	create->m_Level=level-1;
	}
else
	{
	WORD split_count=split->m_Items.get_count();
	auto item=split->m_Items[split_count-1];
	ItemGroup::Remove(editor, split, item->Key);
	UpdateLast(editor, map, pos);
	item->Sequence=create->m_Sequence++;
	create->m_Items.add(item->Key, item);
	}
AddChild(editor, map, create);
return true;
}

template <class _key_t, class _value_t>
VOID Map<_key_t, _value_t>::ParentGroup::UpdateLast(Editor* editor, _map_t* map, WORD pos)
{
auto group=map->m_Groups[pos];
auto child=GetChild(map, pos);
group->Last=child->LastKey();
if(m_Record)
	new Updates::MapUpdateSetLast<_key_t, _value_t>(map, group->Sequence, group->Last);
Invalidate(editor);
}

}