//===============
// SystemTimer.h
//===============

#pragma once


//=======
// Using
//=======

#include "Concurrency/CriticalSection.h"
#include "Concurrency/Signal.h"
#include "Concurrency/Task.h"
#include "Devices/System/System.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Timers {


//==============
// System-Timer
//==============

class SystemTimer
{
public:
	// Using
	using CriticalSection=Concurrency::CriticalSection;
	using Signal=Concurrency::Signal;
	using System=Devices::System::System;
	using Task=Concurrency::Task;

	// Friends
	friend Object;
	friend System;

	// Common
	static inline UINT64 GetTickCount() { return Microseconds()/1000; }
	static UINT64 Microseconds();

private:
	// Settings
	static const UINT TICKS_MS=1000;

	// Common
	static VOID HandleInterrupt();
	static VOID ServiceTask();
	static VOID Start();
	static Signal s_Signal;
	static Handle<Task> s_ServiceTask;
};

}}