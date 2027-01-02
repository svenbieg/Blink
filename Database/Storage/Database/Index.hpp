//===========
// Index.hpp
//===========

// Collection of sorted keys.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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
BOOL Index<_id_t>::Contains(_id_t const& id)
{
return _base_t::TryGet(id, nullptr);
}

template <class _id_t>
UINT64 Index<_id_t>::GetCount()
{
return _base_t::GetCount();
}

template <class _id_t>
_id_t Index<_id_t>::GetFirstId()
{
return _base_t::GetFirstKey();
}

template <class _id_t>
_id_t Index<_id_t>::GetLastId()
{
return _base_t::GetLastKey();
}


//==============
// Modification
//==============

template <class _id_t>
BOOL Index<_id_t>::Add(_id_t const& id)
{
return _base_t::Add(id, Void());
}

template <class _id_t>
BOOL Index<_id_t>::Add(Editor* editor, _id_t const& id)
{
return _base_t::Add(editor, id, Void());
}

template <class _id_t>
BOOL Index<_id_t>::Remove(_id_t const& id)
{
return _base_t::Remove(id);
}

template <class _id_t>
BOOL Index<_id_t>::Remove(Editor* editor, _id_t const& id)
{
return _base_t::Remove(editor, id);
}


//==========================
// Con-/Destructors Private
//==========================

template <class _id_t>
Index<_id_t>::Index(Database* database, UINT id, IndexFlags flags):
Entry(database, id, _base_t::MAP_TYPE),
_base_t(database, id, MapFlags(flags))
{}

template <class _id_t>
Index<_id_t>::Index(Editor* editor, IndexFlags flags):
Entry(editor, _base_t::MAP_TYPE),
_base_t(editor, MapFlags(flags))
{}


//================
// Common Private
//================

template <class _id_t>
BOOL Index<_id_t>::RemoveInternal(Editor* editor, _id_t const& id)
{
return _base_t::RemoveInternal(editor, id);
}

}