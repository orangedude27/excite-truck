// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern s32 sDescriptorStateWords[];
extern s32 sDescriptorStateHandle;
extern s32 sDescriptorStateStatus;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor (.ctors): give the descriptor/menu state block its boot defaults
 * and register a destructor record so the subsystem tears it down at shutdown. */
void initDescriptorState(void) {
#define InitStateSubsys fn_8000D838
#define gStateSubsysHandle sDescriptorStateHandle
#define gStateWords sDescriptorStateWords
#define gStateStatus sDescriptorStateStatus
    s32 defaultCount;
    s32 *stateAfterFirst;
    InitStateSubsys(&gStateSubsysHandle);
    stateAfterFirst = gStateWords + 1;  /* dead: kept to mirror the original's register use */
    gStateWords[0] = 0;
    defaultCount = 0x7B;
    gStateWords[1] = defaultCount;
    gStateWords[2] = 0;
    gStateWords[3] = 0;
    gStateWords[4] = 0;
    gStateStatus = 0x7F000000;
#undef InitStateSubsys
#undef gStateSubsysHandle
#undef gStateWords
#undef gStateStatus
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED420 = initDescriptorState;

