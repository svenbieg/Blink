//==============
// NodeUpdate.h
//==============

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

namespace Storage::Database::Updates {


//========
// Update
//========

NodeUpdate::NodeUpdate(Node* node):
EntryUpdate(node),
m_Node(node)
{}

SIZE_T NodeUpdate::ReadFromStream(Node* node, InputStream* stream)
{
return ReadUpdates<Node, NodeUpdate, NodeUpdateId>(node, stream);
/*SIZE_T size=0;
auto id=NodeUpdateId::None;
while(stream->Available())
	{
	size+=stream->Read(&id, sizeof(NodeUpdateId));
	if(id==NodeUpdateId::None)
		break;
	size+=ReadUpdate(node, stream, id);
	}
return size;*/
}

SIZE_T NodeUpdate::ReadUpdate(Node* node, InputStream* stream, NodeUpdateId id)
{
switch(id)
	{
	case NodeUpdateId::AttributeRemove:
		{
		auto update=new NodeUpdateAttributeRemove(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::AttributeSet:
		{
		auto update=new NodeUpdateAttributeSet(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::ChildAppend:
		{
		auto update=new NodeUpdateChildAppend(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::ChildRemove:
		{
		auto update=new NodeUpdateChildRemove(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::Clear:
		{
		auto update=new NodeUpdateClear(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::TagSet:
		{
		auto update=new NodeUpdateTagSet(node);
		return update->ReadFromStream(stream);
		}
	case NodeUpdateId::ValueSet:
		{
		auto update=new NodeUpdateValueSet(node);
		return update->ReadFromStream(stream);
		}
	default:
		{
		return EntryUpdate::ReadUpdate(node, stream, (EntryUpdateId)id);
		}
	}
}


//==================
// Attribute Remove
//==================

NodeUpdateAttributeRemove::NodeUpdateAttributeRemove(Node* node):
NodeUpdate(node)
{
AppendUpdate(this);
}

NodeUpdateAttributeRemove::NodeUpdateAttributeRemove(Node* node, Handle<String> key):
NodeUpdate(node),
m_Key(key)
{
auto update=GetUpdate();
while(update)
	{
	auto attr_set=dynamic_cast<NodeUpdateAttributeSet*>(update);
	if(attr_set)
		{
		if(attr_set->GetKey()==key)
			{
			DeleteUpdate(update);
			break;
			}
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateAttributeRemove::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=m_Key.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateAttributeRemove::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::AttributeRemove;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=m_Key.WriteToStream(stream);
return size;
}


//===============
// Attribute Set
//===============

NodeUpdateAttributeSet::NodeUpdateAttributeSet(Node* node):
NodeUpdate(node)
{
AppendUpdate(this);
}

NodeUpdateAttributeSet::NodeUpdateAttributeSet(Node* node, Handle<String> key, Handle<String> value):
NodeUpdate(node),
m_Key(key),
m_Value(value)
{
auto update=GetUpdate();
while(update)
	{
	auto attr_remove=dynamic_cast<NodeUpdateAttributeRemove*>(update);
	if(attr_remove)
		{
		if(attr_remove->GetKey()==key)
			{
			DeleteUpdate(update);
			break;
			}
		}
	auto attr_set=dynamic_cast<NodeUpdateAttributeSet*>(update);
	if(attr_set)
		{
		if(attr_set->GetKey()==key)
			{
			DeleteUpdate(update);
			break;
			}
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateAttributeSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=m_Key.ReadFromStream(stream);
size+=m_Value.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateAttributeSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::AttributeSet;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=m_Key.WriteToStream(stream);
size+=m_Value.WriteToStream(stream);
return size;
}


//==============
// Child Append
//==============

NodeUpdateChildAppend::NodeUpdateChildAppend(Node* node):
NodeUpdate(node),
m_Child(-1)
{
AppendUpdate(this);
}

NodeUpdateChildAppend::NodeUpdateChildAppend(Node* node, UINT child):
NodeUpdate(node),
m_Child(child)
{
auto update=GetUpdate();
while(update)
	{
	auto child_rem=dynamic_cast<NodeUpdateChildRemove*>(update);
	if(child_rem)
		{
		if(child_rem->GetChild()==child)
			{
			DeleteUpdate(update);
			break;
			}
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateChildAppend::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &m_Child);
return size;
}

SIZE_T NodeUpdateChildAppend::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::ChildAppend;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=Dwarf::Write(stream, m_Child);
return size;
}


//==============
// Child Remove
//==============

NodeUpdateChildRemove::NodeUpdateChildRemove(Node* node):
NodeUpdate(node),
m_Child(-1)
{
AppendUpdate(this);
}

NodeUpdateChildRemove::NodeUpdateChildRemove(Node* node, UINT child):
NodeUpdate(node),
m_Child(child)
{
auto update=GetUpdate();
while(update)
	{
	auto child_append=dynamic_cast<NodeUpdateChildAppend*>(update);
	if(child_append)
		{
		if(child_append->GetChild()==child)
			{
			DeleteUpdate(update);
			break;
			}
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateChildRemove::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=Dwarf::Read(stream, &m_Child);
return size;
}

SIZE_T NodeUpdateChildRemove::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::ChildRemove;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=Dwarf::Write(stream, m_Child);
return size;
}


//=======
// Clear
//=======

NodeUpdateClear::NodeUpdateClear(Node* node):
NodeUpdate(node)
{
auto update=GetUpdate();
while(update)
	{
	auto tag_set=dynamic_cast<NodeUpdateTagSet*>(update);
	if(tag_set)
		{
		update=NextUpdate(update);
		continue;
		}
	update=DeleteUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateClear::ReadFromStream(InputStream* stream)
{
return 0;
}

SIZE_T NodeUpdateClear::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::Clear;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
return size;
}


//=========
// Tag Set
//=========

NodeUpdateTagSet::NodeUpdateTagSet(Node* node):
NodeUpdate(node)
{
AppendUpdate(this);
}

NodeUpdateTagSet::NodeUpdateTagSet(Node* node, Handle<String> tag):
NodeUpdate(node),
m_Tag(tag)
{
auto update=GetUpdate();
while(update)
	{
	auto tag_set=dynamic_cast<NodeUpdateTagSet*>(update);
	if(tag_set)
		{
		DeleteUpdate(update);
		break;
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateTagSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=m_Tag.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateTagSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::TagSet;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=m_Tag.WriteToStream(stream);
return size;
}


//===========
// Value-Set
//===========

NodeUpdateValueSet::NodeUpdateValueSet(Node* node):
NodeUpdate(node)
{
AppendUpdate(this);
}

NodeUpdateValueSet::NodeUpdateValueSet(Node* node, Handle<String> value):
NodeUpdate(node),
m_Value(value)
{
auto update=GetUpdate();
while(update)
	{
	auto value_set=dynamic_cast<NodeUpdateValueSet*>(update);
	if(value_set)
		{
		DeleteUpdate(update);
		break;
		}
	update=NextUpdate(update);
	}
AppendUpdate(this);
}

SIZE_T NodeUpdateValueSet::ReadFromStream(InputStream* stream)
{
SIZE_T size=0;
size+=m_Value.ReadFromStream(stream);
return size;
}

SIZE_T NodeUpdateValueSet::WriteToStream(OutputStream* stream)
{
SIZE_T size=0;
auto id=NodeUpdateId::ValueSet;
size+=OutputStream::Write(stream, &id, sizeof(NodeUpdateId));
size+=m_Value.WriteToStream(stream);
return size;
}

}