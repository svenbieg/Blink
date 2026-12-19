//========
// Xhci.h
//========

#pragma once


//=======
// Using
//=======

#include "Devices/IoHelper.h"


//===========
// Namespace
//===========

namespace Devices::Usb {


//==========
// Settings
//==========

const UINT XHCI_PAGE_SIZE=4096;


//============
// Capability
//============

typedef struct
{
RW08 CAPLEN;
BYTE RES0;
RW16 HCIVER;
RW32 HCSPARAMS1;
RW32 HCSPARAMS2;
RW32 HCSPARAMS3;
RW32 HCCPARAMS;
RW32 DBOFF;
RW32 RTOFF;
}XHCI_CAP_REGS;

const BITS DBOFF							={ 0xFFFFFFFCUL, 0 };

const WORD HCIVER							=0x110;

const BITS HCSPARAMS1_MAX_PORTS				={ 0xFF, 24 };
const BITS HCSPARAMS1_MAX_SLOTS				={ 0xFF, 0 };

const BITS HCSPARAMS2_MAX_SCRATCHPAD_BUFS	={ 0x1F, 27 };

const BITS RTOFF							={ 0xFFFFFFE0UL, 0 };


//=============
// Operational
//=============

typedef struct
{
RW32 USBCMD;
RW32 USBSTS;
RW32 PAGESIZE;
UINT RES0[2];
RW32 DNCTRL;
RW32 CRCR;
RW32 CRCR_HI;
UINT RES1[4];
RW64 DCBAAP;
RW32 CONFIG;
UINT RES2[15];
RW32 PORTS_BASE;
}XHCI_OP_REGS;

const BITS CONFIG_MAX_SLOTS		={ 0xFF, 0 };

const UINT PAGESIZE_4K			=(1<<0);

const UINT PORTS_OFFSET			=0x400;

const UINT USBCMD_INTE			=(1<<2);
const UINT USBCMD_RUN			=(1<<0);


//======
// Port
//======

typedef struct
{
RW32 PORTSC;
RW32 PORTPMSC;
RW32 PORTLI;
RW32 RES;
}XHCI_PORT_REGS;

const UINT PORTSC_PP		=(1<<9);
const BITS PORTSC_PLS		={ 0xF, 5 };
const UINT PORTSC_OCA		=(1<<3);

enum
{
PORTSC_PLS_U0=0,
PORTSC_PLS_U1=1,
PORTSC_PLS_U2=2,
PORTSC_PLS_U3=3,
PORTSC_PLS_DISABLED=4,
PORTSC_PLS_RX_DETECT=5,
PORTSC_PLS_INACTIVE=6,
PORTSC_PLS_POLLING=7,
PORTSC_PLS_RECOVERY=8,
PORTSC_PLS_HOT_RESET=9,
PORTSC_PLS_COMPLIANCE_MODE=10,
PORTSC_PLS_TEST_MODE=11,
PORTSC_PLS_RESUME=15
};


//=========
// Runtime
//=========

typedef struct
{
RW32 MFINDEX;
UINT RES0[7];
RW32 IR0;
}XHCI_RT_REGS;


//=============
// Interrupter
//=============

typedef struct
{
RW32 IMAN;
RW32 IMOD;
RW32 ERSTSZ;
RW64 ERSTBA;
RW64 ERDP;
}XHCI_IR_REGS;


//==========
// Doorbell
//==========

typedef struct
{
UINT RES;
}XHCI_DB_REGS;


//======
// Slot
//======

typedef struct
{
struct
	{
	UINT RSTR: 20;
	UINT SPEED: 4;
	UINT RES0: 1;
	UINT MTT: 1;
	UINT HUB: 1;
	UINT ENTRIES: 5;
	};
struct
	{
	UINT MAX_EXIT_LATENCY: 16;
	UINT ROOT_HUB_PORT: 8;
	UINT PORTS_COUNT: 8;
	};
struct
	{
	UINT TT_SLOT: 8;
	UINT TT_PORT: 8;
	UINT TTT: 2;
	UINT RES1: 4;
	UINT IRQ_TARGET: 10;
	};
struct
	{
	UINT DEV_ADDR: 8;
	UINT RES2: 19;
	UINT SLOT_STATE: 5;
	};
UINT RES3[12];
}XHCI_SLOT_CTX;

static_assert(sizeof(XHCI_SLOT_CTX)==64);


//===========
// End-Point
//===========

typedef struct
{
struct
	{
	UINT EPSTATE: 3;
	UINT RES0: 5;
	UINT MULT: 2;
	UINT MAX_PSTREAMS: 5;
	UINT LSA: 1;
	UINT INTERVAL: 8;
	UINT RES1: 8;
	};
struct
	{
	UINT RES2: 1;
	UINT CERR: 2;
	UINT EPTYPE: 3;
	UINT RES3: 1;
	UINT HID: 1;
	UINT MAX_BURST_SIZE: 8;
	UINT MAX_PACKET_SIZE: 16;
	};
UINT64 TR_DEQUEUE_PTR;
struct
	{
	UINT AVG_TRB_LEN: 16;
	UINT MAX_ESIT_PAYLOAD: 16;
	};
UINT RES4[11];
}XHCI_EP_CTX;

static_assert(sizeof(XHCI_EP_CTX)==64);


//================
// Device-Context
//================

const UINT XHCI_MAX_ENDPOINTS=31;

typedef struct
{
XHCI_SLOT_CTX SLOT;
XHCI_EP_CTX ENDPOINTS[XHCI_MAX_ENDPOINTS];
}XHCI_DEV_CTX;


//=======================
// Input-Control-Context
//=======================

typedef struct
{
UINT DROP_FLAGS;
UINT ADD_FLAGS;
UINT RES[14];
}XHCI_INPUT_CTRL_CTX;


//===============
// Input-Context
//===============

typedef struct
{
XHCI_INPUT_CTRL_CTX CTRL;
XHCI_DEV_CTX DEV;
}XHCI_INPUT_CTX;


//============
// Event-Ring
//============

typedef struct
{
UINT64 RING_SEG_OFFSET;
UINT RING_SEG_SIZE;
UINT RES;
}XHCI_ERST_ENTRY;

}