//================
// RandomHelper.h
//================

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//===============
// Random-Helper
//===============

class RandomHelper
{
public:
	// Common
	static UINT GetValue();
	static UINT GetValue(UINT Min, UINT Max);
};
