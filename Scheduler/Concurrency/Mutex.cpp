//===========
// Mutex.cpp
//===========

// Mutual exclusion for shared resources.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Scheduler/wiki#mutex

#include "Mutex.h"


//=======
// Using
//=======

#include "Concurrency/Scheduler.h"
#include "Devices/System/Cpu.h"
#include "Devices/System/Interrupts.h"
#include "FlagHelper.h"
#include "StatusHelper.h"

using namespace Devices::System;


//===========
// Namespace
//===========

namespace Concurrency {


//==================
// Con-/Destructors
//==================

Mutex::~Mutex()noexcept
{
assert(!m_Owner);
assert(!m_Waiting);
}


//========
// Common
//========

VOID Mutex::Lock()
{
// You can not use a Mutex in an ISR, You have to use a CriticalSection instead.
assert(!Interrupts::Active());
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
if(!current)
	return;
assert(m_Owner!=current); // Deadlock
Task::ThrowIfFailed(lock, current);
// You can only hold one ReadLock at a time.
assert(!FlagHelper::Get(current->m_Flags, TaskFlags::Sharing));
if(Lock(current))
	return;
Scheduler::Suspend(core, current);
lock.Yield();
Task::ThrowIfFailed(lock, current);
}

VOID Mutex::Lock(AccessMode)
{
// You can not use a Mutex in an ISR, You have to use a CriticalSection instead.
assert(!Interrupts::Active());
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
Task::ThrowIfFailed(lock, current);
// You can only hold one ReadLock at a time.
assert(!FlagHelper::Get(current->m_Flags, TaskFlags::Sharing));
if(Lock(current, AccessMode::ReadOnly))
	return;
Scheduler::Suspend(core, current);
lock.Yield();
Task::ThrowIfFailed(lock, current);
}

VOID Mutex::SetOwner(Task* owner)
{
SpinLock lock(Scheduler::s_CriticalSection);
assert(!m_Owner);
Lock(owner);
}

VOID Mutex::Unlock()noexcept
{
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
if(!current)
	return;
assert(m_Owner==current);
Unlock(current);
}

VOID Mutex::Unlock(AccessMode)noexcept
{
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
Unlock(current, AccessMode::ReadOnly);
}


//==================
// Common Protected
//==================

BOOL Mutex::Lock(Task* current)noexcept
{
if(!m_Owner)
	{
	m_Owner=current;
	return true;
	}
Scheduler::WaitingList::Append(&m_Waiting, current);
current->m_Owner=&m_Waiting;
return false;
}

BOOL Mutex::Lock(Task* current, AccessMode)noexcept
{
FlagHelper::Set(current->m_Flags, TaskFlags::Sharing);
if(!m_Owner)
	{
	m_Owner=current;
	return true;
	}
if(FlagHelper::Get(m_Owner->m_Flags, TaskFlags::Sharing))
	{
	if(!m_Waiting)
		{
		Scheduler::OwnerList::Append(&m_Owner, current);
		return true;
		}
	}
Scheduler::WaitingList::Append(&m_Waiting, current);
current->m_Owner=&m_Waiting;
return false;
}

VOID Mutex::ResumeWaitingTasks()noexcept
{
assert(m_Owner==nullptr);
while(m_Waiting)
	{
	auto resume=Scheduler::WaitingList::RemoveFirst(&m_Waiting);
	resume->m_Owner=nullptr;
	Scheduler::OwnerList::Append(&m_Owner, resume);
	Scheduler::Resume(resume);
	if(!m_Waiting)
		break;
	if(!FlagHelper::Get(resume->m_Flags, TaskFlags::Sharing))
		break;
	if(!FlagHelper::Get(m_Waiting->m_Flags, TaskFlags::Sharing))
		break;
	}
}

VOID Mutex::Unlock(Task* current)noexcept
{
assert(m_Owner==current);
Scheduler::OwnerList::RemoveFirst(&m_Owner);
ResumeWaitingTasks();
}

VOID Mutex::Unlock(Task* current, AccessMode)noexcept
{
Scheduler::OwnerList::Remove(&m_Owner, current);
FlagHelper::Clear(current->m_Flags, TaskFlags::Sharing);
if(!m_Owner)
	ResumeWaitingTasks();
}

}