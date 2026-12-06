//===========
// WifiSpi.h
//===========

#pragma once


//=======
// Using
//=======

#include "Devices/Wifi/Wifi.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Wifi {


//=====
// SPI
//=====

const FN0_32 SPI_CTRL					=0x00;
const FN0_16 SPI_INTS					=0x04;
const FN0_16 SPI_INTE					=0x06;
const FN0_32 SPI_STATUS					=0x08;
const FN0_32 SPI_TEST					=0x14;
const FN0_08 SPI_RESP_DELAY_F1			=0x1D;

const UINT SPI_CTRL_STATUS_IRQ			=(1<<17);
const UINT SPI_CTRL_RESP_DELAY			=(1<<10);
const UINT SPI_CTRL_WAKEUP				=(1<<7);
const UINT SPI_CTRL_IRQL_HIGH			=(1<<5);
const UINT SPI_CTRL_HIGH_SPEED			=(1<<4);
const UINT SPI_CTRL_BIG_ENDIAN			=(1<<1);
const UINT SPI_CTRL_32BIT				=(1<<0);

const UINT SPI_CTRL_DEFAULT=
	SPI_CTRL_STATUS_IRQ|
	SPI_CTRL_RESP_DELAY|
	SPI_CTRL_WAKEUP|
	SPI_CTRL_IRQL_HIGH|
	SPI_CTRL_HIGH_SPEED|
	SPI_CTRL_BIG_ENDIAN|
	SPI_CTRL_32BIT;

const WORD SPI_INT_F3					=(1<<11);
const WORD SPI_INT_F2					=(1<<10);
const WORD SPI_INT_F1					=(1<<9);
const WORD SPI_INT_GSPI_PKT_AVAIL		=(1<<8);
const WORD SPI_INT_F1_OVERFLOW			=(1<<7);
const WORD SPI_INT_F3_PKT_AVAIL			=(1<<6);
const WORD SPI_INT_F2_PKT_AVAIL			=(1<<5);
const WORD SPI_INT_DATA_ERR				=(1<<4);
const WORD SPI_INT_CMD_ERR				=(1<<3);
const WORD SPI_INT_F2_F3_OVERFLOW		=(1<<2);
const WORD SPI_INT_F2_F3_UNDERFLOW		=(1<<1);
const WORD SPI_INT_DATA_UNAVAIL			=(1<<0);
const WORD SPI_INT_ERROR_MASK			=SPI_INT_F1_OVERFLOW|SPI_INT_DATA_ERR|SPI_INT_CMD_ERR|SPI_INT_F2_F3_OVERFLOW|SPI_INT_F2_F3_UNDERFLOW;
const WORD SPI_INT_DEFAULT_MASK			=SPI_INT_ERROR_MASK|SPI_INT_F2_PKT_AVAIL|SPI_INT_DATA_UNAVAIL;

const BITS SPI_STATUS_F2_PKT_LEN		={ 0x7FF, 9 };
const UINT SPI_STATUS_F2_PKT_AVAIL		=(1<<8);
const UINT SPI_STATUS_F2_RX_READY		=(1<<5);
const UINT SPI_STATUS_F2_IRQ			=(1<<3);
const UINT SPI_STATUS_OVERFLOW			=(1<<2);
const UINT SPI_STATUS_UNDERFLOW			=(1<<1);
const UINT SPI_STATUS_DATA_UNAVAIL		=(1<<0);
const UINT SPI_STATUS_ERROR_MASK		=SPI_STATUS_OVERFLOW|SPI_STATUS_UNDERFLOW;


//=========
// Command
//=========

const UINT CMD_WRITE		=(1<<31);
const UINT CMD_INCR			=(1<<30);
const BITS CMD_FN			={ 0x03, 28 };
const BITS CMD_ADDR			={ 0x1FFFF, 11 };
const BITS CMD_SIZE			={ 0x3FF, 0 };

inline UINT Swap16x2(UINT Value)
{
__asm inline volatile("rev16 %0, %0": "+l" (Value));
return Value;
}

}}