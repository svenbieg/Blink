//==============
// GpioHelper.h
//==============

#pragma once


//=======
// Using
//=======

#include "Devices/Gpio/GpioHost.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//======
// Gpio
//======

class GpioHelper
{
public:
	// Using
	using InterruptHandler=Callable<VOID>;

	// Common
	static FLOAT AnalogRead(BYTE Pin);
	static BOOL DigitalRead(BYTE Pin);
	static BOOL DigitalRead(ArmPin Pin);
	static BOOL DigitalRead(GpioPin Pin);
	static VOID DigitalWrite(BYTE Pin, BOOL Value);
	static VOID DigitalWrite(ArmPin Pin, BOOL Value);
	static VOID DigitalWrite(GpioPin Pin, BOOL Value);
	static VOID SetInterruptHandler(BYTE Pin, nullptr_t);
	static VOID SetInterruptHandler(BYTE Pin, VOID (*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge);
	template <class owner_t> static inline VOID SetInterruptHandler(BYTE Pin, owner_t* Owner, VOID (owner_t::*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge)
		{
		auto handler=CallableMemberFunction<owner_t, VOID>::Create(Owner, Procedure);
		SetInterruptHandlerInternal(Pin, handler);
		}
	static VOID SetInterruptHandler(GpioPin Pin, nullptr_t);
	static VOID SetInterruptHandler(GpioPin Pin, VOID (*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge);
	template <class owner_t> static inline VOID SetInterruptHandler(GpioPin Pin, owner_t* Owner, VOID (owner_t::*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge)
		{
		auto handler=CallableMemberFunction<owner_t, VOID>::Create(Owner, Procedure);
		SetInterruptHandlerInternal((BYTE)Pin, handler);
		}
	static VOID SetPinMode(BYTE Pin, GpioPinMode Mode, GpioPullMode PullMode=GpioPullMode::None);
	static VOID SetPinMode(ArmPin Pin, ArmPinMode Mode, GpioPullMode PullMode=GpioPullMode::None);
	static VOID SetPinMode(GpioPin Pin, Rp1PinMode Mode, GpioPullMode PullMode=GpioPullMode::None);

private:
	// Common
	static VOID SetInterruptHandlerInternal(BYTE Pin, InterruptHandler* Handler);
};

}}