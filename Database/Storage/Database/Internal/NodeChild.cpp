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

namespace Storage::Database::Internal {


//========
// Common
//========

Handle<Node> NodeChild::Get()
{
if(!Entry)
	Entry=Node::Create(m_Parent->m_Database, Id);
return Entry;
}

Handle<String> NodeChild::GetTag()
{
auto child=Get();
return child->GetTag();
}


//=======
// Entry
//=======

SIZE_T NodeChild::WriteToStream(OutputStream* stream)
{
if(Id)
	{
	StreamWriter writer(stream);
	return writer.Print("<@%u />", Id);
	}
auto child=Get();
return child->WriteToStream(stream);
}


//==========================
// Con-/Destructors Private
//==========================

NodeChild::NodeChild(Node* parent, Node* child):
Entry(child),
Id(0),
Sequence(parent->m_Child++),
m_Parent(parent)
{
parent->m_Children.append(this);
}

NodeChild::NodeChild(Node* parent, NodeUpdateChildAppend* update):
Entry(update->Child),
Id(update->Id),
Sequence(update->Sequence),
m_Parent(parent)
{
parent->m_Children.append(this);
}

}