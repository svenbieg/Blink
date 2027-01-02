//==============
// NodeUpdate.h
//==============

// Updates for database nodes.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Update.h"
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
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, UINT Sequence, Handle<String> Key, Handle<String> Value);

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
};


//==================
// Attribute Remove
//==================

class NodeUpdateAttributeRemove: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, UINT Sequence);

	// Common
	UINT Sequence;
	static const BYTE Type=BYTE(NodeUpdateType::AttributeRemove);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateAttributeRemove(Node* Node, UINT Sequence=-1);
};


//===============
// Attribute Set
//===============

class NodeUpdateAttributeSet: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, UINT Sequence, Handle<String> Value);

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
};


//==============
// Child Append
//==============

class NodeUpdateChildAppend: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Parent, Handle<Node> Child);

	// Common
	Handle<Node> Child;
	UINT Id;
	static const BYTE Type=BYTE(NodeUpdateType::ChildAppend);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateChildAppend(Node* Parent, Handle<Node> Child=nullptr);
};


//==============
// Child Remove
//==============

class NodeUpdateChildRemove: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, UINT Id);

	// Common
	UINT Id;
	static const BYTE Type=BYTE(NodeUpdateType::ChildRemove);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateChildRemove(Node* Node, UINT Id=0);
};


//=======
// Clear
//=======

class NodeUpdateClear: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node);

	// Common
	static const BYTE Type=BYTE(NodeUpdateType::Clear);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateClear(Node* Node);
};


//=========
// Tag Set
//=========

class NodeUpdateTagSet: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, Handle<String> Tag);

	// Common
	Handle<String> Tag;
	static const BYTE Type=BYTE(NodeUpdateType::TagSet);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateTagSet(Node* Node, Handle<String> Tag=nullptr);
};


//===========
// Value Set
//===========

class NodeUpdateValueSet: public NodeUpdate
{
public:
	// Friends
	friend Object;

	// Con-/Destructors
	static VOID Create(Node* Node, Handle<String> Value);

	// Common
	static const BYTE Type=BYTE(NodeUpdateType::ValueSet);
	Handle<String> Value;

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Con-/Destructors
	NodeUpdateValueSet(Node* Node, Handle<String> Value=nullptr);
};

}