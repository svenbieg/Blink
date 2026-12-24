//==========
// Backup.h
//==========

#pragma once


//=======
// Using
//=======

#include "Storage/Volume.h"


//===========
// Namespace
//===========

namespace Storage {


//========
// Backup
//========

class Backup
{
public:
	// Common
	static VOID Restore(Volume* Volume, UINT Backup);
};

}