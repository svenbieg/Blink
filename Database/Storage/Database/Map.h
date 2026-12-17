//=======
// Map.h
//=======

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Updates/MapUpdate.h"
#include "Storage/Database/Entry.h"


//===========
// Namespace
//===========

namespace Storage {
	namespace Database {


//=====
// Map
//=====

template <class key_t, class value_t, class size_t=UINT, WORD GROUP_SIZE=10>
class Map: public Entry
{
public:
	// Using
	using update_t=Storage::Database::Updates::MapUpdate<key_t, value_t, size_t, GROUP_SIZE>;

	// Friends
	friend Object;

	// Common
	VOID Clear();
	BOOL Set(key_t const& Key, value_t const& Value);

private:
	// Settings
	static const UINT MAP_ID=ENTRY_ID('MAP');

	// Con-/Destructors
	Map(Database* Database): Entry(Database, 0, MAP_ID) {}
	Map(Database* Database, UINT Block): Entry(Database, Block, MAP_ID)
		{
		throw NotImplementedException();
		}
	static inline Handle<Map> Create(Database* Database, UINT Block=0)
		{
		return Entry::Create<Map>(Database, Block);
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

}}