//===========
// PwmHost.h
//===========

#pragma once


//=======
// Using
//=======

#include "Devices/Pcie/PcieHost.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//=======
// Hosts
//=======

enum class PwmHostId
{
Pwm0,
Pwm1
};


//==========
// Channels
//==========

enum class PwmChannel
{
Ch0,
Ch1,
Ch2,
Ch3
};


//======
// Mode
//======

enum class PwmMode
{
Default,
Invert
};


//==========
// PWM-Host
//==========

class PwmHost: public Object
{
public:
	// Settings
	static const UINT HOST_COUNT=2;

	// Using
	using Mutex=Concurrency::Mutex;
	using PcieHost=Devices::Pcie::PcieHost;

	// Friends
	friend Object;

	// Con-/Destructors
	static Handle<PwmHost> Create(PwmHostId Id);

	// Common
	VOID Enable();
	VOID SetChannel(PwmChannel Channel, PwmMode Mode);
	VOID SetDuty(PwmChannel Channel, UINT Duty);

private:
	// Flags
	enum class PwmFlags
		{
		None=0,
		Ready=1
		};

	// Con-/Destructors
	PwmHost(PwmHostId Id);

	// Common
	VOID Initialize();
	PwmFlags m_Flags;
	UINT m_Id;
	Mutex m_Mutex;
	Handle<PcieHost> m_PcieHost;
	Handle<PwmHost> m_This;
	static Mutex s_Mutex;
	static PwmHost* s_PwmHosts[HOST_COUNT];
};

}}