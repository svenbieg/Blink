//================
// BackupUpdate.h
//================

// Updates for the database backup.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Update.h"
#include "Storage/Page.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database::Internal::Backup
{
class Backup;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Backup {


//======
// Type
//======

enum class BackupUpdateType: BYTE
{
Block=BYTE(UpdateType::COUNT),
Page
};


//========
// Update
//========

class BackupUpdate: public Update
{
public:
	// Using
	using Backup=Storage::Database::Internal::Backup::Backup;

	// Friends
	friend Backup;

protected:
	// Con-/Destructors
	BackupUpdate(Backup* Backup);

	// Common
	static SIZE_T ReadFromStream(Backup* Backup, InputStream* Stream);
	static SIZE_T ReadUpdate(Backup* Backup, InputStream* Stream, BackupUpdateType Id);
	Backup* m_Backup;
};


//=======
// Block
//=======

class BackupUpdateBlock: public BackupUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Backup* Backup, Entry* Entry);

	// Common
	Handle<Page> ChangedPage;
	Handle<Entry> ChangedEntry;
	static const BYTE Type=BYTE(BackupUpdateType::Block);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	BackupUpdateBlock(Backup* Backup);
	BackupUpdateBlock(Backup* Backup, Entry* Entry);
};


//======
// Page
//======

class BackupUpdatePage: public BackupUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Backup* Backup, Handle<Page> const& Page);

	// Common
	Handle<Page> ChangedPage;
	static const BYTE Type=BYTE(BackupUpdateType::Page);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	BackupUpdatePage(Backup* Backup);
	BackupUpdatePage(Backup* Backup, Handle<Page> const& Page);
};

}