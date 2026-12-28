// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int sFrameStepDtorRecord;
extern int sFrameStepInitMagic;
extern int sFrameStepTimer[7];
#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Static constructor: register the frame-step timer's destructor record, set its 0xFFFF0000 magic, and reset timer fields +0x10..+0x1C. */
void initFrameStepTimerState(void) {
#define sDtorRecord sFrameStepDtorRecord
#define sInitMagic sFrameStepInitMagic
#define sFrameStepTimerObj sFrameStepTimer
    register int zero asm("r0");
    volatile char *timerBase;
    int one;

    fn_8000D838(&sDtorRecord);
    zero = 0xFFFF0000;
    *(volatile int *)&sInitMagic = zero;

    timerBase = (volatile char *)sFrameStepTimerObj;
    zero = 0;
    one = 1;
    *(volatile int *)(timerBase + 0x10) = zero;
    *(volatile char *)(timerBase + 0x14) = one;
    *(volatile int *)(timerBase + 0x1C) = zero;
    *(volatile int *)(timerBase + 0x18) = zero;

#undef sFrameStepTimerObj
#undef sInitMagic
#undef sDtorRecord
}
#pragma pop

#include "types.h"
DECL_SECTION(".ctors") funcptr_t D_802ED204 = initFrameStepTimerState;
