//=========
// Index.h
//=========

// Collection of sorted ids.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Database

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Index/IndexIterator.h"
#include "Storage/Database/Map.h"


//===========
// Namespace
//===========

namespace Storage::Database {


//=======
// Flags
//=======

enum class IndexFlags: UINT
{
None	=UINT(MapFlags::None),
Count	=UINT(MapFlags::Count)
};


//=======
// Index
//=======

template <class _id_t>
class Index: public virtual Object, private Map<_id_t, Encoding::Void>
{
public:
	// Using
	using _base_t=Map<_id_t, Encoding::Void>;
	using _index_const_iterator_t=Internal::Index::IndexConstIterator<_id_t>;
	using _index_iterator_t=Internal::Index::IndexIterator<_id_t>;
	using ReadLock=Concurrency::ReadLock;
	using Void=Encoding::Void;

	// Friends
	friend Object;

	// Con-/Destructors
	static inline Handle<Index> Create(Database* Database, UINT Id, FileCreateMode Create=FileCreateMode::OpenExisting, IndexFlags Flags=IndexFlags::Count)
		{
		return Object::Create<Index>(Database, Id, Create, Flags);
		}

	// Common
	VOID Destroy(Editor* Editor);

	// Access
	BOOL Contains(_id_t const& Key);
	UINT64 GetCount();
	_id_t GetFirstKey();
	_id_t GetLastKey();

	// Modification
	BOOL Add(_id_t const& Key);
	BOOL Add(Editor* Editor, _id_t const& Key);
	BOOL Remove(_id_t const& Key);
	BOOL Remove(Editor* Editor, _id_t const& Key);

private:
	// Con-/Destructors
	Index(Database* Database, UINT Id, FileCreateMode Create, IndexFlags Flags);
};

}