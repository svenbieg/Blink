//============
// Header.cpp
//============

#include "Header.h"


//=======
// Using
//=======

#include "Storage/Database/Database.h"


//===========
// Namespace
//===========

namespace Storage::Database::Internal {


//========
// Common
//========

VOID Header::Backup(UINT backup)
{
m_Backup=backup;
auto value=String::Create(m_Backup);
m_Node->SetAttribute(nullptr, "Backup", value);
}

VOID Header::Flush()
{
throw NotImplementedException();
}

VOID Header::Used(UINT used)
{
m_Used=used;
auto value=String::Create(m_Used);
m_Node->SetAttribute(nullptr, "Used", value);
}


//==========================
// Con-/Destructors Private
//==========================

Header::Header(Database* database, UINT id, Handle<Node> node):
m_Backup(0),
m_Database(database),
m_Id(id),
m_MapFree(0),
m_Node(node),
m_Used(0),
m_Volume(database->m_Volume)
{
if(!m_Node)
	{
	m_Volume->Erase(m_Id, COUNT);
	m_Node=Node::Create(m_Database, m_Id);
	m_Node->SetTag(nullptr, "Header");
	return;
	}
m_Node->GetAttribute("Backup", &m_Backup);
m_Node->GetAttribute("MapFree", &m_MapFree);
m_Node->GetAttribute("Used", &m_Used);
}

Handle<Header> Header::Create(Database* database, UINT id, FileCreateMode create)
{
if(create==FileCreateMode::CreateAlways)
	return Object::Create<Header>(database, id);
Handle<Node> nodes[COUNT];
INT first=-1;
UINT count=0;
for(UINT pos=0; pos<COUNT; pos++)
	{
	try
		{
		auto node=Node::Create(database, id+pos);
		if(node->GetTag()!="Header")
			continue;
		if(create==FileCreateMode::CreateNew)
			throw AlreadyExistsException();
		nodes[pos]=node;
		if(first==-1)
			first=pos;
		count++;
		}
	catch(InvalidArgumentException)
		{
		continue;
		}
	}
if(count==0)
	{
	if(create==FileCreateMode::OpenExisting)
		throw NotFoundException();
	return Object::Create<Header>(database, id);
	}
UINT first_size=nodes[first]->GetSize();
auto volume=database->m_Volume;
Handle<Node> valid;
for(UINT pos=0; pos<COUNT; pos++)
	{
	if(pos==first)
		continue;
	if(nodes[pos])
		{
		if(nodes[pos]->GetSize()==first_size)
			continue;
		}
	auto record=Record::Create(volume, id+pos, FileCreateMode::CreateAlways);
	nodes[first]->WriteToStream(record);
	record->Flush();
	if(!valid)
		valid=Node::Create(database, id+pos);
	}
if(valid)
	{
	auto record=Record::Create(volume, id+first, FileCreateMode::CreateAlways);
	valid->WriteToStream(record);
	record->Flush();
	}
else
	{
	valid=nodes[first];
	}
return Object::Create<Header>(database, id, valid);
}

}