//==========
// Page.cpp
//==========

// Smallest accessible unit in flash-memory.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Page

#include "Page.h"


//=======
// Using
//=======

#include "Storage/Volume.h"

using namespace Collections;


//===========
// Namespace
//===========

namespace Storage {


//==================
// Con-/Destructors
//==================

Handle<Page> Page::Create(Volume* volume, UINT block, WORD page)
{
WORD meta_size=0;
WORD size=volume->GetPageSize(&meta_size);
return Object::CreateEx<Page>(size+meta_size, sizeof(SIZE_T), volume, block, page);
}


//========
// Common
//========

VOID Page::Clear()
{
auto buf=(COPY_T*)m_Buffer;
SIZE_T count=m_Size/sizeof(COPY_T);
const COPY_T clear(-1);
MemoryHelper::FillT(buf, count, clear);
}

BYTE const* Page::NextChange(WORD* pos_ptr, WORD* size_ptr)
{
WORD pos=*pos_ptr;
auto it=m_Changes.find(pos, find_func::above_or_equal);
if(!it.has_current())
	return nullptr;
pos=it.get_key();
*pos_ptr=pos;
*size_ptr=it.get_value();
return &m_Buffer[pos];
}

BYTE const* Page::Read(WORD size)
{
assert(size);
assert(m_Position+size<=m_TotalSize);
WORD pos=m_Position;
m_Position+=size;
return &m_Buffer[pos];
}

VOID Page::SetPosition(WORD pos)
{
assert(pos<=m_TotalSize);
m_Position=pos;
}

BYTE* Page::Write(WORD size)
{
return Write(m_Position, size);
}

BYTE* Page::Write(WORD pos, WORD size)
{
assert(size);
assert(pos+size<=m_TotalSize);
m_Position=pos+size;
WORD new_pos=pos;
WORD new_end=pos+size;
auto it=m_Changes.find(new_pos, find_func::below_or_equal);
if(it.has_current())
	{
	WORD prev_pos=it.get_key();
	WORD prev_end=prev_pos+it.get_value();
	if(prev_end>=pos)
		{
		new_pos=prev_pos;
		if(prev_end>new_end)
			new_end=prev_end;
		it.remove_current();
		}
	}
it=m_Changes.find(new_pos, find_func::above_or_equal);
while(it.has_current())
	{
	WORD next_pos=it.get_key();
	if(next_pos>new_end)
		break;
	WORD next_end=next_pos+it.get_value();
	if(next_end>new_end)
		new_end=next_end;
	it.remove_current();
	}
WORD new_size=new_end-new_pos;
m_Changes.add(new_pos, new_size);
return &m_Buffer[pos];
}


//==============
// Input-Stream
//==============

SIZE_T Page::Available()
{
return m_Size-m_Position;
}

SIZE_T Page::Read(VOID* buf, SIZE_T size)
{
WORD available=WORD(m_Size-m_Position);
WORD copy=TypeHelper::Min(available, size);
MemoryHelper::Copy(buf, &m_Buffer[m_Position], copy);
m_Position+=copy;
return copy;
}


//===============
// Output-Stream
//===============

VOID Page::Flush()
{
if(!m_Changes)
	return;
m_Volume->WritePage(this);
m_Changes.clear();
}

SIZE_T Page::Write(VOID const* buf, SIZE_T size)
{
WORD available=WORD(m_Size-m_Position);
WORD copy=TypeHelper::Min(available, size);
if(!copy)
	return 0;
Write(m_Position, copy);
MemoryHelper::Copy(&m_Buffer[m_Position], buf, copy);
m_Position+=copy;
return copy;
}


//==========================
// Con-/Destructors Private
//==========================

Page::Page(BYTE* buf, SIZE_T size, Volume* volume, UINT block, WORD page):
m_BlockId(block),
m_Buffer(buf),
m_Id(page),
m_Position(0),
m_Size(0),
m_TotalSize(0),
m_Volume(volume)
{
WORD spare=0;
m_Size=m_Volume->GetPageSize(&spare);
m_TotalSize=m_Size+spare;
}

}