//==============
// WifiSdio.cpp
//==============

#include "WifiSdio.h"


//=======
// Using
//=======

#include "Concurrency/ServiceTask.h"
#include "Devices/Gpio/GpioHelper.h"
#include "Devices/Timers/SystemTimer.h"
#include "Devices/Wifi/Wifi.h"
#include "Devices/Wifi/WifiFirmware.h"

using namespace Concurrency;
using namespace Devices::Emmc;
using namespace Devices::Gpio;
using namespace Devices::Sdio;
using namespace Devices::Timers;


//===========
// Namespace
//===========

namespace Devices {
	namespace Wifi {


//==========
// Settings
//==========

const UINT SDIO_TIMEOUT		=100;
const UINT READY_TIMEOUT	=2000;


//======
// Emmc
//======

const SIZE_T EMMC_BASE				=AXI_EMMC1_BASE;

const UINT EMMC_BASE_CLOCK			=54'000'000;
const UINT EMMC_CLOCK				=25'000'000;

const UINT EMMC_BLOCK_SIZE[3]		={ 64, 64, 512 };


//======
// Sdio
//======

const FN0_08 CCCR_IOENABLE			=0x0002;
const FN0_08 CCCR_IOREADY			=0x0003;
const FN0_08 CCCR_INT_EN			=0x0004;
const FN0_08 CCCR_INT_PENDING		=0x0005;
const FN0_08 CCCR_BUS_IFC			=0x0007;
const FN0_08 CCCR_BLKSIZE_FN0		=0x0010;
const FN0_08 CCCR_SPEED_CTRL		=0x0013;
const FN0_08 CCCR_BLKSIZE_FN1		=0x0110;
const FN0_08 CCCR_BLKSIZE_FN2_0		=0x0210;
const FN0_08 CCCR_BLKSIZE_FN2_1		=0x0211;

const UINT BUS_IFC_32BIT			=2;

const UINT SPEED_CTRL_EHS			=2;


//==================
// Con-/Destructors
//==================

WifiSdio::~WifiSdio()
{
GpioHelper::DigitalWrite(GpioArmPin::WifiOn, false);
m_ServiceTask->Cancel();
}


//============================
// Con-/Destructors Protected
//============================

WifiSdio::WifiSdio():
EmmcHost(EmmcDevice::Wifi),
m_Flags(SdioFlags::None),
m_Window(0)
{
m_ServiceTask=ServiceTask::Create(this, &WifiSdio::ServiceTask, "wifi_sdio");
m_ServiceTask->Run();
}


//==================
// Common Protected
//==================

VOID WifiSdio::WritePacket(WifiPacket* pkt)
{
WriteLock lock(m_Mutex);
if(!FlagHelper::Get(m_Flags, SdioFlags::Ready))
	m_Ready.Wait(lock, READY_TIMEOUT);
auto buf=pkt->Begin();
UINT size=pkt->GetSize();
WriteData(buf, size);
}


//================
// Common Private
//================

UINT WifiSdio::IoRwExtended(UINT fn, UINT flags, UINT addr, BYTE* buf, UINT size)
{
auto cmd_single=EmmcCmd::IoReadSingle;
auto cmd_multi=EmmcCmd::IoReadMulti;
if(BitHelper::Get(flags, IO_RW_WRITE))
	{
	cmd_single=EmmcCmd::IoWriteSingle;
	cmd_multi=EmmcCmd::IoWriteMulti;
	}
UINT response=0;
UINT block_size=EMMC_BLOCK_SIZE[fn];
while(size)
	{
	UINT arg=flags;
	BitHelper::Set(arg, IO_RW_FUNC, fn);
	BitHelper::Set(arg, IO_RW_ADDR, addr);
	UINT copy=size;
	UINT block_count=1;
	if(copy>=block_size)
		{
		block_count=TypeHelper::Min(copy/block_size, IO_RW_COUNT_MAX);
		copy=block_count*block_size;
		BitHelper::Set(arg, IO_RW_BLK);
		BitHelper::Set(arg, IO_RW_COUNT, block_count);
		Command(cmd_multi, arg, &response, buf, block_count, block_size);
		}
	else
		{
		BitHelper::Set(arg, IO_RW_COUNT, copy);
		Command(cmd_single, arg, &response, buf, 1, copy);
		}
	if(BitHelper::Get(arg, IO_RW_INCR))
		addr+=copy;
	buf+=copy;
	size-=copy;
	}
return response;
}

VOID WifiSdio::PollBackplane(UINT addr, UINT mask, UINT value, UINT timeout)
{
SetBackplane(addr);
addr&=SB_WND_MASK;
UINT arg=IO_RW_READ;
BitHelper::Set(arg, IO_RW_FUNC, FN1);
BitHelper::Set(arg, IO_RW_ADDR, SB_ADDR_32BIT|addr);
BitHelper::Set(arg, IO_RW_COUNT, sizeof(UINT));
UINT end=SystemTimer::GetTickCount64()+timeout;
do
	{
	UINT read=0;
	Command(EmmcCmd::IoReadSingle, arg, nullptr, &read, 1, sizeof(UINT));
	if(BitHelper::Get(read, mask)==value)
		return;
	Task::Sleep(10);
	}
while(SystemTimer::GetTickCount64()<=end);
throw TimeoutException();
}

VOID WifiSdio::PollRegister(SDIO_REG const& reg, BYTE mask, BYTE value, UINT timeout)
{
UINT64 end=SystemTimer::GetTickCount64()+timeout;
UINT arg=IO_RW_READ;
BitHelper::Set(arg, IO_RW_FUNC, reg.Function);
BitHelper::Set(arg, IO_RW_ADDR, reg.Address);
BitHelper::Set(arg, IO_RW_COUNT, 1);
do
	{
	UINT read=0;
	Command(EmmcCmd::IoRwDirect, arg, &read);
	if(BitHelper::Get((BYTE)read, mask)==value)
		return;
	Task::Sleep(10);
	}
while(SystemTimer::GetTickCount64()<end);
throw TimeoutException();
}

UINT WifiSdio::ReadBackplane(UINT addr)
{
SetBackplane(addr);
addr&=SB_WND_MASK;
UINT arg=IO_RW_READ;
BitHelper::Set(arg, IO_RW_FUNC, FN1);
BitHelper::Set(arg, IO_RW_ADDR, SB_ADDR_32BIT|addr);
BitHelper::Set(arg, IO_RW_COUNT, sizeof(UINT));
UINT value=0;
Command(EmmcCmd::IoReadSingle, arg, nullptr, &value, 1, sizeof(UINT));
return value;
}

VOID WifiSdio::ReadBackplane(UINT addr, UINT* buf, UINT size)
{
size=TypeHelper::AlignUp(size, sizeof(UINT));
auto dst=(BYTE*)buf;
while(size)
	{
	SetBackplane(addr);
	UINT wnd_pos=addr&SB_WND_MASK;
	UINT copy=TypeHelper::Min(size, SB_WND_SIZE-wnd_pos);
	IoRwExtended(FN1, IO_RW_READ|IO_RW_INCR, SB_ADDR_32BIT|wnd_pos, dst, copy);
	addr+=copy;
	dst+=copy;
	size-=copy;
	}
}

SIZE_T WifiSdio::ReadData(VOID* buf, SIZE_T size)
{
auto dst=(BYTE*)buf;
UINT read=size;
while(read)
	{
	UINT copy=TypeHelper::Min(read, WIFI_PACKET_MAX);
	IoRwExtended(FN2, IO_RW_READ, 0, dst, copy);
	dst+=copy;
	read-=copy;
	}
return size;
}

VOID WifiSdio::ReadMailBox()
{
UINT msg=ReadBackplane(SDIO_MBOX_DATA_IN);
WriteBackplane(SDIO_MBOX_CTRL, MBOX_CTRL_DATA_ACK);
UINT flags=BitHelper::Get(msg, MBOX_DATA_MASK);
while(flags)
	{
	UINT lsb=Cpu::CountTrailingZeros(flags);
	UINT flag=1U<<lsb;
	BitHelper::Clear(flags, flag);
	switch(flag)
		{
		case MBOX_DATA_DEV_READY:
			{
			FlagHelper::Set(m_Flags, SdioFlags::Ready);
			m_Ready.Trigger();
			break;
			}
		case MBOX_DATA_FW_READY:
			{
			break;
			}
		default:
			throw NotImplementedException();
		}
	}
}

VOID WifiSdio::ReadPackets()
{
WIFI_HEADER header;
while(1)
	{
	ReadData(&header, sizeof(UINT));
	UINT len=header.Length;
	if(!len)
		break;
	UINT len_chk=header.LengthChk;
	if(len_chk!=(len^0xFFFF))
		throw InvalidArgumentException();
	auto pkt=WifiPacket::Create(nullptr, len);
	auto buf=pkt->Begin();
	auto header=(WIFI_HEADER*)buf;
	header->Length=len;
	header->LengthChk=len_chk;
	UINT copy=TypeHelper::AlignUp(len-sizeof(UINT), sizeof(UINT));
	ReadData(&buf[sizeof(UINT)], copy);
	pkt->Validate();
	OnPacketReceived(pkt);
	}
}

BYTE WifiSdio::ReadRegister(SDIO_REG const& reg)
{
UINT arg=IO_RW_READ;
BitHelper::Set(arg, IO_RW_FUNC, reg.Function);
BitHelper::Set(arg, IO_RW_ADDR, reg.Address);
BitHelper::Set(arg, IO_RW_COUNT, 1);
UINT value=0;
Command(EmmcCmd::IoRwDirect, arg, &value);
return (BYTE)value;
}

VOID WifiSdio::ResetDevice(UINT addr, UINT flags)
{
addr+=WIFI_WRAP;
UINT reset=RESET_BIT;
WriteBackplane(addr+COM_RESET, &reset, 1);
Task::Sleep(10);
UINT ioctrl=flags|IOCTRL_FGC|IOCTRL_CLOCK;
WriteBackplane(addr+COM_IOCTRL, &ioctrl, 1);
reset=0;
WriteBackplane(addr+COM_RESET, &reset, 1);
Task::Sleep(10);
ioctrl=flags|IOCTRL_CLOCK;
WriteBackplane(addr+COM_IOCTRL, &ioctrl, 1);
}

VOID WifiSdio::ServiceTask()
{
GpioHelper::SetPinMode(GpioArmPin::WifiOn, GpioArmPinMode::Output);
GpioHelper::DigitalWrite(GpioArmPin::WifiOn, true);
Task::Sleep(150);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioClk, GpioArmPinMode::Func4);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioCmd, GpioArmPinMode::Func4, GpioPullMode::PullUp);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioD0, GpioArmPinMode::Func4, GpioPullMode::PullUp);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioD1, GpioArmPinMode::Func3, GpioPullMode::PullUp);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioD2, GpioArmPinMode::Func4, GpioPullMode::PullUp);
GpioHelper::SetPinMode(GpioArmPin::WifiSdioD3, GpioArmPinMode::Func3, GpioPullMode::PullUp);
SetClockRate(EMMC_BASE_CLOCK, EMMC_CLOCK);
Command(EmmcCmd::GoIdle);
UINT op_cond=Command(EmmcCmd::SendOpCond, 0);
for(UINT retry=0; retry<5; retry++)
	{
	if(FlagHelper::Get(op_cond, OP_COND_SUCCESS))
		break;
	Task::Sleep(10);
	op_cond=Command(EmmcCmd::SendOpCond, OP_COND_3V3);
	}
if(!FlagHelper::Get(op_cond, OP_COND_SUCCESS))
	throw DeviceNotReadyException();
UINT rel_addr=Command(EmmcCmd::SendRelAddr);
UINT rca=BitHelper::Get(rel_addr, RELADDR_RCA);
SelectCard(rca);
SetRegister(CCCR_SPEED_CTRL, SPEED_CTRL_EHS);
SetRegister(CCCR_BUS_IFC, BUS_IFC_32BIT);
IoHelper::Set(m_Device->CTRL0, CTRL0_HCTL_HS_EN|CTRL0_HCTL_DWIDTH4);
WriteRegister(CCCR_BLKSIZE_FN1, EMMC_BLOCK_SIZE[1]);
WriteRegister(CCCR_IOENABLE, FN1_BIT);
PollRegister(CCCR_IOREADY, FN1_BIT, FN1_BIT);
WriteRegister(SB_PULLUPS, 0);
ResetDevice(WIFI_ARM_BASE, ARM_IOCTRL_HALT);
WIFI_FIRMWARE const& firmware=WifiFirmware::Get();
WriteBackplane(ARM_RAM_BASE, firmware.Image, firmware.ImageSize);
WriteBackplane(ARM_RAM_BASE+ARM_RAM_SIZE-firmware.ConfigSize, firmware.Config, firmware.ConfigSize);
WriteBackplane(ARM_RESET_VECTOR, firmware.Image[0]);
ResetDevice(WIFI_ARM_BASE, 0);
PollRegister(SB_CLK_CSR, CLK_CSR_HT_AVAIL, CLK_CSR_HT_AVAIL);
WriteRegister(SB_CLK_CSR, CLK_CSR_HT_FORCE);
WriteBackplane(SDIO_MBOX_DATA_OUT, MBOX_DATA_VER);
WriteBackplane(SDIO_INT_MASK, SDIO_INT_HOST_MASK);
WriteBackplane(SDIO_INT_STATUS, ~0U);
UINT block_size=EMMC_BLOCK_SIZE[FN2];
WriteRegister(CCCR_BLKSIZE_FN2_0, (BYTE)block_size);
WriteRegister(CCCR_BLKSIZE_FN2_1, (BYTE)(block_size>>8));
WriteRegister(CCCR_INT_EN, FN2_BIT|FN1_BIT|FN0_BIT);
SetRegister(CCCR_IOENABLE, FN2_BIT);
PollRegister(CCCR_IOREADY, FN2_BIT, FN2_BIT);
WriteLock lock(m_Mutex);
while(1)
	{
	UINT int_status=ReadBackplane(SDIO_INT_STATUS);
	UINT flags=BitHelper::Get(int_status, SDIO_INT_HOST_MASK);
	if(!flags)
		{
		lock.Unlock();
		SpinLock spin_lock(EmmcHost::m_CriticalSection);
		IoHelper::Write(m_Device->IRQ, IRQF_CARD);
		IoHelper::Set(m_Device->IRQ_MASK, IRQF_CARD);
		IoHelper::Set(m_Device->IRQ_EN, IRQF_CARD);
		m_CardIrq.Wait(spin_lock);
		lock.Lock();
		continue;
		}
	WriteBackplane(SDIO_INT_STATUS, flags);
	while(flags)
		{
		UINT lsb=Cpu::CountTrailingZeros(flags);
		UINT flag=1U<<lsb;
		BitHelper::Clear(flags, flag);
		switch(flag)
			{
			case SDIO_INT_FRAME:
				{
				ReadPackets();
				break;
				}
			case SDIO_INT_MAILBOX:
				{
				ReadMailBox();
				break;
				}
			default:
				{
				throw NotImplementedException();
				}
			}
		}
	}
}

VOID WifiSdio::SetBackplane(UINT addr)
{
addr&=~SB_WND_MASK;
if(m_Window==addr)
	return;
m_Window=addr;
WriteRegister(SB_WINDOW_0, (BYTE)(addr>>8));
WriteRegister(SB_WINDOW_1, (BYTE)(addr>>16));
WriteRegister(SB_WINDOW_2, (BYTE)(addr>>24));
}

VOID WifiSdio::SetRegister(SDIO_REG const& reg, BYTE mask, BYTE set)
{
BYTE value=ReadRegister(reg);
BitHelper::Clear(value, mask);
BitHelper::Set(value, set);
WriteRegister(reg, value);
}

VOID WifiSdio::WriteBackplane(UINT addr, UINT value)
{
SetBackplane(addr);
addr&=SB_WND_MASK;
UINT arg=IO_RW_WRITE;
BitHelper::Set(arg, IO_RW_FUNC, FN1);
BitHelper::Set(arg, IO_RW_ADDR, SB_ADDR_32BIT|addr);
BitHelper::Set(arg, IO_RW_COUNT, sizeof(UINT));
Command(EmmcCmd::IoWriteSingle, arg, nullptr, &value, 1, sizeof(UINT));
}

VOID WifiSdio::WriteBackplane(UINT addr, UINT const* buf, UINT size)
{
size=TypeHelper::AlignUp(size, sizeof(UINT));
auto src=(BYTE*)buf;
while(size)
	{
	SetBackplane(addr);
	UINT wnd_pos=addr&SB_WND_MASK;
	UINT copy=TypeHelper::Min(size, SB_WND_SIZE-wnd_pos);
	IoRwExtended(FN1, IO_RW_WRITE|IO_RW_INCR, SB_ADDR_32BIT|wnd_pos, src, copy);
	addr+=copy;
	src+=copy;
	size-=copy;
	}
}

SIZE_T WifiSdio::WriteData(VOID const* buf, SIZE_T size)
{
auto src=(BYTE*)buf;
UINT write=size;
while(write)
	{
	UINT copy=TypeHelper::Min(write, WIFI_PACKET_MAX);
	IoRwExtended(FN2, IO_RW_WRITE, 0, src, copy);
	src+=copy;
	write-=copy;
	}
return size;
}

VOID WifiSdio::WriteRegister(SDIO_REG const& reg, BYTE value)
{
UINT arg=IO_RW_WRITE;
BitHelper::Set(arg, IO_RW_FUNC, reg.Function);
BitHelper::Set(arg, IO_RW_ADDR, reg.Address);
BitHelper::Set(arg, IO_RW_DATA, value);
Command(EmmcCmd::IoRwDirect, arg);
}

}}