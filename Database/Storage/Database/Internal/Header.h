//==========
// Header.h
//==========

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Node.h"
#include "Storage/File.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//========
// Header
//========

class Header: public Object
{
public:
	// Settings
	static const UINT COUNT=2;

	// Using
	using Node=Storage::Database::Node;

	// Friends
	friend Database;
	friend Object;

	// Common
	inline UINT Backup()const { return m_Backup; }
	VOID Backup(UINT Backup);
	VOID Flush();
	inline UINT MapFree()const { return m_MapFree; }
	inline UINT Used()const { return m_Used; }
	VOID Used(UINT Used);

private:
	// Con/Destructors
	Header(Database* Database, UINT Id, FileCreateMode Create);
	static inline Handle<Header> Create(Database* Database, UINT Id, FileCreateMode Create)
		{
		return Object::Create<Header>(Database, Id, Create);
		}

	// Common
	VOID Initialize();
	VOID SetAttribute(Handle<String> Key, UINT Value);
	UINT m_Backup;
	Database* m_Database;
	UINT m_Id;
	UINT m_MapFree;
	Handle<Node> m_Nodes[COUNT];
	UINT m_Used;
	Volume* m_Volume;
};

}