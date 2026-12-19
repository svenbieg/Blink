//===========
// UsbHost.h
//===========

#pragma once


//=======
// Using
//=======

#include "Devices/Usb/XhciDevice.h"


//===========
// Namespace
//===========

namespace Devices::Usb {


//==========
// USB-Host
//==========

class UsbHost: public Object
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<UsbHost> Create()
		{
		return Object::Create<UsbHost>();
		}

private:
	// Con-/Destructors
	UsbHost();

	// Common
	Handle<XhciDevice> m_XhciDevices[2];
};

}