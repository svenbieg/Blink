//==================
// RandomDevice.cpp
//==================

#include "RandomDevice.h"


//=======
// Using
//=======

#include "Concurrency/Task.h"
#include "Devices/Timers/SystemTimer.h"
#include "Devices/IoHelper.h"

using namespace Concurrency;
using namespace Devices::Timers;


//===========
// Namespace
//===========

namespace Devices::Random {


//===========
// Registers
//===========

typedef struct
{
RW32 CTRL;
UINT RES0[2];
RW32 TOTAL_BIT_COUNT;
RW32 TOTAL_BIT_COUNT_THRESHOLD;
UINT RES1[3];
RW32 FIFO_DATA;
RW32 FIFO_COUNT;
}RNG200_REGS;

static const BITS CTRL_DIV_CTRL={ 0x3, 13 };
static const UINT CTRL_DIV_CTRL_DEFAULT=3;
static const UINT CTRL_RBGEN_MASK=0x1FFF;

static const UINT FIFO_COUNT_MASK=0xFF;

static const UINT TRESHOLD_DEFAULT=0x40000;


//========
// Common
//========

UINT RandomDevice::GetValue()
{
auto rng=(RNG200_REGS*)ARM_RNG_BASE;
IoHelper::Wait(rng->FIFO_COUNT, FIFO_COUNT_MASK, 100);
return IoHelper::Read(rng->FIFO_DATA);
}


//==========================
// Con-/Destructors Private
//==========================

RandomDevice::RandomDevice()
{
auto rng=(RNG200_REGS*)ARM_RNG_BASE;
IoHelper::Write(rng->TOTAL_BIT_COUNT_THRESHOLD, TRESHOLD_DEFAULT);
UINT ctrl=CTRL_RBGEN_MASK;
BitHelper::Set(ctrl, CTRL_DIV_CTRL, CTRL_DIV_CTRL_DEFAULT);
IoHelper::Write(rng->CTRL, ctrl);
UINT64 time=SystemTimer::GetTickCount();
UINT64 end=time+100;
while(time<end)
	{
	if(IoHelper::Read(rng->TOTAL_BIT_COUNT)>=32)
		return;
	Task::Sleep(10);
	time=SystemTimer::GetTickCount();
	}
throw TimeoutException();
}

}