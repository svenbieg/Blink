//=============
// Scheduler.h
//=============

// Task-management for embedded C++ applications.

// Copyright 2026, Sven Bieg (svenbieg@outlook.de)
// https://github.com/svenbieg/Scheduler

#pragma once


//=======
// Using
//=======

#include "Concurrency/DispatchedQueue.h"
#include "Concurrency/ReadLock.h"
#include "Concurrency/ServiceMutex.h"
#include "Concurrency/ServiceTask.h"
#include "Concurrency/Signal.h"
#include "Concurrency/SpinLock.h"
#include "Concurrency/Task.h"
#include "Concurrency/TaskHelper.h"
#include "Concurrency/TaskMonitor.h"
#include "Concurrency/WriteLock.h"
#include "Devices/System/Interrupts.h"
#include "Devices/Timers/SystemTimer.h"


//===========
// Namespace
//===========

namespace Concurrency {


//===========
// Scheduler
//===========

class Scheduler
{
public:
	// Using
	using Interrupts=Devices::System::Interrupts;
	using SystemTimer=Devices::Timers::SystemTimer;

	// Friends
	friend Interrupts;
	friend Mutex;
	friend ServiceMutex;
	friend Signal;
	friend SystemTimer;
	friend Task;
	friend TaskMonitor;

	// Con-/Destructors
	Scheduler()=delete;

	// Common
	static VOID Begin();
	static VOID Initialize();

protected:
	// Common
	static VOID AddTask(Task* Task)noexcept;
	static VOID CancelTask(Task* Task)noexcept;
	static VOID ExitTask(Status Status)noexcept;
	static Task* GetCurrentTask()noexcept;
	static VOID HandleTaskSwitch()noexcept;
	static VOID Schedule()noexcept;
	static VOID SuspendCurrentTask(UINT MilliSeconds);

private:
	// Using
	static const UINT CPU_COUNT=Devices::System::Cpu::CPU_COUNT;
	using AllList=LINKED_LIST(Task, m_All);
	using CreateList=LINKED_LIST(Task, m_Create);
	using OwnerList=FORWARD_LIST(Task, m_Owners);
	using ReleaseList=LINKED_LIST(Task, m_Release);
	using SleepingList=FORWARD_LIST(Task, m_Sleeping);
	using WaitingList=FORWARD_LIST(Task, m_Waiting);

	// Common
	static VOID CreateTasks()noexcept;
	static VOID IdleTask();
	static VOID MainTask();
	static VOID ReleaseTasks(SpinLock& Lock);
	static VOID Resume(Task* Resume)noexcept;
	static VOID Suspend(UINT Core, Task* Suspend)noexcept;
	static VOID Suspend(UINT Core, Task* Suspend, UINT64 ResumeTime)noexcept;
	static VOID WakeupTasks();
	static AllList s_All;
	static CreateList s_Create;
	static CriticalSection s_CriticalSection;
	static UINT s_CurrentCore;
	static Task* s_CurrentTask[CPU_COUNT];
	static Task* s_IdleTask[CPU_COUNT];
	static Task* s_MainTask;
	static ReleaseList s_Release;
	static SleepingList s_Sleeping;
	static WaitingList s_Waiting;
};

}