//============
// Clocks.cpp
//============

#include "Clocks.h"


//=======
// Using
//=======

#include "Devices/IoHelper.h"
#include "Devices/Peripherals.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Timers {


//===========
// Registers
//===========

typedef struct
{
RW32 CTRL;
RW32 DIV_INT;
RW32 DIV_FRAC;
RW32 SEL;
}RP1_CLOCK_REGS;

const UINT CLK_CTRL_EN			=(1<<11);
const BITS CLK_CTRL_AUXSRC		={ 0x1F, 5 };

typedef struct
{
RW32 RES[5];
RP1_CLOCK_REGS CLOCK[28];
}RP1_CLOCKS_REGS;


//========
// Common
//========

VOID Clocks::Disable(Rp1Clock rp1_clock)
{
UINT id=(UINT)rp1_clock;
auto clocks=(RP1_CLOCKS_REGS*)RP1_CLOCKS_MAIN_BASE;
auto clock=&clocks->CLOCK[id];
IoHelper::Set(clock->CTRL, CLK_CTRL_EN, 0);
}

VOID Clocks::Enable(Rp1Clock rp1_clock, UINT freq)
{
Disable(rp1_clock);
UINT id=(UINT)rp1_clock;
auto clocks=(RP1_CLOCKS_REGS*)RP1_CLOCKS_MAIN_BASE;
auto clock=&clocks->CLOCK[id];
switch(rp1_clock)
	{
	case Rp1Clock::Pwm0:
	case Rp1Clock::Pwm1:
		{
		UINT64 div=(((UINT64)XOSC_HZ<<16)+freq/2)/freq;
		IoHelper::Write(clock->DIV_INT, (UINT)(div>>16));
		IoHelper::Write(clock->DIV_FRAC, TypeHelper::MakeLong(0, (WORD)div));
		UINT ctrl=IoHelper::Read(clock->CTRL);
		const BYTE AUXSRC_XOSC=2;
		BitHelper::Set(ctrl, CLK_CTRL_AUXSRC, AUXSRC_XOSC);
		IoHelper::Write(clock->CTRL, ctrl);
		IoHelper::Set(clock->CTRL, CLK_CTRL_EN);
		break;
		}
	default:
		throw NotImplementedException();
	}
}

}}