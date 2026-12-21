//==============
// MapGroup.hpp
//==============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//==========================
// Con-/Destructors Private
//==========================

template <class _key_t, class _value_t>
MapGroup<_key_t, _value_t>::MapGroup(_map_t* parent, _map_t* child):
Entry(child),
First(child->FirstKey()),
Last(child->LastKey()),
Sequence(parent->m_Sequence++)
{
parent->m_Groups.set(First, this);
}

}