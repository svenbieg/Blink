//==========
// Record.h
//==========

// Block with error-correction and skip-bits.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage

#pragma once


//=======
// Using
//=======

#include "Storage/ErrorCorrection.h"
#include "Storage/Volume.h"
#include "Storage/SkipBits.h"


//===========
// Namespace
//===========

namespace Storage {


//========
// Record
//========

class Record: public Object, public Streams::RandomAccessStream
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Record> Create(Volume* Volume, UINT Block)
		{
		return Object::Create<Record>(Volume, Block);
		}

	// Common
	UINT GetPosition()const;
	VOID SkipUpdates();

	// Input-Stream
	SIZE_T Available()override;
	SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	VOID Flush()override;
	SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

private:
	// Flags
	enum class RecordFlags: UINT
		{
		None=0,
		ErrorCorrection=1
		};

	// Con-/Destructors
	Record(Volume* Volume, UINT Block);

	// Common
	VOID ReadPage(WORD Id);
	VOID ReadSkipBits();
	UINT m_Block;
	ErrorCorrection m_ErrorCorrection;
	RecordFlags m_Flags;
	Handle<Page> m_Page;
	WORD m_PageCount;
	WORD m_PageId;
	WORD m_PageSize;
	UINT m_Position;
	UINT m_Size;
	SkipBits m_SkipBlock;
	SkipBits m_SkipPage;
	Handle<Volume> m_Volume;
};

}