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

const UINT EMMC_TIMEOUT=100;


//=========
// Devices
//=========

typedef struct
{
SIZE_T Address;
Irq Interrupt;
}EMMC_DEVICE;

constexpr EMMC_DEVICE EMMC_DEVICES[]=
	{
	{ AXI_EMMC0_BASE, Irq::SdCard },
	{ AXI_EMMC1_BASE, Irq::Wifi }
	};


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
UINT response[4];
Command(lock, cmd, arg, response, nullptr, 0, 0);
return response[0];
}

VOID EmmcHost::Command(EmmcCmd cmd, UINT arg, UINT* response, VOID* buf, UINT block_count, UINT block_size)
{
WriteLock lock(m_Mutex);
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
Command(lock, EmmcCmd::AppCmd, m_RelativeCardAddress<<16, nullptr, nullptr, 0, 0);
Command(lock, (EmmcCmd)cmd, arg, response, buf, block_size, block_count);
}

VOID EmmcHost::PowerOff()
{
WriteLock lock(m_Mutex);
Interrupts::SetHandler(m_Irq, nullptr);
IoHelper::Set(m_Device->CTRL0, CTRL0_POWER, CTRL0_POWER_OFF);
}

VOID EmmcHost::SelectCard(UINT rca)
{
WriteLock lock(m_Mutex);
Command(lock, EmmcCmd::SelectCard, rca<<16, nullptr, nullptr, 0, 0);
m_RelativeCardAddress=rca;
}

VOID EmmcHost::SetClockRate(UINT base_clock, UINT clock_rate)
{
WriteLock lock(m_Mutex);
UINT ctrl1=IoHelper::Read(m_Device->CTRL1);
if(BitHelper::Get(ctrl1, CTRL1_CLK_EN))
	{
	BitHelper::Set(ctrl1, CTRL1_CLK_INTLEN|CTRL1_CLK_EN, 0U);
	IoHelper::Write(m_Device->CTRL1, ctrl1);
	Task::Sleep(10);
	}
UINT div=base_clock/(clock_rate<<1);
BitHelper::Set(ctrl1, CTRL1_CLK_FREQ_LO, div);
BitHelper::Set(ctrl1, CTRL1_CLK_FREQ_HI, div>>8);
BitHelper::Set(ctrl1, CTRL1_DATA_DTO, CTRL1_DATA_DTO_DEFAULT);
BitHelper::Set(ctrl1, CTRL1_CLK_INTLEN);
IoHelper::Write(m_Device->CTRL1, ctrl1);
Task::Sleep(10);
if(IoHelper::Read(m_Device->CTRL1, CTRL1_CLK_STABLE)==0)
	throw DeviceNotReadyException();
IoHelper::Set(m_Device->CTRL1, CTRL1_CLK_EN);
}


//==========================
// Con-/Destructors Private
//==========================

EmmcHost::EmmcHost(EmmcDevice device):
m_Buffer(nullptr),
m_BufferEnd(nullptr),
m_Device((EMMC_REGS*)EMMC_DEVICES[(UINT)device].Address),
m_Irq(EMMC_DEVICES[(UINT)device].Interrupt),
m_IrqFlags(0),
m_RelativeCardAddress(0)
{
auto name=String::Create("emmc%u", (UINT)device);
m_ServiceTask=ServiceTask::Create(this, &EmmcHost::ServiceTask, name);
m_Mutex.SetOwner(m_ServiceTask);
m_ServiceTask->Run();
}


//================
// Common Private
//================

VOID EmmcHost::Command(WriteLock& lock, EmmcCmd cmd, UINT arg, UINT* response, VOID* buf, UINT block_count, UINT block_size)
{
assert(block_count<0x10000);
assert((SIZE_T)buf%sizeof(UINT)==0);
if(IoHelper::Read(m_Device->STATUS, STATUS_CMD_INHIBIT|STATUS_DAT_INHIBIT))
	throw DeviceNotReadyException();
if(buf)
	{
	m_Buffer=(UINT*)buf;
	m_BufferEnd=&m_Buffer[block_count*block_size/sizeof(UINT)];
	}
IoHelper::Write(m_Device->BLKSIZECNT, (block_count<<16)|block_size);
IoHelper::Write(m_Device->ARG1, arg);
IoHelper::Write(m_Device->CMD, (UINT)cmd);
m_CommandDone.Wait(lock, EMMC_TIMEOUT);
UINT resp_type=BitHelper::Get(cmd, CMF_RSPNS_MASK);
if(response)
	{
	switch(resp_type)
		{
		case CMF_RSPNS_136:
			{
			response[0]=IoHelper::Read(m_Device->RESP[0]);
			response[1]=IoHelper::Read(m_Device->RESP[1]);
			response[2]=IoHelper::Read(m_Device->RESP[2]);
			response[3]=IoHelper::Read(m_Device->RESP[3]);
			break;
			}
		case CMF_RSPNS_48:
		case CMF_RSPNS_48_BUSY:
			{
			response[0]=IoHelper::Read(m_Device->RESP[0]);
			break;
			}
		default:
			break;
		}
	}
if(m_Buffer)
	m_DataDone.Wait(lock, EMMC_TIMEOUT);
}

VOID EmmcHost::HandleInterrupt()
{
SpinLock lock(m_CriticalSection);
UINT irq=IoHelper::Read(m_Device->IRQ);
IoHelper::Write(m_Device->IRQ, irq);
BitHelper::Set(m_IrqFlags, irq);
m_InterruptPending.Trigger();
}

VOID EmmcHost::ServiceTask()
{
WriteLock lock(m_Mutex, WriteLockMode::Owner);
IoHelper::Write(m_Device->CTRL1, CTRL1_RESET_HOST);
Task::Sleep(10);
if(IoHelper::Read(m_Device->CTRL1, CTRL1_RESET_ALL))
	throw DeviceNotReadyException();
IoHelper::Set(m_Device->CTRL0, CTRL0_POWER, CTRL0_POWER_VDD1);
Task::Sleep(10);
Interrupts::SetHandler(m_Irq, this, &EmmcHost::HandleInterrupt);
SpinLock spin_lock(m_CriticalSection);
IoHelper::Write(m_Device->IRQ_MASK, IRQF_DEFAULT);
IoHelper::Write(m_Device->IRQ_EN, IRQF_DEFAULT);
IoHelper::Write(m_Device->IRQ, ~0U);
lock.Unlock();
while(1)
	{
	UINT flags=m_IrqFlags;
	if(!flags)
		{
		m_InterruptPending.Wait(spin_lock);
		continue;
		}
	m_IrqFlags=0;
	spin_lock.Unlock();
	assert(BitHelper::Get(flags, IRQF_ERR)==0);
	lock.Lock();
	while(flags)
		{
		UINT lsb=Cpu::CountTrailingZeros(flags);
		UINT flag=1<<lsb;
		BitHelper::Clear(flags, flag);
		switch(flag)
			{
			case IRQF_CARD:
				{
				IoHelper::Clear(m_Device->IRQ_MASK, IRQF_CARD);
				IoHelper::Clear(m_Device->IRQ_EN, IRQF_CARD);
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
				while(IoHelper::Read(m_Device->STATUS, STATUS_WRITE_AVAILABLE))
					{
					if(m_Buffer>=m_BufferEnd)
						break;
					m_Device->DATA=*m_Buffer++;
					}
				break;
				}
			case IRQF_READ_RDY:
				{
				if(!m_Buffer)
					break;
				while(IoHelper::Read(m_Device->STATUS, STATUS_READ_AVAILABLE))
					{
					if(m_Buffer>=m_BufferEnd)
						break;
					*m_Buffer++=m_Device->DATA;
					}
				break;
				}
			}
		}
	lock.Unlock();
	spin_lock.Lock();
	}
}

}}