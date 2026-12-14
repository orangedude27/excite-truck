// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *lbl_8055D5E8;
extern s32 lbl_8055D5F0;
extern s32 lbl_80358668[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initStaticModuleState(void) {
    /* Static-initialization thunk: register the module's destructor record, clear its
       5-word state block and set the associated sentinel flag word. */
#define registerStaticDtor fn_8000D838
#define sDtorRecord lbl_8055D5E8
#define sStateBlock lbl_80358668
#define sStateWord  lbl_8055D5F0
    s32 stateValue;
    s32 *stateEnd;
    registerStaticDtor(&sDtorRecord);
    stateEnd = sStateBlock + 1;
    sStateBlock[0] = 0;
    stateValue = 0x7B;
    sStateBlock[1] = stateValue;
    sStateBlock[2] = 0;
    sStateBlock[3] = 0;
    sStateBlock[4] = 0;
    sStateWord = 0x7F000000;
#undef sStateWord
#undef sStateBlock
#undef sDtorRecord
#undef registerStaticDtor
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8001EEE8_0)(void) = initStaticModuleState;
#pragma force_active reset
