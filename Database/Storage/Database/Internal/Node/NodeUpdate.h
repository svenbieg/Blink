//==============
// NodeUpdate.h
//==============

// Updates for database nodes.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Update.h"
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


//======
// Type
//======

enum class NodeUpdateType: BYTE
{
AttributeAdd=BYTE(UpdateType::COUNT),
AttributeRemove,
AttributeSet,
ChildAppend,
ChildRemove,
Clear,
TagSet,
ValueSet
};


//========
// Update
//========

class NodeUpdate: public Update
{
public:
	// Using
	using Node=Storage::Database::Node;

	// Friends
	friend Node;

protected:
	// Con-/Destructors
	NodeUpdate(Node* Node);

	// Common
	static SIZE_T ReadFromStream(Node* Node, InputStream* Stream);
	static SIZE_T ReadUpdate(Node* Node, InputStream* Stream, NodeUpdateType Id);
	Node* m_Node;
};


//===============
// Attribute Add
//===============

class NodeUpdateAttributeAdd: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Handle<String> Key;
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::AttributeAdd);
	Handle<String> Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateAttributeAdd(Node* Node, UINT Sequence=-1, Handle<String> Key=nullptr, Handle<String> Value=nullptr);
	static VOID Create(Node* Node, UINT Sequence, Handle<String> Key, Handle<String> Value);
};


//==================
// Attribute Remove
//==================

class NodeUpdateAttributeRemove: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::AttributeRemove);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateAttributeRemove(Node* Node, UINT Sequence=-1);
	static VOID Create(Node* Node, UINT Sequence);
};


//===============
// Attribute Set
//===============

class NodeUpdateAttributeSet: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::AttributeSet);
	Handle<String> Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateAttributeSet(Node* Node, UINT Sequence=-1, Handle<String> Value=nullptr);
	static VOID Create(Node* Node, UINT Sequence, Handle<String> Value);
};


//==============
// Child Append
//==============

class NodeUpdateChildAppend: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Handle<Node> Child;
	UINT Id;
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::ChildAppend);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateChildAppend(Node* Parent, UINT Sequence=-1, Handle<Node> Child=nullptr);
	static VOID Create(Node* Parent, UINT Sequence, Handle<Node> Child);
};


//==============
// Child Remove
//==============

class NodeUpdateChildRemove: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::ChildRemove);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateChildRemove(Node* Node, UINT Sequence=-1);
	static VOID Create(Node* Node, UINT Sequence);
};


//=======
// Clear
//=======

class NodeUpdateClear: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	static const BYTE Type=BYTE(NodeUpdateType::Clear);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateClear(Node* Node);
	static VOID Create(Node* Node);
};


//=========
// Tag Set
//=========

class NodeUpdateTagSet: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	Handle<String> Tag;
	static const BYTE Type=BYTE(NodeUpdateType::TagSet);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateTagSet(Node* Node, Handle<String> Tag=nullptr);
	static VOID Create(Node* Node, Handle<String> Tag);
};


//===========
// Value Set
//===========

class NodeUpdateValueSet: public NodeUpdate
{
public:
	// Friends
	friend Node;
	friend NodeUpdate;
	friend Object;

	// Common
	static const BYTE Type=BYTE(NodeUpdateType::ValueSet);
	Handle<String> Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateValueSet(Node* Node, Handle<String> Value=nullptr);
	static VOID Create(Node* Node, Handle<String> Value);
};

}