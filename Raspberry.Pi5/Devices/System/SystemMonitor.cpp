//===================
// SystemMonitor.cpp
//===================

#include "SystemMonitor.h"


//=======
// Using
//=======

#include "Concurrency/ServiceTask.h"
#include "Devices/System/Cpu.h"
#include "Math/LinearHelper.h"

using namespace Concurrency;
using namespace Devices::Gpio;
using namespace Math;


//===========
// Namespace
//===========

namespace Devices {
	namespace System {


//==========
// Settings
//==========

const BYTE PIN_FAN=11;

const UINT CPU_TEMP[]	={ 0,   30,   40,   50,   60, 1000 };
const UINT FAN_SPEED[]	={ 0,    0, 1000, 1500, 2000, 2000 };


//==========================
// Con-/Destructors Private
//==========================

SystemMonitor::SystemMonitor():
m_This(this)
{
m_Console=Console::Create();
m_Console->AddCommand("sysmon", this, &SystemMonitor::OnConsoleRequest);
m_GpioHost=GpioHost::Create(GpioHostId::Gpio2);
m_PwmHost=PwmHost::Create(PwmHostId::Pwm1);
m_ServiceTask=ServiceTask::Create(this, &SystemMonitor::ServiceTask, "sysmon");
m_ServiceTask->Run();
}


//================
// Common Private
//================

VOID SystemMonitor::OnConsoleRequest()
{
UINT cpu_temp=Cpu::GetTemperature();
Console::Print("CPU: %u°C\n", cpu_temp);
}

VOID SystemMonitor::ServiceTask()
{
m_PwmHost->SetChannel(PwmChannel::Ch3, PwmMode::Invert);
m_GpioHost->SetPinMode(PIN_FAN, Rp1PinMode::Alt0, GpioPullMode::PullDown);
while(1)
	{
	UINT cpu_temp=Cpu::GetTemperature();
	UINT fan_speed=0;
	LinearHelper::Map(CPU_TEMP, FAN_SPEED, TypeHelper::ArraySize(CPU_TEMP), cpu_temp, &fan_speed);
	m_PwmHost->SetDuty(PwmChannel::Ch3, fan_speed);
	Task::Sleep(500);
	}
}

}}