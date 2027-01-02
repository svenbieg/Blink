//==================
// BackupUpdate.cpp
//==================

// Updates for the database backup.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "BackupUpdate.h"


//=======
// Using
//=======

#include "Storage/Database/Internal/Backup/Backup.h"
#include "Storage/Encoding/Dwarf.h"
#include "Storage/Buffer.h"

using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Backup {


//========
// Update
//========

BackupUpdate::BackupUpdate(Backup* backup):
Update(backup),
m_Backup(backup)
{}

SIZE_T BackupUpdate::ReadFromStream(Backup* backup, InputStream* stream)
{
SIZE_T size=0;
UpdateType type=UpdateType::None;
while(stream->Available())
	{
	size+=stream->Read(&type, sizeof(UpdateType));
	if(type==UpdateType::None)
		break;
	size+=ReadUpdate(backup, stream, BackupUpdateType(type));
	}
return size;
}

SIZE_T BackupUpdate::ReadUpdate(Backup* backup, InputStream* stream, BackupUpdateType type)
{
switch(type)
	{
	case BackupUpdateType::Page:
		{
		auto update=Object::Create<BackupUpdatePage>(backup);
		SIZE_T size=update->ReadFromStream(stream);
		AppendUpdate(backup, update);
		return size;
		}
	default:
		{
		return Update::ReadUpdate(backup, stream, UpdateType(type));
		}
	}
}


//=======
// Block
//=======

BackupUpdateBlock::BackupUpdateBlock(Backup* backup):
BackupUpdate(backup)
{}

BackupUpdateBlock::BackupUpdateBlock(Backup* backup, Entry* entry):
BackupUpdate(backup),
ChangedEntry(entry)
{}

VOID BackupUpdateBlock::Create(Backup* backup, Entry* entry)
{
auto update=Object::Create<BackupUpdateBlock>(backup, entry);
AppendUpdate(backup, update);
}

SIZE_T BackupUpdateBlock::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT block_id=0;
WORD buf_size=0;
size+=Dwarf::Read(stream, &block_id);
size+=Dwarf::Read(stream, &buf_size);
auto volume=m_Backup->GetVolume();
ChangedPage=Page::Create(volume, block_id, 0);
auto buf=ChangedPage->Write(0, buf_size);
size+=stream->Read(buf, buf_size);
return size;
}

SIZE_T BackupUpdateBlock::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, Type);
UINT block_id=ChangedEntry->GetId();
WORD buf_size=ChangedEntry->WriteToStream(nullptr);
size+=Dwarf::Write(stream, block_id);
size+=Dwarf::Write(stream, buf_size);
size+=ChangedEntry->WriteToStream(stream);
return size;
}


//======
// Page
//======

BackupUpdatePage::BackupUpdatePage(Backup* backup):
BackupUpdate(backup)
{}

BackupUpdatePage::BackupUpdatePage(Backup* backup, Handle<Page> const& page):
BackupUpdate(backup),
ChangedPage(page)
{}

VOID BackupUpdatePage::Create(Backup* backup, Handle<Page> const& page)
{
auto update=Object::Create<BackupUpdatePage>(backup, page);
AppendUpdate(backup, update);
}

SIZE_T BackupUpdatePage::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
UINT block_id=0;
WORD page_id=0;
size+=Dwarf::Read(stream, &block_id);
size+=Dwarf::Read(stream, &page_id);
auto volume=m_Backup->GetVolume();
ChangedPage=Page::Create(volume, block_id, page_id);
while(1)
	{
	WORD buf_size=0;
	size+=Dwarf::Read(stream, &buf_size);
	if(!buf_size)
		break;
	WORD buf_pos=0;
	size+=Dwarf::Read(stream, &buf_pos);
	auto buf=ChangedPage->Write(buf_pos, buf_size);
	size+=stream->Read(buf, buf_size);
	}
return size;
}

SIZE_T BackupUpdatePage::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
size+=OutputStream::Write(stream, Type);
UINT block_id=ChangedPage->GetBlockId();
WORD page_id=ChangedPage->GetId();
size+=Dwarf::Write(stream, block_id);
size+=Dwarf::Write(stream, page_id);
WORD buf_pos=0;
WORD buf_size=0;
while(1)
	{
	auto buf=ChangedPage->NextChange(&buf_pos, &buf_size);
	if(!buf)
		break;
	size+=Dwarf::Write(stream, buf_size);
	size+=Dwarf::Write(stream, buf_pos);
	size+=OutputStream::Write(stream, buf, buf_size);
	}
size+=Dwarf::Write(stream, WORD(0));
return size;
}

}