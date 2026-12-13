//==============
// SerialPort.h
//==============

#pragma once


//=======
// Using
//=======

#include "Concurrency/CriticalSection.h"
#include "Concurrency/Mutex.h"
#include "Devices/Gpio/GpioHost.h"
#include "Devices/Serial/PL011.h"
#include "Storage/Streams/StreamBuffer.h"
#include "Storage/RingBuffer.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Serial {


//=======
// Ports
//=======

enum class SerialPortId
{
Serial0,
Serial1,
Serial2,
Serial3,
Serial4
};


//=============
// Serial-Port
//=============

class SerialPort: public Object, public Storage::Streams::RandomAccessStream
{
public:
	// Settings
	static const UINT PORT_COUNT=5;

	// Using
	using CriticalSection=Concurrency::CriticalSection;
	using GpioHost=Devices::Gpio::GpioHost;
	using Mutex=Concurrency::Mutex;
	using RingBuffer=Storage::RingBuffer;
	using Signal=Concurrency::Signal;
	using StreamBuffer=Storage::Streams::StreamBuffer;
	using Task=Concurrency::Task;

	// Friends
	friend Object;

	// Con-/Destructors
	~SerialPort();
	static Handle<SerialPort> Create(SerialPortId Id=SerialPortId::Serial0, BaudRate Baud=BaudRate::Baud115200);

	// Input-Stream
	SIZE_T Available()override;
	SIZE_T Read(VOID* Buffer, SIZE_T Size)override;

	// Output-Stream
	VOID Flush()override;
	SIZE_T Write(VOID const* Buffer, SIZE_T Size)override;

protected:
	// Common
	UINT Release()noexcept override;

private:
	// Con-/Destructors
	SerialPort(SerialPortId Id, BaudRate Baud);

	// Common
	VOID OnInterrupt();
	VOID ServiceTask();
	UINT m_BaudRate;
	CriticalSection m_CriticalSection;
	UINT m_Id;
	Handle<RingBuffer> m_InputBuffer;
	Signal m_InputSignal;
	Handle<GpioHost> m_GpioHost;
	Handle<StreamBuffer> m_OutputBuffer;
	Signal m_OutputSignal;
	Handle<Task> m_ServiceTask;
	static Concurrency::Mutex s_Mutex;
	static SerialPort* s_SerialPorts[PORT_COUNT];
};

}}