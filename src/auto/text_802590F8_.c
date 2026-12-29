// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sDtorRecord_8055F378;
extern s32 sModuleStateFlag_8055F380;
extern s32 sModuleStateBlock_80498E80[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* RealName: __sinit_ (C++ static initializer for one of this file's global objects) */
void initGlobalObjectState(void) {
    /* Static init: hang this file's init node on the runtime's global-destructor chain
       (fn_8000D838 pushes it, marking it 0x31 and linking it at gDtorChainHead), then
       clear the object's state block, leaving its fragment number 0x7B, and arm the
       node's own state word. */
#define initNode   sDtorRecord_8055F378
#define stateWord  sModuleStateFlag_8055F380
#define stateBlock sModuleStateBlock_80498E80
    s32 value;
    s32 *cursor;
    fn_8000D838(&initNode);
    cursor = stateBlock + 1;
    stateBlock[0] = 0;
    value = 0x7B;
    stateBlock[1] = value;
    stateBlock[2] = 0;
    stateBlock[3] = 0;
    stateBlock[4] = 0;
    stateWord = 0x7F000000;
#undef initNode
#undef stateWord
#undef stateBlock
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802590F8_0)(void) = initGlobalObjectState;
#pragma force_active reset
