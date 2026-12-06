//================
// TaskHelper.cpp
//================

#include "TaskHelper.h"


//=======
// Using
//=======

#include "Concurrency/Task.h"
#include "Runtime/IrqFrame.h"
#include "Runtime/TaskFrame.h"
#include <assert.h>
#include <config.h>

using namespace Runtime;

extern "C" {
BYTE __stack_end;
SIZE_T task_restore_context(SIZE_T StackPointer);
SIZE_T task_save_context(SIZE_T StackPointer);
}


//===========
// Namespace
//===========

namespace Concurrency {


//========
// Common
//========

VOID TaskHelper::Initialize(SIZE_T* StackPointer, VOID (*TaskProc)(VOID*), VOID* Parameter)noexcept
{
SIZE_T stack=*StackPointer;
stack-=sizeof(IRQ_FRAME);
auto irq_frame=(IRQ_FRAME*)stack;
irq_frame->X0=(SIZE_T)Parameter;
stack-=sizeof(TASK_FRAME);
const SIZE_T SPSR_EL1H=5;
auto task_frame=(TASK_FRAME*)stack;
task_frame->ELR=(SIZE_T)TaskProc;
task_frame->SPSR=SPSR_EL1H;
task_frame->FPCR=0;
task_frame->FPSR=0;
*StackPointer=stack;
}

VOID TaskHelper::Switch(UINT core, Task* current, Task* next)noexcept
{
SIZE_T stack_end=(SIZE_T)&__stack_end;
auto irq_stack=(IRQ_STACK*)(stack_end-core*CONFIG_STACK_SIZE-sizeof(IRQ_STACK));
assert(irq_stack->SP-sizeof(TASK_FRAME)>=current->m_StackBottom); // Stack-Overflow
current->m_StackPointer=task_save_context(irq_stack->SP);
irq_stack->SP=task_restore_context(next->m_StackPointer);
}

}