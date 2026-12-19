//================
// XhciDevice.cpp
//================

#include "XhciDevice.h"


//=======
// Using
//=======

using namespace Concurrency;


//===========
// Namespace
//===========

namespace Devices::Usb {


//==================
// Con-/Destructors
//==================

XhciDevice::~XhciDevice()
{
IoHelper::Clear(m_Operational->USBCMD, USBCMD_INTE|USBCMD_RUN);
m_PcieHost->SetInterruptHandler(m_Irq, nullptr);
MemoryHelper::Free(m_Scratchpad);
}


//==========================
// Con-/Destructors Private
//==========================

XhciDevice::XhciDevice(SIZE_T addr, Rp1Irq irq):
m_Address(addr),
m_Capability(nullptr),
m_Doorbell(nullptr),
m_Interrupter(nullptr),
m_Irq(irq),
m_Operational(nullptr),
m_Ports(nullptr),
m_PortsCount(0),
m_Runtime(nullptr),
m_Scratchpad(nullptr)
{
m_PcieHost=PcieHost::Create();
m_PcieHost->SetInterruptHandler(m_Irq, this, &XhciDevice::HandleInterrupt);
m_Capability=(XHCI_CAP_REGS*)m_Address;
if(IoHelper::Read(m_Capability->HCIVER)!=HCIVER)
	throw NotImplementedException();
BYTE cap_len=IoHelper::Read(m_Capability->CAPLEN);
UINT rt_off=IoHelper::Read(m_Capability->RTOFF, RTOFF);
UINT db_off=IoHelper::Read(m_Capability->DBOFF, DBOFF);
m_Operational=(XHCI_OP_REGS*)(m_Address+cap_len);
m_Runtime=(XHCI_RT_REGS*)(m_Address+rt_off);
m_Doorbell=(XHCI_DB_REGS*)(m_Address+db_off);
m_Ports=(XHCI_PORT_REGS*)((SIZE_T)m_Operational+PORTS_OFFSET);
m_PortsCount=IoHelper::Read(m_Capability->HCSPARAMS1, HCSPARAMS1_MAX_PORTS);
InitializeScratchpad();
UINT slots_count=IoHelper::Read(m_Capability->HCSPARAMS1, HCSPARAMS1_MAX_SLOTS);
IoHelper::Set(m_Operational->CONFIG, CONFIG_MAX_SLOTS, slots_count);
m_Slots=SlotArray::Create(slots_count+1);
auto slots=PcieHost::GetDmaAddress(m_Slots->Begin());
IoHelper::Write(m_Operational->DCBAAP, slots);
// Event-Ring...
IoHelper::Set(m_Operational->USBCMD, USBCMD_INTE|USBCMD_RUN);
for(UINT port=0; port<m_PortsCount; port++)
	InitializePort(port);
}


//================
// Common Private
//================

VOID XhciDevice::HandleInterrupt()
{
}

VOID XhciDevice::InitializePort(UINT port)
{
if(IoHelper::Read(m_Ports[port].PORTSC, PORTSC_OCA)) // Over-current
	{
	IoHelper::Clear(m_Ports[port].PORTSC, PORTSC_PP); // Power off
	return;
	}
}

VOID XhciDevice::InitializeScratchpad()
{
static_assert(XHCI_PAGE_SIZE==4096);
assert(IoHelper::Read(m_Operational->PAGESIZE, PAGESIZE_4K));
UINT scratchpad_count=IoHelper::Read(m_Capability->HCSPARAMS2, HCSPARAMS2_MAX_SCRATCHPAD_BUFS);
m_Scratchpad=(BYTE*)MemoryHelper::Allocate(XHCI_PAGE_SIZE); // Align scratchpad_count*sizeof(XHCI_PAGE_SIZE)
m_Scratchpads=ScratchpadArray::Create(scratchpad_count);
auto scratchpad=PcieHost::GetDmaAddress(m_Scratchpad);
for(UINT u=0; u<scratchpad_count; u++)
	m_Scratchpads->SetAt(u, scratchpad+u*XHCI_PAGE_SIZE);
}

}