//=================
// SystemMonitor.h
//=================

#pragma once


//=======
// Using
//=======

#include "Devices/Gpio/GpioHost.h"
#include "Devices/Gpio/PwmHost.h"
#include "UI/Console.h"
#include "Global.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace System {


//================
// System-Monitor
//================

class SystemMonitor: public Global<SystemMonitor>
{
public:
	// Using
	using Console=UI::Console;
	using GpioHost=Devices::Gpio::GpioHost;
	using PwmHost=Devices::Gpio::PwmHost;
	using Task=Concurrency::Task;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<SystemMonitor> Create() { return Global::Create(); }

private:
	// Con-/Destructors
	SystemMonitor();

	// Common
	VOID OnConsoleRequest();
	VOID ServiceTask();
	Handle<Console> m_Console;
	Handle<GpioHost> m_GpioHost;
	Handle<PwmHost> m_PwmHost;
	Handle<Task> m_ServiceTask;
	Handle<SystemMonitor> m_This;
};

}}