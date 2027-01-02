//================
// RandomDevice.h
//================

#pragma once


//=======
// Using
//=======

#include "Global.h"


//===========
// Namespace
//===========

namespace Devices::Random {


//===============
// Random-Device
//===============

class RandomDevice: public Global<RandomDevice>
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<RandomDevice> Create()
		{
		return Global::Create();
		}

	// Common
	UINT GetValue();

private:
	// Con-/Destructors
	RandomDevice();
};

}