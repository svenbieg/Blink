//=============
// NodeChild.h
//=============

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


//============
// Node-Child
//============

class NodeChild: public Object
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
	Node* Child;
	Handle<Node> Get();
	Handle<String> GetTag();
	UINT Id;
	UINT Sequence;

	// Entry
	SIZE_T WriteToStream(OutputStream* Stream);

private:
	// Con-/Destructors
	NodeChild(Node* Parent, Node* Child);
	NodeChild(Node* Parent, NodeUpdateChildAppend* Update);
	static inline Handle<NodeChild> Create(Node* Parent, Node* Child)
		{
		return Object::Create<NodeChild>(Parent, Child);
		}
	static inline Handle<NodeChild> Create(Node* Parent, NodeUpdateChildAppend* Update)
		{
		return Object::Create<NodeChild>(Parent, Update);
		}

	// Common
	Handle<Node> m_Child;
	Node* m_Parent;
};

}