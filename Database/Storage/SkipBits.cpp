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

WORD SkipBits::ReadFromStream(InputStream* stream)
{
WORD size=m_BitCount/8;
WORD count=size/sizeof(UINT);
m_SkipCount=0;
for(UINT u=0; u<count; u++)
	{
	UINT bits=0;
	stream->Read(&bits, sizeof(UINT));
	UINT skip=BitHelper::CountTrailingZeros(bits);
	if(!skip)
		break;
	m_SkipCount+=skip;
	}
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

WORD SkipBits::WriteToStream(OutputStream* stream)const
{
WORD size=m_BitCount/8;
WORD count=size/sizeof(UINT);
for(WORD u=0; u<count; u++)
	{
	UINT bits=GetBits(u*32, m_SkipCount);
	if(bits==-1)
		break;
	OutputStream::Write(stream, &bits, sizeof(UINT));
	}
return size;
}


//============================
// Con-/Destructors Protected
//============================

SkipBits::SkipBits(WORD bit_count, WORD skip_count):
m_BitCount(bit_count),
m_SkipCount(skip_count)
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