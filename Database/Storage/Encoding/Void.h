//========
// Void.h
//========

// Placeholder for maps with no values.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"


//===========
// Namespace
//===========

namespace Storage::Encoding {


//======
// Void
//======

class Void
{
public:
	// Using
	using InputStream=Storage::Streams::InputStream;
	using OutputStream=Storage::Streams::OutputStream;

	// Con-/Destructors
	inline Void()=default;

	// Comparison
	inline bool operator==(Void const&) { return true; }

	// Common
	inline SIZE_T ReadFromStream(InputStream* Stream)
		{
		return 0;
		}
	inline SIZE_T WriteToStream(OutputStream* Stream)
		{
		return 0;
		}
};

}