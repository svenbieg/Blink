//============
// Editor.cpp
//============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Editor.h"


//=======
// Using
//=======

#include "Storage/Database/Database.h"
#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//==================
// Con-/Destructors
//==================

Editor::~Editor()
{
m_Database->m_Mutex.Unlock();
}


//========
// Common
//========

UINT Editor::Allocate(UINT count)
{
throw NotImplementedException();
return 0;
}

VOID Editor::Free(Entry* entry)
{
throw NotImplementedException();
}

VOID Editor::Free(UINT block, UINT count)
{
throw NotImplementedException();
}

VOID Editor::Save()
{
throw NotImplementedException();
}


//==========================
// Con-/Destructors Private
//==========================

Editor::Editor(Database* database):
m_Database(database)
{
auto map=Map<Handle<String>, Handle<String>>::Create(this);
m_Database->m_Mutex.Lock();
}

}