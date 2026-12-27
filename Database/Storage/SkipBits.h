//============
// SkipBits.h
//============

// Skipping pages and chunks out of date.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Skip-Bits

#pragma once


//=======
// Using
//=======

#include "Storage/Page.h"


//===========
// Namespace
//===========

namespace Storage {


//======================
// Forward-Declarations
//======================

class Record;


//===========
// Skip-Bits
//===========

class SkipBits
{
public:
	// Using
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Record;

	// Common
	VOID Clear();
	WORD GetSize()const;
	WORD ReadFromPage(Page* Page);
	BOOL SetSkipCount(WORD Count);
	WORD WriteToPage(Page* Page);

protected:
	// Con-/Destructors
	SkipBits(WORD BitCount, WORD SkipCount=0);

	// Common
	WORD m_BitCount;
	WORD m_SkipCount;
	WORD m_SkipOld;

private:
	// Common
	static UINT GetBits(WORD Position, WORD Skip);
};

}