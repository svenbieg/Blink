//===========
// Index.hpp
//===========

// Collection of sorted keys.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Index/IndexIterator.hpp"
#include "Storage/Database/Index.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//========
// Common
//========

template <class _id_t>
VOID Index<_id_t>::Destroy(Editor* editor)
{
_base_t::Destroy(editor);
}


//========
// Access
//========

template <class _id_t>
BOOL Index<_id_t>::Contains(_id_t const& key)
{
return _base_t::TryGet(key, nullptr);
}

template <class _id_t>
UINT64 Index<_id_t>::GetCount()
{
return _base_t::GetCount();
}

template <class _id_t>
_id_t Index<_id_t>::GetFirstKey()
{
return _base_t::GetFirstKey();
}

template <class _id_t>
_id_t Index<_id_t>::GetLastKey()
{
return _base_t::GetLastKey();
}


//==============
// Modification
//==============

template <class _id_t>
BOOL Index<_id_t>::Add(_id_t const& key)
{
return _base_t::Add(key, Void());
}

template <class _id_t>
BOOL Index<_id_t>::Add(Editor* editor, _id_t const& key)
{
return _base_t::Add(editor, key, Void());
}

template <class _id_t>
BOOL Index<_id_t>::Remove(_id_t const& key)
{
return _base_t::Remove(key);
}

template <class _id_t>
BOOL Index<_id_t>::Remove(Editor* editor, _id_t const& key)
{
return _base_t::Remove(editor, key);
}


//==========================
// Con-/Destructors Private
//==========================

template <class _id_t>
Index<_id_t>::Index(Database* database, UINT id, FileCreateMode create, IndexFlags flags):
_base_t(database, id, create, MapFlags(flags))
{}

}