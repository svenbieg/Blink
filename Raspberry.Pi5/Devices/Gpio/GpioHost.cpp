//==============
// GpioHost.cpp
//==============

#include "GpioHost.h"


//=======
// Using
//=======

#include "Concurrency/SpinLock.h"
#include "Devices/IoHelper.h"

using namespace Concurrency;
using namespace Devices::Pcie;


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//==========
// Settings
//==========

const SIZE_T GPIO_BASE[]	={ RP1_GPIO0_BASE, RP1_GPIO1_BASE, RP1_GPIO2_BASE };
const SIZE_T PADS_BASE[]	={ RP1_PADS0_BASE, RP1_PADS1_BASE, RP1_PADS2_BASE };
const SIZE_T RIO_BASE[]		={ RP1_RIO0_BASE, RP1_RIO1_BASE, RP1_RIO2_BASE };
const Rp1Irq GPIO_IRQ[]		={ Rp1Irq::Gpio0, Rp1Irq::Gpio1, Rp1Irq::Gpio2 };


//===========
// Registers
//===========

typedef struct
{
RW32 STATUS;
RW32 CTRL;
}PIN_REGS;

const UINT CTRL_IRQRESET			=(1<<28);
const UINT CTRL_IRQMASK				=(0xF<<20);
const UINT CTRL_IRQMASK_EDGE_HIGH	=(1<<21);
const UINT CTRL_IRQMASK_EDGE_LOW	=(1<<20);
const BITS CTRL_INOVER				={ 3, 16 };
const BITS CTRL_OEOVER				={ 3, 14 };
const UINT CTRL_OEOVER_DISABLE		=2;
const UINT CTRL_OEOVER_ENABLE		=3;
const BITS CTRL_OUTOVER				={ 3, 12 };
const UINT CTRL_OUTOVER_LOW			=2;
const UINT CTRL_OUTOVER_HIGH		=3;
const BITS CTRL_FUNCSEL				={ 0x1F, 0 };
const UINT CTRL_FUNCSEL_DEFAULT		=5;

const UINT STATUS_INFILTERED		=(1<<18);

typedef struct
{
RW32 INTE;
RW32 INTF;
RW32 INTS;
}INT_REGS;

typedef struct
{
PIN_REGS PIN[GpioHost::PIN_COUNT];
RW32 INTR;
INT_REGS PROC[2];
INT_REGS PCIE;
}GPIO_REGS;

typedef struct
{
RW32 VSEL;
RW32 PIN[GpioHost::PIN_COUNT];
}PADS_REGS;

const UINT PADS_VSEL_3V3=0;
const UINT PADS_VSEL_1V8=1;

const UINT PADS_OUTPUT_DISABLE	=(1<<7);
const UINT PADS_INPUT_ENABLE	=(1<<6);
const BITS PADS_DRIVE			={ 0x3, 3 };
const UINT PADS_DRIVE_2MA		=0;
const UINT PADS_DRIVE_4MA		=1;
const UINT PADS_DRIVE_8MA		=2;
const UINT PADS_DRIVE_12MA		=3;
const BITS PADS_PULL			={ 0x3, 2 };
const UINT PADS_SCHMITT			=(1<<1);
const UINT PADS_SLEWFAST		=(1<<0);

typedef struct
{
RW32 RES0;
RW32 RES1;
RW32 READ;
RW32 RES2[1021];
RW32 XOR;
RW32 RES3[1023];
RW32 SET;
RW32 RES4[1023];
RW32 CLEAR;
RW32 RES5[1023];
}RIO_REGS;


//==================
// Con-/Destructors
//==================

Handle<GpioHost> GpioHost::Create(GpioHostId host_id)
{
UINT id=(UINT)host_id;
WriteLock lock(s_Mutex);
if(s_GpioHosts[id])
	return s_GpioHosts[id];
s_GpioHosts[id]=Object::Create<GpioHost>(host_id);
return s_GpioHosts[id];
}


//========
// Common
//========

BOOL GpioHost::DigitalRead(BYTE pin)
{
WriteLock lock(m_Mutex);
Initialize();
auto rio=(RIO_REGS*)RIO_BASE[m_Id];
UINT pin_mask=1UL<<pin;
return IoHelper::Read(rio->READ, pin_mask)!=0;
}

VOID GpioHost::DigitalWrite(BYTE pin, BOOL value)
{
WriteLock lock(m_Mutex);
Initialize();
auto rio=(RIO_REGS*)RIO_BASE[m_Id];
UINT pin_mask=1UL<<pin;
IoHelper::Set(value? rio->SET: rio->CLEAR, pin_mask);
}

VOID GpioHost::Enable()
{
WriteLock lock(m_Mutex);
Initialize();
}

VOID GpioHost::SetInterruptHandler(BYTE pin, nullptr_t)
{
SetInterruptHandlerInternal(pin, nullptr);
}

VOID GpioHost::SetInterruptHandler(BYTE pin, VOID (*proc)(), GpioIrqMode mode)
{
auto handler=CallableFunction<VOID>::Create(proc);
SetInterruptHandlerInternal(pin, handler, mode);
}

VOID GpioHost::SetPinMode(BYTE pin, Rp1PinMode mode, GpioPullMode pull_mode)
{
WriteLock lock(m_Mutex);
Initialize();
auto pads=(PADS_REGS*)PADS_BASE[m_Id];
auto gpio=(GPIO_REGS*)GPIO_BASE[m_Id];
UINT pad=IoHelper::Read(pads->PIN[pin]);
UINT ctrl=IoHelper::Read(gpio->PIN[pin].CTRL);
BitHelper::Set(pad, PADS_PULL, (UINT)pull_mode);
switch(mode)
	{
	case Rp1PinMode::Input:
		{
		BitHelper::Set(pad, PADS_OUTPUT_DISABLE);
		BitHelper::Set(pad, PADS_INPUT_ENABLE);
		BitHelper::Set(ctrl, CTRL_OEOVER, CTRL_OEOVER_DISABLE);
		BitHelper::Set(ctrl, CTRL_FUNCSEL, CTRL_FUNCSEL_DEFAULT);
		break;
		}
	case Rp1PinMode::Output:
		{
		BitHelper::Clear(pad, PADS_OUTPUT_DISABLE);
		BitHelper::Clear(pad, PADS_INPUT_ENABLE);
		BitHelper::Set(ctrl, CTRL_OEOVER, CTRL_OEOVER_ENABLE);
		BitHelper::Set(ctrl, CTRL_FUNCSEL, CTRL_FUNCSEL_DEFAULT);
		break;
		}
	default:
		{
		UINT func=(UINT)mode-(UINT)Rp1PinMode::Alt0;
		BitHelper::Clear(pad, PADS_OUTPUT_DISABLE);
		BitHelper::Set(pad, PADS_INPUT_ENABLE);
		BitHelper::Set(ctrl, CTRL_INOVER, 0);
		BitHelper::Set(ctrl, CTRL_OEOVER, 0);
		BitHelper::Set(ctrl, CTRL_OUTOVER, 0);
		BitHelper::Set(ctrl, CTRL_FUNCSEL, func);
		break;
		}
	}
IoHelper::Write(pads->PIN[pin], pad);
IoHelper::Write(gpio->PIN[pin].CTRL, ctrl);
}


//==========================
// Con-/Destructors Private
//==========================

GpioHost::GpioHost(GpioHostId id):
m_Flags(GpioFlags::None),
m_Id((UINT)id),
m_IrqMask(0),
m_This(this)
{
m_PcieHost=PcieHost::Create();
}


//================
// Common Private
//================

VOID GpioHost::HandleInterrupt()
{
auto gpio=(GPIO_REGS*)GPIO_BASE[m_Id];
UINT ints=gpio->PCIE.INTS;
while(ints)
	{
	UINT pin=Cpu::CountTrailingZeros(ints);
	UINT pin_mask=1UL<<pin;
	BitHelper::Clear(ints, pin_mask);
	SpinLock lock(m_CriticalSection);
	auto handler=m_IrqHandlers[pin];
	lock.Unlock();
	if(handler)
		handler->Call();
	IoHelper::Set(gpio->PIN[pin].CTRL, CTRL_IRQRESET);
	}
}

VOID GpioHost::Initialize()
{
if(FlagHelper::Get(m_Flags, GpioFlags::Ready))
	return;
m_PcieHost->Enable();
FlagHelper::Set(m_Flags, GpioFlags::Ready);
}

VOID GpioHost::SetInterruptHandlerInternal(BYTE pin, InterruptHandler* handler, GpioIrqMode mode)
{
assert(pin<PIN_COUNT);
WriteLock lock(m_Mutex);
Initialize();
UINT pin_mask=1UL<<pin;
auto gpio=(GPIO_REGS*)GPIO_BASE[m_Id];
if(handler)
	{
	if(m_IrqMask==0)
		m_PcieHost->SetInterruptHandler(GPIO_IRQ[m_Id], this, &GpioHost::HandleInterrupt);
	SpinLock spin_lock(m_CriticalSection);
	BitHelper::Set(m_IrqMask, pin_mask);
	m_IrqHandlers[pin]=handler;
	UINT flags=0;
	switch(mode)
		{
		case GpioIrqMode::Edge:
			{
			BitHelper::Set(flags, CTRL_IRQMASK_EDGE_HIGH);
			BitHelper::Set(flags, CTRL_IRQMASK_EDGE_LOW);
			break;
			}
		case GpioIrqMode::FallingEdge:
			{
			BitHelper::Set(flags, CTRL_IRQMASK_EDGE_LOW);
			break;
			}
		case GpioIrqMode::RisingEdge:
			{
			BitHelper::Set(flags, CTRL_IRQMASK_EDGE_HIGH);
			break;
			}
		}
	IoHelper::Write(gpio->PIN[pin].CTRL, flags);
	IoHelper::Set(gpio->PCIE.INTE, pin_mask);
	}
else
	{
	SpinLock spin_lock(m_CriticalSection);
	IoHelper::Clear(gpio->PCIE.INTE, pin_mask);
	IoHelper::Clear(gpio->PIN[pin].CTRL, CTRL_IRQMASK);
	BitHelper::Clear(m_IrqMask, pin_mask);
	m_IrqHandlers[pin]=nullptr;
	if(m_IrqMask==0)
		m_PcieHost->SetInterruptHandler(GPIO_IRQ[m_Id], nullptr);
	}
}

GpioHost* GpioHost::s_GpioHosts[HOST_COUNT]={ nullptr };
Mutex GpioHost::s_Mutex;

}}