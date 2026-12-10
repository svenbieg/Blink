//===============
// SystemTimer.h
//===============

#pragma once


//=======
// Using
//=======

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
	static inline UINT GetTickCount() { return (UINT)GetTickCount64(); }
	static UINT64 GetTickCount64();
	static inline UINT Microseconds() { return (UINT)Microseconds64(); }
	static UINT64 Microseconds64();

private:
	// Common
	static VOID HandleInterrupt();
	static VOID ServiceTask();
	static VOID Start();
	static Handle<Task> s_ServiceTask;
	static Signal s_Signal;
};

}}