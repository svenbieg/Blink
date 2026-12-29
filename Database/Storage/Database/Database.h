//============
// Database.h
//============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Concurrency/WriteLock.h"
#include "Storage/Database/Internal/Header.h"
#include "Storage/Database/Editor.h"
#include "Storage/Database/Node.h"
#include "Storage/File.h"
#include "Storage/Redirection.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//==========
// Database
//==========

class Database: public Object
{
public:
	// Using
	using BlockMap=Internal::BlockMap;
	using Header=Internal::Header;
	using Mutex=Concurrency::Mutex;

	// Friends
	friend BlockMap;
	friend Editor;
	friend Entry;
	friend Header;
	friend Object;

	// Con-/Destructors
	static inline Handle<Database> Create(Volume* Volume, FileCreateMode Create=FileCreateMode::OpenExisting)
		{
		return Object::Create<Database>(Volume, Create);
		}

	// Common
	inline Handle<Editor> Edit() { return Editor::Create(this); }

private:
	// Con-/Destructors
	Database(Volume* Volume, FileCreateMode Create);

	// Common
	Handle<Header> m_Header;
	Handle<BlockMap> m_MapFree;
	Mutex m_Mutex;
	Handle<Redirection> m_Redirection;
	UINT m_Used;
	Handle<Volume> m_Volume;
};

}