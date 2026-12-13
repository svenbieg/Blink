//==============
// EmmcHost.cpp
//==============

#include "EmmcHost.h"


//=======
// Using
//=======

#include "Concurrency/ServiceTask.h"
#include "Devices/System/Interrupts.h"
#include "Devices/IoHelper.h"

using namespace Concurrency;
using namespace Devices::System;


//===========
// Namespace
//===========

namespace Devices {
	namespace Emmc {


//==========
// Settings
//==========

const UINT EMMC_COUNT=2;
const UINT EMMC_TIMEOUT=100;

const SIZE_T EMMC_BASE[EMMC_COUNT]={ AXI_EMMC0_BASE, AXI_EMMC1_BASE };
const Irq EMMC_IRQ[EMMC_COUNT]={ Irq::SdCard, Irq::Wifi };


//==================
// Con-/Destructors
//==================

EmmcHost::~EmmcHost()
{
PowerOff();
}


//========
// Common
//========

UINT EmmcHost::Command(EmmcCmd cmd, UINT arg)
{
WriteLock lock(m_Mutex);
Initialize();
UINT response[4];
Command(lock, cmd, arg, response, nullptr, 0, 0);
return response[0];
}

VOID EmmcHost::Command(EmmcCmd cmd, UINT arg, UINT* response, VOID* buf, UINT block_count, UINT block_size)
{
WriteLock lock(m_Mutex);
Initialize();
Command(lock, cmd, arg, response, buf, block_count, block_size);
}

UINT EmmcHost::Command(EmmcAppCmd cmd, UINT arg)
{
UINT response[4];
Command(cmd, arg, response);
return response[0];
}

VOID EmmcHost::Command(EmmcAppCmd cmd, UINT arg, UINT* response, VOID* buf, UINT block_count, UINT block_size)
{
WriteLock lock(m_Mutex);
Initialize();
Command(lock, EmmcCmd::AppCmd, m_RelativeCardAddress<<16, nullptr, nullptr, 0, 0);
Command(lock, (EmmcCmd)cmd, arg, response, buf, block_count, block_size);
}

VOID EmmcHost::Enable()
{
WriteLock lock(m_Mutex);
Initialize();
}

VOID EmmcHost::PowerOff()
{
WriteLock lock(m_Mutex);
Initialize();
auto emmc=(EMMC_REGS*)EMMC_BASE[m_Id];
IoHelper::Set(emmc->CTRL0, CTRL0_POWER, CTRL0_POWER_OFF);
auto irq=EMMC_IRQ[m_Id];
Interrupts::SetHandler(irq, nullptr);
}

VOID EmmcHost::SelectCard(UINT rca)
{
WriteLock lock(m_Mutex);
Initialize();
Command(lock, EmmcCmd::SelectCard, rca<<16, nullptr, nullptr, 0, 0);
m_RelativeCardAddress=rca;
}

VOID EmmcHost::SetClockRate(UINT base_clock, UINT clock_rate)
{
WriteLock lock(m_Mutex);
Initialize();
auto emmc=(EMMC_REGS*)EMMC_BASE[m_Id];
UINT ctrl1=IoHelper::Read(emmc->CTRL1);
if(BitHelper::Get(ctrl1, CTRL1_CLK_EN))
	{
	BitHelper::Set(ctrl1, CTRL1_CLK_INTLEN|CTRL1_CLK_EN, 0U);
	IoHelper::Write(emmc->CTRL1, ctrl1);
	Task::Sleep(10);
	}
UINT div=base_clock/(clock_rate<<1);
BitHelper::Set(ctrl1, CTRL1_CLK_FREQ_LO, div);
BitHelper::Set(ctrl1, CTRL1_CLK_FREQ_HI, div>>8);
BitHelper::Set(ctrl1, CTRL1_DATA_DTO, CTRL1_DATA_DTO_DEFAULT);
BitHelper::Set(ctrl1, CTRL1_CLK_INTLEN);
IoHelper::Write(emmc->CTRL1, ctrl1);
Task::Sleep(10);
if(IoHelper::Read(emmc->CTRL1, CTRL1_CLK_STABLE)==0)
	throw DeviceNotReadyException();
IoHelper::Set(emmc->CTRL1, CTRL1_CLK_EN);
}


//==========================
// Con-/Destructors Private
//==========================

EmmcHost::EmmcHost(EmmcHostId id):
m_Buffer(nullptr),
m_BufferEnd(nullptr),
m_Flags(EmmcFlags::None),
m_Id((UINT)id),
m_RelativeCardAddress(0)
{}


//================
// Common Private
//================

VOID EmmcHost::Command(WriteLock& lock, EmmcCmd cmd, UINT arg, UINT* response, VOID* buf, UINT block_count, UINT block_size)
{
assert(block_count<0x10000);
assert((SIZE_T)buf%sizeof(UINT)==0);
auto emmc=(EMMC_REGS*)EMMC_BASE[m_Id];
UINT status=IoHelper::Read(emmc->STATUS);
if(BitHelper::Get(status, STATUS_CMD_INHIBIT|STATUS_DAT_INHIBIT))
	throw DeviceNotReadyException();
if(buf)
	{
	m_Buffer=(UINT*)buf;
	m_BufferEnd=&m_Buffer[block_count*block_size/sizeof(UINT)];
	}
SpinLock spin_lock(m_CriticalSection);
IoHelper::Write(emmc->BLKSIZECNT, (block_count<<16)|block_size);
IoHelper::Write(emmc->ARG1, arg);
IoHelper::Write(emmc->CMD, (UINT)cmd);
m_CommandDone.Wait(spin_lock, EMMC_TIMEOUT);
UINT resp_type=BitHelper::Get(cmd, CMF_RSPNS_MASK);
if(response)
	{
	switch(resp_type)
		{
		case CMF_RSPNS_136:
			{
			response[0]=IoHelper::Read(emmc->RESP[0]);
			response[1]=IoHelper::Read(emmc->RESP[1]);
			response[2]=IoHelper::Read(emmc->RESP[2]);
			response[3]=IoHelper::Read(emmc->RESP[3]);
			break;
			}
		case CMF_RSPNS_48:
		case CMF_RSPNS_48_BUSY:
			{
			response[0]=IoHelper::Read(emmc->RESP[0]);
			break;
			}
		default:
			break;
		}
	}
spin_lock.Unlock();
if(m_Buffer)
	m_DataDone.Wait(EMMC_TIMEOUT);
}

VOID EmmcHost::HandleInterrupt()
{
SpinLock lock(m_CriticalSection);
auto emmc=(EMMC_REGS*)EMMC_BASE[m_Id];
UINT irq_flags=IoHelper::Read(emmc->IRQ);
assert(BitHelper::Get(irq_flags, IRQF_ERR)==0);
IoHelper::Write(emmc->IRQ, irq_flags);
while(irq_flags)
	{
	UINT lsb=Cpu::CountTrailingZeros(irq_flags);
	UINT flag=1<<lsb;
	BitHelper::Clear(irq_flags, flag);
	switch(flag)
		{
		case IRQF_CARD:
			{
			IoHelper::Clear(emmc->IRQ_MASK, IRQF_CARD);
			IoHelper::Clear(emmc->IRQ_EN, IRQF_CARD);
			m_CardIrq.Trigger();
			break;
			}
		case IRQF_CMD_DONE:
			{
			m_CommandDone.Trigger();
			break;
			}
		case IRQF_DATA_DONE:
			{
			m_Buffer=nullptr;
			m_BufferEnd=nullptr;
			m_DataDone.Trigger();
			break;
			}
		case IRQF_WRITE_RDY:
			{
			if(!m_Buffer)
				break;
			while(IoHelper::Read(emmc->STATUS, STATUS_WRITE_AVAILABLE))
				{
				if(m_Buffer>=m_BufferEnd)
					break;
				emmc->DATA=*m_Buffer++;
				}
			break;
			}
		case IRQF_READ_RDY:
			{
			if(!m_Buffer)
				break;
			while(IoHelper::Read(emmc->STATUS, STATUS_READ_AVAILABLE))
				{
				if(m_Buffer>=m_BufferEnd)
					break;
				*m_Buffer++=emmc->DATA;
				}
			break;
			}
		default:
			{
			throw NotImplementedException();
			}
		}
	}
}

VOID EmmcHost::Initialize()
{
if(FlagHelper::Get(m_Flags, EmmcFlags::Ready))
	return;
auto emmc=(EMMC_REGS*)EMMC_BASE[m_Id];
IoHelper::Write(emmc->CTRL1, CTRL1_RESET_HOST);
Task::Sleep(10);
if(IoHelper::Read(emmc->CTRL1, CTRL1_RESET_ALL))
	throw DeviceNotReadyException();
IoHelper::Set(emmc->CTRL0, CTRL0_POWER, CTRL0_POWER_VDD1);
Task::Sleep(10);
auto irq=EMMC_IRQ[m_Id];
Interrupts::SetHandler(irq, this, &EmmcHost::HandleInterrupt);
IoHelper::Write(emmc->IRQ_MASK, IRQF_DEFAULT);
IoHelper::Write(emmc->IRQ_EN, IRQF_DEFAULT);
FlagHelper::Set(m_Flags, EmmcFlags::Ready);
}

}}