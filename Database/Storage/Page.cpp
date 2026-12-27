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

VOID Page::SetPosition(WORD pos)
{
assert(pos<=m_TotalSize);
m_Position=pos;
}

VOID Page::Written(WORD pos)
{
assert(pos<=m_TotalSize);
if(!m_Changed)
	m_ChangedAt=m_Position;
m_Position=pos;
m_Changed=m_Position-m_ChangedAt;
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
if(!m_Changed)
	return;
m_Volume->Write(m_Block, m_Page, m_ChangedAt, &m_Buffer[m_ChangedAt], m_Changed);
m_Changed=0;
m_ChangedAt=0;
}

SIZE_T Page::Write(VOID const* buf, SIZE_T size)
{
WORD available=WORD(m_Size-m_Position);
WORD copy=TypeHelper::Min(available, size);
MemoryHelper::Copy(&m_Buffer[m_Position], buf, copy);
if(!m_Changed)
	m_ChangedAt=m_Position;
m_Position+=copy;
m_Changed=m_Position-m_ChangedAt;
return copy;
}


//==========================
// Con-/Destructors Private
//==========================

Page::Page(BYTE* buf, SIZE_T size, Volume* volume, UINT block, WORD page):
m_Block(block),
m_Buffer(buf),
m_Changed(0),
m_ChangedAt(0),
m_Page(page),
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