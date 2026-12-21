//================
// NodeUpdate.cpp
//================

// Updates for database nodes.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#include "NodeUpdate.h"


//=======
// Using
//=======

#include "Storage/Database/Node.h"
#include "Storage/Encoding/Dwarf.h"

using namespace Storage::Encoding;


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//========
// Update
//========

NodeUpdate::NodeUpdate(Node* node):
EntryUpdate(node),
m_Node(node)
{}

SIZE_T NodeUpdate::ReadFromStream(Node* node, InputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::None;
while(stream->Available())
	{
	size+=stream->Read(&type, sizeof(NodeUpdateType));
	if(type==NodeUpdateType::None)
		break;
	size+=ReadUpdate(node, stream, type);
	}
return size;
}

SIZE_T NodeUpdate::ReadUpdate(Node* node, InputStream* stream, NodeUpdateType type)
{
switch(type)
	{
	case NodeUpdateType::AttributeAdd:
		{
		auto update=new NodeUpdateAttributeAdd(node);
		SIZE_T size=update->ReadFromStream(stream);
		NodeAttribute::Create(node, update);
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::AttributeRemove:
		{
		auto update=new NodeUpdateAttributeRemove(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->RemoveAttribute(update->Sequence);
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::AttributeSet:
		{
		auto update=new NodeUpdateAttributeSet(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->SetAttribute(update->Sequence, update->Value);
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::ChildAppend:
		{
		auto update=new NodeUpdateChildAppend(node);
		SIZE_T size=update->ReadFromStream(stream);
		NodeChild::Create(node, update);
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::ChildRemove:
		{
		auto update=new NodeUpdateChildRemove(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->RemoveChild(update->Sequence);
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::Clear:
		{
		auto update=new NodeUpdateClear(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->ClearInternal();
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::TagSet:
		{
		auto update=new NodeUpdateTagSet(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->m_Tag=update->Tag;
		AppendUpdate(node, update);
		return size;
		}
	case NodeUpdateType::ValueSet:
		{
		auto update=new NodeUpdateValueSet(node);
		SIZE_T size=update->ReadFromStream(stream);
		node->m_Value=update->Value;
		AppendUpdate(node, update);
		return size;
		}
	default:
		{
		return EntryUpdate::ReadUpdate(node, stream, (EntryUpdateType)type);
		}
	}
}


//===============
// Attribute Add
//===============

NodeUpdateAttributeAdd::NodeUpdateAttributeAdd(Node* node, UINT seq, Handle<String> key, Handle<String> value):
NodeUpdate(node),
Key(key),
Sequence(seq),
Value(value)
{}

VOID NodeUpdateAttributeAdd::Create(Node* node, UINT seq, Handle<String> key, Handle<String> value)
{
auto update=new NodeUpdateAttributeAdd(node, seq, key, value);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateAttributeAdd::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Key.ReadFromStream(stream);
size+=Value.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateAttributeAdd::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::AttributeAdd;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Key.WriteToStream(stream);
size+=Value.WriteToStream(stream);
return size;
}


//==================
// Attribute Remove
//==================

NodeUpdateAttributeRemove::NodeUpdateAttributeRemove(Node* node, UINT seq):
NodeUpdate(node),
Sequence(seq)
{}

VOID NodeUpdateAttributeRemove::Create(Node* node, UINT seq)
{
auto update=GetUpdate(node);
while(update)
	{
	auto attr_set=dynamic_cast<NodeUpdateAttributeSet*>(update);
	if(attr_set)
		{
		if(attr_set->Sequence==seq)
			{
			DeleteUpdate(node, update);
			break;
			}
		}
	update=NextUpdate(node, update);
	}
update=new NodeUpdateAttributeRemove(node, seq);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateAttributeRemove::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
return size;
}

SIZE_T NodeUpdateAttributeRemove::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::AttributeRemove;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Dwarf::Write(stream, Sequence);
return size;
}


//===============
// Attribute Set
//===============

NodeUpdateAttributeSet::NodeUpdateAttributeSet(Node* node, UINT seq, Handle<String> value):
NodeUpdate(node),
Sequence(seq),
Value(value)
{}

VOID NodeUpdateAttributeSet::Create(Node* node, UINT seq, Handle<String> value)
{
auto update=GetUpdate(node);
while(update)
	{
	auto attr_set=dynamic_cast<NodeUpdateAttributeSet*>(update);
	if(attr_set)
		{
		if(attr_set->Sequence==seq)
			{
			DeleteUpdate(node, update);
			break;
			}
		}
	update=NextUpdate(node, update);
	}
update=new NodeUpdateAttributeSet(node, seq, value);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateAttributeSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Value.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateAttributeSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::AttributeSet;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Value.WriteToStream(stream);
return size;
}


//==============
// Child Append
//==============

NodeUpdateChildAppend::NodeUpdateChildAppend(Node* node, UINT seq, Handle<Node> child):
NodeUpdate(node),
Child(child),
Id(0),
Sequence(seq)
{}

VOID NodeUpdateChildAppend::Create(Node* node, UINT seq, Handle<Node> child)
{
auto update=new NodeUpdateChildAppend(node, seq, child);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateChildAppend::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
size+=Dwarf::Read(stream, &Id);
if(Id==0)
	{
	auto child=Node::Create(m_Node);
	size+=child->ReadFromStream(stream);
	}
return size;
}

SIZE_T NodeUpdateChildAppend::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::ChildAppend;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Dwarf::Write(stream, Sequence);
size+=Dwarf::Write(stream, Id);
if(Id==0)
	size+=Child->WriteToStream(stream);
return size;
}


//==============
// Child Remove
//==============

NodeUpdateChildRemove::NodeUpdateChildRemove(Node* node, UINT seq):
NodeUpdate(node),
Sequence(seq)
{}

VOID NodeUpdateChildRemove::Create(Node* node, UINT seq)
{
BOOL skip=false;
auto update=GetUpdate(node);
while(update)
	{
	auto child_append=dynamic_cast<NodeUpdateChildAppend*>(update);
	if(child_append)
		{
		if(child_append->Sequence==seq)
			{
			DeleteUpdate(node, update);
			skip=true;
			break;
			}
		}
	update=NextUpdate(node, update);
	}
if(!skip)
	{
	update=new NodeUpdateChildRemove(node, seq);
	AppendUpdate(node, update);
	}
}

SIZE_T NodeUpdateChildRemove::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &Sequence);
return size;
}

SIZE_T NodeUpdateChildRemove::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::ChildRemove;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Dwarf::Write(stream, Sequence);
return size;
}


//=======
// Clear
//=======

NodeUpdateClear::NodeUpdateClear(Node* node):
NodeUpdate(node)
{}

VOID NodeUpdateClear::Create(Node* node)
{
auto update=GetUpdate(node);
while(update)
	{
	auto tag_set=dynamic_cast<NodeUpdateTagSet*>(update);
	if(tag_set)
		{
		update=NextUpdate(node, update);
		continue;
		}
	update=DeleteUpdate(node, update);
	}
update=new NodeUpdateClear(node);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateClear::ReadFromStream(InputStream* stream)
{
return 0;
}

SIZE_T NodeUpdateClear::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::Clear;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
return size;
}


//=========
// Tag Set
//=========

NodeUpdateTagSet::NodeUpdateTagSet(Node* node, Handle<String> tag):
NodeUpdate(node),
Tag(tag)
{}

VOID NodeUpdateTagSet::Create(Node* node, Handle<String> tag)
{
auto update=GetUpdate(node);
while(update)
	{
	auto tag_set=dynamic_cast<NodeUpdateTagSet*>(update);
	if(tag_set)
		{
		DeleteUpdate(node, update);
		break;
		}
	update=NextUpdate(node, update);
	}
update=new NodeUpdateTagSet(node, tag);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateTagSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Tag.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateTagSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::TagSet;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Tag.WriteToStream(stream);
return size;
}


//===========
// Value-Set
//===========

NodeUpdateValueSet::NodeUpdateValueSet(Node* node, Handle<String> value):
NodeUpdate(node),
Value(value)
{}

VOID NodeUpdateValueSet::Create(Node* node, Handle<String> value)
{
auto update=GetUpdate(node);
while(update)
	{
	auto value_set=dynamic_cast<NodeUpdateValueSet*>(update);
	if(value_set)
		{
		DeleteUpdate(node, update);
		break;
		}
	update=NextUpdate(node, update);
	}
update=new NodeUpdateValueSet(node, value);
AppendUpdate(node, update);
}

SIZE_T NodeUpdateValueSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Value.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateValueSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto type=NodeUpdateType::ValueSet;
size+=OutputStream::Write(stream, &type, sizeof(NodeUpdateType));
size+=Value.WriteToStream(stream);
return size;
}

}