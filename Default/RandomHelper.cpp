//==================
// RandomHelper.cpp
//==================

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#include "RandomHelper.h"


//=======
// Using
//=======

#include "Devices/Random/RandomDevice.h"
#include "BitHelper.h"

using namespace Devices::Random;


//========
// Common
//========

UINT RandomHelper::GetValue()
{
auto random=RandomDevice::Create();
return random->GetValue();
}

UINT RandomHelper::GetValue(UINT min, UINT max)
{
assert(max>min);
auto random=RandomDevice::Create();
UINT value=random->GetValue();
UINT64 range=UINT64(max-min)+1;
range*=value;
value=min+TypeHelper::HighLong(range);
return value;
}
