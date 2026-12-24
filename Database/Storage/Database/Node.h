//========
// Node.h
//========

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Collections/list.hpp"
#include "Collections/map.hpp"
#include "Storage/Database/Internal/Node/NodeAttribute.h"
#include "Storage/Database/Internal/Node/NodeChild.h"
#include "Storage/Database/Internal/Node/NodeUpdate.h"
#include "Storage/Database/Entry.h"
#include "Storage/Streams/StreamReader.h"
#include "Storage/Xml/Xml.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
class Database;
class Editor;
class NodeAttributeIterator;
class NodeChildIterator;
}

namespace Storage::Database::Internal
{
class Header;
}


//===========
// Namespace
//===========

namespace Storage::Database {


//======
// Node
//======

class Node: public Entry, public Storage::Xml::Xml
{
public:
	// Using
	using Header=Internal::Header;
	using NodeAttribute=Internal::Node::NodeAttribute;
	using NodeChild=Internal::Node::NodeChild;
	using NodeUpdate=Internal::Node::NodeUpdate;
	using NodeUpdateChildAppend=Internal::Node::NodeUpdateChildAppend;
	using StreamReader=Storage::Streams::StreamReader;
	using XmlAttributeIterator=Storage::Xml::XmlAttributeIterator;
	using XmlChildIterator=Storage::Xml::XmlChildIterator;

	// Friends
	friend Entry;
	friend Header;
	friend NodeAttribute;
	friend NodeAttributeIterator;
	friend NodeChild;
	friend NodeChildIterator;
	friend NodeUpdate;
	friend NodeUpdateChildAppend;
	friend Object;

	// Con-/Destructors
	static inline Handle<Node> Create(Editor* Editor, Entry* Parent, Handle<String> Tag=nullptr)
		{
		return Object::Create<Node>(Editor, Parent, Tag);
		}

	// Common
	BOOL Clear()override;
	BOOL Clear(Editor* Editor);
	Handle<String> GetAttribute(Handle<String> Key)override;
	BOOL GetAttribute(Handle<String> Key, UINT* Value);
	Handle<XmlAttributeIterator> GetAttributes()override;
	Handle<Node> GetChild(Handle<String> Tag);
	Handle<Node> GetChildAt(UINT Position);
	UINT GetChildCount()override;
	Handle<XmlChildIterator> GetChildren()override;
	Handle<String> GetTag()override;
	Handle<String> GetValue()override;
	BOOL HasAttribute(Handle<String> Key)override;
	BOOL RemoveAttribute(Handle<String> Key)override;
	BOOL RemoveAttribute(Editor* Editor, Handle<String> Key);
	VOID RemoveChild(Handle<Node> Child);
	VOID RemoveChild(Editor* Editor, Handle<Node> Child);
	BOOL SetAttribute(Handle<String> Key, Handle<String> Value)override;
	BOOL SetAttribute(Editor* Editor, Handle<String> Key, Handle<String> Value);
	BOOL SetTag(Handle<String> Tag)override;
	BOOL SetTag(Editor* Editor, Handle<String> Tag);
	BOOL SetValue(Handle<String> Value)override;
	BOOL SetValue(Editor* Editor, Handle<String> Value);

	// Entry
	SIZE_T ReadFromStream(InputStream* Stream)override;
	SIZE_T WriteToStream(OutputStream* Stream)override;

protected:
	// Settings
	static const UINT NODE_TYPE=ENTRY_TYPE('NODE');

	// Using
	using AttributeMap=Collections::map<Handle<String>, Handle<NodeAttribute>>;
	using ChildList=Collections::list<Handle<NodeChild>>;

	// Con-/Destructors
	Node();
	Node(Database* Database, UINT Id);
	Node(Database* Database, Handle<String> Tag);
	Node(Editor* Editor, Entry* Parent, Handle<String> Tag);
	static inline Handle<Node> Create()
		{
		return Object::Create<Node>();
		}
	static inline Handle<Node> Create(Database* Database, UINT Id)
		{
		return Object::Create<Node>(Database, Id);
		}
	static inline Handle<Node> Create(Database* Database, Handle<String> Tag)
		{
		return Object::Create<Node>(Database, Tag);
		}

	// Common
	VOID ClearInternal();
	VOID OnChildReleased(Entry* Child)override;
	SIZE_T ReadFromStream(StreamReader& Reader);
	VOID RemoveAttribute(UINT Sequence);
	VOID RemoveChild(UINT Sequence);
	VOID Reset()override;
	VOID SetAttribute(UINT Sequence, Handle<String> Value);
	UINT m_Attribute;
	AttributeMap m_Attributes;
	UINT m_Child;
	ChildList m_Children;
	Handle<String> m_Tag;
	Handle<String> m_Value;
};


//====================
// Attribute-Iterator
//====================

class NodeAttributeIterator: public Storage::Xml::XmlAttributeIterator
{
public:
	// Using
	using AccessMode=Concurrency::AccessMode;
	using NodeAttribute=Internal::Node::NodeAttribute;

	// Friends
	friend Node;
	friend Object;

	// Access
	Handle<String> GetKey()const override { return m_It.get_key(); }
	Handle<String> GetValue()const override { return m_It.get_value()->Value; }
	BOOL HasCurrent()const override { return m_It.has_current(); }

	// Navigation
	BOOL Begin()override { return m_It.begin(); }
	BOOL End()override { return m_It.rbegin(); }
	UINT GetPosition() { return m_It.get_position(); }
	BOOL MoveNext()override { return m_It.move_next(); }
	BOOL MovePrevious()override { return m_It.move_previous(); }
	BOOL SetPosition(UINT Position)override { return m_It.set_position(Position); }

private:
	// Con-/Destructors
	NodeAttributeIterator(Node* Node): m_It(&Node->m_Attributes), m_Node(Node)
		{
		m_Node->m_Mutex.Lock(AccessMode::ReadOnly);
		}
	~NodeAttributeIterator()
		{
		m_Node->m_Mutex.Unlock(AccessMode::ReadOnly);
		}
	static inline Handle<NodeAttributeIterator> Create(Node* Node)
		{
		return Object::Create<NodeAttributeIterator>(Node);
		}

	// Common
	typename Collections::map<Handle<String>, Handle<NodeAttribute>>::iterator m_It;
	Handle<Node> m_Node;
};


//================
// Child-Iterator
//================

class NodeChildIterator: public Storage::Xml::XmlChildIterator
{
public:
	// Using
	using AccessMode=Concurrency::AccessMode;
	using NodeChild=Internal::Node::NodeChild;
	using Xml=Storage::Xml::Xml;

	// Friends
	friend Node;
	friend Object;

	// Access
	Handle<Xml> GetCurrent()const override { return m_It.get_current()->Get(); }
	BOOL HasCurrent()const override { return m_It.has_current(); }

	// Navigation
	BOOL Begin()override { return m_It.begin(); }
	BOOL End()override { return m_It.rbegin(); }
	UINT GetPosition() { return m_It.get_position(); }
	BOOL MoveNext()override { return m_It.move_next(); }
	BOOL MovePrevious()override { return m_It.move_previous(); }
	BOOL SetPosition(UINT Position)override { return m_It.set_position(Position); }

protected:
	// Con-/Destructors
	NodeChildIterator(Node* Node): m_It(&Node->m_Children), m_Node(Node)
		{
		m_Node->m_Mutex.Lock(AccessMode::ReadOnly);
		}
	~NodeChildIterator()
		{
		m_Node->m_Mutex.Unlock(AccessMode::ReadOnly);
		}
	static inline Handle<NodeChildIterator> Create(Node* Node)
		{
		return Object::Create<NodeChildIterator>(Node);
		}

	// Common
	typename Collections::list<Handle<NodeChild>>::iterator m_It;
	Handle<Node> m_Node;
};

}