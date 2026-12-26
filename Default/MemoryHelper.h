//================
// MemoryHelper.h
//================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "Devices/System/Memory.h"


//===============
// Memory-Helper
//===============

class MemoryHelper
{
public:
	// Using
	using Memory=Devices::System::Memory;

	// Settings
	static const UINT PAGE_SIZE=4096;

	// Common
	static inline VOID* Allocate(SIZE_T Size)
		{
		return Memory::Allocate(Size);
		}
	static INT Compare(VOID const* Buffer1, VOID const* Buffer2, SIZE_T Size)noexcept;
	template <class _value_t> static constexpr INT CompareT(_value_t const* Values1, _value_t const* Values2, SIZE_T Count)noexcept
		{
		for(SIZE_T u=0; u<Count; u++)
			{
			if(Values1[u]>Values2[u])
				return 1;
			if(Values1[u]<Values2[u])
				return -1;
			}
		return 0;
		}
	static VOID Copy(VOID* To, VOID const* From, SIZE_T Size)noexcept;
	template <class _value_t> static constexpr inline VOID CopyT(_value_t* To, _value_t const* From, SIZE_T Count)noexcept
		{
		while(Count--)
			*To++=*From++;
		}
	template <class _value_t> static constexpr inline VOID CopyT(_value_t* To, _value_t const* From, _value_t* End)noexcept
		{
		while(To<End)
			*To++=*From++;
		}
	static VOID Fill(VOID* To, SIZE_T Size, BYTE Value)noexcept;
	template <class _value_t> static constexpr inline VOID FillT(_value_t* To, SIZE_T Count, const _value_t Value)noexcept
		{
		while(Count--)
			*To++=Value;
		}
	template <class _value_t> static constexpr inline VOID FillT(_value_t* To, _value_t* End, const _value_t Value)noexcept
		{
		while(To<End)
			*To++=Value;
		}
	static inline VOID Free(VOID* Buffer)noexcept
		{
		Memory::Free(Buffer);
		}
	static VOID Move(VOID* To, VOID const* From, SIZE_T Size)noexcept;
	template <class _value_t> static VOID MoveT(_value_t* To, _value_t const* From, SIZE_T Count)noexcept
		{
		auto dst=To;
		if(To==From)
			return;
		if(To>From)
			{
			auto end=To;
			To+=Count;
			From+=Count;
			while(To>=end)
				*--To=*--From;
			}
		else
			{
			auto end=To+Count;
			while(To<end)
				*To++=*From++;
			}
		}
	static constexpr inline VOID Zero(VOID* To, SIZE_T Size)noexcept
		{
		Fill(To, Size, 0);
		}
	template <class _value_t> static constexpr inline VOID ZeroT(_value_t* To)noexcept
		{
		*To=_value_t(0);
		}
	template <class _value_t> static constexpr inline VOID ZeroT(_value_t* To, SIZE_T Count)noexcept
		{
		FillT<_value_t>(To, Count, _value_t(0));
		}
	template <class _value_t> static constexpr inline VOID ZeroT(_value_t* To, _value_t* End)noexcept
		{
		FillT<_value_t>(To, End, _value_t(0));
		}
};


//===========
// Copy-Type
//===========

struct COPY_T
{
constexpr COPY_T(SIZE_T Init=0) { MemoryHelper::FillT<SIZE_T>(Values, COPY_MAX, Init); }
SIZE_T Values[COPY_MAX];
};
