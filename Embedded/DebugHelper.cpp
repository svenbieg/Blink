//=================
// DebugHelper.cpp
//=================

#include "DebugHelper.h"

#ifdef _DEBUG


//=======
// Using
//=======

#include "Devices/System/Cpu.h"

using namespace Devices::System;


//========
// Common
//========

VOID DebugHelper::Breakpoint()
{
Cpu::Breakpoint();
}

VOID DebugHelper::Print(LPCSTR msg)
{
Console::Print(msg);
}

#endif
