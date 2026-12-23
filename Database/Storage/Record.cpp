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
throw NotSupportedException();
}

SIZE_T Record::Read(VOID* buf, SIZE_T size)
{
auto dst=(BYTE*)buf;
SIZE_T dst_pos=0;
while(dst_pos<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(page_id==m_PageCount)
		return dst_pos;
	if(m_PageId!=page_id)
		ReadPage(page_id);
	if(FlagHelper::Get(m_Flags, RecordFlags::ErrorCorrection))
		{
		WORD read=m_ErrorCorrection.Read(m_Page, &dst[dst_pos], size-dst_pos);
		if(read==0)
			break;
		if(read==ErrorCorrection::PAGE_END)
			{
			m_Position=(m_PageId+1)*m_PageSize;
			continue;
			}
		dst_pos+=read;
		WORD page_pos=m_Page->GetPosition();
		m_Position=m_PageId*m_PageSize+page_pos;
		}
	else
		{
		WORD page_pos=m_Page->GetPosition();
		WORD available=m_PageSize-page_pos;
		WORD copy=TypeHelper::Min(available, size-dst_pos);
		SIZE_T read=m_Page->Read(&dst[dst_pos], copy);
		dst_pos+=read;
		m_Position+=read;
		}
	}
return dst_pos;
}


//===============
// Output-Stream
//===============

VOID Record::Flush()
{
if(FlagHelper::Get(m_Flags, RecordFlags::ErrorCorrection))
	m_ErrorCorrection.Flush(m_Page);
auto buf=m_Page->Begin();
m_Volume->Write(m_Block, m_PageId, 0, buf, m_PageSize);
}

SIZE_T Record::Write(VOID const* buf, SIZE_T size)
{
auto src=(BYTE const*)buf;
SIZE_T src_pos=0;
while(src_pos<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(page_id==m_PageCount)
		throw BufferOverrunException();
	if(m_PageId!=page_id)
		PreparePage(page_id);
	if(FlagHelper::Get(m_Flags, RecordFlags::ErrorCorrection))
		{
		WORD written=m_ErrorCorrection.Write(m_Page, &src[src_pos], size-src_pos);
		if(written==ErrorCorrection::PAGE_END)
			{
			m_Position=(m_PageId+1)*m_PageSize;
			continue;
			}
		src_pos+=written;
		WORD page_pos=m_Page->GetPosition();
		m_Position=m_PageId*m_PageSize+page_pos;
		}
	else
		{
		WORD page_pos=m_Page->GetPosition();
		WORD available=m_PageSize-page_pos;
		WORD copy=TypeHelper::Min(available, size-src_pos);
		SIZE_T written=m_Page->Write(&src[src_pos], copy);
		src_pos+=written;
		m_Position+=written;
		}
	}
return src_pos;
}


//==========================
// Con-/Destructors Private
//==========================

Record::Record(Volume* volume, UINT block, RecordCreateMode create):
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
switch(create)
	{
	case RecordCreateMode::CreateAlways:
		{
		m_Volume->Erase(m_Block);
		break;
		}
	case RecordCreateMode::OpenExisting:
		{
		ReadPage(0);
		break;
		}
	}
}


//================
// Common Private
//================

VOID Record::PreparePage(WORD page_id)
{
m_ErrorCorrection.Clear();
m_Page=Page::Create(m_Volume);
m_PageId=page_id;
m_Position=m_PageId*m_PageSize;
if(page_id==0)
	m_Position+=m_SkipBlock.GetSize(m_Page);
m_Position+=m_SkipPage.GetSize(m_Page);
m_Page->SetPosition(m_Position%m_PageSize);
}

VOID Record::ReadPage(WORD page_id)
{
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