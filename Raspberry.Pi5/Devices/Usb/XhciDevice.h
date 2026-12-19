//==============
// XhciDevice.h
//==============

#pragma once


//=======
// Using
//=======

#include "Collections/Array.h"
#include "Devices/Pcie/PcieHost.h"
#include "Devices/Usb/Xhci.h"


//===========
// Namespace
//===========

namespace Devices::Usb {


//=============
// XHCI-Device
//=============

class XhciDevice: public Object
{
public:
	// Using
	using PcieHost=Devices::Pcie::PcieHost;
	using Rp1Irq=Devices::Pcie::Rp1Irq;
	using ScratchpadArray=Collections::Array<SIZE_T>;
	using SlotArray=Collections::Array<SIZE_T>;

	// Friends
	friend Object;

	// Con-/Destructors
	~XhciDevice();
	static inline Handle<XhciDevice> Create(SIZE_T Address, Rp1Irq Irq)
		{
		return Object::Create<XhciDevice>(Address, Irq);
		}

private:
	// Con-/Destructors
	XhciDevice(SIZE_T Address, Rp1Irq Irq);

	// Common
	VOID HandleInterrupt();
	VOID InitializePort(UINT Port);
	VOID InitializeScratchpad();
	SIZE_T m_Address;
	XHCI_CAP_REGS* m_Capability;
	XHCI_DB_REGS* m_Doorbell;
	XHCI_IR_REGS* m_Interrupter;
	Rp1Irq m_Irq;
	XHCI_OP_REGS* m_Operational;
	XHCI_PORT_REGS* m_Ports;
	UINT m_PortsCount;
	Handle<PcieHost> m_PcieHost;
	XHCI_RT_REGS* m_Runtime;
	BYTE* m_Scratchpad;
	Handle<ScratchpadArray> m_Scratchpads;
	Handle<SlotArray> m_Slots;
};

}