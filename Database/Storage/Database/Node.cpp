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
#include "Storage/Record.h"

using namespace Concurrency;
using namespace Devices::System;
using namespace Storage::Database::Internal::Node;
using namespace Storage::Encoding;
using namespace Storage::Xml;


//===========
// Namespace
//===========

namespace Storage::Database {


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
for(auto item: m_Children)
	{
	auto child=item->Get();
	child->Destroy(editor);
	}
m_Children.clear();
m_Value=nullptr;
if(m_Record)
	NodeUpdateClear::Create(this);
Invalidate(editor);
return true;
}

Handle<String> Node::GetAttribute(Handle<String> key)
{
ReadLock lock(m_Mutex);
Handle<NodeAttribute> attr;
if(m_Attributes.try_get(key, &attr))
	return attr->Value;
return nullptr;
}

BOOL Node::GetAttribute(Handle<String> key, UINT* value_ptr)
{
auto value=GetAttribute(key);
if(!value)
	return false;
return value->ToUInt(value_ptr);
}

Handle<XmlAttributeIterator> Node::GetAttributes()
{
return NodeAttributeIterator::Create(this);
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
Handle<NodeAttribute> attr;
if(!m_Attributes.remove(key, &attr))
	return false;
if(m_Record)
	NodeUpdateAttributeRemove::Create(this, attr->Sequence);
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
for(auto it=m_Children.begin(); it.has_current(); it.move_next())
	{
	auto item=it.get_current();
	if(item->Child==child)
		{
		child->m_Parent=nullptr;
		if(item->Id)
			{
			if(m_Record)
				NodeUpdateChildRemove::Create(this, item->Id);
			}
		it.remove_current();
		Invalidate(editor);
		return;
		}
	}
throw NotFoundException();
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
Handle<NodeAttribute> attr;
if(m_Attributes.try_get(key, &attr))
	{
	if(attr->Value==value)
		return false;
	attr->Value=value;
	if(m_Record)
		NodeUpdateAttributeSet::Create(this, attr->Sequence, value);
	}
else
	{
	attr=NodeAttribute::Create(this, m_Attribute++, key, value);
	if(m_Record)
		NodeUpdateAttributeAdd::Create(this, attr->Sequence, key, value);
	}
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
if(m_Record)
	NodeUpdateTagSet::Create(this, tag);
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
if(m_Record)
	NodeUpdateValueSet::Create(this, value);
Invalidate(editor);
return true;
}


//=======
// Entry
//=======

SIZE_T Node::ReadFromStream(InputStream* stream)
{
WriteLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::ReadFromStream(stream);
if(size==0)
	return 0;
size+=m_Tag.ReadFromStream(stream);
UINT attr_count=0;
size+=Dwarf::Read(stream, &attr_count);
for(UINT u=0; u<attr_count; u++)
	{
	UINT seq=0;
	Handle<String> key;
	Handle<String> value;
	size+=Dwarf::Read(stream, &seq);
	size+=key.ReadFromStream(stream);
	size+=value.ReadFromStream(stream);
	NodeAttribute::Create(this, seq, key, value);
	}
UINT child_count=0;
size+=Dwarf::Read(stream, &child_count);
for(UINT u=0; u<child_count; u++)
	{
	UINT id=0;
	size+=Dwarf::Read(stream, &id);
	NodeChild::Create(this, id);
	}
size+=m_Value.ReadFromStream(stream);
return size;
}

SIZE_T Node::WriteToStream(OutputStream* stream)
{
ReadLock lock(m_Mutex);
SIZE_T size=0;
size+=Entry::WriteToStream(stream);
size+=m_Tag.WriteToStream(stream);
UINT attr_count=m_Attributes.get_count();
size+=Dwarf::Write(stream, attr_count);
for(auto const& it: m_Attributes)
	{
	auto const& attr=it.get_value();
	size+=Dwarf::Write(stream, attr->Sequence);
	size+=attr->Key.WriteToStream(stream);
	size+=attr->Value.WriteToStream(stream);
	}
UINT child_count=m_Children.get_count();
size+=Dwarf::Write(stream, child_count);
for(auto const& child: m_Children)
	size+=Dwarf::Write(stream, child->Id);
size+=m_Value.WriteToStream(stream);
return size;
}


//============================
// Con-/Destructors Protected
//============================

Node::Node(Database* database, UINT id):
Entry(database, id, NODE_TYPE),
m_Attribute(0)
{
Reset();
}

Node::Node(Editor* editor, Entry* parent, Handle<String> tag):
Entry(editor, parent, NODE_TYPE),
m_Attribute(0),
m_Tag(tag)
{}


//==================
// Common Protected
//==================

VOID Node::ClearInternal()
{
m_Attributes.clear();
m_Children.clear();
m_Value=nullptr;
}

VOID Node::Destroy(Editor* editor)
{
WriteLock lock(m_Mutex);
Entry::Destroy(editor);
for(auto item: m_Children)
	{
	auto child=item->Get();
	child->Destroy(editor);
	}
ClearInternal();
m_Attribute=0;
m_Tag=nullptr;
}

VOID Node::OnChildReleased(Entry* child)
{
for(auto item: m_Children)
	{
	if(item->Child==child)
		{
		item->Child=nullptr;
		break;
		}
	}
}

VOID Node::RemoveAttribute(UINT seq)
{
for(auto it=m_Attributes.begin(); it.has_current(); it.move_next())
	{
	auto attr=it.get_value();
	if(attr->Sequence==seq)
		{
		it.remove_current();
		return;
		}
	}
throw NotFoundException();
}

VOID Node::RemoveChild(UINT id)
{
for(auto it=m_Children.begin(); it.has_current(); it.move_next())
	{
	auto item=it.get_current();
	if(item->Id==id)
		{
		it.remove_current();
		return;
		}
	}
throw NotFoundException();
}

VOID Node::Reset()
{
WriteLock lock(m_Mutex);
ClearInternal();
m_Record=nullptr;
m_Updates.Clear();
if(m_Id)
	{
	m_Record=Record::Create(m_Volume, m_Id);
	SIZE_T size=ReadFromStream(m_Record);
	if(!size)
		{
		m_Record->Begin();
		return;
		}
	if(!m_Record->SkipUpdates())
		return;
	NodeUpdate::ReadFromStream(this, m_Record);
	}
}

VOID Node::SetAttribute(UINT seq, Handle<String> value)
{
for(auto it=m_Attributes.begin(); it.has_current(); it.move_next())
	{
	auto attr=it.get_value();
	if(attr->Sequence==seq)
		{
		attr->Value=value;
		return;
		}
	}
throw NotFoundException();
}

}