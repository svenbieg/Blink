//============
// Backup.cpp
//============

#include "Backup.h"


//=======
// Using
//=======

#include "Storage/Database/Database.h"
#include "RandomHelper.h"

using namespace Concurrency;


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Backup {


//========
// Common
//========

VOID Backup::Append(Entry* entry)
{
WriteLock lock(m_Mutex);
auto record=entry->UpdateRecord();
if(record)
	{
	for(auto page: record->ChangedPages)
		BackupUpdatePage::Create(this, page);
	}
else
	{
	BackupUpdateBlock::Create(this, entry);
	}
}

VOID Backup::Restore()
{
WriteLock lock(m_Mutex);
for(auto update: m_Updates)
	{
	auto update_block=update.As<BackupUpdateBlock>();
	if(update_block)
		{
		auto page=update_block->ChangedPage;
		UINT block_id=page->GetBlockId();
		m_Volume->Erase(block_id);
		page->Flush();
		}
	auto update_page=update.As<BackupUpdatePage>();
	if(update_page)
		{
		auto page=update_page->ChangedPage;
		page->Flush();
		}
	}
m_Updates.Clear();
auto header=m_Database->m_Header;
header->Backup(0);
header->Flush();
}


//=======
// Entry
//=======

SIZE_T Backup::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Entry::ReadFromStream(stream);
return size;
}

SIZE_T Backup::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::WriteToStream(stream);
size+=BackupUpdate::WriteToStream(this, stream);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Backup::Backup(Database* database, UINT id):
Entry(database, id, BACKUP_TYPE)
{
Reset();
}

Backup::Backup(Editor* editor):
Entry(editor->m_Database, 0, BACKUP_TYPE)
{
m_Id=editor->m_Used;
UINT64 vol_size=m_Volume->GetSize();
if(vol_size)
	{
	UINT block_size=m_Volume->GetBlockSize();
	UINT block_count=vol_size/block_size;
	m_Id=RandomHelper::GetValue(m_Id, block_count-1);
	}
}


//==================
// Common Protected
//==================

VOID Backup::Flush()
{
Entry::Flush();
m_Updates.Clear();
}

VOID Backup::Reset()
{
WriteLock lock(m_Mutex);
m_Updates.Clear();
if(m_Record)
	{
	m_Record->Reset();
	ReadFromStream(m_Record);
	m_Record->SkipUpdates();
	BackupUpdate::ReadFromStream(this, m_Record);
	}
}

}