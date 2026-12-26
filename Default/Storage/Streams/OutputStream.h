//================
// OutputStream.h
//================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//===========
// Namespace
//===========

namespace Storage::Streams {


//===============
// Output-Stream
//===============

class OutputStream
{
public:
	// Common
	virtual VOID Flush()=0;
	virtual SIZE_T Write(VOID const* Buffer, SIZE_T Size)=0;
	static inline SIZE_T Write(OutputStream* Stream, BYTE Value)
		{
		if(!Stream)
			return sizeof(BYTE);
		return Stream->Write(&Value, sizeof(BYTE));
		}
	static inline SIZE_T Write(OutputStream* Stream, VOID const* Buffer, SIZE_T Size)
		{
		if(!Stream)
			return Size;
		return Stream->Write(Buffer, Size);
		}
};

}