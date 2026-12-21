//===================
// NodeAttribute.cpp
//===================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "NodeAttribute.h"


//=======
// Using
//=======

#include "Storage/Database/Node.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//========
// Common
//========

//SIZE_T NodeAttribute::WriteToStream(OutputStream* Stream)
//{
//throw NotImplementedException();
//}


//==========================
// Con-/Destructors Private
//==========================

NodeAttribute::NodeAttribute(Node* node, Handle<String> key, Handle<String> value):
Key(key),
Sequence(node->m_Attribute++),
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