//==============
// SkipBits.cpp
//==============

// Skipping pages and chunks out of date.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Skip-Bits

#include "SkipBits.h"


//=======
// Using
//=======

#include "BitHelper.h"


//===========
// Namespace
//===========

namespace Storage {


//========
// Common
//========

VOID SkipBits::Clear()
{
m_SkipCount=0;
}

WORD SkipBits::GetSize()const
{
return m_BitsCount/8;
}

WORD SkipBits::GetSize(Page* page)const
{
WORD meta_size=0;
page->MetaData(&meta_size);
if(meta_size)
	return 0;
return m_BitsCount/8;
}

WORD SkipBits::ReadFromPage(Page* page, WORD* meta_pos)
{
WORD page_pos=page->GetPosition();
BYTE* buf=page->Begin();
WORD buf_pos=page_pos;
WORD buf_size=page->GetSize();
WORD meta_size=0;
BYTE* meta=page->MetaData(&meta_size);
if(meta)
	{
	buf=meta;
	buf_pos=*meta_pos;
	buf_size=meta_size;
	}
WORD size=m_BitsCount/8;
assert(buf_pos+size<=buf_size);
m_SkipCount=0;
WORD count=size/sizeof(UINT);
for(UINT u=0; u<count; u++)
	{
	UINT bits=0;
	MemoryHelper::Copy(&bits, &buf[buf_pos], sizeof(UINT));
	UINT skip=BitHelper::CountTrailingZeros(bits);
	if(!skip)
		break;
	m_SkipCount+=skip;
	buf_pos+=sizeof(UINT);
	}
if(meta)
	{
	*meta_pos+=size;
	}
else
	{
	page->SetPosition(page_pos+size);
	}
return size;
}

WORD SkipBits::WriteToStream(OutputStream* stream)const
{
WORD size=m_BitsCount/8;
if(!stream)
	return size;
WORD count=size/sizeof(UINT);
for(WORD u=0; u<count; u++)
	{
	UINT bits=GetBits(u*32, m_SkipCount);
	stream->Write(&bits, sizeof(UINT));
	}
return size;
}


//============================
// Con-/Destructors Protected
//============================

SkipBits::SkipBits(WORD bits_count):
m_BitsCount(bits_count),
m_SkipCount(0)
{}


//================
// Common Private
//================

UINT SkipBits::GetBits(WORD pos, WORD skip)
{
if(pos>=skip)
	return -1;
UINT bits=-1;
UINT shift=TypeHelper::Min(skip-pos, 32);
bits>>=shift;
bits<<=shift;
return bits;
}

}