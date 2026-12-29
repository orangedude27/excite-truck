// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern void *gCtorStateDtorRecord;
extern s32 gCtorStateValue;
extern s32 gCtorStateArray[];

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Registers a static-destructor record for gCtorStateDtorRecord and initializes
 * the associated global state: gCtorStateArray[0..4] = {0, 0x7B, 0, 0, 0} and
 * gCtorStateValue = 0x7F000000. Registered as a static constructor in .ctors. */
void ctorInitGlobalState(void) {
#define gStateArray gCtorStateArray
#define gStateValue gCtorStateValue
    s32 stateWord;
    s32 *unusedBase;
    fn_8000D838(&gCtorStateDtorRecord);
    unusedBase = gStateArray + 1;
    gStateArray[0] = 0;
    stateWord = 0x7B;
    gStateArray[1] = stateWord;
    gStateArray[2] = 0;
    gStateArray[3] = 0;
    gStateArray[4] = 0;
    gStateValue = 0x7F000000;
#undef gStateArray
#undef gStateValue
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3BC = ctorInitGlobalState;
