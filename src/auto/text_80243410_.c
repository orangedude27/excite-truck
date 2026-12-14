// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern s32 sMRollEndMenuEntry[];
extern s32 sMRollDtorRecord;
extern s32 lbl_8055F1F0;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static initializer for this unit's menu/UI state: reset the control block
 * fields and set the default alpha/color value. */
void MRollStaticInit(void) {
    s32 defaultValue;
    s32 *entryPtr;

    fn_8000D838(&sMRollDtorRecord);

    entryPtr = sMRollEndMenuEntry + 1;
    sMRollEndMenuEntry[0] = 0;
    defaultValue = 0x7B;
    sMRollEndMenuEntry[1] = defaultValue;
    sMRollEndMenuEntry[2] = 0;
    sMRollEndMenuEntry[3] = 0;
    sMRollEndMenuEntry[4] = 0;

    lbl_8055F1F0 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED418 = MRollStaticInit;
