//===================
// IndexIterator.hpp
//===================

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Index.hpp"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Index {


//=================
// Iterator Access
//=================

template <class _id_t>
_id_t const& IndexIterator<_id_t>::GetCurrent()const
{
return _base_t::GetKey();
}

template <class _id_t>
BOOL IndexIterator<_id_t>::HasCurrent()const
{
return _base_t::HasCurrent();
}


//=====================
// Iterator Navigation
//=====================

template <class _id_t>
BOOL IndexIterator<_id_t>::Begin()
{
return _base_t::Begin();
}

template <class _id_t>
VOID IndexIterator<_id_t>::End()
{
return _base_t::End();
}

template <class _id_t>
BOOL IndexIterator<_id_t>::Find(_id_t const& key, IndexFindMode mode)
{
return _base_t::Find(key, MapFindMode(mode));
}

template <class _id_t>
BOOL IndexIterator<_id_t>::MoveNext()
{
return _base_t::MoveNext();
}

template <class _id_t>
BOOL IndexIterator<_id_t>::MovePrevious()
{
return _base_t::MovePrevious();
}


//=======================
// Iterator Modification
//=======================

template <class _id_t>
BOOL IndexIterator<_id_t>::RemoveCurrent()
{
return _base_t::RemoveCurrent();
}


//==================
// Iterator Private
//==================

template <class _id_t>
IndexIterator<_id_t>::IndexIterator(Editor* editor, _index_t* index):
_base_t(editor, index)
{}


//=======================
// Const Iterator Access
//=======================

template <class _id_t>
_id_t const& IndexConstIterator<_id_t>::GetCurrent()const
{
return _base_t::GetKey();
}

template <class _id_t>
BOOL IndexConstIterator<_id_t>::HasCurrent()const
{
return _base_t::HasCurrent();
}


//===========================
// Const Iterator Navigation
//===========================

template <class _id_t>
BOOL IndexConstIterator<_id_t>::Begin()
{
return _base_t::Begin();
}

template <class _id_t>
VOID IndexConstIterator<_id_t>::End()
{
return _base_t::End();
}

template <class _id_t>
BOOL IndexConstIterator<_id_t>::Find(_id_t const& key, IndexFindMode mode)
{
return _base_t::Find(key, MapFindMode(mode));
}

template <class _id_t>
BOOL IndexConstIterator<_id_t>::MoveNext()
{
return _base_t::MoveNext();
}

template <class _id_t>
BOOL IndexConstIterator<_id_t>::MovePrevious()
{
return _base_t::MovePrevious();
}


//========================
// Const Iterator Private
//========================

template <class _id_t>
IndexConstIterator<_id_t>::IndexConstIterator(_index_t* index):
_base_t(index)
{}

}