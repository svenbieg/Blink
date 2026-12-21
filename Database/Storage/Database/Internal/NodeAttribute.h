//=================
// NodeAttribute.h
//=================

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/NodeUpdate.h"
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

namespace Storage::Database::Internal {


//================
// Node-Attribute
//================

class NodeAttribute: public Object
{
public:
	// Using
	using OutputStream=Storage::Streams::OutputStream;

	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Handle<String> Key;
	UINT Sequence;
	Handle<String> Value;
	//SIZE_T WriteToStream(OutputStream* Stream);

private:
	// Con-/Destructors
	NodeAttribute(Node* Node, Handle<String> Key, Handle<String> Value);
	NodeAttribute(Node* Node, NodeUpdateAttributeAdd* Update);
	static inline Handle<NodeAttribute> Create(Node* Node, Handle<String> Key, Handle<String> Value)
		{
		return Object::Create<NodeAttribute>(Node, Key, Value);
		}
	static inline Handle<NodeAttribute> Create(Node* Node, NodeUpdateAttributeAdd* Update)
		{
		return Object::Create<NodeAttribute>(Node, Update);
		}
};

}