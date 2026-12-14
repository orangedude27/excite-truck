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
/* Static constructor: registers the destructor record sGlobalStateDtorRecord, resets the
 * lbl_804B2FC0 state block to {0, 0x7B, 0, 0, 0} and sets lbl_8055F668 to 0x7F000000. */
void ctorInitGlobalStateBlock(void) {
    s32 stateValue;
    s32 *unusedBase;
    fn_8000D838(&sGlobalStateDtorRecord);
    unusedBase = lbl_804B2FC0 + 1;
    lbl_804B2FC0[0] = 0;
    stateValue = 0x7B;
    lbl_804B2FC0[1] = stateValue;
    lbl_804B2FC0[2] = 0;
    lbl_804B2FC0[3] = 0;
    lbl_804B2FC0[4] = 0;
    lbl_8055F668 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
