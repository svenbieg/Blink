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
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Record;

	// Common
	VOID Clear();
	WORD GetSize()const;
	WORD GetSize(Page* Page)const;
	WORD ReadFromPage(Page* Page, WORD* MetaData);
	WORD WriteToStream(OutputStream* Stream)const;

protected:
	// Con-/Destructors
	SkipBits(WORD BitsCount);

	// Common
	WORD m_BitsCount;
	WORD m_SkipCount;

private:
	// Common
	static UINT GetBits(WORD Position, WORD Skip);
};

}