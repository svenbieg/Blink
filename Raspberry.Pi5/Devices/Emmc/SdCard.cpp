//============
// SdCard.cpp
//============

#include "SdCard.h"


//=======
// Using
//=======

#include "Storage/Buffer.h"
#include "Devices/Peripherals.h"

using namespace Concurrency;
using namespace Devices;
using namespace Devices::Emmc;
using namespace Devices::System;
using namespace Storage;


//===========
// Namespace
//===========

namespace Devices::Emmc {


//==========
// Settings
//==========

const UINT EMMC_BASE_CLOCK=200'000'000;
const UINT EMMC_CLOCK_RATE=50'000'000;

const UINT SD_TIMEOUT=100;


//========
// Volume
//========

VOID SdCard::Erase(UINT block, UINT block_count)
{
throw NotImplementedException();
}

UINT SdCard::GetBlockSize()
{
return BLOCK_SIZE;
}

VolumeFlags SdCard::GetFlags()
{
return VolumeFlags::ErrorCorrection;
}

WORD SdCard::GetPageSize(WORD* spare_ptr)
{
if(spare_ptr)
	*spare_ptr=0;
return PAGE_SIZE;
}

UINT64 SdCard::GetSize()
{
WriteLock lock(m_Mutex);
if(!FlagHelper::Get(m_Flags, SdFlags::Ready))
	m_Ready.Wait(lock, SD_TIMEOUT);
return m_Size;
}

Handle<Page> SdCard::ReadPage(UINT block_id, WORD page_id)
{
auto page=Page::Create(this);
auto dst=page->Begin();
UINT pos=block_id*BLOCK_SIZE/PAGE_SIZE+page_id;
WriteLock lock(m_Mutex);
if(!FlagHelper::Get(m_Flags, SdFlags::Ready))
	m_Ready.Wait(lock, SD_TIMEOUT);
Command(EmmcCmd::ReadSingle, pos, nullptr, dst, 1, PAGE_SIZE);
return page;
}

BOOL SdCard::SetSize(UINT block_count)
{
WriteLock lock(m_Mutex);
if(!FlagHelper::Get(m_Flags, SdFlags::Ready))
	m_Ready.Wait(lock, SD_TIMEOUT);
UINT64 size=(UINT64)block_count*BLOCK_SIZE;
return size<=m_Size;
}

VOID SdCard::Write(UINT block_id, WORD page_id, WORD page_pos, VOID const* buf, WORD size)
{
auto page=ReadPage(block_id, page_id);
page->Write(page_pos, buf, size);
auto src=page->Begin();
UINT pos=block_id*BLOCK_SIZE/PAGE_SIZE+page_id;
WriteLock lock(m_Mutex);
if(!FlagHelper::Get(m_Flags, SdFlags::Ready))
	m_Ready.Wait(lock, SD_TIMEOUT);
Command(EmmcCmd::WriteSingle, pos, nullptr, src, 1, PAGE_SIZE);
}


//==========================
// Con-/Destructors Private
//==========================

SdCard::SdCard():
EmmcHost(EmmcHostId::SdCard),
m_Flags(SdFlags::None),
m_Size(0)
{
m_ServiceTask=Task::Create(this, &SdCard::ServiceTask, "sd_card");
m_ServiceTask->Run();
}


//================
// Common Private
//================

VOID SdCard::ServiceTask()
{
SetClockRate(EMMC_BASE_CLOCK, EMMC_CLOCK_RATE);
Command(EmmcCmd::GoIdle);
UINT if_cond=Command(EmmcCmd::SendIfCond, IF_COND_DEFAULT);
assert(if_cond==IF_COND_DEFAULT);
UINT op_cond=Command(EmmcAppCmd::SendOpCond, 0);
for(UINT retry=0; retry<10; retry++)
	{
	Task::Sleep(100);
	op_cond=Command(EmmcAppCmd::SendOpCond, op_cond);
	if(FlagHelper::Get(op_cond, OP_COND_SUCCESS))
		break;
	}
if(!FlagHelper::Get(op_cond, OP_COND_SUCCESS))
	throw DeviceNotReadyException();
UINT cid[4];
Command(EmmcCmd::SendCid, 0, cid);
UINT rel_addr=Command(EmmcCmd::SendRelAddr);
UINT rca=BitHelper::Get(rel_addr, RELADDR_RCA);
UINT csd[4];
Command(EmmcCmd::SendCsd, rca<<16, csd);
UINT size=(((csd[2]&0x3FF)<<2)|csd[1]>>30)+1;
UINT shift=((csd[1]>>15)&0x7)+12;
m_Size=((UINT64)size<<shift)*PAGE_SIZE;
SelectCard(rca);
WriteLock lock(m_Mutex);
FlagHelper::Set(m_Flags, SdFlags::Ready);
m_Ready.Trigger();
}

}