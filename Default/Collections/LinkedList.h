//==============
// LinkedList.h
//==============

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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


//======================
// Forward-Declarations
//======================

template <class _item_t, std::size_t _member, class _ref_t> class LinkedListIterator;


//======
// Link
//======

template <class _item_t, class _ref_t> struct Link
{
_ref_t Next=nullptr;
_item_t* Previous=nullptr;
};


//=============
// Linked-List
//=============

template <class _item_t, std::size_t _member, class _ref_t=Handle<_item_t>> class LinkedList
{
public:
	// Using
	using _iterator_t=LinkedListIterator<_item_t, _member, _ref_t>;

	// Friends
	friend _iterator_t;

	// Comparison
	typedef BOOL (*COMPARE_FN)(_item_t const* First, _item_t const* Second);

	// Con-/Destructors
	LinkedList(): m_First(nullptr), m_Last(nullptr) {}
	LinkedList(LinkedList const&)=delete;
	LinkedList(LinkedList&& Move): m_First(std::move(Move.m_First)), m_Last(Move.m_Last)
		{
		Move.m_First=nullptr;
		Move.m_Last=nullptr;
		}
	~LinkedList() { Clear(); }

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
	inline _ref_t Last()const noexcept { return m_Last; }
	static _ref_t Next(_item_t const* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberNext(Item);
		}
	static _ref_t Previous(_item_t const* Item)noexcept
		{
		if(!Item)
			return nullptr;
		return *MemberPrevious(Item);
		}

	// Navigation
	_iterator_t begin();
	_iterator_t end();

	// Modification
	inline VOID Append(_item_t* Item)noexcept { Append(&m_First, &m_Last, Item); }
	static VOID Append(_ref_t* First, _item_t** Last, _item_t* Item)noexcept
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
	inline VOID Clear() { Clear(&m_First, &m_Last); }
	static VOID Clear(_ref_t* First, _item_t** Last)
		{
		assert(First);
		assert(Last);
		auto current=std::move(*First);
		*First=nullptr;
		*Last=nullptr;
		while(current)
			{
			auto current_next=MemberNext(current);
			auto next=std::move(*current_next);
			*current_next=nullptr;
			if(next)
				*MemberPrevious(next)=nullptr;
			current=std::move(next);
			}
		}
	inline VOID Insert(_item_t* Item, COMPARE_FN Compare)noexcept { Insert(&m_First, &m_Last, Item, Compare); }
	static VOID Insert(_ref_t* First, _item_t** Last, _item_t* Item, COMPARE_FN Compare)noexcept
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
				*MemberNext(Item)=std::move(*current_ptr);
				*current_ptr=Item;
				return;
				}
			auto current_next=MemberNext(current);
			if(*current_next==nullptr)
				{
				*MemberPrevious(Item)=current;
				*current_next=Item;
				*Last=Item;
				return;
				}
			current_ptr=current_next;
			}
		*First=Item;
		*Last=Item;
		}
	inline _ref_t Remove(_item_t* Item)noexcept { return Remove(&m_First, &m_Last, Item); }
	static _ref_t Remove(_ref_t* First, _item_t** Last, _ref_t Item)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		assert(Item!=nullptr);
		auto item_prev=MemberPrevious(Item);
		auto item_next=MemberNext(Item);
		_item_t* prev=*item_prev;
		_item_t* next=*item_next;
		if(prev)
			{
			*MemberNext(prev)=std::move(*item_next);
			}
		else
			{
			*First=std::move(*item_next);
			}
		if(next)
			{
			*MemberPrevious(next)=prev;
			}
		else
			{
			*Last=prev;
			}
		*item_prev=nullptr;
		*item_next=nullptr;
		return next;
		}
	inline _ref_t RemoveFirst()noexcept { return RemoveFirst(&m_First, &m_Last); }
	static _ref_t RemoveFirst(_ref_t* First, _item_t** Last)noexcept
		{
		assert(First!=nullptr);
		assert(Last!=nullptr);
		auto first=std::move(*First);
		*First=nullptr;
		if(!first)
			return nullptr;
		auto first_next=MemberNext(first);
		auto next=std::move(*first_next);
		*first_next=nullptr;
		if(next)
			{
			*MemberPrevious(next)=nullptr;
			*First=std::move(next);
			}
		else
			{
			*Last=nullptr;
			}
		return first;
		}

private:
	// Common
	static inline _ref_t* MemberNext(_item_t const* Item)noexcept
		{
		auto link=(Link<_item_t, _ref_t>*)((SIZE_T)Item+_member);
		return &link->Next;
		}
	static inline _item_t** MemberPrevious(_item_t const* Item)noexcept
		{
		auto link=(Link<_item_t, _ref_t>*)((SIZE_T)Item+_member);
		return &link->Previous;
		}
	_ref_t m_First;
	_item_t* m_Last;
};


//==========
// Iterator
//==========

template <class _item_t, std::size_t _member, class _ref_t>
class LinkedListIterator
{
public:
	// Using
	using _linked_list_t=LinkedList<_item_t, _member, _ref_t>;

	// Con-/Destructors
	LinkedListIterator() : m_Current(nullptr) {}
	LinkedListIterator(_ref_t Item): m_Current(Item) {}

	// Access
	inline BOOL operator!=(LinkedListIterator const& It)const
		{
		return m_Current!=It.m_Current;
		}
	inline BOOL operator==(LinkedListIterator const& It)const
		{
		return m_Current==It.m_Current;
		}
	inline _ref_t operator*()const
		{
		return m_Current;
		}

	// Navigation
	LinkedListIterator& operator++()
		{
		m_Current=_linked_list_t::Next(m_Current);
		return *this;
		}

private:
	// Common
	_ref_t m_Current;
};

template <class _item_t, std::size_t _member, class _ref_t>
LinkedListIterator<_item_t, _member, _ref_t> LinkedList<_item_t, _member, _ref_t>::begin()
{
return _iterator_t(m_First);
}

template <class _item_t, std::size_t _member, class _ref_t>
LinkedListIterator<_item_t, _member, _ref_t> LinkedList<_item_t, _member, _ref_t>::end()
{
return _iterator_t();
}

}