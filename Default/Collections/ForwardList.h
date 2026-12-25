//===============
// ForwardList.h
//===============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "Handle.h"
#include <utility>


//===========
// Namespace
//===========

namespace Collections {


//======
// Link
//======

template <class _item_t, class _ref_t=Handle<_item_t>> struct FwdLink
{
_ref_t Next=nullptr;
};


//==============
// Forward-List
//==============

template <class _item_t, std::size_t _member, class _ref_t=Handle<_item_t>> class ForwardList
{
public:
	// Comparison
	typedef BOOL (*COMPARE_FN)(_item_t const* First, _item_t const* Second);

	// Con-/Destructors
	ForwardList(): m_First(nullptr) {}
	ForwardList(ForwardList const&)=delete;
	ForwardList(ForwardList&& Move): m_First(std::move(Move.m_First)) { Move.m_First=nullptr; }
	~ForwardList() { Clear(); }

	// Access
	inline operator BOOL()const noexcept { return m_First!=nullptr; }
	inline UINT Count()const noexcept { return Count(m_First); }
	static UINT Count(_item_t const* First)noexcept
		{
		UINT count=0;
		auto current=First;
		while(current)
			{
			count++;
			current=*MemberNext(current);
			}
		return count;
		}
	inline _ref_t First()const noexcept { return m_First; }
	static inline _ref_t Next(_item_t const* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberNext(Item);
		}

	// Modification
	inline VOID Append(_item_t* Item)noexcept { Append(&m_First, Item); }
	static VOID Append(_ref_t* First, _item_t* Item)noexcept
		{
		assert(First);
		assert(Item);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto current=*current_ptr;
			assert(current!=Item);
			current_ptr=MemberNext(current);
			}
		*current_ptr=Item;
		}
	inline VOID Clear()noexcept { Clear(&m_First); }
	static VOID Clear(_ref_t* First)noexcept
		{
		assert(First);
		auto current=std::move(*First);
		*First=nullptr;
		while(current)
			{
			auto current_next=MemberNext(current);
			auto next=std::move(*current_next);
			*current_next=nullptr;
			current=std::move(next);
			}
		}
	inline VOID Insert(_item_t* Item, COMPARE_FN Compare)noexcept { Insert(&m_First, Item, Compare); }
	static VOID Insert(_ref_t* First, _item_t* Item, COMPARE_FN Compare)noexcept
		{
		assert(First);
		assert(Item);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto current=*current_ptr;
			assert(current!=Item);
			if(Compare(Item, current))
				{
				auto item_next=MemberNext(Item);
				*item_next=current;
				*current_ptr=Item;
				return;
				}
			current_ptr=MemberNext(current);
			}
		*current_ptr=Item;
		}
	inline _ref_t Remove(_item_t* Item)noexcept { return Remove(&m_First, Item); }
	static _ref_t Remove(_ref_t* First, _item_t* Item)noexcept
		{
		assert(First);
		assert(Item);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto current=*current_ptr;
			if(current==Item)
				{
				auto current_next=MemberNext(current);
				*current_ptr=*current_next;
				*current_next=nullptr;
				return *current_ptr;
				}
			current_ptr=MemberNext(current);
			}
		return nullptr;
		}
	inline _ref_t RemoveFirst()noexcept { return RemoveFirst(&m_First); }
	static _ref_t RemoveFirst(_ref_t* First)noexcept
		{
		assert(First);
		auto first=*First;
		if(!first)
			return nullptr;
		auto first_next=MemberNext(first);
		*First=*first_next;
		*first_next=nullptr;
		return first;
		}

private:
	// Common
	static inline _ref_t* MemberNext(_item_t const* Item)noexcept
		{
		auto link=(FwdLink<_item_t, _ref_t>*)((SIZE_T)Item+_member);
		return &link->Next;
		}
	_ref_t m_First;
};

}