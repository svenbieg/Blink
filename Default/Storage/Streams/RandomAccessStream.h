//======================
// RandomAccessStream.h
//======================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "Storage/Streams/InputStream.h"
#include "Storage/Streams/OutputStream.h"


//===========
// Namespace
//===========

namespace Storage::Streams {


//======================
// Random-Access-Stream
//======================

class RandomAccessStream: public InputStream, public OutputStream
{};

}