//=========
// PL011.h
//=========

#pragma once


//=======
// Using
//=======

#include "Devices/IoHelper.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Serial {


//==========
// Settings
//==========

const UINT PL011_RX_BYTES=48;
const UINT PL011_TX_BYTES=32;


//===========
// Baud-Rate
//===========

enum class BaudRate: UINT
{
Baud57600=57600,
Baud74880=74880,
Baud115200=115200,
Baud230400=230400,
Baud460800=460800,
Baud921600=921600
};

inline UINT BAUD_INT(UINT clock, UINT baud)
{
return clock/(baud<<4);
}

inline UINT BAUD_FRAC(UINT clock, UINT baud)
{
UINT baud16=baud<<4;
UINT rem=clock%baud16;
return (rem*64+baud16/2)/baud16;
}


//===========
// Registers
//===========

typedef struct
{
RW32 DATA;
RW32 STATUS;
RW32 RES0[4];
RW32 FLAGS;
RW32 RES1;
RW32 ILPR;
RW32 IBRD;
RW32 FBRD;
RW32 LCRH;
RW32 CTRL;
RW32 IFLS;
RW32 IMSC;
RW32 RIS;
RW32 MIS;
RW32 ICR;
RW32 DMACR;
}PL011_REGS;

const UINT CTRL_RX_ENABLE		=(1<<9);
const UINT CTRL_TX_ENABLE		=(1<<8);
const UINT CTRL_ENABLE			=(1<<0);

const UINT FLAG_TX_EMPTY		=(1<<7);
const UINT FLAG_RX_FULL			=(1<<6);
const UINT FLAG_TX_FULL			=(1<<5);
const UINT FLAG_RX_EMPTY		=(1<<4);
const UINT FLAG_BUSY			=(1<<3);

const BITS IFLS_RXIFSEL			={ 7, 3 };
const BITS IFLS_TXIFSEL			={ 7, 0 };
const UINT IFLS_IFSEL_1_8		=0;
const UINT IFLS_IFSEL_1_4		=1;
const UINT IFLS_IFSEL_1_2		=2;
const UINT IFLS_IFSEL_3_4		=3;
const UINT IFLS_IFSEL_7_8		=4;

const UINT IMSC_INT_OE			=(1<<10);
const UINT IMSC_INT_RT			=(1<<6);
const UINT IMSC_INT_TX			=(1<<5);
const UINT IMSC_INT_RX			=(1<<4);

const UINT LCRH_WORD_LEN_8		=(3<<5);
const UINT LCRH_FIFO_ENABLE		=(1<<4);

}}