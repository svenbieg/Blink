//==========
// Clocks.h
//==========

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Timers {


//============
// RP1 Clocks
//============

enum class Rp1Clock
{
Sys				=0,
SlowSys			=1,
Dma				=3,
UArt			=4,
Ether			=5,
Pwm0			=6,
Pwm1			=7,
AudioIn			=8,
AudioOut		=9,
I2S				=10,
Mipi0Cfg		=11,
Mipi1Cfg		=12,
PcieAux			=13,
Usb0MicroFrame	=14,
Usb1MicroFrame	=15,
Usb0Suspend		=16,
Usb1Suspend		=17,
EtherTsu		=18,
Adc				=19,
SdioTimer		=20,
Gp0				=21,
Gp1				=22,
Gpio4			=22,
Gpio20			=22,
Gp2				=23,
Gpio5			=23,
Gpio18			=23,
Gpio21			=23,
Gp3				=24,
Gpio6			=24,
Gp4				=25,
Gp5				=26
};

enum class Rp1ClockSource: BYTE
{
None,
Xosc,			// 50MHz
PllSys,			// 200MHz
PllSysSec,		// 125MHz
PllSysPriPh,	// 100MHz
PllAudioCore,
PllAudio,
ClkSys,			// 200MHz
MipiDsi
};


//========
// Clocks
//========

class Clocks
{
public:
	// Settings
	static const UINT SYS_CLK_HZ	=1'500'000'000; // 1.5GHz
	static const UINT XOSC_HZ		=50'000'000; // 50MHz

	// Common
	static VOID Disable(Rp1Clock Clock);
	static VOID Enable(Rp1Clock Clock, UINT Frequency);
};

}}
