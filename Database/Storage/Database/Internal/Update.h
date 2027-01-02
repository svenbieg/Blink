//==========
// Update.h
//==========

// Base-class for entry-updates.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Entry

#pragma once


//=======
// Using
//=======

#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"
#include "Handle.h"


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

enum class UpdateType: BYTE
{
None=0,
ParentSet,
COUNT
};


//========
// Update
//========

class Update: public Object
{
public:
	// Using
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Entry;

	// Con-/Destructors
	virtual ~Update()=default;

	// Common
	virtual SIZE_T ReadFromStream(InputStream* Stream)=0;
	virtual SIZE_T WriteToStream(OutputStream* Stream)=0;

protected:
	// Con-/Destructors
	Update(Entry* Entry);

	// Common
	static VOID AppendUpdate(Entry* Entry, Update* Update);
	static VOID ClearUpdates(Entry* Entry);
	static Handle<Update> GetUpdate(Entry* Entry);
	static Handle<Update> NextUpdate(Entry* Entry, Update* Update);
	static SIZE_T ReadUpdate(Entry* Entry, InputStream* Stream, UpdateType Type);
	static Handle<Update> RemoveUpdate(Entry* Entry, Update* Update);
	static SIZE_T WriteToStream(Entry* Entry, OutputStream* Stream);
	Entry* m_Entry;
	Handle<Update> m_Next;
};


//============
// Parent Set
//============

class UpdateParentSet: public Update
{
public:
	// Friends
	friend Entry;
	friend Object;
	friend Update;

	// Common
	UINT Parent;
	static const BYTE Type=BYTE(UpdateType::ParentSet);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	UpdateParentSet(Entry* Entry, UINT Parent=0);
	static VOID Create(Entry* Entry, UINT Parent);
};

}