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

VOID Record::Begin()
{
m_Position=m_Begin;
}

VOID Record::Clear()
{
m_Volume->Erase(m_Block);
ReadPage(0);
m_Begin=m_Position;
m_ChangedPages.clear();
m_Update=-1;
}

UINT Record::GetPosition()
{
WORD page_pos=m_ErrorCorrection.GetPosition();
m_Position=m_PageId*m_PageSize+page_pos;
if(m_Update==UINT_MAX)
	m_Update=m_Position;
return m_Position;
}

BOOL Record::IsEmpty()
{
return m_Position==m_Begin;
}

BOOL Record::SkipUpdates()
{
WORD skip_page=m_SkipPage.m_SkipCount;
if(!skip_page)
	return false;
WORD skip_block=m_SkipBlock.m_SkipCount;
if(m_PageId!=skip_block)
	{
	ReadPage(skip_block);
	skip_page=m_SkipPage.m_SkipCount;
	}
WORD page_pos=skip_page*ErrorCorrection::BLOCK_SIZE;
m_Page->SetPosition(page_pos);
m_Position=m_PageId*m_PageSize+page_pos;
return true;
}


//==============
// Input-Stream
//==============

SIZE_T Record::Available()
{
return m_ErrorCorrection.Available(m_Page);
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
return dst_pos;
}


//===============
// Output-Stream
//===============

VOID Record::Flush()
{
if(m_Update==UINT_MAX)
	return;
m_ErrorCorrection.Flush(m_Page);
WORD page_pos=m_ErrorCorrection.GetPosition();
WORD skip_pos=0;
WORD meta_size=0;
WORD meta_pos=m_Volume->GetPageSize(&meta_size);
if(meta_size)
	skip_pos=meta_pos+META_DATA_OFFSET;
m_Page->SetPosition(skip_pos);
WORD skip_block=m_Update/m_PageSize;
WORD skip_page=(m_Update%m_PageSize)/ErrorCorrection::BLOCK_SIZE;
BOOL skip_pages=m_SkipBlock.SetSkipCount(skip_block);
if(skip_pages)
	{
	if(m_PageId==0)
		{
		m_SkipBlock.WriteToPage(m_Page);
		if(skip_block==0)
			{
			m_SkipPage.SetSkipCount(skip_page);
			m_SkipPage.WriteToPage(m_Page);
			}
		m_Page->Flush();
		m_Page->SetPosition(page_pos);
		if(skip_block==0)
			return;
		skip_pages=false;
		}
	}
if(m_PageId==skip_block)
	{
	m_SkipPage.SetSkipCount(skip_page);
	m_SkipPage.WriteToPage(m_Page);
	m_Page->Flush();
	m_Page->SetPosition(page_pos);
	}
else
	{
	auto page=Page::Create(m_Volume, m_Block, skip_block);
	page->SetPosition(skip_pos);
	WORD bit_count=m_SkipPage.m_BitCount;
	SkipBits bits(bit_count, skip_page);
	bits.WriteToPage(page);
	page->Flush();
	}
if(skip_pages)
	{
	auto page=Page::Create(m_Volume, m_Block, 0);
	page->SetPosition(skip_pos);
	WORD bit_count=m_SkipBlock.m_BitCount;
	SkipBits bits(bit_count, skip_block);
	bits.WriteToPage(page);
	page->Flush();
	}
for(auto it: m_ChangedPages)
	{
	auto page=it.get_value();
	page->Flush();
	}
m_ChangedPages.clear();
m_Page->Flush();
}

SIZE_T Record::Write(VOID const* buf, SIZE_T size)
{
auto src=(BYTE const*)buf;
SIZE_T src_pos=0;
while(src_pos<size)
	{
	WORD page_id=WORD(m_Position/m_PageSize);
	if(page_id==m_PageCount)
		return RECORD_END;
	if(m_PageId!=page_id)
		{
		if(m_PageId!=-1)
			m_ChangedPages.add(m_PageId, m_Page);
		PreparePage(page_id);
		}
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
return src_pos;
}


//==========================
// Con-/Destructors Private
//==========================

Record::Record(Volume* volume, UINT block, FileCreateMode create):
m_Begin(0),
m_Block(block),
m_ErrorCorrection(volume),
m_PageCount(0),
m_PageId(-1),
m_PageSize(0),
m_Position(0),
m_Size(0),
m_SkipBlock(m_PageCount),
m_SkipPage(m_PageSize/ErrorCorrection::BLOCK_SIZE),
m_Update(-1),
m_Volume(volume)
{
m_PageSize=m_Volume->GetPageSize();
m_Size=m_Volume->GetBlockSize();
m_PageCount=m_Size/m_PageSize;
switch(create)
	{
	case FileCreateMode::CreateAlways:
		{
		m_Volume->Erase(m_Block);
		break;
		}
	case FileCreateMode::OpenExisting:
		{
		break;
		}
	default:
		{
		throw NotSupportedException();
		}
	}
ReadPage(0);
m_Begin=m_Position;
}


//================
// Common Private
//================

VOID Record::PreparePage(WORD page_id)
{
m_ErrorCorrection.Clear();
m_Page=Page::Create(m_Volume, m_Block, page_id);
m_Page->Clear();
m_PageId=page_id;
m_Position=m_PageId*m_PageSize;
ReadSkipBits();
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
WORD skip_pos=0;
WORD meta_size=0;
WORD meta_pos=m_Volume->GetPageSize(&meta_size);
if(meta_size)
	skip_pos=meta_pos+META_DATA_OFFSET;
m_Page->SetPosition(skip_pos);
WORD size=0;
if(m_PageId==0)
	size+=m_SkipBlock.ReadFromPage(m_Page);
size+=m_SkipPage.ReadFromPage(m_Page);
if(meta_size)
	{
	m_Page->SetPosition(0);
	}
else
	{
	m_Position=m_PageId*m_PageSize+size;
	}
}

}