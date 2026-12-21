//===============
// EntryUpdate.h
//===============

// Updates for database entries.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#pragma once


//=======
// Using
//=======

#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Entry;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//======
// Type
//======

enum class EntryUpdateType: UINT
{
None,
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
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Entry;

	// Con-/Destructors
	virtual ~EntryUpdate()=default;

	// Common
	virtual SIZE_T ReadFromStream(InputStream* Stream)=0;
	virtual SIZE_T WriteToStream(OutputStream* Stream)=0;

protected:
	// Con-/Destructors
	EntryUpdate(Entry* Entry);

	// Common
	static VOID AppendUpdate(Entry* Entry, EntryUpdate* Update);
	static VOID ClearUpdates(Entry* Entry);
	static EntryUpdate* DeleteUpdate(Entry* Entry, EntryUpdate* Update);
	static EntryUpdate* GetUpdate(Entry* Entry);
	static EntryUpdate* NextUpdate(Entry* Entry, EntryUpdate* Update);
	static SIZE_T ReadUpdate(Entry* Entry, InputStream* Stream, EntryUpdateType Type);
	static SIZE_T WriteToStream(Entry* Entry, OutputStream* Stream);
	Entry* m_Entry;
	EntryUpdate* m_Next;
};


//============
// Parent Set
//============

class EntryUpdateParentSet: public EntryUpdate
{
public:
	// Friends
	friend Entry;
	friend EntryUpdate;

	// Common
	UINT Parent;
	static const UINT Type=UINT(EntryUpdateType::ParentSet);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	EntryUpdateParentSet(Entry* Entry, UINT Parent=0);
	static VOID Create(Entry* Entry, UINT Parent);
};

}