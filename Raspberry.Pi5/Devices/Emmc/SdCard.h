//==========
// SdCard.h
//==========

#pragma once


//=======
// Using
//=======

#include "Concurrency/Task.h"
#include "Devices/Emmc/EmmcHost.h"
#include "Storage/Volume.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Emmc {


//=========
// SD-Card
//=========

class SdCard: public Storage::Volume, private EmmcHost
{
public:
	// Settings
	static const UINT BLOCK_SIZE=4096;
	static const UINT PAGE_SIZE=512;

	// Using
	using Mutex=Concurrency::Mutex;
	using Signal=Concurrency::Signal;
	using Task=Concurrency::Task;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<SdCard> Create() { return Object::Create<SdCard>(); }

	// Common
	VOID Erase(UINT Block)override;
	UINT GetBlockSize()override;
	WORD GetPageSize(WORD* Spare=nullptr)override;
	UINT64 GetSize()override;
	Handle<Page> ReadPage(UINT Block, WORD Page)override;
	VOID Write(UINT Block, WORD Page, WORD Position, VOID const* Buffer, WORD Size)override;

private:
	// Flags
	enum class SdFlags
		{
		None=0,
		Ready=1
		};

	// Con-/Destructors
	SdCard();

	// Common
	VOID ServiceTask();
	SdFlags m_Flags;
	Mutex m_Mutex;
	Signal m_Ready;
	Handle<Task> m_ServiceTask;
	UINT64 m_Size;
};

}}