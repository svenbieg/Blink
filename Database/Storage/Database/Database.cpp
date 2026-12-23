//==============
// Database.cpp
//==============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Database.h"


//=======
// Using
//=======

#include "Storage/Record.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//==========
// Settings
//==========

const UINT HEADER_0=Redirection::BLOCK_COUNT;
const UINT HEADER_1=HEADER_0+1;
const UINT HEADER_COUNT=2;


//==========================
// Con-/Destructors Private
//==========================

Database::Database(Volume* volume, FileCreateMode create):
m_BlockMap(this),
m_MapFree(0),
m_Used(0),
m_Volume(volume)
{
auto header=ReadHeader();
switch(create)
	{
	case FileCreateMode::CreateNew:
		{
		if(header)
			throw AlreadyExistsException();
		break;
		}
	case FileCreateMode::OpenExisting:
		{
		if(!header)
			throw NotFoundException();
		break;
		}
	default:
		{
		break;
		}
	}
switch(create)
	{
	case FileCreateMode::CreateNew:
	case FileCreateMode::CreateAlways:
		{
		Initialize();
		break;
		}
	case FileCreateMode::OpenAlways:
		{
		if(!header)
			{
			Initialize();
			break;
			}
		ValidateHeader(header);
		break;
		}
	case FileCreateMode::OpenExisting:
		{
		ValidateHeader(header);
		break;
		}
	}
if(!m_Redirection)
	m_Redirection=Redirection::Create(m_Volume);
m_Header->GetAttribute("MapFree", &m_MapFree);
m_Header->GetAttribute("Used", &m_Used);
}


//================
// Common Private
//================

VOID Database::Initialize()
{
m_Redirection=Redirection::Create(m_Volume, FileCreateMode::CreateAlways);
m_Used=Redirection::BLOCK_COUNT;
m_Header=Node::Create(this, "Header");
WriteHeader(HEADER_0, m_Header);
WriteHeader(HEADER_1, m_Header);
m_Used+=HEADER_COUNT;
}

Handle<Node> Database::ReadHeader()
{
Handle<Node> header;
for(UINT id=0; id<HEADER_COUNT; id++)
	{
	try
		{
		header=Node::Create(this, HEADER_0+id);
		}
	catch(InvalidArgumentException)
		{
		continue;
		}
	break;
	}
return header;
}

VOID Database::ValidateHeader(Node* header)
{
UINT size=header->GetSize();
if(header->m_Id==HEADER_0)
	{
	try
		{
		auto header1=Node::Create(this, HEADER_1);
		UINT size1=header1->GetSize();
		if(size!=size1)
			throw InvalidArgumentException();
		}
	catch(InvalidArgumentException)
		{
		WriteHeader(HEADER_1, header);
		WriteHeader(HEADER_0, header);
		}
	}
else
	{
	WriteHeader(HEADER_0, header);
	WriteHeader(HEADER_1, header);
	}
m_Header=header;
}

VOID Database::WriteHeader(UINT block_id, Node* header)
{
auto record=Record::Create(m_Volume, block_id, RecordCreateMode::CreateAlways);
header->WriteToStream(record);
record->Flush();
}

}