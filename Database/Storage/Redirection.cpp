//=================
// Redirection.cpp
//=================

// Bad blocks are redirected on backup-failure.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database/wiki/Storage#Redirection

#include "Redirection.h"


//=======
// Using
//=======

#include "Storage/Block.h"

using namespace Storage::Database;


//===========
// Namespace
//===========

namespace Storage {


//==========================
// Con-/Destructors Private
//==========================

Redirection::Redirection(Volume* volume, FileCreateMode create):
m_Volume(volume)
{
switch(create)
	{
	case FileCreateMode::OpenExisting:
		{
		auto block=Block::Create(volume, 0);
		ReadFromStream(block);
		break;
		}
	case FileCreateMode::CreateAlways:
		{
		volume->Erase(0);
		break;
		}
	default:
		throw InvalidArgumentException();
	}
}


//==================
// Common Protected
//==================

SIZE_T Redirection::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
while(stream->Available())
	{
	UINT type=0;
	size+=stream->Read(&type, sizeof(UINT));
	if(type==ENTRY_TYPE_NONE)
		break;
	if(type!=REDIR_TYPE)
		continue;
	UINT block[2];
	size+=stream->Read(&block[0], sizeof(UINT));
	size+=stream->Read(&block[1], sizeof(UINT));
	if(block[0]!=~block[1])
		continue;
	if(m_Blocks.remove(block[0]))
		continue;
	m_Blocks.add(block[0]);
	}
return size;
}

}