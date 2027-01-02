//==================
// RandomDevice.cpp
//==================

#include "RandomDevice.h"


//=======
// Using
//=======

#include "Devices/IoHelper.h"


//===========
// Namespace
//===========

namespace Devices::Random {


//===========
// Registers
//===========

typedef struct
{
UINT RES0[65];
RW32 ISR;
RW32 ICR;
RW32 CONFIG;
UINT RES1;
RW32 DATA[6];
RW32 SRC;
RW32 SAMPLE_CNT;
}TRNG_REGS;

static const UINT STATUS_VALID=(1<<0);

static const UINT SRC_EN=(1<<0);


//========
// Common
//========

UINT RandomDevice::GetValue()
{
auto rng=(TRNG_REGS*)TRNG_BASE;
IoHelper::Wait(rng->ISR, STATUS_VALID, STATUS_VALID);
UINT value=IoHelper::Read(rng->DATA[0]);
IoHelper::Write(rng->ICR, STATUS_VALID);
return value;
}


//==========================
// Con-/Destructors Private
//==========================

RandomDevice::RandomDevice()
{
auto rng=(TRNG_REGS*)TRNG_BASE;
IoHelper::Write(rng->SRC, SRC_EN);
}

}