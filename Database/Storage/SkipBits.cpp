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
return m_BitCount/8;
}

WORD SkipBits::ReadFromPage(Page* page)
{
WORD size=m_BitCount/8;
auto buf=(UINT const*)page->Read(size);
WORD count=size/sizeof(UINT);
m_SkipCount=0;
for(UINT u=0; u<count; u++)
	{
	UINT skip=BitHelper::CountTrailingZeros(buf[u]);
	if(!skip)
		break;
	m_SkipCount+=skip;
	}
m_SkipOld=m_SkipCount;
return size;
}

BOOL SkipBits::SetSkipCount(WORD count)
{
assert(count<=m_BitCount);
if(m_SkipCount==count)
	return false;
m_SkipCount=count;
return true;
}

WORD SkipBits::WriteToPage(Page* page)
{
WORD size=m_BitCount/8;
WORD page_pos=page->GetPosition();
auto page_buf=page->Begin();
auto buf=(UINT*)&page_buf[page_pos];
WORD count=size/sizeof(UINT);
WORD start=m_SkipOld/32;
WORD pos=start;
for(; pos<count; pos++)
	{
	UINT bits=GetBits(pos*32, m_SkipCount);
	if(bits==UINT_MAX)
		break;
	buf[pos]=bits;
	}
start*=sizeof(UINT);
pos*=sizeof(UINT);
page_pos+=start;
page->Write(page_pos, pos-start);
m_SkipOld=m_SkipCount;
return size;
}


//============================
// Con-/Destructors Protected
//============================

SkipBits::SkipBits(WORD bit_count, WORD skip_count):
m_BitCount(bit_count),
m_SkipCount(skip_count),
m_SkipOld(0)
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