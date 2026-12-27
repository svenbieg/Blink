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

#include "Collections/map.hpp"
#include "Storage/ErrorCorrection.h"
#include "Storage/File.h"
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
	// Settings
	static const SIZE_T RECORD_END=-1;

	// Using
	using PageMap=Collections::map<WORD, Handle<Page>>;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Record> Create(Volume* Volume, UINT Block, FileCreateMode Create=FileCreateMode::OpenExisting)
		{
		return Object::Create<Record>(Volume, Block, Create);
		}

	// Common
	VOID Begin();
	VOID Clear();
	UINT GetPosition();
	BOOL IsEmpty();
	BOOL SkipUpdates();

	// Input-Stream
	SIZE_T Available()override;
	SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	VOID Flush()override;
	SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

private:
	// Con-/Destructors
	Record(Volume* Volume, UINT Block, FileCreateMode Create);

	// Common
	VOID PreparePage(WORD Id);
	VOID ReadPage(WORD Id);
	VOID ReadSkipBits();
	UINT m_Begin;
	UINT m_Block;
	PageMap m_ChangedPages;
	ErrorCorrection m_ErrorCorrection;
	Handle<Page> m_Page;
	WORD m_PageCount;
	WORD m_PageId;
	WORD m_PageSize;
	UINT m_Position;
	UINT m_Size;
	SkipBits m_SkipBlock;
	SkipBits m_SkipPage;
	UINT m_Update;
	Handle<Volume> m_Volume;
};

}