//==========
// Status.h
//==========

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//========
// Status
//========

enum class Status
{
Success,
Error,
Aborted,
AccessDenied,
AlreadyExists,
BufferOverrun,
ChecksumError,
ConnectionFailed,
DeviceNotReady,
DivisionByZero,
InvalidArgument,
InvalidContext,
NotFound,
NotImplemented,
NotSupported,
NullPointer,
OutOfMemory,
OutOfRange,
Overflow,
Timeout
};
