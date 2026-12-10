//==========
// System.h
//==========

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//======================
// Forward-Declarations
//======================

namespace Concurrency
{
class Scheduler;
}


//===========
// Namespace
//===========

namespace Devices {
	namespace System {


//=======
// Reset
//=======

enum class ResetDevice
{
None=0
};


//========
// System
//========

class System
{
public:
	// Using
	using Scheduler=Concurrency::Scheduler;

	// Friends
	friend Scheduler;

	// Common
	static VOID Enable(ResetDevice Device);
	[[noreturn]] static VOID PowerOff();
	[[noreturn]] static VOID Reset();
	[[noreturn]] static VOID Restart();

private:
	// Common
	static VOID Initialize();
};

}}