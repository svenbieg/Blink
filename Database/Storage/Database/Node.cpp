//==========
// Node.cpp
//==========

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "Node.h"


//=======
// Using
//=======

#include "Concurrency/ReadLock.h"
#include "Concurrency/WriteLock.h"
#include "Storage/Database/Database.h"
#include "Storage/Encoding/Dwarf.h"
#include "Storage/Streams/StreamReader.h"
#include "Storage/Streams/StreamWriter.h"
#include "Storage/Record.h"

using namespace Concurrency;
using namespace Devices::System;
using namespace Storage::Database::Updates;
using namespace Storage::Encoding;
using namespace Storage::Streams;
using namespace Storage::Xml;


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {


//========
// Common
//========

BOOL Node::Clear()
{
auto editor=m_Database->Edit();
BOOL cleared=Clear(editor);
if(cleared)
	editor->Save();
return cleared;
}

BOOL Node::Clear(Editor* editor)
{
WriteLock lock(m_Mutex);
BOOL clear=false;
clear|=m_Attributes;
clear|=m_Children;
clear|=m_Value;
if(!clear)
	return false;
m_Attributes.clear();
UINT child_count=m_Children.get_count();
for(UINT pos=0; pos<child_count; pos++)
	{
	auto child=GetChildAt(pos);
	child->Clear();
	editor->Free(child->m_Block);
	}
m_Value=nullptr;
if(m_Block)
	new NodeUpdateClear(this);
Invalidate(editor);
return true;
}

Handle<String> Node::GetAttribute(Handle<String> key)
{
ReadLock lock(m_Mutex);
return m_Attributes.get(key);
}

BOOL Node::GetAttribute(Handle<String> key, Handle<String>* value_ptr)
{
ReadLock lock(m_Mutex);
return m_Attributes.try_get(key, value_ptr);
}

Handle<XmlAttributeIterator> Node::GetAttributes()
{
return NodeAttributeIterator::Create(this);
}

Handle<Node> Node::GetChild(Handle<String> tag)
{
ReadLock lock(m_Mutex);
for(auto child: m_Children)
	{
	if(child->GetTag()==tag)
		return child;
	}
throw NotFoundException();
}

Handle<Node> Node::GetChildAt(UINT pos)
{
ReadLock lock(m_Mutex);
UINT block_id=m_Children.get_at(pos);
return Node::Create(m_Database, block_id);
}

UINT Node::GetChildCount()
{
ReadLock lock(m_Mutex);
return m_Children.get_count();
}

Handle<XmlChildIterator> Node::GetChildren()
{
return NodeChildIterator::Create(this);
}

Handle<String> Node::GetTag()
{
ReadLock lock(m_Mutex);
return m_Tag;
}

Handle<String> Node::GetValue()
{
ReadLock lock(m_Mutex);
return m_Value;
}

BOOL Node::HasAttribute(Handle<String> key)
{
ReadLock lock(m_Mutex);
return m_Attributes.contains(key);
}

SIZE_T Node::ReadFromStream(InputStream* stream)
{
WriteLock lock(m_Mutex);
StreamReader reader(stream);
SIZE_T size=0;
size+=Entry::ReadFromStream(reader);
size+=Node::ReadFromStream(reader);
if(!m_Tag)
	throw InvalidArgumentException();
return size;
}

BOOL Node::RemoveAttribute(Handle<String> key)
{
auto editor=m_Database->Edit();
BOOL removed=RemoveAttribute(editor, key);
if(removed)
	editor->Save();
return removed;
}

BOOL Node::RemoveAttribute(Editor* editor, Handle<String> key)
{
WriteLock lock(m_Mutex);
if(!m_Attributes.remove(key))
	return false;
if(m_Block)
	new NodeUpdateAttributeRemove(this, key);
Invalidate(editor);
return true;
}

VOID Node::RemoveChild(Handle<Node> child)
{
auto editor=m_Database->Edit();
RemoveChild(editor, child);
editor->Save();
}

VOID Node::RemoveChild(Editor* editor, Handle<Node> child)
{
WriteLock lock(m_Mutex);
if(!m_Children.remove(child))
	throw NotFoundException();
if(m_Block)
	new NodeUpdateChildRemove(this, child);
Invalidate(editor);
}

BOOL Node::SetAttribute(Handle<String> key, Handle<String> value)
{
auto editor=m_Database->Edit();
BOOL set=SetAttribute(editor, key, value);
if(set)
	editor->Save();
return set;
}

BOOL Node::SetAttribute(Editor* editor, Handle<String> key, Handle<String> value)
{
WriteLock lock(m_Mutex);
if(!m_Attributes.set(key, value))
	return false;
if(m_Block)
	new NodeUpdateAttributeSet(this, key, value);
Invalidate(editor);
return true;
}

BOOL Node::SetTag(Handle<String> tag)
{
auto editor=m_Database->Edit();
BOOL set=SetTag(editor, tag);
if(set)
	editor->Save();
return set;
}

BOOL Node::SetTag(Editor* editor, Handle<String> tag)
{
WriteLock lock(m_Mutex);
if(m_Tag==tag)
	return false;
m_Tag=tag;
if(m_Block)
	new NodeUpdateTagSet(this, tag);
Invalidate(editor);
return true;
}

BOOL Node::SetValue(Handle<String> value)
{
auto editor=m_Database->Edit();
BOOL set=SetValue(editor, value);
if(set)
	editor->Save();
return set;
}

BOOL Node::SetValue(Editor* editor, Handle<String> value)
{
WriteLock lock(m_Mutex);
assert(m_Tag==nullptr);
if(m_Value==value)
	return false;
m_Value=value;
if(m_Block)
	new NodeUpdateValueSet(this, value);
Invalidate(editor);
return true;
}

SIZE_T Node::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
StreamWriter writer(stream);
SIZE_T size=0;
size+=Entry::WriteToStream(writer);
size+=Node::WriteToStream(writer);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Node::Node(Database* database, UINT block):
Entry(database, block, NODE_ID)
{
if(!m_Block)
	return;
m_Record=Record::Create(m_Volume, m_Block);
ReadFromStream(m_Record);
m_Record->SkipUpdates();
NodeUpdate::ReadFromStream(this, m_Record);
}

Node::Node(Database* database, Handle<String> tag):
Entry(database, 0, NODE_ID),
m_Tag(tag)
{}

Node::Node(Node* parent, Handle<String> tag):
Entry(parent->m_Database, 0, NODE_ID),
m_Tag(tag)
{}


//================
// Common Private
//================

SIZE_T Node::ReadFromStream(StreamReader& reader)
{
SIZE_T size=0;
if(!CharHelper::Equal(reader.LastChar, '<'))
	{
	size+=reader.ReadChar();
	if(!CharHelper::Equal(reader.LastChar, '<'))
		throw InvalidArgumentException();
	}
auto tag=reader.ReadString(&size, " />");
if(!tag)
	{
	if(!CharHelper::Equal(reader.LastChar, '/'))
		throw InvalidArgumentException();
	return size;
	}
while(CharHelper::Equal(reader.LastChar, ' '))
	{
	auto key=reader.ReadString(&size, " =/>");
	if(!key)
		break;
	if(!CharHelper::Equal(reader.LastChar, '='))
		throw InvalidArgumentException();
	size+=reader.ReadChar();
	if(!CharHelper::Equal(reader.LastChar, '\"'))
		throw InvalidArgumentException();
	Handle<String> value=reader.ReadString(&size, "\"");
	m_Attributes.set(key, value);
	size+=reader.ReadChar();
	}
if(CharHelper::Equal(reader.LastChar, '/'))
	{
	size+=reader.ReadChar();
	if(!CharHelper::Equal(reader.LastChar, '>'))
		throw InvalidArgumentException();
	m_Tag=tag;
	return size;
	}
if(!CharHelper::Equal(reader.LastChar, '>'))
	throw InvalidArgumentException();
while(1)
	{
	auto value=reader.ReadString(&size, "<");
	if(!CharHelper::Equal(reader.LastChar, '<'))
		throw InvalidArgumentException();
	if(value)
		{
		auto child=Node::Create(this);
		child->m_Value=value;
		m_Children.append(child);
		}
	auto child=Node::Create(this);
	size+=child->ReadFromStream(reader);
	if(!child->m_Tag)
		{
		if(!CharHelper::Equal(reader.LastChar, '/'))
			throw InvalidArgumentException();
		break;
		}
	m_Children.append(child);
	}
auto end_tag=reader.ReadString(&size, ">", "</");
if(!CharHelper::Equal(reader.LastChar, '>'))
	throw InvalidArgumentException();
if(tag!=end_tag)
	throw InvalidArgumentException();
m_Tag=tag;
return size;
}

SIZE_T Node::WriteToStream(StreamWriter& writer)
{
SIZE_T size=0;
if(m_Value)
	{
	size+=writer.Print(m_Value);
	return size;
	}
if(!m_Tag)
	throw InvalidArgumentException();
size+=writer.Print("<");
size+=writer.Print(m_Tag);
for(auto const& attr: m_Attributes)
	{
	auto const& key=attr.get_key();
	auto const& value=attr.get_value();
	size+=writer.Print(" ");
	size+=writer.Print(key);
	size+=writer.Print("=\"");
	size+=writer.Print(value);
	size+=writer.Print("\"");
	}
if(!m_Children.get_count())
	{
	size+=writer.Print(" />");
	return size;
	}
size+=writer.Print(">");
for(auto const& child: m_Children)
	{
	if(child->m_Block)
		{
		size+=writer.Print("<@%u />", child->m_Block);
		}
	else
		{
		size+=child->WriteToStream(writer);
		}
	}
size+=writer.Print("</");
size+=writer.Print(m_Tag);
size+=writer.Print(">");
return size;
}

}}