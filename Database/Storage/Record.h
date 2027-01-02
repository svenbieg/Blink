//==========
// Record.h
//==========

// Block with error-correction and skip-bits.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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
	static const SIZE_T PAGE_END=-1;
	static const SIZE_T RECORD_END=-2;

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
	VOID BeginUpdate();
	VOID Clear();
	PageMap const& ChangedPages;
	inline UINT GetPosition()const { return m_Position; }
	VOID Reset();
	VOID SkipUpdates();
	VOID UpdateSkipBits();

	// Input-Stream
	SIZE_T Available()override;
	SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	VOID Flush()override;
	SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

private:
	// Flags
	enum class RecordFlags
		{
		None=0,
		Span=1
		};

	// Con-/Destructors
	Record(Volume* Volume, UINT Block, FileCreateMode Create);

	// Common
	UINT GetPayload(WORD Page);
	VOID PreparePage(WORD Id);
	VOID ReadPage(WORD Id);
	VOID ReadSkipBits();
	UINT m_Block;
	PageMap m_ChangedPages;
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
	UINT m_Update;
	Handle<Volume> m_Volume;
	UINT m_Written;
};

}