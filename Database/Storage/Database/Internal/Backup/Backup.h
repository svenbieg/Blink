//==========
// Backup.h
//==========

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Backup/BackupUpdate.h"
#include "Storage/Database/Entry.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Backup {



//========
// Backup
//========

class Backup: public Entry
{
public:
	// Settings
	static const UINT BACKUP_TYPE=ENTRY_TYPE('BKUP');

	// Friends
	friend BackupUpdate;
	friend Editor;
	friend Object;

	// Con-/Destructors
	static inline Handle<Backup> Create(Database* Database, UINT Id)
		{
		return Object::Create<Backup>(Database, Id);
		}
	static inline Handle<Backup> Create(Editor* Editor)
		{
		return Object::Create<Backup>(Editor);
		}

	// Common
	VOID Append(Entry* Entry);
	inline Volume* GetVolume()const { return m_Volume; }
	VOID Restore();

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

protected:
	// Con-/Destructors
	Backup(Database* Database, UINT Id);
	Backup(Editor* Editor);

	// Common
	VOID Flush()override;
	VOID Reset()override;
};

}