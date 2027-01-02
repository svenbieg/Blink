//===================
// NodeAttribute.cpp
//===================

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "NodeAttribute.h"


//=======
// Using
//=======

#include "Storage/Database/Node.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Node {


//==========================
// Con-/Destructors Private
//==========================

NodeAttribute::NodeAttribute(Node* node, UINT seq, Handle<String> key, Handle<String> value):
Key(key),
Sequence(seq),
Value(value)
{
node->m_Attributes.set(Key, this);
}

NodeAttribute::NodeAttribute(Node* node, NodeUpdateAttributeAdd* update):
Key(update->Key),
Sequence(update->Sequence),
Value(update->Value)
{
node->m_Attributes.set(Key, this);
}

}