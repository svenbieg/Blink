//==============
// Database.cpp
//==============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Database.h"


//=======
// Using
//=======

#include "Storage/Database/Map.hpp"
#include "Storage/Backup.h"
#include "Storage/Record.h"
#include "FlagHelper.h"

using namespace Storage::Database::Internal;


//===========
// Namespace
//===========

namespace Storage::Database {


//==========
// Settings
//==========

static const UINT HEADER=Redirection::BLOCK_COUNT;
static const UINT MAP_FREE=HEADER+Header::BLOCK_COUNT;
static const UINT USED=MAP_FREE+BlockMap::BLOCK_COUNT;


//==========================
// Con-/Destructors Private
//==========================

Database::Database(Volume* volume, FileCreateMode create):
m_Used(0),
m_Volume(volume)
{
m_Header=Header::Create(this, HEADER, create);
m_Used=m_Header->Used();
if(!m_Used)
	{
	m_Redirection=Redirection::Create(m_Volume, FileCreateMode::CreateAlways);
	m_MapFree=BlockMap::Create(this, MAP_FREE, FileCreateMode::CreateAlways);
	m_Used=USED;
	m_Header->Used(m_Used);
	m_Header->Flush();
	return;
	}
m_Redirection=Redirection::Create(m_Volume);
UINT backup=m_Header->Backup();
if(backup)
	{
	Backup::Restore(m_Volume, backup);
	m_Header->Backup(0);
	m_Header->Flush();
	}
m_MapFree=BlockMap::Create(this, MAP_FREE);
}

}