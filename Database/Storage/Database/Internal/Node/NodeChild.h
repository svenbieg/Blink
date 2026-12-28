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

	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Node* Child;
	Handle<Node> Get();
	UINT Id;

private:
	// Con-/Destructors
	NodeChild(Node* Parent, UINT Id, Node* Child);
	static inline Handle<NodeChild> Create(Node* Parent, UINT Id, Node* Child=nullptr)
		{
		return Object::Create<NodeChild>(Parent, Id, Child);
		}

	// Common
	Handle<Node> m_Child;
	Node* m_Parent;
};

}