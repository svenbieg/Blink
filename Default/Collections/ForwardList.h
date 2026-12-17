//===============
// ForwardList.h
//===============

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

#define FORWARD_LIST(item_t, member) Collections::ForwardList<item_t, offsetof(item_t, member)>


//===========
// Namespace
//===========

namespace Collections {


//======
// Link
//======

template <class item_t> struct FwdLink
{
item_t* Next=nullptr;
};


//==============
// Forward-List
//==============

template <class item_t, std::size_t _member> class ForwardList
{
public:
	// Comparison
	typedef bool (*COMPARE_FN)(item_t* First, item_t* Second);

	// Con-/Destructors
	ForwardList(): m_First(nullptr) {}
	ForwardList(ForwardList const&)=delete;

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
	static inline item_t* Next(item_t* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberNext(Item);
		}

	// Modification
	inline VOID Append(item_t* Item)noexcept { Append(&m_First, Item); }
	static VOID Append(item_t** First, item_t* Item)noexcept
		{
		assert(First);
		assert(Item);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto current=*current_ptr;
			assert(current!=Item);
			auto current_next=MemberNext(current);
			current_ptr=current_next;
			}
		*current_ptr=Item;
		}
	inline VOID Clear()noexcept { Clear(&m_First); }
	static VOID Clear(item_t** First)noexcept
		{
		assert(First);
		auto current_ptr=First;
		while(*current_ptr)
			{
			auto next_ptr=MemberNext(*current_ptr);
			*current_ptr=nullptr;
			current_ptr=next_ptr;
			}
		}
	inline VOID Delete()noexcept { Delete(&m_First); }
	static VOID Delete(item_t** First)noexcept
		{
		assert(First);
		while(*First)
			{
			auto first=*First;
			auto first_next=MemberNext(first);
			*First=*first_next;
			delete first;
			}
		}
	inline item_t* Delete(item_t* Item)noexcept { return Delete(&m_First, Item); }
	static item_t* Delete(item_t** First, item_t* Item)noexcept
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
				delete current;
				return *current_ptr;
				}
			current_ptr=MemberNext(current);
			}
		return nullptr;
		}
	inline VOID Insert(item_t* Item, COMPARE_FN Compare)noexcept { Insert(&m_First, Item, Compare); }
	static VOID Insert(item_t** First, item_t* Item, COMPARE_FN Compare)noexcept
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
	inline item_t* Remove(item_t* Item)noexcept { return Remove(&m_First, Item); }
	static item_t* Remove(item_t** First, item_t* Item)noexcept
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
	inline item_t* RemoveFirst()noexcept { return RemoveFirst(&m_First); }
	static item_t* RemoveFirst(item_t** First)noexcept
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
	inline BOOL TryRemove(item_t* Item)noexcept { return TryRemove(&m_First, Item); }
	static BOOL TryRemove(item_t** First, item_t* Item)noexcept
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
				return true;
				}
			current_ptr=MemberNext(current);
			}
		return false;
		}

private:
	// Common
	static inline item_t** MemberNext(item_t const* Item)noexcept
		{
		auto link=(FwdLink<item_t>*)((SIZE_T)Item+_member);
		return &link->Next;
		}
	item_t* m_First;
};

}