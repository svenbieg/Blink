//=============
// Exception.h
//=============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "Status.h"


//===========
// Exception
//===========

class Exception
{
public:
	// Con-/Destructors
	Exception(Status Status=Status::Error): m_Status(Status) {}

	// Common
	inline Status GetStatus()const { return m_Status; }

private:
	// Common
	Status m_Status;
};


//============
// Exceptions
//============

class AbortException: public Exception
{
public:
	AbortException(): Exception(Status::Aborted) {}
};

class AccessDeniedException: public Exception
{
public:
	AccessDeniedException(): Exception(Status::AccessDenied) {}
};

class AlreadyExistsException: public Exception
{
public:
	AlreadyExistsException(): Exception(Status::AlreadyExists) {}
};

class BufferOverrunException: public Exception
{
public:
	BufferOverrunException(): Exception(Status::BufferOverrun) {}
};

class ChecksumException: public Exception
{
public:
	ChecksumException(): Exception(Status::ChecksumError) {}
};

class ConnectionFailedException: public Exception
{
public:
	ConnectionFailedException(): Exception(Status::ConnectionFailed) {}
};

class DeviceNotReadyException: public Exception
{
public:
	DeviceNotReadyException(): Exception(Status::DeviceNotReady) {}
};

class DivisionByZeroException: public Exception
{
public:
	DivisionByZeroException(): Exception(Status::DivisionByZero) {}
};

class ErrorException: public Exception
{
public:
	ErrorException(): Exception(Status::Error) {}
};

class InvalidArgumentException: public Exception
{
public:
	InvalidArgumentException(): Exception(Status::InvalidArgument) {}
};

class InvalidContextException: public Exception
{
public:
	InvalidContextException(): Exception(Status::InvalidContext) {}
};

class NotFoundException: public Exception
{
public:
	NotFoundException(): Exception(Status::NotFound) {}
};

class NotImplementedException: public Exception
{
public:
	NotImplementedException(): Exception(Status::NotImplemented) {}
};

class NotSupportedException: public Exception
{
public:
	NotSupportedException(): Exception(Status::NotSupported) {}
};

class NullPointerException: public Exception
{
public:
	NullPointerException(): Exception(Status::NullPointer) {}
};

class OutOfMemoryException: public Exception
{
public:
	OutOfMemoryException(): Exception(Status::OutOfMemory) {}
};

class OutOfRangeException: public Exception
{
public:
	OutOfRangeException(): Exception(Status::OutOfRange) {}
};

class OverflowException: public Exception
{
public:
	OverflowException(): Exception(Status::Overflow) {}
};

class TimeoutException: public Exception
{
public:
	TimeoutException(): Exception(Status::Timeout) {}
};
