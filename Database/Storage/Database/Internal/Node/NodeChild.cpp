//===============
// NodeChild.cpp
//===============

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "NodeChild.h"


//=======
// Using
//=======

#include "Storage/Database/Node.h"
#include "Storage/Streams/StreamWriter.h"

using namespace Storage::Streams;


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Node {


//========
// Common
//========

Handle<Storage::Database::Node> NodeChild::Get()
{
Handle<Node> child=Child;
if(!child)
	{
	child=Node::Create(m_Parent->m_Database, Id);
	Child=child;
	}
return child;
}


//==========================
// Con-/Destructors Private
//==========================

NodeChild::NodeChild(Node* parent, UINT id, Node* child):
Child(child),
Id(id),
m_Child(child),
m_Parent(parent)
{
parent->m_Children.append(this);
}

}