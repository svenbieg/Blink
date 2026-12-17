//==================
// StatusHelper.cpp
//==================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#include "StatusHelper.h"


//=======
// Using
//=======

#include "DebugHelper.h"
#include "Exception.h"


//========
// Common
//========

void StatusHelper::Throw(Status status)
{
switch(status)
	{
	case Status::Aborted:
		throw AbortException();
	case Status::AccessDenied:
		throw AccessDeniedException();
	case Status::AlreadyExists:
		throw AlreadyExistsException();
	case Status::BufferOverrun:
		throw BufferOverrunException();
	case Status::ChecksumError:
		throw ChecksumException();
	case Status::ConnectionFailed:
		throw ConnectionFailedException();
	case Status::DeviceNotReady:
		throw DeviceNotReadyException();
	case Status::DivisionByZero:
		throw DivisionByZeroException();
	case Status::InvalidArgument:
		throw InvalidArgumentException();
	case Status::InvalidContext:
		throw InvalidContextException();
	case Status::NotFound:
		throw NotFoundException();
	case Status::NotImplemented:
		throw NotImplementedException();
	case Status::NotSupported:
		throw NotSupportedException();
	case Status::NullPointer:
		throw NullPointerException();
	case Status::OutOfMemory:
		throw OutOfMemoryException();
	case Status::OutOfRange:
		throw OutOfRangeException();
	case Status::Overflow:
		throw OverflowException();
	case Status::Timeout:
		throw TimeoutException();
	default:
		{
		DebugHelper::Breakpoint();
		throw Exception(status);
		}
	}
}

void StatusHelper::ThrowIfFailed(Status status)
{
if(status!=Status::Success)
	Throw(status);
}
