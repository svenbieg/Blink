//=============
// PwmHost.cpp
//=============

#include "PwmHost.h"


//=======
// Using
//=======

#include "Concurrency/WriteLock.h"
#include "Devices/Timers/Clocks.h"
#include "Devices/IoHelper.h"

using namespace Concurrency;
using namespace Devices::Timers;


//===========
// Namespace
//===========

namespace Devices {
	namespace Gpio {


//==========
// Settings
//==========

const UINT PWM_CHANNELS			=4;
const UINT PWM_FREQ				=25'000;
const UINT PWM_RANGE			=2000;

const UINT CLK_FREQ				=PWM_FREQ*PWM_RANGE;

const SIZE_T PWM_BASE[2]		={ RP1_PWM0_BASE, RP1_PWM1_BASE };
const Rp1Clock PWM_CLOCK[2]		={ Rp1Clock::Pwm0, Rp1Clock::Pwm1 };


//===========
// Registers
//===========

typedef struct
{
RW32 CTRL;
RW32 RANGE;
RW32 PHASE;
RW32 DUTY;
}PWM_CH_REGS;

const UINT CH_CTRL_POP_FIFO		=(1<<8);
const UINT CH_CTRL_INVERT		=(1<<3);
const BITS CH_CTRL_MODE			={ 0x7, 0 };

const UINT MODE_TRAILING_EDGE	=1;

typedef struct
{
RW32 GLOBAL_CTRL;
RW32 FIFO_CTRL;
RW32 COMMON_RANGE;
RW32 COMMON_DUTY;
RW32 DUTY_FIFO;
PWM_CH_REGS CHANNEL[PWM_CHANNELS];
RW32 INTR;
RW32 INTE;
RW32 INTF;
RW32 INTS;
}PWM_REGS;

const UINT GLOBAL_CTRL_UPDATE		=(1U<<31);
const UINT GLOBAL_CTRL_EN_MASK		=0xF;


//==================
// Con-/Destructors
//==================

Handle<PwmHost> PwmHost::Create(PwmHostId pwm_id)
{
UINT id=(UINT)pwm_id;
WriteLock lock(s_Mutex);
if(s_PwmHosts[id])
	return s_PwmHosts[id];
s_PwmHosts[id]=Object::Create<PwmHost>(pwm_id);
return s_PwmHosts[id];
}


//========
// Common
//========

VOID PwmHost::Enable()
{
WriteLock lock(m_Mutex);
Initialize();
}

VOID PwmHost::SetChannel(PwmChannel channel, PwmMode mode)
{
WriteLock lock(m_Mutex);
Initialize();
UINT ch=(UINT)channel;
auto pwm=(PWM_REGS*)PWM_BASE[m_Id];
auto pwm_ch=(PWM_CH_REGS*)&pwm->CHANNEL[ch];
UINT ctrl=0;//CH_CTRL_POP_FIFO;
BitHelper::Set(ctrl, CH_CTRL_MODE, MODE_TRAILING_EDGE);
if(mode==PwmMode::Invert)
	BitHelper::Set(ctrl, CH_CTRL_INVERT);
IoHelper::Write(pwm_ch->CTRL, ctrl);
IoHelper::Write(pwm_ch->DUTY, 0);
IoHelper::Write(pwm_ch->PHASE, 0);
IoHelper::Write(pwm_ch->RANGE, PWM_RANGE);
UINT global_ctrl=IoHelper::Read(pwm->GLOBAL_CTRL);
BitHelper::Set(global_ctrl, 1U<<ch);
BitHelper::Set(global_ctrl, GLOBAL_CTRL_UPDATE);
IoHelper::Write(pwm->GLOBAL_CTRL, global_ctrl);
}

VOID PwmHost::SetDuty(PwmChannel channel, UINT duty)
{
UINT ch=(UINT)channel;
WriteLock lock(m_Mutex);
Initialize();
auto pwm=(PWM_REGS*)PWM_BASE[m_Id];
UINT global_ctrl=IoHelper::Read(pwm->GLOBAL_CTRL);
if(!BitHelper::Get(global_ctrl, 1U<<ch))
	throw DeviceNotReadyException();
auto pwm_ch=(PWM_CH_REGS*)&pwm->CHANNEL[ch];
IoHelper::Write(pwm_ch->DUTY, duty);
BitHelper::Set(global_ctrl, GLOBAL_CTRL_UPDATE);
IoHelper::Write(pwm->GLOBAL_CTRL, global_ctrl);
}


//==========================
// Con-/Destructors Private
//==========================

PwmHost::PwmHost(PwmHostId id):
m_Flags(PwmFlags::None),
m_Id((UINT)id),
m_This(this)
{
m_PcieHost=PcieHost::Create();
}


//================
// Common Private
//================

VOID PwmHost::Initialize()
{
if(FlagHelper::Get(m_Flags, PwmFlags::Ready))
	return;
m_PcieHost->Enable();
auto clock=PWM_CLOCK[m_Id];
Clocks::Enable(clock, CLK_FREQ);
FlagHelper::Set(m_Flags, PwmFlags::Ready);
}

Mutex PwmHost::s_Mutex;
PwmHost* PwmHost::s_PwmHosts[HOST_COUNT]={ nullptr };

}}