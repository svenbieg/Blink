//=============
// UsbHost.cpp
//=============

#include "UsbHost.h"


//=======
// Using
//=======

#include "Devices/Peripherals.h"

using namespace Devices::Pcie;


//===========
// Namespace
//===========

namespace Devices::Usb {


//==========================
// Con-/Destructors Private
//==========================

UsbHost::UsbHost()
{
m_XhciDevices[0]=XhciDevice::Create(RP1_XHCI0_BASE, Rp1Irq::Xhci0_0);
m_XhciDevices[1]=XhciDevice::Create(RP1_XHCI1_BASE, Rp1Irq::Xhci1_0);
}

}