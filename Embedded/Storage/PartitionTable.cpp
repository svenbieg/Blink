//====================
// PartitionTable.cpp
//====================

#include "PartitionTable.h"


//===========
// Namespace
//===========

namespace Storage {


//====================
// Master-Boot-Record
//====================

const UINT MBR_ENTRIES=4;
const WORD MBR_MAGIC=0xAA55;
const UINT MBR_SIZE=66;

enum
{
MBR_TYPE_NONE=0x00,
MBR_TYPE_FAT=0x06,
MBR_TYPE_DATABASE=0xDB
};

typedef struct
{
BYTE Flags;
BYTE FirstCHS[3];
BYTE Type;
BYTE LastCHS[3];
UINT Position;
UINT Size;
}MBR_ENTRY;

typedef struct
{
MBR_ENTRY Entries[MBR_ENTRIES];
WORD Magic;
}MBR;


//==========================
// Con-/Destructors Private
//==========================

PartitionTable::PartitionTable(Volume* volume)
{
//auto buf=Buffer::Create(PAGE_SIZE);
//auto buf_ptr=buf->Begin();
//MemoryHelper::Zero(buf_ptr, PAGE_SIZE);
//Read(0, buf_ptr, SD_PAGE_SIZE);
//auto mbr=(MBR*)&buf_ptr[SD_PAGE_SIZE-MBR_SIZE];
//if(mbr->Magic!=MBR_MAGIC)
//	throw DeviceNotReadyException();
//auto entries=mbr->Entries;
//if(entries[1].Type!=MBR_TYPE_DATABASE)
//	{
//	UINT db_pos=entries[0].Position+entries[0].Size;
//	UINT db_size=(UINT)(m_Size/SD_PAGE_SIZE-db_pos);
//	MemoryHelper::Zero(&entries[1], 3*sizeof(MBR_ENTRY));
//	entries[1].Position=db_pos;
//	entries[1].Size=db_size;
//	entries[1].Type=MBR_TYPE_DATABASE;
//	Write(0, buf_ptr, SD_PAGE_SIZE);
//	}
//m_Offset=(UINT64)entries[1].Position*SD_PAGE_SIZE;
//m_Size=(UINT64)entries[1].Size*SD_PAGE_SIZE;
}

}