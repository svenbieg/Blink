//============
// Record.cpp
//============

// Block with error-correction and skip-bits.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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

VOID Record::BeginUpdate()
{
WORD page_pos=m_ErrorCorrection.GetPosition();
m_Position=m_PageId*m_PageSize+page_pos;
m_Update=m_Position;
}

VOID Record::Clear()
{
m_Volume->Erase(m_Block);
m_ChangedPages.clear();
m_SkipBlock.Clear();
m_Written=0;
PreparePage(0);
}

VOID Record::SkipUpdates()
{
WORD skip_block=m_SkipBlock.m_SkipCount;
WORD skip_page=m_SkipPage.m_SkipCount;
if(m_PageId!=skip_block)
	{
	ReadPage(skip_block);
	skip_page=m_SkipPage.m_SkipCount;
	}
WORD page_pos=m_Page->GetPosition();
WORD skip_pos=skip_page*ErrorCorrection::BLOCK_SIZE;
if(skip_pos>page_pos)
	{
	m_Page->SetPosition(skip_pos);
	page_pos=skip_pos;
	}
m_Position=m_PageId*m_PageSize+page_pos;
}

VOID Record::Reset()
{
m_ChangedPages.clear();
m_Update=-1;
m_Written=0;
ReadPage(0);
}

VOID Record::UpdateSkipBits()
{
if(m_ChangedPages.contains(m_PageId))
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
if(m_PageId==0)
	{
	if(skip_pages)
		{
		skip_pos+=m_SkipBlock.WriteToPage(m_Page);
		skip_pages=false;
		}
	else
		{
		skip_pos+=m_SkipBlock.GetSize();
		m_Page->SetPosition(skip_pos);
		}
	}
if(skip_pages)
	{
	Handle<Page> page;
	if(!m_ChangedPages.try_get(0, &page))
		{
		page=Page::Create(m_Volume, m_Block, 0);
		m_ChangedPages.add(0, page);
		}
	page->SetPosition(skip_pos);
	m_SkipBlock.WriteToPage(page);
	}
assert(m_PageId==skip_block);
m_SkipPage.SetSkipCount(skip_page);
m_SkipPage.WriteToPage(m_Page);
m_Page->SetPosition(page_pos);
m_ChangedPages.add(m_PageId, m_Page);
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
	if(page_id>=m_PageCount)
		throw OverflowException();
	if(m_PageId!=page_id)
		ReadPage(page_id);
	WORD read=m_ErrorCorrection.Read(m_Page, &dst[dst_pos], size-dst_pos);
	if(read==0)
		break;
	if(read==ErrorCorrection::PAGE_END)
		{
		if(!FlagHelper::Get(m_Flags, RecordFlags::Span))
			break;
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
if(!m_Written)
	return;
UpdateSkipBits();
for(auto page: m_ChangedPages)
	page->Flush();
m_ChangedPages.clear();
m_Written=0;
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
		if(!FlagHelper::Get(m_Flags, RecordFlags::Span))
			{
			PreparePage(page_id);
			return Record::PAGE_END;
			}
		if(m_PageId!=WORD(-1))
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
	m_Written+=written;
	WORD page_pos=m_Page->GetPosition();
	m_Position=m_PageId*m_PageSize+page_pos;
	}
return src_pos;
}


//==========================
// Con-/Destructors Private
//==========================

Record::Record(Volume* volume, UINT block, FileCreateMode create):
ChangedPages(m_ChangedPages),
m_Block(block),
m_ErrorCorrection(volume),
m_Flags(RecordFlags::None),
m_PageCount(0),
m_PageId(-1),
m_PageSize(0),
m_Position(0),
m_Size(0),
m_SkipBlock(m_PageCount),
m_SkipPage(m_PageSize/ErrorCorrection::BLOCK_SIZE),
m_Update(-1),
m_Volume(volume),
m_Written(0)
{
m_PageSize=m_Volume->GetPageSize();
m_Size=m_Volume->GetBlockSize();
m_PageCount=m_Size/m_PageSize;
switch(create)
	{
	case FileCreateMode::CreateAlways:
		{
		Clear();
		break;
		}
	case FileCreateMode::OpenExisting:
		{
		ReadPage(0);
		break;
		}
	default:
		{
		throw NotSupportedException();
		}
	}
}


//================
// Common Private
//================

UINT Record::GetPayload(WORD page_id)
{
WORD meta_size=0;
m_Volume->GetPageSize(&meta_size);
if(meta_size)
	return page_id*m_PageSize;
WORD payload=0;
if(page_id==0)
	payload+=m_SkipBlock.GetSize();
payload+=m_SkipPage.GetSize();
return page_id*m_PageSize+payload;
}

VOID Record::PreparePage(WORD page_id)
{
m_ErrorCorrection.Clear();
m_Page=Page::Create(m_Volume, m_Block, page_id);
m_PageId=page_id;
m_Position=GetPayload(page_id);
m_SkipPage.Clear();
WORD page_pos=m_Position%m_PageSize;
m_SkipPage.SetSkipCount(page_pos/ErrorCorrection::BLOCK_SIZE);
m_Update=m_Position;
}

VOID Record::ReadPage(WORD page_id)
{
m_ErrorCorrection.Clear();
m_Page=m_Volume->ReadPage(m_Block, page_id);
m_PageId=page_id;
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
	m_Position=m_PageId*m_PageSize;
	}
else
	{
	m_SkipPage.SetSkipCount(size/ErrorCorrection::BLOCK_SIZE);
	m_Position=m_PageId*m_PageSize+size;
	}
}

}