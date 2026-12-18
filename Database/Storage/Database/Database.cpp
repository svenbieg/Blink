//==============
// Database.cpp
//==============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Database.h"


//=======
// Using
//=======

#include "Storage/Block.h"


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {


//==========================
// Con-/Destructors Private
//==========================

Database::Database(Volume* volume, FileCreateMode create):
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
}


//================
// Common Private
//================

VOID Database::Initialize()
{
m_Redirection=Redirection::Create(m_Volume, FileCreateMode::CreateAlways);
m_Used+=Redirection::BLOCK_COUNT;
m_Header=Node::Create(this, "Header");
WriteHeader(HEADER_0, m_Header);
WriteHeader(HEADER_1, m_Header);
m_Used+=HEADER_COUNT;
}

Handle<Node> Database::ReadHeader()
{
Handle<Node> header;
for(UINT id=0; id<2; id++)
	{
	try
		{
		header=Node::Create(this, HEADER_0+id);
		}
	catch(InvalidArgumentException)
		{
		continue;
		}
	}
return header;
}

VOID Database::ValidateHeader(Node* header)
{
if(header->m_Id==HEADER_0)
	{
	try
		{
		auto header1=Node::Create(this, HEADER_1);
		if(header1->m_Size!=header->m_Size)
			throw InvalidArgumentException();
		}
	catch(InvalidArgumentException)
		{
		WriteHeader(HEADER_1, header);
		}
	}
else
	{
	WriteHeader(HEADER_0, header);
	}
m_Header=header;
}

VOID Database::WriteHeader(UINT block_id, Entry* entry)
{
m_Volume->Erase(block_id);
auto block=Block::Create(m_Volume, block_id);
entry->WriteToStream(block);
block->Flush();
}

}}