//==============
// LinkedList.h
//==============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Default

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//========
// Macros
//========

#define LINKED_LIST(item_t, member) Collections::LinkedList<item_t, offsetof(item_t, member)>


//===========
// Namespace
//===========

namespace Collections {


//======
// Link
//======

template <class item_t> struct Link
{
item_t* Previous=nullptr;
item_t* Next=nullptr;
};


//=============
// Linked-List
//=============

template <class item_t, std::size_t _member> class LinkedList
{
public:
	// Comparison
	typedef bool (*COMPARE_FN)(item_t* First, item_t* Second);

	// Con-/Destructors
	LinkedList(): m_First(nullptr), m_Last(nullptr) {}
	LinkedList(LinkedList const&)=delete;

	// Access
	inline operator bool()const noexcept { return m_First!=nullptr; }
	inline UINT Count()const noexcept { return Count(m_First); }
	static UINT Count(item_t const* First)noexcept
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
	inline item_t* First()const noexcept { return m_First; }
	inline item_t* Last()const noexcept { return m_Last; }
	static item_t* Next(item_t* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberNext(Item);
		}
	static item_t* Previous(item_t* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberPrevious(Item);
		}

	// Modification
	inline VOID Append(item_t* Item)noexcept { Append(&m_First, &m_Last, Item); }
	static VOID Append(item_t** First, item_t** Last, item_t* Item)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		assert(Item!=nullptr);
		auto last=*Last;
		if(!last)
			{
			*First=Item;
			*Last=Item;
			return;
			}
		auto next_ptr=MemberNext(last);
		*next_ptr=Item;
		auto prev_ptr=MemberPrevious(Item);
		*prev_ptr=last;
		*Last=Item;
		}
	inline VOID Insert(item_t* Item, COMPARE_FN Compare)noexcept { Insert(&m_First, &m_Last, Item, Compare); }
	static VOID Insert(item_t** First, item_t** Last, item_t* Item, COMPARE_FN Compare)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		assert(Item!=nullptr);
		assert(Compare!=nullptr);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto current=*current_ptr;
			assert(current!=Item);
			if(Compare(Item, current))
				{
				auto item_prev=MemberPrevious(Item);
				auto current_prev=MemberPrevious(current);
				*item_prev=*current_prev;
				*current_prev=Item;
				auto item_next=MemberNext(Item);
				*item_next=current;
				return;
				}
			auto current_next=MemberNext(current);
			if(*current_next==nullptr)
				{
				auto item_prev=MemberPrevious(Item);
				*item_prev=current;
				*current_next=Item;
				*Last=Item;
				return;
				}
			current_ptr=current_next;
			}
		*First=Item;
		*Last=Item;
		}
	inline item_t* Remove(item_t* Item)noexcept { return Remove(&m_First, &m_Last, Item); }
	static item_t* Remove(item_t** First, item_t** Last, item_t* Item)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		assert(Item!=nullptr);
		auto item_prev=MemberPrevious(Item);
		auto item_next=MemberNext(Item);
		auto prev=*item_prev;
		auto next=*item_next;
		if(prev)
			{
			auto prev_next=MemberNext(prev);
			*prev_next=next;
			}
		else
			{
			*First=next;
			}
		if(next)
			{
			auto next_prev=MemberPrevious(next);
			*next_prev=prev;
			}
		else
			{
			*Last=prev;
			}
		*item_prev=nullptr;
		*item_next=nullptr;
		return next;
		}
	inline item_t* RemoveFirst()noexcept { return RemoveFirst(&m_First, &m_Last); }
	static item_t* RemoveFirst(item_t** First, item_t** Last)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		auto first=*First;
		if(!first)
			return nullptr;
		auto first_next=MemberNext(first);
		auto next=*first_next;
		*First=next;
		*first_next=nullptr;
		if(!next)
			*Last=nullptr;
		return first;
		}

private:
	// Common
	static inline item_t** MemberNext(item_t const* Item)noexcept
		{
		auto link=(Link<item_t>*)((SIZE_T)Item+_member);
		return &link->Next;
		}
	static inline item_t** MemberPrevious(item_t const* Item)noexcept
		{
		auto link=(Link<item_t>*)((SIZE_T)Item+_member);
		return &link->Previous;
		}
	item_t* m_First;
	item_t* m_Last;
};

}