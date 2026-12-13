//============
// PcieHost.h
//============

#pragma once


//=======
// Using
//=======

#include "Concurrency/CriticalSection.h"
#include "Concurrency/Signal.h"
#include "Concurrency/Task.h"
#include "Devices/Pcie/Pcie.h"
#include "Callable.h"
#include "Global.h"


//===========
// Namespace
//===========

namespace Devices {
	namespace Pcie {


//===========
// Pcie-Host
//===========

class PcieHost: public Global<PcieHost>
{
public:
	// Using
	using CriticalSection=Concurrency::CriticalSection;
	using InterruptHandler=Callable<VOID>;
	using Mutex=Concurrency::Mutex;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<PcieHost> Create() { return Global::Create(); }

	// Common
	VOID Enable();
	static inline SIZE_T GetDmaAddress(VOID* Buffer) { return (SIZE_T)Buffer|DMA_OFFSET; }
	static inline SIZE_T GetDmaAddress(SIZE_T Address) { return Address|DMA_OFFSET; }
	VOID SetInterruptHandler(Rp1Irq Irq, nullptr_t);
	VOID SetInterruptHandler(Rp1Irq Irq, VOID (*Procedure)());
	template <class owner_t> inline VOID SetInterruptHandler(Rp1Irq Irq, owner_t* Owner, VOID (owner_t::*Procedure)())
		{
		auto handler=CallableMemberFunction<owner_t, VOID>::Create(Owner, Procedure);
		SetInterruptHandlerInternal(Irq, handler);
		}

private:
	// Flags
	enum class PcieFlags
		{
		None=0,
		Ready=1
		};

	// Con-/Destructors
	PcieHost();

	// Common
	VOID EnableDevice(UINT Id, BYTE Slot, BYTE Function);
	UINT EncodeBarSize(UINT64 Size);
	VOID HandleInterrupt();
	VOID Initialize();
	BOOL IsConnected();
	SIZE_T MapConfiguration(UINT Bus, UINT Slot, UINT Function);
	VOID MdioWrite(UINT Port, BYTE Register, WORD Value);
	VOID SetInterruptHandlerInternal(Rp1Irq Irq, InterruptHandler* Handler)noexcept;
	VOID SetOutboundWindow(UINT Id, SIZE_T CpuAddress, SIZE_T PcieAddress, SIZE_T Size);
	CriticalSection m_CriticalSection;
	PcieFlags m_Flags;
	Handle<InterruptHandler> m_IrqHandlers[RP1_IRQ_COUNT];
	Mutex m_Mutex;
	Handle<PcieHost> m_This;
};

}}