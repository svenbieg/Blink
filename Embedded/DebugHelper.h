//===============
// DebugHelper.h
//===============

#pragma once


//=======
// Using
//=======

#include "UI/Console.h"


//==============
// Debug-Helper
//==============

#ifdef _DEBUG

class DebugHelper
{
public:
	// Using
	using Console=UI::Console;

	// Common
	static VOID Breakpoint();
	static VOID Print(LPCSTR Message);
	template <class... _args_t> static inline VOID Print(LPCSTR Format, _args_t... Arguments)
		{
		auto msg=String::Create(Format, Arguments...);
		Console::Print(msg);
		}
};

#elif

class DebugHelper
{
public:
	// Common
	static __force_inline VOID Breakpoint() {}
	static __force_inline VOID Print(LPCSTR Message) {}
};

#endif
