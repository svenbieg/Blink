//=================
// SystemMonitor.h
//=================

#pragma once


//=======
// Using
//=======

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
	Handle<Task> m_ServiceTask;
	Handle<SystemMonitor> m_This;
};

}}