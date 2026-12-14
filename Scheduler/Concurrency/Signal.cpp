//============
// Signal.cpp
//============

// Task-synchronisation primitive.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Scheduler/wiki#signal

#include "Signal.h"


//=======
// Using
//=======

#include "Concurrency/Scheduler.h"
#include "Devices/System/Cpu.h"
#include "Devices/Timers/SystemTimer.h"
#include "StatusHelper.h"

using namespace Devices::System;
using namespace Devices::Timers;


//===========
// Namespace
//===========

namespace Concurrency {


//========
// Common
//========

VOID Signal::Count(UINT times, UINT timeout)
{
assert(!Interrupts::Active());
assert(!Task::IsMainTask());
UINT64 resume_time=0;
if(timeout)
	resume_time=SystemTimer::GetTickCount()+timeout;
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
Task::ThrowIfFailed(lock, current);
Scheduler::WaitingList::Insert(&m_Waiting, current, Task::Priority);
current->m_Owner=&m_Waiting;
current->m_SignalCount=times;
Scheduler::Suspend(core, current, resume_time);
lock.Yield();
if(FlagHelper::Get(current->m_Flags, TaskFlags::Timeout))
	current->m_Status=Status::Timeout;
Task::ThrowIfFailed(lock, current);
}

VOID Signal::Count(SpinLock& signal_lock, UINT times, UINT timeout)
{
assert(!Interrupts::Active());
assert(!Task::IsMainTask());
UINT64 resume_time=0;
if(timeout)
	resume_time=SystemTimer::GetTickCount()+timeout;
SpinLock lock(Scheduler::s_CriticalSection);
signal_lock.Unlock();
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
Task::ThrowIfFailed(lock, current);
Scheduler::WaitingList::Insert(&m_Waiting, current, Task::Priority);
current->m_Owner=&m_Waiting;
current->m_SignalCount=times;
Scheduler::Suspend(core, current, resume_time);
lock.Yield();
if(FlagHelper::Get(current->m_Flags, TaskFlags::Timeout))
	current->m_Status=Status::Timeout;
Task::ThrowIfFailed(lock, current);
lock.Unlock();
signal_lock.Lock();
}

VOID Signal::Count(WriteLock& signal_lock, UINT times, UINT timeout)
{
assert(!Interrupts::Active());
assert(!Task::IsMainTask());
UINT64 resume_time=0;
if(timeout)
	resume_time=SystemTimer::GetTickCount()+timeout;
SpinLock lock(Scheduler::s_CriticalSection);
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
signal_lock.Unlock(current);
Task::ThrowIfFailed(lock, current);
Scheduler::WaitingList::Insert(&m_Waiting, current, Task::Priority);
current->m_Owner=&m_Waiting;
current->m_SignalCount=times;
current->m_SignalLock=&signal_lock;
Scheduler::Suspend(core, current, resume_time);
lock.Yield();
if(FlagHelper::Get(current->m_Flags, TaskFlags::Timeout))
	current->m_Status=Status::Timeout;
Task::ThrowIfFailed(lock, current);
}

VOID Signal::Trigger(Status status)noexcept
{
SpinLock lock(Scheduler::s_CriticalSection);
auto resume=m_Waiting;
while(resume)
	{
	if(status==Status::Success)
		{
		if(--resume->m_SignalCount)
			{
			resume=Scheduler::WaitingList::Next(resume);
			continue;
			}
		}
	else
		{
		resume->m_SignalCount=0;
		}
	if(resume->m_ResumeTime)
		{
		Scheduler::s_Sleeping.Remove(resume);
		resume->m_ResumeTime=0;
		}
	auto next=Scheduler::WaitingList::Remove(&m_Waiting, resume);
	resume->m_Owner=nullptr;
	resume->m_Status=status;
	auto signal_lock=resume->m_SignalLock;
	if(signal_lock)
		{
		resume->m_SignalLock=nullptr;
		if(!signal_lock->Lock(resume))
			{
			resume=next;
			continue;
			}
		}
	Scheduler::Resume(resume);
	resume=next;
	}
}


//================
// Common Private
//================

VOID Signal::WaitInternal(SpinLock& spin_lock)
{
SpinLock lock(Scheduler::s_CriticalSection);
spin_lock.Unlock();
UINT core=Cpu::GetId();
auto current=Scheduler::s_CurrentTask[core];
Scheduler::WaitingList::Append(&m_Waiting, current);
current->m_Owner=&m_Waiting;
current->m_SignalCount=1;
Scheduler::Suspend(core, current, 0);
lock.Unlock();
spin_lock.Lock();
}

}