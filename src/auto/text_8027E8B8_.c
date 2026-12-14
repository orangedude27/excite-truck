// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sGlobalStateDtorRecord;
extern s32 lbl_8055F668;
extern s32 lbl_804B2FC0[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void ctorInitGlobalStateBlock(void) {
    /* Initialize a small global state block and its associated flag word. */
#define stateBlock lbl_804B2FC0
#define stateWord  lbl_8055F668
    s32 v;
    s32 *p;
    fn_8000D838(&sGlobalStateDtorRecord);
    p = stateBlock + 1;
    stateBlock[0] = 0;
    v = 0x7B;
    stateBlock[1] = v;
    stateBlock[2] = 0;
    stateBlock[3] = 0;
    stateBlock[4] = 0;
    stateWord = 0x7F000000;
#undef stateBlock
#undef stateWord
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
