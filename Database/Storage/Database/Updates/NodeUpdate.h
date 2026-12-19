//==============
// NodeUpdate.h
//==============

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Updates/EntryUpdate.h"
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

namespace Storage::Database::Updates {


//=========
// Updates
//=========

enum class NodeUpdateId: BYTE
{
None=0,
AttributeRemove=BYTE(EntryUpdateId::COUNT),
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

class NodeUpdate: public EntryUpdate
{
public:
	// Friends
	friend Node;

protected:
	// Con-/Destructors
	NodeUpdate(Node* Node);

	// Common
	static SIZE_T ReadFromStream(Node* Node, InputStream* Stream);
	static SIZE_T ReadUpdate(Node* Node, InputStream* Stream, NodeUpdateId Id);
	Node* m_Node;
};


//==================
// Attribute Remove
//==================

class NodeUpdateAttributeRemove: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateAttributeRemove(Node* Node);
	NodeUpdateAttributeRemove(Node* Node, Handle<String> Key);

	// Common
	inline Handle<String> GetKey()const { return m_Key; }
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	Handle<String> m_Key;
};


//===============
// Attribute Set
//===============

class NodeUpdateAttributeSet: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateAttributeSet(Node* Node);
	NodeUpdateAttributeSet(Node* Node, Handle<String> Key, Handle<String> Value);

	// Common
	inline Handle<String> GetKey()const { return m_Key; }
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	Handle<String> m_Key;
	Handle<String> m_Value;
};


//==============
// Child Append
//==============

class NodeUpdateChildAppend: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateChildAppend(Node* Parent);
	NodeUpdateChildAppend(Node* Parent, UINT Child);

	// Common
	inline UINT GetChild()const { return m_Child; }
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	UINT m_Child;
};


//==============
// Child-Remove
//==============

class NodeUpdateChildRemove: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateChildRemove(Node* Node);
	NodeUpdateChildRemove(Node* Node, UINT Child);

	// Common
	inline UINT GetChild()const { return m_Child; }
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	UINT m_Child;
};


//=======
// Clear
//=======

class NodeUpdateClear: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateClear(Node* Node);

	// Common
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;
};


//=========
// Tag Set
//=========

class NodeUpdateTagSet: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateTagSet(Node* Node);
	NodeUpdateTagSet(Node* Node, Handle<String> Tag);

	// Common
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	Handle<String> m_Tag;
};


//===========
// Value Set
//===========

class NodeUpdateValueSet: public NodeUpdate
{
public:
	// Con-/Destructors
	NodeUpdateValueSet(Node* Node);
	NodeUpdateValueSet(Node* Node, Handle<String> Value);

	// Common
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

private:
	// Common
	Handle<String> m_Value;
};

}