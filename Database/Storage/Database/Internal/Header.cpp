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
SetAttribute("Backup", backup);
m_Backup=backup;
}

VOID Header::Flush()
{
for(UINT pos=0; pos<COUNT; pos++)
	m_Nodes[pos]->Update();
}

VOID Header::Used(UINT used)
{
SetAttribute("Used", used);
m_Used=used;
}


//==========================
// Con-/Destructors Private
//==========================

Header::Header(Database* database, UINT id, FileCreateMode create):
m_Backup(0),
m_Database(database),
m_Id(id),
m_MapFree(0),
m_Used(0),
m_Volume(database->m_Volume)
{
if(create==FileCreateMode::CreateAlways)
	{
	Initialize();
	return;
	}
UINT first=COUNT;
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
		m_Nodes[pos]=node;
		if(first==COUNT)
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
	Initialize();
	return;
	}
auto first_record=m_Nodes[first]->m_Record;
UINT first_pos=first_record->GetPosition();
Handle<Node> valid;
UINT valid_pos=first_pos;
for(UINT pos=0; pos<COUNT; pos++)
	{
	if(pos==first)
		continue;
	if(m_Nodes[pos])
		{
		auto record=m_Nodes[pos]->m_Record;
		if(record->GetPosition()==first_pos)
			continue;
		}
	auto record=Record::Create(m_Volume, id+pos, FileCreateMode::CreateAlways);
	m_Nodes[first]->WriteToStream(record);
	record->Flush();
	m_Nodes[pos]=Node::Create(database, id+pos);
	if(!valid)
		{
		valid=m_Nodes[pos];
		valid_pos=record->GetPosition();
		}
	}
if(first_pos!=valid_pos)
	{
	auto record=Record::Create(m_Volume, id+first, FileCreateMode::CreateAlways);
	valid->WriteToStream(record);
	record->Flush();
	m_Nodes[first]=Node::Create(database, id+first);
	}
auto node=m_Nodes[0];
node->GetAttribute("Backup", &m_Backup);
node->GetAttribute("MapFree", &m_MapFree);
node->GetAttribute("Used", &m_Used);
}


//================
// Common Private
//================

VOID Header::Initialize()
{
m_Volume->Erase(m_Id, COUNT);
for(UINT pos=0; pos<COUNT; pos++)
	{
	m_Nodes[pos]=Node::Create(m_Database, m_Id+pos);
	m_Nodes[pos]->SetTag(nullptr, "Header");
	}
}

VOID Header::SetAttribute(Handle<String> key, UINT value)
{
auto value_str=String::Create(value);
for(UINT pos=0; pos<COUNT; pos++)
	m_Nodes[pos]->SetAttribute(nullptr, key, value_str);
}

}