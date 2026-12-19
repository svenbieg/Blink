//===============
// EntryUpdate.h
//===============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#pragma once


//=======
// Using
//=======

#include "Collections/ForwardList.h"
#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Entry;
}

namespace Storage::Database::Updates
{
class EntryUpdateList;
}


//===========
// Namespace
//===========

namespace Storage::Database::Updates {


//=========
// Updates
//=========

enum class EntryUpdateId: BYTE
{
None=0,
ParentSet,
COUNT
};


//========
// Update
//========

class EntryUpdate
{
public:
	// Using
	using Entry=Storage::Database::Entry;
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Entry;

	// Con-/Destructors
	virtual ~EntryUpdate()=default;

	// Common
	EntryUpdate* Next;
	virtual SIZE_T ReadFromStream(InputStream* Stream)=0;
	virtual SIZE_T WriteToStream(OutputStream* Stream)=0;

protected:
	// Con-/Destructors
	EntryUpdate(Entry* Entry);

	// Common
	VOID AppendUpdate(EntryUpdate* Update);
	EntryUpdate* DeleteUpdate(EntryUpdate* Update);
	EntryUpdate* GetUpdate();
	EntryUpdate* NextUpdate(EntryUpdate* Update);
	static SIZE_T ReadUpdate(Entry* Entry, InputStream* Stream, EntryUpdateId Id);
	static SIZE_T WriteToStream(Entry* Entry, OutputStream* Stream);
	Entry* m_Entry;
};


//======
// List
//======

class EntryUpdateList: public FORWARD_LIST(EntryUpdate, Next) {};


//============
// Parent Set
//============

class EntryUpdateParentSet: public EntryUpdate
{
public:
	// Con-/Destructors
	EntryUpdateParentSet(Entry* Entry);
	EntryUpdateParentSet(Entry* Entry, UINT Parent);

	// Common
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	UINT m_Parent;
};

}