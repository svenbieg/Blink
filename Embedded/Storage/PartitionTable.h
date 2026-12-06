//==================
// PartitionTable.h
//==================

#pragma once


//=======
// Using
//=======

#include "Storage/Volume.h"


//===========
// Namespace
//===========

namespace Storage {


//=================
// Partition-Table
//=================

class PartitionTable: public Object
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<PartitionTable> Create(Volume* Volume) { return Object::Create<PartitionTable>(Volume); }

private:
	// Con-/Destructors
	PartitionTable(Volume* Volume);
};

}