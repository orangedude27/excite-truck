// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

extern void *sSoundOptionStateHandle;
extern s32 sSoundOptionStateStatus;
extern s32 sSoundOptionStateWords[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor (.ctors): give the sound/controller-options descriptor UI state block
 * its boot defaults and register a destructor record so the subsystem tears it down at shutdown. */
void initSoundOptionState(void) {
#define sInitNode   sSoundOptionStateHandle
#define sStateBlock sSoundOptionStateWords
#define sStateWord  sSoundOptionStateStatus
    s32 initValue;
    s32 *statePtr;
    fn_8000D838(&sInitNode);
    statePtr = sStateBlock + 1;  /* dead: kept to mirror the original's register use */
    sStateBlock[0] = 0;
    initValue = 0x7B;
    sStateBlock[1] = initValue;
    sStateBlock[2] = 0;
    sStateBlock[3] = 0;
    sStateBlock[4] = 0;
    sStateWord = 0x7F000000;
#undef sInitNode
#undef sStateBlock
#undef sStateWord
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED474 = initSoundOptionState;
