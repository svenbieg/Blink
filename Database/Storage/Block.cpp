//===========
// Block.cpp
//===========

// Smallest erasable unit in flash-memory.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Block

#include "Block.h"


//=======
// Using
//=======

#include "Storage/Volume.h"
#include "FlagHelper.h"


//===========
// Namespace
//===========

namespace Storage {


//========
// Common
//========

VOID Block::Erase()
{
m_Volume->Erase(m_Id);
m_Page=nullptr;
m_PageId=-1;
m_Position=0;
}

VOID Block::Set(UINT block)
{
m_Id=block;
m_Page=nullptr;
m_PageId=-1;
m_Position=0;
}


//==============
// Input-Stream
//==============

SIZE_T Block::Available()
{
return m_Size-m_Position;
}

SIZE_T Block::Read(VOID* buf, SIZE_T size)
{
auto dst=(BYTE*)buf;
SIZE_T read=0;
while(read<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(m_PageId!=page_id)
		{
		if(page_id==m_PageCount)
			return read;
		m_Page=m_Volume->ReadPage(m_Id, page_id);
		m_PageId=page_id;
		}
	WORD page_pos=WORD(m_Position%m_PageSize);
	WORD available=m_PageSize-page_pos;
	WORD copy=TypeHelper::Min(available, size-read);
	read+=m_Page->Read(&dst[read], copy);
	m_Position+=read;
	}
return read;
}


//===============
// Output-Stream
//===============

VOID Block::Flush()
{
if(m_Page)
	m_Page->Flush();
}

SIZE_T Block::Write(VOID const* buf, SIZE_T size)
{
auto src=(BYTE const*)buf;
SIZE_T written=0;
while(written<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(m_PageId!=page_id)
		{
		if(m_Page)
			m_Page->Flush();
		if(page_id==m_PageCount)
			{
			m_Id++;
			m_Position=0;
			}
		if(m_Position==0)
			m_Volume->Erase(m_Id);
		m_Page=Page::Create(m_Volume, m_Id, page_id);
		m_PageId=page_id;
		}
	WORD page_pos=WORD(m_Position%m_PageSize);
	WORD available=m_PageSize-page_pos;
	WORD copy=TypeHelper::Min(available, size-written);
	written+=m_Page->Write(&src[written], copy);
	m_Position+=written;
	}
return size;
}


//==========================
// Con-/Destructors Private
//==========================

Block::Block(Volume* volume, UINT id):
m_Id(id),
m_PageCount(0),
m_PageId(-1),
m_PageSize(0),
m_Position(0),
m_Size(0),
m_Volume(volume)
{
m_PageSize=m_Volume->GetPageSize();
m_Size=m_Volume->GetBlockSize();
m_PageCount=m_Size/m_PageSize;
}

}