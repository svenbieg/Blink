//==========
// Object.h
//==========

// Reference-counted object on the heap.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default/wiki#Handles

#pragma once


//=======
// Using
//=======

#include "Devices/System/Cpu.h"
#include "MemoryHelper.h"
#include <new>
#include <utility>


//========
// Object
//========

class Object
{
public:
	// Friends
	template <class obj_t> friend class Handle;

	// Using
	using Cpu=Devices::System::Cpu;

	// Con-/Destructors
	virtual ~Object() {}

	// Common
	UINT GetReferenceCount()const noexcept { return m_ReferenceCount; }

protected:
	// Con-/Destructors
	Object()noexcept: m_ReferenceCount(1) {}
	template <class obj_t, class... args_t> static obj_t* Create(args_t&&... Arguments)
		{
		auto obj=(obj_t*)MemoryHelper::Allocate(sizeof(obj_t));
		try
			{
			new (obj) obj_t(std::forward<args_t>(Arguments)...);
			}
		catch(...)
			{
			MemoryHelper::Free(obj);
			throw;
			}
		Cpu::InterlockedDecrement(&obj->m_ReferenceCount);
		return obj;
		}
	template <class obj_t, class... args_t> static obj_t* CreateEx(SIZE_T Extra, SIZE_T Align=sizeof(SIZE_T), args_t&&... Arguments)
		{
		assert(Extra!=0);
		assert(Align!=0);
		auto obj=(obj_t*)MemoryHelper::Allocate(sizeof(obj_t)+Align+Extra);
		auto buf=(SIZE_T)obj+sizeof(obj_t);
		buf=TypeHelper::AlignUp(buf, Align);
		try
			{
			new (obj) obj_t((BYTE*)buf, Extra, std::forward<args_t>(Arguments)...);
			}
		catch(...)
			{
			MemoryHelper::Free(obj);
			throw;
			}
		Cpu::InterlockedDecrement(&obj->m_ReferenceCount);
		return obj;
		}

	// Common
	inline VOID AddReference()noexcept
		{
		Cpu::InterlockedIncrement(&m_ReferenceCount);
		}
	virtual UINT Release()noexcept;
	UINT m_ReferenceCount;
};
