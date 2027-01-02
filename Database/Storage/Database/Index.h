//=========
// Index.h
//=========

// Collection of sorted ids.

// Copyright 2027, Sven Bieg (svenbieg@outlook.de)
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
class Index: public virtual Entry, private Map<_id_t, Encoding::Void>
{
public:
	// Using
	using _base_t=Map<_id_t, Encoding::Void>;
	using _index_const_iterator_t=Internal::Index::IndexConstIterator<_id_t>;
	using _index_iterator_t=Internal::Index::IndexIterator<_id_t>;
	using BlockMap=Internal::BlockMap;
	using ReadLock=Concurrency::ReadLock;
	using Void=Encoding::Void;

	// Friends
	friend BlockMap;
	friend Object;

	// Con-/Destructors
	static inline Handle<Index> Create(Database* Database, UINT Id, IndexFlags Flags=IndexFlags::Count)
		{
		return Object::Create<Index>(Database, Id, Flags);
		}
	static inline Handle<Index> Create(Editor* Editor, IndexFlags Flags=IndexFlags::Count)
		{
		return Object::Create<Index>(Editor, Flags);
		}

	// Common
	VOID Destroy(Editor* Editor);

	// Access
	BOOL Contains(_id_t const& Id);
	UINT64 GetCount();
	_id_t GetFirstId();
	_id_t GetLastId();

	// Modification
	BOOL Add(_id_t const& Id);
	BOOL Add(Editor* Editor, _id_t const& Id);
	BOOL Remove(_id_t const& Id);
	BOOL Remove(Editor* Editor, _id_t const& Id);

private:
	// Con-/Destructors
	Index(Database* Database, UINT Id, IndexFlags Flags);
	Index(Editor* Editor, IndexFlags Flags);

	// Common
	BOOL RemoveInternal(Editor* Editor, _id_t const& Id);
};

}