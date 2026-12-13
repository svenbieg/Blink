//================
// SerialPort.cpp
//================

#include "SerialPort.h"


//=======
// Using
//=======

#include "Concurrency/ServiceTask.h"
#include "Devices/Gpio/Gpio.h"
#include "Devices/System/Interrupts.h"
#include "Devices/Timers/Clocks.h"

using namespace Concurrency;
using namespace Devices::Gpio;
using namespace Devices::Pcie;
using namespace Devices::System;
using namespace Devices::Timers;
using namespace Storage;


//===========
// Namespace
//===========

namespace Devices {
	namespace Serial {


//==========
// Settings
//==========

const SIZE_T UART_BASE[]=
	{
	RP1_UART0_BASE,
	RP1_UART1_BASE,
	RP1_UART2_BASE,
	RP1_UART3_BASE,
	RP1_UART4_BASE
	};

const UINT UART_CLOCK=Clocks::XOSC_HZ;

const Rp1Irq UART_IRQ[]=
	{
	Rp1Irq::UArt0,
	Rp1Irq::UArt1,
	Rp1Irq::UArt2,
	Rp1Irq::UArt3,
	Rp1Irq::UArt4
	};

const Rp1PinMode UART_RX_MODE[]=
	{
	Rp1PinMode::Alt4,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2
	};

const GpioPin UART_RX_PIN[]=
	{
	GpioPin::Gpio15,
	GpioPin::Gpio1,
	GpioPin::Gpio5,
	GpioPin::Gpio9,
	GpioPin::Gpio13
	};

const Rp1PinMode UART_TX_MODE[]=
	{
	Rp1PinMode::Alt4,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2,
	Rp1PinMode::Alt2
	};

const GpioPin UART_TX_PIN[]=
	{
	GpioPin::Gpio14,
	GpioPin::Gpio0,
	GpioPin::Gpio4,
	GpioPin::Gpio8,
	GpioPin::Gpio12
	};


//==================
// Con-/Destructors
//==================

SerialPort::~SerialPort()
{
m_ServiceTask->Cancel();
}

Handle<SerialPort> SerialPort::Create(SerialPortId port_id, BaudRate baud)
{
WriteLock lock(s_Mutex);
UINT id=(UINT)port_id;
if(!s_SerialPorts[id])
	s_SerialPorts[id]=Object::Create<SerialPort>(port_id, baud);
return s_SerialPorts[id];
}


//==============
// Input-Stream
//==============

SIZE_T SerialPort::Available()
{
return m_InputBuffer->Available();
}

SIZE_T SerialPort::Read(VOID* buf, SIZE_T size)
{
auto dst=(BYTE*)buf;
for(SIZE_T pos=0; pos<size;)
	{
	SIZE_T available=m_InputBuffer->Available();
	if(!available)
		{
		m_InputSignal.Wait();
		continue;
		}
	SIZE_T copy=size-pos;
	SIZE_T read=m_InputBuffer->Read(&dst[pos], copy);
	pos+=read;
	}
return size;
}


//===============
// Output-Stream
//===============

VOID SerialPort::Flush()
{
m_OutputBuffer->Flush();
SpinLock lock(m_CriticalSection);
m_OutputSignal.Trigger();
}

SIZE_T SerialPort::Write(VOID const* buf, SIZE_T size)
{
return m_OutputBuffer->Write(buf, size);
}


//==========================
// Con-/Destructors Private
//==========================

SerialPort::SerialPort(SerialPortId id, BaudRate baud):
m_BaudRate((UINT)baud),
m_Id((UINT)id)
{
m_GpioHost=GpioHost::Create(GpioHostId::Gpio0);
m_InputBuffer=RingBuffer::Create(PL011_RX_BYTES*4);
m_OutputBuffer=StreamBuffer::Create(PL011_TX_BYTES*4);
auto name=String::Create("serial%u", m_Id);
m_ServiceTask=ServiceTask::Create(this, &SerialPort::ServiceTask, name);
m_ServiceTask->Run();
}


//==================
// Common Protected
//==================

UINT SerialPort::Release()noexcept
{
WriteLock lock(s_Mutex);
UINT ref_count=Cpu::InterlockedDecrement(&m_ReferenceCount);
if(ref_count==0)
	{
	s_SerialPorts[m_Id]=nullptr;
	delete this;
	}
return ref_count;
}


//================
// Common Private
//================

VOID SerialPort::OnInterrupt()
{
SpinLock lock(m_CriticalSection);
auto uart=(PL011_REGS*)UART_BASE[m_Id];
Status status=Status::Success;
UINT read=0;
while(!IoHelper::Read(uart->FLAGS, FLAG_RX_EMPTY))
	{
	UINT value=IoHelper::Read(uart->DATA);
	read++;
	if(!m_InputBuffer->Write((BYTE)value))
		{
		status=Status::BufferOverrun;
		break;
		}
	}
UINT mis=IoHelper::Read(uart->MIS);
IoHelper::Write(uart->ICR, mis);
if(read)
	m_InputSignal.Trigger(status);
m_OutputSignal.Trigger();
}

VOID SerialPort::ServiceTask()
{
auto tx_pin=UART_TX_PIN[m_Id];
auto tx_mode=UART_TX_MODE[m_Id];
auto rx_pin=UART_RX_PIN[m_Id];
auto rx_mode=UART_RX_MODE[m_Id];
m_GpioHost->SetPinMode((BYTE)tx_pin, tx_mode);
m_GpioHost->SetPinMode((BYTE)rx_pin, rx_mode, GpioPullMode::PullUp);
auto irq=UART_IRQ[m_Id];
Interrupts::SetHandler(irq, this, &SerialPort::OnInterrupt);
auto uart=(PL011_REGS*)UART_BASE[m_Id];
if(IoHelper::Read(uart->FLAGS, FLAG_BUSY))
	throw DeviceNotReadyException();
IoHelper::Write(uart->IMSC, 0);
IoHelper::Write(uart->ICR, 0x7FF);
IoHelper::Write(uart->IBRD, BAUD_INT(UART_CLOCK, m_BaudRate));
IoHelper::Write(uart->FBRD, BAUD_FRAC(UART_CLOCK, m_BaudRate));
IoHelper::Write(uart->LCRH, LCRH_WORD_LEN_8|LCRH_FIFO_ENABLE);
UINT ifls=0;
BitHelper::Set(ifls, IFLS_RXIFSEL, IFLS_IFSEL_3_4);
BitHelper::Set(ifls, IFLS_TXIFSEL, IFLS_IFSEL_1_4);
IoHelper::Write(uart->IFLS, ifls);
IoHelper::Write(uart->IMSC, IMSC_INT_OE|IMSC_INT_RT|IMSC_INT_TX|IMSC_INT_RX);
SpinLock lock(m_CriticalSection);
IoHelper::Set(uart->CTRL, CTRL_RX_ENABLE|CTRL_TX_ENABLE|CTRL_ENABLE);
while(1)
	{
	while(m_OutputBuffer->Available())
		{
		if(IoHelper::Read(uart->FLAGS, FLAG_TX_FULL))
			break;
		BYTE value=0;
		m_OutputBuffer->TryRead(&value, 1);
		IoHelper::Write(uart->DATA, value);
		}
	m_OutputSignal.Wait(lock);
	}
}

Mutex SerialPort::s_Mutex;
SerialPort* SerialPort::s_SerialPorts[SerialPort::PORT_COUNT]={ nullptr };

}}