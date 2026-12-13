//============
// GpioHost.h
//============

#pragma once


//=======
// Using
//=======

#include "Devices/Gpio/Gpio.h"
#include "Devices/Pcie/PcieHost.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//======================
// Forward-Declarations
//======================

class GpioHelper;


//=======
// Hosts
//=======

enum class GpioHostId
{
Gpio0,
Gpio1,
Gpio2
};


//===========
// Gpio-Host
//===========

class GpioHost: public Object
{
public:
	// Settings
	static const UINT HOST_COUNT=3;
	static const UINT PIN_COUNT=28;

	// Using
	using CriticalSection=Concurrency::CriticalSection;
	using InterruptHandler=Callable<VOID>;
	using Mutex=Concurrency::Mutex;
	using PcieHost=Devices::Pcie::PcieHost;

	// Friends
	friend GpioHelper;
	friend Object;

	// Con-/Destructors
	static Handle<GpioHost> Create(GpioHostId Id);

	// Common
	BOOL DigitalRead(BYTE Pin);
	VOID DigitalWrite(BYTE Pin, BOOL Value);
	VOID Enable();
	VOID SetInterruptHandler(BYTE Pin, nullptr_t);
	VOID SetInterruptHandler(BYTE Pin, VOID (*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge);
	template <class owner_t> VOID SetInterruptHandler(BYTE Pin, owner_t* Owner, VOID (owner_t::*Procedure)(), GpioIrqMode Mode=GpioIrqMode::Edge)
		{
		auto handler=CallableMemberFunction<owner_t, VOID>::Create(Owner, Procedure);
		SetInterruptHandlerInternal(Pin, handler, Mode);
		}
	VOID SetPinMode(BYTE Pin, Rp1PinMode Mode, GpioPullMode PullMode=GpioPullMode::None);

private:
	// Flags
	enum class GpioFlags
		{
		None=0,
		Ready=1
		};

	// Con-/Destructors
	GpioHost(GpioHostId Id);

	// Common
	VOID HandleInterrupt();
	VOID Initialize();
	VOID SetInterruptHandlerInternal(BYTE Pin, InterruptHandler* Handler, GpioIrqMode Mode=GpioIrqMode::Edge);
	CriticalSection m_CriticalSection;
	GpioFlags m_Flags;
	UINT m_Id;
	Handle<InterruptHandler> m_IrqHandlers[PIN_COUNT];
	UINT m_IrqMask;
	Mutex m_Mutex;
	Handle<PcieHost> m_PcieHost;
	Handle<GpioHost> m_This;
	static GpioHost* s_GpioHosts[HOST_COUNT];
	static Mutex s_Mutex;
};

}}