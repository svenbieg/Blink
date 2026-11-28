//========
// task.S
//========

.section ".text"


//=======
// Using
//=======

#include "Runtime/TaskFrame.h"


//==============
// Task-Context
//==============

.globl task_restore_context
task_restore_context:
ldp x1, x2, [x0, TASK_FRAME_ELR]
msr elr_el1, x1
msr spsr_el1, x2
ldp x1, x2, [x0, TASK_FRAME_FPCR]
msr fpcr, x1
msr fpsr, x2
ldp q0, q1, [x0, TASK_FRAME_Q0]
ldp q2, q3, [x0, TASK_FRAME_Q2]
ldp q4, q5, [x0, TASK_FRAME_Q4]
ldp q6, q7, [x0, TASK_FRAME_Q6]
ldp q8, q9, [x0, TASK_FRAME_Q8]
ldp q10, q11, [x0, TASK_FRAME_Q10]
ldp q12, q13, [x0, TASK_FRAME_Q12]
ldp q14, q15, [x0, TASK_FRAME_Q14]
ldp q16, q17, [x0, TASK_FRAME_Q16]
ldp q18, q19, [x0, TASK_FRAME_Q18]
ldp q20, q21, [x0, TASK_FRAME_Q20]
ldp q22, q23, [x0, TASK_FRAME_Q22]
ldp q24, q25, [x0, TASK_FRAME_Q24]
ldp q26, q27, [x0, TASK_FRAME_Q26]
ldp q28, q29, [x0, TASK_FRAME_Q28]
ldp q30, q31, [x0, TASK_FRAME_Q30]
add x0, x0, TASK_FRAME_SIZE
ret

.globl task_save_context
task_save_context:
sub x0, x0, TASK_FRAME_SIZE
mrs x1, elr_el1
mrs x2, spsr_el1
stp x1, x2, [x0, TASK_FRAME_ELR]
mrs x1, fpcr
mrs x2, fpsr
stp x1, x2, [x0, TASK_FRAME_FPCR]
stp q0, q1, [x0, TASK_FRAME_Q0]
stp q2, q3, [x0, TASK_FRAME_Q2]
stp q4, q5, [x0, TASK_FRAME_Q4]
stp q6, q7, [x0, TASK_FRAME_Q6]
stp q8, q9, [x0, TASK_FRAME_Q8]
stp q10, q11, [x0, TASK_FRAME_Q10]
stp q12, q13, [x0, TASK_FRAME_Q12]
stp q14, q15, [x0, TASK_FRAME_Q14]
stp q16, q17, [x0, TASK_FRAME_Q16]
stp q18, q19, [x0, TASK_FRAME_Q18]
stp q20, q21, [x0, TASK_FRAME_Q20]
stp q22, q23, [x0, TASK_FRAME_Q22]
stp q24, q25, [x0, TASK_FRAME_Q24]
stp q26, q27, [x0, TASK_FRAME_Q26]
stp q28, q29, [x0, TASK_FRAME_Q28]
stp q30, q31, [x0, TASK_FRAME_Q30]
ret
