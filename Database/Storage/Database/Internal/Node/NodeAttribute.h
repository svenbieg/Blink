//=================
// NodeAttribute.h
//=================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Node/NodeUpdate.h"
#include "Storage/Streams/OutputStream.h"
#include "StringClass.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Node;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Node {


//================
// Node-Attribute
//================

class NodeAttribute: public Object
{
public:
	// Using
	using Node=Storage::Database::Node;
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Handle<String> Key;
	UINT Sequence;
	Handle<String> Value;

private:
	// Con-/Destructors
	NodeAttribute(Node* Node, UINT Sequence, Handle<String> Key, Handle<String> Value);
	NodeAttribute(Node* Node, NodeUpdateAttributeAdd* Update);
	static inline Handle<NodeAttribute> Create(Node* Node, UINT Sequence, Handle<String> Key, Handle<String> Value)
		{
		return Object::Create<NodeAttribute>(Node, Sequence, Key, Value);
		}
	static inline Handle<NodeAttribute> Create(Node* Node, NodeUpdateAttributeAdd* Update)
		{
		return Object::Create<NodeAttribute>(Node, Update);
		}
};

}