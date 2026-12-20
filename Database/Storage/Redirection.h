//===============
// Redirection.h
//===============

// Bad blocks are redirected on backup-failure.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Redirection

#pragma once


//=======
// Using
//=======

#include "Collections/index.hpp"
#include "Storage/Database/Entry.h"
#include "Storage/Streams/InputStream.h"
#include "Storage/ErrorCorrection.h"
#include "Storage/File.h"


//===========
// Namespace
//===========

namespace Storage {


//=============
// Redirection
//=============

class Redirection: public Object
{
public:
	// Settings
	static const UINT BLOCK_COUNT=4;
	static const UINT REDIR_TYPE=Database::ENTRY_TYPE('RDIR');

	// Using
	using InputStream=Storage::Streams::InputStream;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Redirection> Create(Volume* Volume, FileCreateMode Create=FileCreateMode::OpenExisting)
		{
		return Object::Create<Redirection>(Volume, Create);
		}

private:
	// Con-/Destructors
	Redirection(Volume* Volume, FileCreateMode Create);

	// Common
	SIZE_T ReadFromStream(InputStream* Stream);
	Collections::index<UINT> m_Blocks;
	Volume* m_Volume;
};

}