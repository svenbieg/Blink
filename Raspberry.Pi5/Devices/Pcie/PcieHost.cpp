//==============
// PcieHost.cpp
//==============

#include "PcieHost.h"


//=======
// Using
//=======

#include "Concurrency/SpinLock.h"
#include "Concurrency/ServiceTask.h"
#include "Devices/System/Cpu.h"
#include "Devices/System/Interrupts.h"
#include "Devices/System/System.h"

using namespace Concurrency;
using namespace Devices::System;


//===========
// Namespace
//===========

namespace Devices {
	namespace Pcie {


//========
// Common
//========

VOID PcieHost::Enable()
{
WriteLock lock(m_Mutex);
Initialize();
}

VOID PcieHost::SetInterruptHandler(Rp1Irq irq, nullptr_t)
{
SetInterruptHandlerInternal(irq, nullptr);
}

VOID PcieHost::SetInterruptHandler(Rp1Irq irq, VOID (*proc)())
{
auto handler=CallableFunction<VOID>::Create(proc);
SetInterruptHandlerInternal(irq, handler);
}


//==========================
// Con-/Destructors Private
//==========================

PcieHost::PcieHost():
m_Flags(PcieFlags::None),
m_This(this)
{}


//================
// Common Private
//================

VOID PcieHost::EnableDevice(UINT id, BYTE slot, BYTE func)
{
auto pcie=(PCIE_REGS*)MapConfiguration(1, slot, func);
if(IoHelper::Read(pcie->CLASSREV, CLASSREV_CLASS)!=id)
	throw DeviceNotReadyException();
if(IoHelper::Read(pcie->HEADER_TYPE)!=HEADER_TYPE_NORMAL)
	throw DeviceNotReadyException();
IoHelper::Write(pcie->CACHE_LINE_SIZE, Cpu::CACHE_LINE_SIZE/4);
IoHelper::Write(pcie->BASE_LO, TypeHelper::LowLong(PCIE_OFFSET)|BASE_MEM_TYPE_64);
IoHelper::Write(pcie->BASE_HI, TypeHelper::HighLong(PCIE_OFFSET));
IoHelper::Write(pcie->IRQ_PIN, 1);
IoHelper::Write(pcie->CMD, CMD_MEMORY|CMD_MASTER|CMD_PARITY|CMD_SERR);
}

UINT PcieHost::EncodeBarSize(UINT64 size)
{
UINT bits=64-Cpu::CountLeadingZeros(size);
if(bits<12)
	return 0;
if(bits<16)
	return (bits-12)+0x1C; // 4kB..32kB
if(bits<38)
	return bits-15; // 64kB..32GB
return 0;
}

VOID PcieHost::HandleInterrupt()
{
auto intc=(rp1_intc_regs_t*)RP1_INTC_BASE;
UINT64 mask=IoHelper::Read(intc->INT_STAT);
while(mask)
	{
	UINT irq=Cpu::CountTrailingZeros(mask);
	UINT64 irq_mask=1ULL<<irq;
	BitHelper::Clear(mask, irq_mask);
	SpinLock lock(m_CriticalSection);
	auto handler=m_IrqHandlers[irq];
	lock.Unlock();
	if(handler)
		handler->Call();
	if(!BitHelper::Get(irq_mask, RP1_IRQ_EDGE_MASK))
		IoHelper::Write(intc->MSIX_CFG_SET[irq], MSIX_CFG_IACK);
	}
}

VOID PcieHost::Initialize()
{
if(FlagHelper::Get(m_Flags, PcieFlags::Ready))
	return;
auto pcie=(PCIE_HOST_REGS*)AXI_PCIE_HOST_BASE;
const BYTE regs[]={ 0x16, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x1E };
const WORD data[]={ 0x50B9, 0xBDA1, 0x0094, 0x97B4, 0x5030, 0x5030, 0x0007 };
MdioWrite(0, MDIO_REG_SET_ADDR_OFFSET, 0x1600);
for(UINT u=0; u<TypeHelper::ArraySize(regs); u++)
	MdioWrite(0, regs[u], data[u]);
Task::Sleep(10);
IoHelper::Set(pcie->PL_PHY_CTL_15, PL_PHY_CTL_15_CLOCK_PERIOD, PL_PHY_CTL_15_CLOCK_PERIOD_DEFAULT);
UINT misc_ctrl=IoHelper::Read(pcie->MISC_CTRL);
BitHelper::Set(misc_ctrl, MISC_CTRL_CFG_READ_UR_MODE|MISC_CTRL_RCB_MPS_MODE|MISC_CTRL_SCB_ACCESS_EN);
BitHelper::Set(misc_ctrl, MISC_CTRL_MAX_BURST_SIZE, MISC_CTRL_MAX_BURST_SIZE_256);
IoHelper::Write(pcie->MISC_CTRL, misc_ctrl);
IoHelper::Clear(pcie->AXI_INTF_CTRL, AXI_INTF_CTRL_REQFIFO_EN_QOS_PROP);
IoHelper::Clear(pcie->MISC_CTRL1, MISC_CTRL1_EN_VDM_QOS_CONTROL);
IoHelper::Set(pcie->MISC_CTRL1, MISC_CTRL1_EN_VDM_QOS_CONTROL);
const UINT QOS_MAP=0xBBAA9888U;
IoHelper::Write(pcie->VDM_PRIORITY_TO_QOS_MAP_LO, QOS_MAP);
IoHelper::Write(pcie->VDM_PRIORITY_TO_QOS_MAP_HI, QOS_MAP);
IoHelper::Write(pcie->CFG.TL_VDM_CTL1, 0);
IoHelper::Set(pcie->CFG.TL_VDM_CTL0, TL_VDM_CTL0_VDM_ENABLED|TL_VDM_CTL0_VDM_IGNORETAG|TL_VDM_CTL0_VDM_IGNOREVNDRID);
IoHelper::Write(pcie->RC_BAR2_CONFIG_LO, TypeHelper::LowLong(RBAR2_OFFSET)|EncodeBarSize(RBAR2_SIZE));
IoHelper::Write(pcie->RC_BAR2_CONFIG_HI, TypeHelper::HighLong(RBAR2_OFFSET));
UINT scb0_bits=64-Cpu::CountLeadingZeros(RBAR2_SIZE);
IoHelper::Set(pcie->MISC_CTRL, MISC_CTRL_SCB0_SIZE, scb0_bits-15);
IoHelper::Set(pcie->UBUS_CTRL, UBUS_CTRL_REPLY_ERR_DIS|UBUS_CTRL_REPLY_DECERR_DIS);
IoHelper::Write(pcie->AXI_READ_ERROR_DATA, 0xFFFFFFFF);
IoHelper::Write(pcie->UBUS_TIMEOUT, 0xB2D0000);
IoHelper::Write(pcie->RC_CONFIG_RETRY_TIMEOUT, 0xABA0000);
IoHelper::Set(pcie->CFG.PRIV1_LINK_CAPABILITY, PRIV1_LINKCAP_ASPM_SUPPORT, LINK_STATE_L0S|LINK_STATE_L1);
SetOutboundWindow(0, OUTWND_OFFSET, PCIE_OFFSET, OUTWND_SIZE);
IoHelper::Write(pcie->RC_BAR1_CONFIG_LO, TypeHelper::LowLong(RBAR1_OFFSET)|EncodeBarSize(RBAR1_SIZE));
IoHelper::Write(pcie->RC_BAR1_CONFIG_HI, TypeHelper::HighLong(RBAR1_OFFSET));
IoHelper::Write(pcie->UBUS_BAR1_CONFIG_REMAP, TypeHelper::LowLong(AXI_MSI_BASE)|UBUS_BAR_CONFIG_REMAP_ACCESS_EN);
IoHelper::Write(pcie->UBUS_BAR1_CONFIG_REMAP_HI, TypeHelper::HighLong(AXI_MSI_BASE));
IoHelper::Set(pcie->PCIE_CTRL, PCIE_CTRL_PERST);
Task::Sleep(100);
if(!IsConnected())
	throw DeviceNotReadyException();
IoHelper::Clear(pcie->HARD_DEBUG, HARD_DEBUG_CLKREQ_L1SS_EN);
auto bridge=(PCIE_REGS*)pcie;
assert(IoHelper::Read(bridge->CLASSREV, CLASSREV_CLASS)==CLASSREV_CLASS_HOST);
assert(IoHelper::Read(bridge->HEADER_TYPE)==HEADER_TYPE_BRIDGE);
IoHelper::Write(bridge->CACHE_LINE_SIZE, Cpu::CACHE_LINE_SIZE/4);
IoHelper::Write(bridge->SECONDARY_BUS, 1);
IoHelper::Write(bridge->SUBORDINATE_BUS, 1);
IoHelper::Write(bridge->MEM_BASE, 0);
IoHelper::Write(bridge->MEM_LIMIT, 0);
IoHelper::Write(bridge->BRIDGE_CTRL, BRIDGE_CTRL_PARITY);
IoHelper::Write(bridge->ROOT_CTRL, ROOT_CTRL_CRSSVE);
IoHelper::Write(bridge->CMD, CMD_MEMORY|CMD_MASTER|CMD_PARITY|CMD_SERR);
const UINT RP1_CLASS=0x20000;
EnableDevice(RP1_CLASS, 0, 0);
Interrupts::SetHandler(Irq::PcieHostIntA, this, &PcieHost::HandleInterrupt);
FlagHelper::Set(m_Flags, PcieFlags::Ready);
}

BOOL PcieHost::IsConnected()
{
auto pcie=(PCIE_HOST_REGS*)AXI_PCIE_HOST_BASE;
UINT status=IoHelper::Read(pcie->PCIE_STATUS);
if(!BitHelper::Get(status, PCIE_STATUS_DL_ACTIVE))
	return false;
if(!BitHelper::Get(status, PCIE_STATUS_PHYLINKUP))
	return false;
return true;
}

SIZE_T PcieHost::MapConfiguration(UINT bus, UINT slot, UINT func)
{
auto pcie=(PCIE_HOST_REGS*)AXI_PCIE_HOST_BASE;
UINT id=0;
BitHelper::Set(id, CFG_INDEX_BUS, bus);
BitHelper::Set(id, CFG_INDEX_SLOT, slot);
BitHelper::Set(id, CFG_INDEX_FUNC, func);
IoHelper::Write(pcie->CFG_INDEX, id);
Cpu::Delay(10);
return (SIZE_T)&pcie->CFG_DATA;
}

VOID PcieHost::MdioWrite(UINT port, BYTE reg, WORD value)
{
auto pcie=(PCIE_HOST_REGS*)AXI_PCIE_HOST_BASE;
UINT addr=0;
BitHelper::Set(addr, MDIO_CMD, MDIO_CMD_WRITE);
BitHelper::Set(addr, MDIO_PORT, port);
BitHelper::Set(addr, MDIO_REG, reg);
IoHelper::Write(pcie->DL_MDIO_ADDR, addr);
IoHelper::Read(pcie->DL_MDIO_ADDR);
UINT write=(UINT)value|MDIO_DATA_DONE;
IoHelper::Write(pcie->DL_MDIO_WR_DATA, write);
for(UINT retry=0; retry<100; retry++)
	{
	if(!IoHelper::Read(pcie->DL_MDIO_WR_DATA, MDIO_DATA_DONE))
		return;
	}
throw DeviceNotReadyException();
}

VOID PcieHost::SetInterruptHandlerInternal(Rp1Irq irq, InterruptHandler* handler)noexcept
{
WriteLock lock(m_Mutex);
Initialize();
auto intc=(rp1_intc_regs_t*)RP1_INTC_BASE;
UINT32 id=(UINT)irq;
UINT64 mask=1ULL<<id;
if(!handler)
	{
	IoHelper::Write(intc->MSIX_CFG_CLEAR[id], MSIX_CFG_EN);
	IoHelper::Write(intc->MSIX_CFG_CLEAR[id], MSIX_CFG_IACK_EN);
	}
SpinLock spin_lock(m_CriticalSection);
m_IrqHandlers[id]=handler;
spin_lock.Unlock();
if(handler)
	{
	if(BitHelper::Get(mask, RP1_IRQ_EDGE_MASK))
		{
		IoHelper::Write(intc->MSIX_CFG_CLEAR[id], MSIX_CFG_IACK_EN);
		}
	else
		{
		IoHelper::Write(intc->MSIX_CFG_SET[id], MSIX_CFG_IACK_EN);
		}
	IoHelper::Write(intc->MSIX_CFG_SET[id], MSIX_CFG_EN);
	}
}

VOID PcieHost::SetOutboundWindow(UINT id, SIZE_T cpu_addr, SIZE_T pcie_addr, SIZE_T size)
{
auto pcie=(PCIE_HOST_REGS*)AXI_PCIE_HOST_BASE;
IoHelper::Write(pcie->CPU2_MEM_WIN[id].LOW, TypeHelper::LowLong(pcie_addr));
IoHelper::Write(pcie->CPU2_MEM_WIN[id].HIGH, TypeHelper::HighLong(pcie_addr));
SIZE_T base_mb=cpu_addr>>20;
SIZE_T limit_mb=(cpu_addr+size-1)>>20;
UINT base_limit=0;
BitHelper::Set(base_limit, CPU2_MEM_WIN_BASE_LIMIT_BASE, base_mb);
BitHelper::Set(base_limit, CPU2_MEM_WIN_BASE_LIMIT_LIMIT, limit_mb);
IoHelper::Write(pcie->CPU2_MEM_WIN_BASE_LIMIT[id], base_limit);
base_mb>>=CPU2_MEM_WIN_BASE_LIMIT_NUM_BITS;
limit_mb>>=CPU2_MEM_WIN_BASE_LIMIT_NUM_BITS;
base_mb&=CPU2_MEM_WIN_BASE_LIMIT_HI_MASK;
limit_mb&=CPU2_MEM_WIN_BASE_LIMIT_HI_MASK;
IoHelper::Write(pcie->CPU2_MEM_WIN_BASE_LIMIT_HI[id].BASE, base_mb);
IoHelper::Write(pcie->CPU2_MEM_WIN_BASE_LIMIT_HI[id].LIMIT, limit_mb);
}

}}