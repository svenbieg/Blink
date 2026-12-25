//========
// Task.h
//========

// Separate execution context for multi-threading.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Scheduler/wiki#task-creation

#pragma once


//=======
// Using
//=======

#include "Collections/ForwardList.h"
#include "Collections/LinkedList.h"
#include "Concurrency/CriticalSection.h"
#include "Concurrency/DispatchedHandler.h"
#include "Concurrency/Mutex.h"
#include "Concurrency/ReadLock.h"
#include "Concurrency/ServiceMutex.h"
#include "Concurrency/Signal.h"
#include "Concurrency/SpinLock.h"
#include "Concurrency/WriteLock.h"
#include "Runtime/UnwindException.h"
#include "FlagHelper.h"
#include "StringClass.h"
#include <utility>


//===========
// Namespace
//===========

namespace Concurrency {


//======================
// Forward-Declarations
//======================

class Scheduler;
class ServiceTask;
class TaskHelper;
class TaskMonitor;


//=======
// Flags
//=======

enum class TaskFlags: UINT
{
None=0,
Active=(1<<0),
Creator=(1<<1),
Idle=(1<<2),
Priority=(1<<3),
Release=(1<<4),
Sharing=(1<<5),
Suspend=(1<<6),
Timeout=(1<<7)
};


//======
// Task
//======

class Task: public Object
{
public:
	// Using
	using UnwindException=Runtime::UnwindException;

	// Friends
	friend Mutex;
	friend Scheduler;
	friend ServiceMutex;
	friend ServiceTask;
	friend Signal;
	friend TaskHelper;
	friend TaskMonitor;
	friend UnwindException;

	// Con-/Destructors
	~Task()noexcept;
	static Handle<Task> Create(VOID (*Procedure)(), LPCSTR Name="task", SIZE_T StackSize=STACK_SIZE);
	static Handle<Task> Create(VOID (*Procedure)(), Handle<String> Name, SIZE_T StackSize=STACK_SIZE);
	template <class _owner_t> static Handle<Task> Create(_owner_t* Owner, VOID (_owner_t::*Procedure)(), Handle<String> Name="task", SIZE_T StackSize=STACK_SIZE);
	template <class _owner_t> static Handle<Task> Create(Handle<_owner_t> const& Owner, VOID (_owner_t::*Procedure)(), Handle<String> Name="task", SIZE_T StackSize=STACK_SIZE);
	template <class _owner_t, class _lambda_t> static Handle<Task> Create(_owner_t* Owner, _lambda_t&& Lambda, Handle<String> Name="task", SIZE_T StackSize=STACK_SIZE);
	template <class _owner_t, class _lambda_t> static Handle<Task> Create(Handle<_owner_t> const& Owner, _lambda_t&& Lambda, Handle<String> Name="task", SIZE_T StackSize=STACK_SIZE);
	template <class _lambda_t> static Handle<Task> Create(nullptr_t Owner, _lambda_t&& Lambda, Handle<String> Name="task", SIZE_T StackSize=STACK_SIZE);

	// Common
	VOID Cancel()noexcept;
	BOOL Cancelled();
	static Handle<Task> Get()noexcept;
	inline Handle<String> GetName()const noexcept { return m_Name; }
	inline Status GetStatus()const noexcept { return m_Status; }
	static BOOL IsMainTask()noexcept;
	const LPCTSTR Name;
	Handle<Object> Result;
	VOID Run();
	static VOID Sleep(UINT Milliseconds);
	inline VOID Then(VOID (*Procedure)())
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedProcedure(Procedure);
		}
	template <class _owner_t> inline VOID Then(_owner_t* Owner, VOID (_owner_t::*Procedure)())
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedMemberProcedure<_owner_t>(Owner, Procedure);
		}
	template <class _owner_t, class... _args_t> inline VOID Then(Handle<_owner_t> const& Owner, VOID (_owner_t::*Procedure)())
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedMemberProcedure<_owner_t>(Owner, Procedure);
		}
	template <class _owner_t, class _lambda_t> inline VOID Then(_owner_t* Owner, _lambda_t&& Lambda)
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedLambda<_owner_t, _lambda_t>(Owner, std::forward<_lambda_t>(Lambda));
		}
	template <class _owner_t, class _lambda_t> inline VOID Then(Handle<_owner_t> const& Owner, _lambda_t&& Lambda)
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedLambda<_owner_t, _lambda_t>(Owner, std::forward<_lambda_t>(Lambda));
		}
	template <class _lambda_t> inline VOID Then(nullptr_t Owner, _lambda_t&& Lambda)
		{
		assert(m_Then==nullptr);
		assert(Task::Get()==m_Creator);
		m_Then=new DispatchedLambda<nullptr_t, _lambda_t>(std::forward<_lambda_t>(Lambda));
		}

protected:
	// Using
	static const UINT STACK_SIZE=512*sizeof(SIZE_T);
	static const UINT STACK_HEADER=0xABCDEF;
	template <class _item_t> using FwdLink=Collections::FwdLink<_item_t, _item_t*>;
	template <class _item_t> using Link=Collections::Link<_item_t, _item_t*>;

	// Con-/Destructors
	Task(BYTE* Stack, SIZE_T StackSize, Handle<String>&& Name)noexcept;
	static Handle<Task> CreateInternal(VOID (*Procedure)(), Handle<String> Name, SIZE_T StackSize=STACK_SIZE);

	// Common
	virtual VOID Execute()=0;
	static BOOL Priority(Task const* First, Task const* Second)noexcept;
	static BOOL ResumeTime(Task const* First, Task const* Second)noexcept;
	static VOID Schedule(Task* Task)noexcept;
	static VOID TaskProc(VOID* Parameter);
	static VOID ThrowIfFailed(SpinLock& SchedulerLock, Task* Task);
	Link<Task> m_All;
	Link<Task> m_Create;
	Task* m_Creator;
	UnwindException* m_Exception;
	TaskFlags m_Flags;
	Handle<String> m_Name;
	Task* m_Next;
	Task** m_Owner;
	FwdLink<Task> m_Owners;
	UINT m_PriorityCount;
	Link<Task> m_Release;
	UINT64 m_ResumeTime;
	UINT m_SignalCount;
	WriteLock* m_SignalLock;
	Link<Task> m_Sleeping;
	SIZE_T m_StackBottom;
	SIZE_T m_StackPointer;
	SIZE_T m_StackUsed;
	SIZE_T m_StackSize;
	SIZE_T m_StackTop;
	UINT64 m_StartTime;
	Status m_Status;
	DispatchedHandler* m_Then;
	Handle<Task> m_This;
	UINT64 m_TotalTime;
	FwdLink<Task> m_Waiting;
	SIZE_T z_StackHeader;
};


//===========
// Procedure
//===========

class TaskProcedure: public Task
{
private:
	// Using
	typedef VOID (*_proc_t)();

	// Con-/Destructors
	friend Object;
	friend Task;
	TaskProcedure(BYTE* Stack, SIZE_T StackSize, _proc_t Procedure, Handle<String>&& Name):
		Task(Stack, StackSize, std::forward<Handle<String>>(Name)),
		m_Procedure(Procedure)
		{}
	static inline Handle<Task> Create(_proc_t Procedure, Handle<String>&& Name, SIZE_T StackSize)
		{
		return Object::CreateEx<TaskProcedure>(StackSize, sizeof(SIZE_T), Procedure, std::forward<Handle<String>>(Name));
		}

	// Common
	VOID Execute()override { m_Procedure(); }
	_proc_t m_Procedure;
};


//==================
// Member-Procedure
//==================

template <class _owner_t>
class TaskMemberProcedure: public Task
{
private:
	// Using
	typedef VOID (_owner_t::*_proc_t)();

	// Con-/Destructors
	friend Object;
	friend Task;
	TaskMemberProcedure(BYTE* Stack, SIZE_T StackSize, _owner_t* Owner, _proc_t Procedure, Handle<String>&& Name):
		Task(Stack, StackSize, std::forward<Handle<String>>(Name)),
		m_Owner(Owner),
		m_Procedure(Procedure)
		{}
	static inline Handle<Task> Create(_owner_t* Owner, _proc_t Procedure, Handle<String>&& Name, SIZE_T StackSize)
		{
		return Object::CreateEx<TaskMemberProcedure>(StackSize, sizeof(SIZE_T), Owner, Procedure, std::forward<Handle<String>>(Name));
		}

	// Common
	VOID Execute()override { (m_Owner->*m_Procedure)(); }
	Handle<_owner_t> m_Owner;
	_proc_t m_Procedure;
};


//=============
// Task-Lambda
//=============

template <class _owner_t, class _lambda_t>
class TaskLambda: public Task
{
private:
	// Con-/Destructors
	friend Object;
	friend Task;
	TaskLambda(BYTE* Stack, SIZE_T StackSize, _owner_t* Owner, _lambda_t&& Lambda, Handle<String>&& Name):
		Task(Stack, StackSize, std::forward<Handle<String>>(Name)),
		m_Lambda(std::move(Lambda)),
		m_Owner(Owner)
		{}
	static inline Handle<Task> Create(_owner_t* Owner, _lambda_t&& Lambda, Handle<String>&& Name, SIZE_T StackSize)
		{
		return Object::CreateEx<TaskLambda>(StackSize, sizeof(SIZE_T), Owner, std::forward<_lambda_t>(Lambda), std::forward<Handle<String>>(Name));
		}

	// Common
	VOID Execute()override { m_Lambda(); }
	_lambda_t m_Lambda;
	Handle<_owner_t> m_Owner;
};

template <class _lambda_t>
class TaskLambda<nullptr_t, _lambda_t>: public Task
{
private:
	// Con-/Destructors
	friend Object;
	friend Task;
	TaskLambda(BYTE* Stack, SIZE_T StackSize, _lambda_t&& Lambda, Handle<String>&& Name):
		Task(Stack, StackSize, std::forward<Handle<String>>(Name)),
		m_Lambda(std::move(Lambda))
		{}
	static inline Handle<Task> Create(_lambda_t&& Lambda, Handle<String>&& Name, SIZE_T StackSize)
		{
		return Object::CreateEx<TaskLambda>(StackSize, sizeof(SIZE_T), std::forward<_lambda_t>(Lambda), std::forward<Handle<String>>(Name));
		}

	// Common
	VOID Execute()override { m_Lambda(); }
	_lambda_t m_Lambda;
};


//==================
// Con-/Destructors
//==================

template <class _owner_t> Handle<Task> Task::Create(_owner_t* Owner, VOID (_owner_t::*Procedure)(), Handle<String> Name, SIZE_T StackSize)
{
assert(StackSize%sizeof(SIZE_T)==0);
auto task=TaskMemberProcedure<_owner_t>::Create(Owner, Procedure, std::forward<Handle<String>>(Name), StackSize);
Schedule(task);
return task;
}

template <class _owner_t> Handle<Task> Task::Create(Handle<_owner_t> const& Owner, VOID (_owner_t::*Procedure)(), Handle<String> Name, SIZE_T StackSize)
{
assert(StackSize%sizeof(SIZE_T)==0);
auto task=TaskMemberProcedure<_owner_t>::Create(Owner, Procedure, std::forward<Handle<String>>(Name), StackSize);
Schedule(task);
return task;
}

template <class _owner_t, class _lambda_t> Handle<Task> Task::Create(_owner_t* Owner, _lambda_t&& Lambda, Handle<String> Name, SIZE_T StackSize)
{
assert(StackSize%sizeof(SIZE_T)==0);
auto task=TaskLambda<_owner_t, _lambda_t>::Create(Owner, std::forward<_lambda_t>(Lambda), std::forward<Handle<String>>(Name), StackSize);
Schedule(task);
return task;
}

template <class _owner_t, class _lambda_t> Handle<Task> Task::Create(Handle<_owner_t> const& Owner, _lambda_t&& Lambda, Handle<String> Name, SIZE_T StackSize)
{
assert(StackSize%sizeof(SIZE_T)==0);
auto task=TaskLambda<_owner_t, _lambda_t>::Create(Owner, std::forward<_lambda_t>(Lambda), std::forward<Handle<String>>(Name), StackSize);
Schedule(task);
return task;
}

template <class _lambda_t> Handle<Task> Task::Create(nullptr_t Owner, _lambda_t&& Lambda, Handle<String> Name, SIZE_T StackSize)
{
assert(StackSize%sizeof(SIZE_T)==0);
auto task=TaskLambda<nullptr_t, _lambda_t>::Create(std::forward<_lambda_t>(Lambda), std::forward<Handle<String>>(Name), StackSize);
Schedule(task);
return task;
}

}