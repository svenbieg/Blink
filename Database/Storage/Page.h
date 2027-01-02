//========
// Page.h
//========

// Smallest accessible unit in flash-memory.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Page

#pragma once


//=======
// Using
//=======

#include "Collections/map.hpp"
#include "Storage/Streams/RandomAccessStream.h"
#include "Handle.h"


//===========
// Namespace
//===========

namespace Storage {


//======================
// Forward-Declarations
//======================

class Volume;


//======
// Page
//======

class Page: public Object, public Streams::RandomAccessStream
{
public:
	// Using
	using ChangesMap=Collections::map<WORD, WORD>;

	// Friends
	friend Object;

	// Con-/Destructors
	static Handle<Page> Create(Volume* Volume, UINT Block, WORD Page);

	// Common
	inline BYTE* Begin()const { return m_Buffer; }
	inline UINT GetBlockId()const { return m_BlockId; }
	inline WORD GetId()const { return m_Id; }
	inline WORD GetPosition()const { return m_Position; }
	inline WORD GetSize()const { return m_Size; }
	BYTE const* NextChange(WORD* Position, WORD* Size);
	BYTE const* Read(WORD Size);
	VOID SetPosition(WORD Position);
	BYTE* Write(WORD Size);
	BYTE* Write(WORD Position, WORD Size);

	// Input-Stream
	virtual SIZE_T Available()override;
	virtual SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	virtual VOID Flush()override;
	virtual SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

protected:
	// Con-/Destructors
	Page(BYTE* Buffer, SIZE_T Size, Volume* Volume, UINT Block, WORD Page);

	// Common
	VOID AddChange(WORD Position, WORD Size);
	UINT m_BlockId;
	BYTE* m_Buffer;
	WORD m_Change;
	ChangesMap m_Changes;
	WORD m_Id;
	WORD m_Position;
	WORD m_Size;
	WORD m_TotalSize;
	Handle<Volume> m_Volume;
};

}