//=========
// Block.h
//=========

// Smallest erasable unit in flash-memory.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Block

#pragma once


//=======
// Using
//=======

#include "Storage/Volume.h"


//===========
// Namespace
//===========

namespace Storage {


//=======
// Block
//=======

class Block: public Object, public Streams::RandomAccessStream
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Block> Create(Volume* Volume, UINT Id)
		{
		return Object::Create<Block>(Volume, Id);
		}

	// Common
	virtual VOID Erase();
	inline Handle<Page> GetCurrentPage()const { return m_Page; }
	inline WORD GetPageCount()const { return m_PageCount; }
	inline UINT GetPosition()const { return m_Position; }
	inline UINT GetSize()const { return m_Size; }
	VOID Select(UINT Block);

	// Input-Stream
	virtual SIZE_T Available()override;
	virtual SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	virtual VOID Flush()override;
	virtual SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

protected:
	// Con-/Destructors
	Block(Volume* Volume, UINT Id);

	// Common
	UINT m_Id;
	Handle<Page> m_Page;
	WORD m_PageCount;
	WORD m_PageId;
	WORD m_PageSize;
	UINT m_Position;
	UINT m_Size;
	Handle<Volume> m_Volume;
	UINT m_Written;
};

}