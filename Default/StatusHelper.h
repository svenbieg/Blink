//================
// StatusHelper.h
//================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "Status.h"


//===============
// Status-Helper
//===============

class StatusHelper
{
public:
	// Common
	static inline bool Failed(Status Status)noexcept
		{
		return Status!=Status::Success;
		}
	static inline bool Succeeded(Status Status)noexcept
		{
		return Status==Status::Success;
		}
	static void Throw(Status Status);
	static void ThrowIfFailed(Status Status);
};
