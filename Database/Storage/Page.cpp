//==========
// Page.cpp
//==========

// Smallest readable unit in flash-memory.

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

Handle<Page> Page::Create(Volume* volume)
{
WORD spare=0;
WORD size=volume->GetPageSize(&spare);
return Object::CreateEx<Page>(size+spare, sizeof(SIZE_T), volume);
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

BYTE* Page::MetaData(WORD* size_ptr)const
{
if(size_ptr)
	*size_ptr=m_Spare;
if(m_Spare)
	return &m_Buffer[m_Size];
return nullptr;
}

VOID Page::SetPosition(WORD pos)
{
assert(pos<=m_Size);
m_Position=pos;
}

VOID Page::Write(WORD pos, VOID const* buf, WORD size)
{
assert(pos+size<=m_Size);
MemoryHelper::Copy(&m_Buffer[pos], buf, size);
m_Position=pos+size;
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
WORD copy=TypeHelper::Min((WORD)(m_Size-m_Position), size);
MemoryHelper::Copy(buf, &m_Buffer[m_Position], copy);
m_Position+=copy;
return copy;
}


//===============
// Output-Stream
//===============

VOID Page::Flush()
{
throw NotSupportedException();
}

SIZE_T Page::Write(VOID const* buf, SIZE_T size)
{
WORD copy=TypeHelper::Min((WORD)(m_Size-m_Position), size);
MemoryHelper::Copy(&m_Buffer[m_Position], buf, copy);
m_Position+=copy;
return copy;
}


//==========================
// Con-/Destructors Private
//==========================

Page::Page(BYTE* buf, SIZE_T size, Volume* volume):
m_Buffer(buf),
m_Position(0),
m_Size(0),
m_Spare(0)
{
m_Size=volume->GetPageSize(&m_Spare);
}

}