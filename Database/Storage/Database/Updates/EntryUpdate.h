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
	VOID AppendUpdate(EntryUpdate* Update);
	EntryUpdate* DeleteUpdate(EntryUpdate* Update);
	EntryUpdate* GetUpdate();
	EntryUpdate* NextUpdate(EntryUpdate* Update);
	static SIZE_T ReadUpdate(Entry* Entry, InputStream* Stream, EntryUpdateId Id);
	template <class entry_t, class update_t, class id_t> static SIZE_T ReadUpdates(entry_t* Entry, InputStream* Stream)
		{
		SIZE_T size=0;
		auto id=id_t::None;
		while(Stream->Available())
			{
			size+=Stream->Read(&id, sizeof(id_t));
			if(id==id_t::None)
				break;
			size+=update_t::ReadUpdate(Entry, Stream, id);
			}
		return size;
		}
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
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	EntryUpdateParentSet(Entry* Entry);
	EntryUpdateParentSet(Entry* Entry, UINT Parent);

	// Common
	UINT m_Parent;
};

}