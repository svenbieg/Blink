//============
// Record.cpp
//============

// Block with error-correction and skip-bits.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage

#include "Record.h"


//=======
// Using
//=======

#include "FlagHelper.h"


//===========
// Namespace
//===========

namespace Storage {


//==========
// Settings
//==========

const WORD META_DATA_OFFSET=4;


//========
// Common
//========

UINT Record::GetPosition()const
{
return m_Position;
}

VOID Record::SkipUpdates()
{
WORD page_id=m_SkipBlock.m_SkipCount;
if(m_PageId!=page_id)
	{
	ReadPage(page_id);
	}
else
	{
	m_ErrorCorrection.Clear();
	m_Available=0;
	}
WORD page_pos=m_SkipPage.m_SkipCount*ErrorCorrection::BLOCK_SIZE;
m_Page->SetPosition(page_pos);
m_Position=m_PageId*m_PageSize+page_pos;
}


//==============
// Input-Stream
//==============

SIZE_T Record::Available()
{
if(m_Available)
	return m_Available;
WORD page_id=WORD(m_Position/m_PageSize);
if(m_PageId!=page_id)
	ReadPage(page_id);
if(!FlagHelper::Get(m_Flags, RecordFlags::ErrorCorrection))
	{
	WORD page_pos=WORD(m_Position%m_PageSize);
	return m_PageSize-page_pos;
	}
m_Available=m_ErrorCorrection.Available(m_Page);
if(m_Available==0)
	return 0;
if(m_Available==ErrorCorrection::PAGE_END)
	{
	WORD page_id=m_PageId+1;
	if(page_id>=m_PageCount)
		return 0;
	ReadPage(page_id);
	m_Available=m_ErrorCorrection.Available(m_Page);
	}
return m_Available;
}

SIZE_T Record::Read(VOID* buf, SIZE_T size)
{
auto dst=(BYTE*)buf;
SIZE_T read=0;
while(read<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(page_id==m_PageCount)
		return read;
	if(m_PageId!=page_id)
		ReadPage(page_id);
	if(FlagHelper::Get(m_Flags, RecordFlags::ErrorCorrection))
		{
		if(!m_Available)
			{
			m_Available=m_ErrorCorrection.Available(m_Page);
			if(m_Available==ErrorCorrection::PAGE_END)
				{
				m_Available=0;
				m_Position=(m_PageId+1)*m_PageSize;
				continue;
				}
			WORD page_pos=m_Page->GetPosition();
			m_Position=m_PageId*m_PageSize+page_pos;
			if(m_Available==0)
				return read;
			}
		WORD copy=TypeHelper::Min(m_Available, size-read);
		read+=m_Page->Read(&dst[read], copy);
		m_Available-=copy;
		m_Position+=copy;
		}
	else
		{
		WORD available=m_Page->Available();
		WORD copy=TypeHelper::Min(available, size-read);
		read+=m_Page->Read(&dst[read], copy);
		m_Position+=read;
		}
	}
return read;
}


//==========================
// Con-/Destructors Private
//==========================

Record::Record(Volume* volume, UINT block):
m_Available(0),
m_Block(block),
m_Flags(RecordFlags::None),
m_PageCount(0),
m_PageId(-1),
m_PageSize(0),
m_Position(0),
m_Size(0),
m_SkipBlock(m_PageCount),
m_SkipPage(m_PageSize/ErrorCorrection::BLOCK_SIZE),
m_Volume(volume)
{
m_PageSize=m_Volume->GetPageSize();
m_Size=m_Volume->GetBlockSize();
m_PageCount=m_Size/m_PageSize;
ReadPage(0);
}


//================
// Common Private
//================

VOID Record::ReadPage(WORD page_id)
{
m_Available=0;
m_ErrorCorrection.Clear();
m_Page=m_Volume->ReadPage(m_Block, page_id);
m_PageId=page_id;
m_Position=m_PageId*m_PageSize;
ReadSkipBits();
}

VOID Record::ReadSkipBits()
{
WORD meta_pos=META_DATA_OFFSET;
WORD skip_min=0;
if(m_PageId==0)
	skip_min+=m_SkipBlock.ReadFromPage(m_Page, &meta_pos);
skip_min+=m_SkipPage.ReadFromPage(m_Page, &meta_pos);
if(meta_pos==META_DATA_OFFSET)
	{
	WORD skip_count=skip_min/ErrorCorrection::BLOCK_SIZE;
	if(m_SkipPage.m_SkipCount<skip_count)
		m_SkipPage.m_SkipCount=skip_count;
	m_Position=m_PageId*m_PageSize+skip_min;
	}
else
	{
	FlagHelper::Set(m_Flags, RecordFlags::ErrorCorrection);
	}
}

}