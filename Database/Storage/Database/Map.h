//=======
// Map.h
//=======

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Node.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//=====
// Map
//=====

template <class key_t, class value_t>
class Map: private Node
{
public:
	// Settings
	static constexpr WORD GROUP_SIZE=10;
	static constexpr LPCSTR MAP_TAG="Map";

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Map> Create(Database* Database)
		{
		return Object::Create<Map>(Database, 0);
		}

	// Common
	BOOL Set(key_t const& Key, value_t const& Value);

private:
	// Con-/Destructors
	Map(Database* Database, UINT Block):
		Node(Database, Block)
		{
		if(m_Block)
			{
			if(m_Tag!=MAP_TAG)
				throw InvalidArgumentException();
			return;
			}
		}

	// Group
	class Group: public Entry
		{
		public:
			// Common
			virtual key_t const& GetFirstKey();
			virtual key_t const& GetLastKey();
			virtual WORD GetLevel();
			virtual BOOL Set(key_t const& Key, value_t const& Value);
		};

	// Item-Group
	class ItemGroup: public Group
		{
		public:
			// Common
			key_t const& GetFirstKey()override;
			key_t const& GetLastKey()override;
			WORD GetLevel()override { return 0; }
			BOOL Set(key_t const& Key, value_t const& Value)override;
		};

	// Parent-Group
	class ParentGroup: public Group
		{
		public:
			// Common
			key_t const& GetFirstKey()override;
			key_t const& GetLastKey()override;
			WORD GetLevel()override;
			BOOL Set(key_t const& Key, value_t const& Value)override;
		};

	// Common
	Handle<Group> m_Root;
};

}