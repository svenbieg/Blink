//================
// GpioHelper.cpp
//================

#include "GpioHelper.h"


//=======
// Using
//=======

#include "Devices/Gpio/GpioHost.h"
#include "Devices/Gpio/PwmHost.h"
#include "Devices/IoHelper.h"
#include "Devices/Peripherals.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//==========
// Settings
//==========

const UINT RP1_PIN_COUNT=28;


//===============
// ARM-Registers
//===============

typedef struct
{
RW32 RES0[1];
RW32 DATA0;
RW32 IODIR0;
}ARM_GPIO;

typedef struct
{
RW32 FSEL[7];
RW32 PULL[4];
}ARM_PINCTRL;


//========
// Common
//========

FLOAT GpioHelper::AnalogRead(BYTE pin)
{
throw NotImplementedException();
return 0.f;
}

BOOL GpioHelper::DigitalRead(BYTE pin)
{
if(pin<RP1_PIN_COUNT)
	return DigitalRead((GpioPin)pin);
return DigitalRead((ArmPin)pin);
}

BOOL GpioHelper::DigitalRead(ArmPin pin)
{
auto gpio=(ARM_GPIO*)ARM_GPIO1_BASE;
UINT id=(UINT)pin;
if(id>=32)
	{
	gpio=(ARM_GPIO*)ARM_GPIO2_BASE;
	id-=32;
	}
UINT mask=1UL<<id;
return IoHelper::Read(gpio->DATA0, mask)!=0;
}

BOOL GpioHelper::DigitalRead(GpioPin pin)
{
auto gpio=GpioHost::Create(GpioHostId::Gpio0);
return gpio->DigitalRead((BYTE)pin);
}

VOID GpioHelper::DigitalWrite(BYTE pin, BOOL value)
{
if(pin<RP1_PIN_COUNT)
	return DigitalWrite((GpioPin)pin, value);
return DigitalWrite((ArmPin)pin, value);
}

VOID GpioHelper::DigitalWrite(ArmPin arm_pin, BOOL value)
{
auto gpio=(ARM_GPIO*)ARM_GPIO1_BASE;
UINT pin=(UINT)arm_pin;
if(pin>=32)
	{
	gpio=(ARM_GPIO*)ARM_GPIO2_BASE;
	pin-=32;
	}
UINT mask=1UL<<pin;
UINT set=value? mask: 0;
IoHelper::Set(gpio->DATA0, mask, set);
}

VOID GpioHelper::DigitalWrite(GpioPin pin, BOOL value)
{
auto gpio=GpioHost::Create(GpioHostId::Gpio0);
return gpio->DigitalWrite((BYTE)pin, value);
}

VOID GpioHelper::SetInterruptHandler(BYTE pin, nullptr_t)
{
SetInterruptHandlerInternal(pin, nullptr);
}

VOID GpioHelper::SetInterruptHandler(BYTE pin, VOID (*proc)(), GpioIrqMode mode)
{
auto handler=CallableFunction<VOID>::Create(proc);
SetInterruptHandlerInternal(pin, handler);
}

VOID GpioHelper::SetInterruptHandler(GpioPin pin, nullptr_t)
{
SetInterruptHandlerInternal((BYTE)pin, nullptr);
}

VOID GpioHelper::SetInterruptHandler(GpioPin pin, VOID (*proc)(), GpioIrqMode mode)
{
auto handler=CallableFunction<VOID>::Create(proc);
SetInterruptHandlerInternal((BYTE)pin, handler);
}

VOID GpioHelper::SetPinMode(BYTE pin, GpioPinMode mode, GpioPullMode pull_mode)
{
assert(pin<RP1_PIN_COUNT);
return SetPinMode((GpioPin)pin, (Rp1PinMode)mode, pull_mode);
}

VOID GpioHelper::SetPinMode(ArmPin arm_pin, ArmPinMode mode, GpioPullMode pull_mode)
{
auto pin_ctrl=(ARM_PINCTRL*)ARM_PINCTRL1_BASE;
UINT pin=(UINT)arm_pin;
BYTE sel_reg=pin/8;
BYTE sel_shift=(pin%8)*4;
BITS sel_bits={ 0xF, sel_shift };
IoHelper::Set(pin_ctrl->FSEL[sel_reg], sel_bits, (UINT)mode);
UINT offset=pin+7;
BYTE pull_reg=offset/15;
BYTE pull_shift=(offset%15)*2;
BITS pull_bits={ 0x3, pull_shift };
IoHelper::Set(pin_ctrl->PULL[pull_reg], pull_bits, (UINT)pull_mode);
if(mode==ArmPinMode::Output)
	{
	auto gpio=(ARM_GPIO*)ARM_GPIO1_BASE;
	if(pin>32)
		{
		gpio=(ARM_GPIO*)ARM_GPIO2_BASE;
		pin-=32;
		}
	IoHelper::Set(gpio->IODIR0, 1UL<<pin, 0);
	}
}

VOID GpioHelper::SetPinMode(GpioPin pin, Rp1PinMode mode, GpioPullMode pull_mode)
{
auto gpio=GpioHost::Create(GpioHostId::Gpio0);
gpio->SetPinMode((BYTE)pin, mode, pull_mode);
}


//================
// Common Private
//================

VOID GpioHelper::SetInterruptHandlerInternal(BYTE pin, InterruptHandler* handler)
{
assert(pin<RP1_PIN_COUNT);
auto gpio=GpioHost::Create(GpioHostId::Gpio0);
gpio->SetInterruptHandlerInternal(pin, handler);
}

}}