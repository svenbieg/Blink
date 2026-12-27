//===================
// ErrorCorrection.h
//===================

// Checksum computation for variable sized chunks.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Error-Correction

#pragma once


//=======
// Using
//=======

#include "Storage/Volume.h"


//===========
// Namespace
//===========

namespace Storage {


//======================
// Forward-Declarations
//======================

class Backup;
class Record;


//==================
// Error-Correction
//==================

class ErrorCorrection
{
public:
	// Settings
	static const UINT BLOCK_SIZE=8;
	static const WORD PAGE_END=-1;

	// Friends
	friend Backup;
	friend Record;

	// Common
	WORD Available(Page* Page);
	VOID Clear();
	BOOL Flush(Page* Page);
	WORD GetPosition();
	WORD Read(Page* Page, VOID* Buffer, SIZE_T Size);
	WORD Write(Page* Page, VOID const* Buffer, WORD Size);

private:
	// Con-/Destructors
	ErrorCorrection(Volume* Volume);

	// Common
	static VOID ChecksumX(BYTE* Checksum, WORD SizeId, BYTE const* Buffer);
	static VOID ChecksumY(BYTE* Checksum, WORD SizeId, BYTE const* Buffer);
	static VOID Correct(BYTE* Buffer, WORD SizeId);
	static VOID CorrectX(BYTE const* ErrorY, BYTE Y, WORD SizeId, BYTE* Buffer);
	static VOID CorrectY(BYTE const* ErrorX, BYTE X, WORD SizeId, BYTE* Buffer);
	static BYTE ErrorX(BYTE* Error, WORD SizeId, BYTE const* Buffer, BYTE* Y);
	static BYTE ErrorY(BYTE* Error, WORD SizeId, BYTE const* Buffer, BYTE* X);
	static WORD GetSizeBits(WORD SizeId);
	static BYTE GetSizeId(WORD Bits);
	static BOOL GetSizeId(BYTE Bits, BYTE* SizeId);
	static BYTE MaxSizeId(WORD Available);
	static BYTE MinSizeId(WORD Payload);
	WORD m_Available;
	VolumeFlags m_Flags;
	WORD m_PageSize;
	WORD m_Position;
	WORD m_Size;
	WORD m_Writable;
};

}