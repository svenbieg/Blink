//=====================
// ErrorCorrection.cpp
//=====================

// Checksum computation for variable sized chunks.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Error-Correction

#include "ErrorCorrection.h"


//=======
// Using
//=======

#include "Storage/Page.h"
#include "BitHelper.h"
#include "FlagHelper.h"


//===========
// Namespace
//===========

namespace Storage {


//==========
// Settings
//==========

constexpr WORD EC_PAYLOAD[]		={ 4, 16, 36, 64, 100, 144, 196, 256 };
constexpr WORD EC_SIZE[]		={ 8, 24, 48, 80, 120, 168, 224, 288 };
constexpr BYTE EC_SQUARE[]		={ 2,  4,  6,  8,  10,  12,  14,  16 };

constexpr BYTE EC_BUFFER		=EC_SQUARE[TypeHelper::ArraySize(EC_SQUARE)-1];
constexpr BYTE EC_COUNT			=TypeHelper::ArraySize(EC_SIZE);
constexpr BYTE EC_NONE			=0xFF;


//========
// Common
//========

WORD ErrorCorrection::Available(Page* page)
{
WORD page_pos=page->GetPosition();
WORD available=m_PageSize-page_pos;
if(!FlagHelper::Get(m_Flags, VolumeFlags::ErrorCorrection))
	{
	m_Position=page_pos;
	return available;
	}
if(!m_Available)
	{
	if(available<EC_SIZE[0])
		return PAGE_END;
	auto buf=page->Begin();
	WORD size_bits=0;
	MemoryHelper::Copy(&size_bits, &buf[page_pos], sizeof(WORD));
	BYTE size_id=GetSizeId(size_bits);
	if(size_id==EC_NONE)
		return 0;
	Correct(&buf[page_pos], size_id);
	page->SetPosition(page_pos+sizeof(WORD));
	m_Available=EC_PAYLOAD[size_id]-sizeof(WORD);
	m_Position=page_pos;
	m_Size=EC_SIZE[size_id];
	}
return m_Available;
}

VOID ErrorCorrection::Clear()
{
m_Available=0;
m_Position=0;
m_Size=0;
m_Writable=0;
}

BOOL ErrorCorrection::Flush(Page* page)
{
WORD page_pos=page->GetPosition();
WORD written=page_pos-m_Position;
if(!FlagHelper::Get(m_Flags, VolumeFlags::ErrorCorrection))
	{
	if(!written)
		return false;
	page->Write(written);
	return true;
	}
if(written<=sizeof(WORD))
	return false;
BYTE size_id=MinSizeId(written);
WORD payload=EC_PAYLOAD[size_id];
BYTE square=EC_SQUARE[size_id];
WORD chunk_size=payload+2*square;
auto buf=page->Write(chunk_size);
WORD size_bits=GetSizeBits(size_id);
MemoryHelper::Copy(buf, &size_bits, sizeof(WORD));
auto sum_x=&buf[payload];
auto sum_y=&buf[payload+square];
ChecksumX(sum_x, size_id, buf);
ChecksumY(sum_y, size_id, buf);
m_Position+=EC_SIZE[size_id];
return true;
}

WORD ErrorCorrection::GetPosition()
{
if(m_Available)
	{
	m_Available=0;
	m_Position+=m_Size;
	m_Size=0;
	}
return m_Position;
}

WORD ErrorCorrection::Read(Page* page, VOID* dst, SIZE_T size)
{
WORD available=Available(page);
if(!FlagHelper::Get(m_Flags, VolumeFlags::ErrorCorrection))
	{
	if(!available)
		return PAGE_END;
	WORD copy=TypeHelper::Min(available, size);
	WORD read=page->Read(dst, copy);
	m_Position+=read;
	return read;
	}
if(!available)
	return 0;
if(available==PAGE_END)
	return PAGE_END;
WORD copy=TypeHelper::Min(available, size);
WORD read=(WORD)page->Read(dst, copy);
m_Available-=read;
return read;
}

WORD ErrorCorrection::Write(Page* page, VOID const* src, WORD size)
{
if(!FlagHelper::Get(m_Flags, VolumeFlags::ErrorCorrection))
	{
	WORD page_pos=page->GetPosition();
	WORD available=m_PageSize-page_pos;
	if(!available)
		return PAGE_END;
	WORD copy=TypeHelper::Min(available, size);
	return page->Write(src, copy);
	}
if(!m_Writable)
	{
	WORD page_pos=GetPosition();
	if(Flush(page))
		page_pos=m_Position;
	WORD available=m_PageSize-page_pos;
	if(available<EC_SIZE[0])
		return PAGE_END;
	BYTE size_id=MaxSizeId(available);
	page->SetPosition(page_pos+sizeof(WORD));
	m_Writable=EC_PAYLOAD[size_id]-sizeof(WORD);
	}
WORD copy=TypeHelper::Min(size, m_Writable);
WORD written=(WORD)page->Write(src, copy);
m_Writable-=written;
return written;
}


//==========================
// Con-/Destructors Private
//==========================

ErrorCorrection::ErrorCorrection(Volume* volume):
m_Available(0),
m_Flags(VolumeFlags::None),
m_PageSize(0),
m_Position(0),
m_Size(0),
m_Writable(0)
{
m_Flags=volume->GetFlags();
m_PageSize=volume->GetPageSize();
}


//================
// Common Private
//================

VOID ErrorCorrection::ChecksumX(BYTE* sum_x, WORD size_id, BYTE const* buf)
{
BYTE square=EC_SQUARE[size_id];
WORD pos=0;
for(BYTE y=0; y<square; y++)
	{
	sum_x[y]=0;
	for(BYTE x=0; x<square; x++)
		{
		sum_x[y]+=buf[pos];
		pos++;
		}
	}
}

VOID ErrorCorrection::ChecksumY(BYTE* sum_y, WORD size_id, BYTE const* buf)
{
BYTE square=EC_SQUARE[size_id];
for(BYTE x=0; x<square; x++)
	{
	sum_y[x]=0;
	WORD pos=x;
	for(BYTE y=0; y<square; y++)
		{
		sum_y[x]+=buf[pos];
		pos+=square;
		}
	}
}

VOID ErrorCorrection::Correct(BYTE* buf, WORD size_id)
{
BYTE err_x[EC_BUFFER];
BYTE y=0;
BYTE errc_x=ErrorX(err_x, size_id, buf, &y);
if(errc_x==0)
	return;
BYTE err_y[EC_BUFFER];
BYTE x=0;
BYTE errc_y=ErrorY(err_y, size_id, buf, &x);
if(errc_y==0)
	return;
if(errc_x==1)
	{
	CorrectX(err_y, y, size_id, buf);
	return;
	}
if(errc_y==1)
	{
	CorrectY(err_x, x, size_id, buf);
	return;
	}
if(errc_x==2)
	{
	BYTE square=EC_SQUARE[size_id];
	BYTE square_2=square/2;
	MemoryHelper::Zero(err_x, square_2);
	MemoryHelper::Copy(&err_x[square_2], &err_y[square_2], square_2);
	CorrectX(err_x, y, size_id, buf);
	MemoryHelper::Copy(err_x, err_y, square_2);
	MemoryHelper::Zero(&err_x[square_2], square_2);
	CorrectX(err_x, y+1, size_id, buf);
	return;
	}
throw ChecksumException();
}

VOID ErrorCorrection::CorrectX(BYTE const* err_y, BYTE y, WORD size_id, BYTE* buf)
{
BYTE square=EC_SQUARE[size_id];
WORD pos=y*square;
BYTE chk=0;
for(BYTE x=0; x<square; x++)
	{
	buf[pos]-=err_y[x];
	chk+=buf[pos];
	pos++;
	}
WORD payload=EC_PAYLOAD[size_id];
auto sum_x=&buf[payload];
if(sum_x[y]!=chk)
	throw ChecksumException();
}

VOID ErrorCorrection::CorrectY(BYTE const* err_x, BYTE x, WORD size_id, BYTE* buf)
{
BYTE square=EC_SQUARE[size_id];
WORD pos=x;
BYTE chk=0;
for(BYTE y=0; y<square; y++)
	{
	buf[pos]-=err_x[y];
	chk+=buf[pos];
	pos+=square;
	}
WORD payload=EC_PAYLOAD[size_id];
auto sum_y=&buf[payload+square];
if(sum_y[x]!=chk)
	throw ChecksumException();
}

BYTE ErrorCorrection::ErrorX(BYTE* err_x, WORD size_id, BYTE const* buf, BYTE* y_ptr)
{
BYTE square=EC_SQUARE[size_id];
WORD payload=EC_PAYLOAD[size_id];
auto sum_x=&buf[payload];
BYTE count=0;
WORD pos=0;
for(BYTE y=0; y<square; y++)
	{
	err_x[y]=0;
	for(BYTE x=0; x<square; x++)
		{
		err_x[y]+=buf[pos];
		pos++;
		}
	err_x[y]-=sum_x[y];
	if(err_x[y])
		{
		if(!count)
			*y_ptr=y;
		count++;
		}
	}
return count;
}

BYTE ErrorCorrection::ErrorY(BYTE* err_y, WORD size_id, BYTE const* buf, BYTE* x_ptr)
{
BYTE square=EC_SQUARE[size_id];
WORD payload=EC_PAYLOAD[size_id];
auto sum_y=&buf[payload+square];
BYTE count=0;
for(BYTE x=0; x<square; x++)
	{
	err_y[x]=0;
	WORD pos=x;
	for(BYTE y=0; y<square; y++)
		{
		err_y[x]+=buf[pos];
		pos+=square;
		}
	err_y[x]-=sum_y[x];
	if(err_y[x])
		{
		if(!count)
			*x_ptr=x;
		count++;
		}
	}
return count;
}

WORD ErrorCorrection::GetSizeBits(WORD size_id)
{
WORD bits=0;
bits|=(WORD)(1U<<(size_id+8));
bits|=(WORD)(1U<<size_id);
return bits;
}

BYTE ErrorCorrection::GetSizeId(WORD bits)
{
if(bits==0xFFFF)
	return EC_NONE;
auto buf=(BYTE const*)&bits;
BYTE size_id=0;
if(GetSizeId(buf[0], &size_id))
	return size_id;
if(GetSizeId(buf[1], &size_id))
	return size_id;
throw ChecksumException();
}

BOOL ErrorCorrection::GetSizeId(BYTE bits, BYTE* size_id)
{
if(bits==0xFF)
	{
	*size_id=EC_NONE;
	return true;
	}
UINT lsb=BitHelper::CountTrailingZeros(bits);
UINT mask=1U<<lsb;
if(bits!=mask)
	return false;
*size_id=lsb;
return true;
}

BYTE ErrorCorrection::MaxSizeId(WORD available)
{
for(BYTE pos=0; pos<EC_COUNT; pos++)
	{
	BYTE size_id=EC_COUNT-pos-1;
	if(EC_SIZE[size_id]<=available)
		return size_id;
	}
throw OutOfRangeException();
}

BYTE ErrorCorrection::MinSizeId(WORD payload)
{
for(BYTE size_id=0; size_id<EC_COUNT; size_id++)
	{
	if(EC_PAYLOAD[size_id]>=payload)
		return size_id;
	}
throw OutOfRangeException();
}

}