//===================
// ErrorCorrection.h
//===================

// Checksum computation for variable sized blocks.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Error-Correction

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


//==================
// Error-Correction
//==================

class ErrorCorrection
{
public:
	// Settings
	static const UINT BLOCK_SIZE=8;
	static const WORD PAGE_END=0xFFFF;

	// Friends
	friend Record;

	// Common
	WORD Available(Page* Page);
	VOID Clear();
	VOID Flush(Page* Page);
	WORD Writable(Page* Page);

protected:
	// Con-/Destructors
	ErrorCorrection();

private:
	// Common
	VOID ChecksumX(BYTE* Checksum, WORD SizeId, BYTE const* Buffer);
	VOID ChecksumY(BYTE* Checksum, WORD SizeId, BYTE const* Buffer);
	VOID Correct(BYTE* Buffer, WORD SizeId);
	VOID CorrectX(BYTE const* ErrorY, BYTE Y, WORD SizeId, BYTE* Buffer);
	VOID CorrectY(BYTE const* ErrorX, BYTE X, WORD SizeId, BYTE* Buffer);
	BYTE ErrorX(BYTE* Error, WORD SizeId, BYTE const* Buffer, BYTE* Y);
	BYTE ErrorY(BYTE* Error, WORD SizeId, BYTE const* Buffer, BYTE* X);
	WORD GetSizeBits(WORD SizeId);
	BYTE GetSizeId(WORD Bits);
	BOOL GetSizeId(BYTE Bits, BYTE* SizeId);
	BYTE MaxSizeId(WORD Available);
	BYTE MinSizeId(WORD Payload);
	WORD m_Position;
	WORD m_Size;
};

}