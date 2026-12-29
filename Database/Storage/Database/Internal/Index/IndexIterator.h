//=================
// IndexIterator.h
//=================

#pragma once


//=======
// Using
//=======

#include "Storage/Database/Internal/Map/MapIterator.h"
#include "Storage/Encoding/Void.h"


//======================
// Forward-Declarations
//======================

namespace Storage::Database
{
enum class IndexFindMode
	{
	Above			=INT(Collections::find_func::above),
	AboveOrEqual	=INT(Collections::find_func::above_or_equal),
	Any				=INT(Collections::find_func::any),
	Below			=INT(Collections::find_func::below),
	BelowOrEqual	=INT(Collections::find_func::below_or_equal),
	Equal			=INT(Collections::find_func::equal)
	};
template <class _id_t> class Index;
}


//===========
// Namespace
//===========

namespace Storage::Database::Internal::Index {


//==========
// Iterator
//==========

template <class _id_t>
class IndexIterator: private Map::MapIterator<_id_t, Encoding::Void>
{
public:
	// Using
	using _base_t=Map::MapIterator<_id_t, Encoding::Void>;
	using _index_t=Storage::Database::Index<_id_t>;

	// Friends
	friend _index_t;

	// Access
	_id_t const& GetCurrent()const;
	BOOL HasCurrent()const;

	// Navigation
	BOOL Begin();
	VOID End();
	BOOL Find(_id_t const& Key, IndexFindMode Mode=IndexFindMode::Equal);
	BOOL MoveNext();
	BOOL MovePrevious();

	// Modification
	BOOL RemoveCurrent();

private:
	// Con-/Destructors
	IndexIterator(Editor* Editor, _index_t* Index);
};


//================
// Const Iterator
//================

template <class _id_t>
class IndexConstIterator: private Map::MapConstIterator<_id_t, Encoding::Void>
{
public:
	// Using
	using _base_t=Map::MapConstIterator<_id_t, Encoding::Void>;
	using _index_t=Storage::Database::Index<_id_t>;

	// Friends
	friend _index_t;

	// Access
	_id_t const& GetCurrent()const;
	BOOL HasCurrent()const;

	// Navigation
	BOOL Begin();
	VOID End();
	BOOL Find(_id_t const& Key, IndexFindMode Mode=IndexFindMode::Equal);
	BOOL MoveNext();
	BOOL MovePrevious();

private:
	// Con-/Destructors
	IndexConstIterator(_index_t* Index);
};

}