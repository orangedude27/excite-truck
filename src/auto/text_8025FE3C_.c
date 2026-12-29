// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <macros.h>

extern void *sDbgTimesDtorRecord;
extern s32 sDbgTimesStateStatus;
extern s32 sDbgTimesEndMenuItem[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor for the debug times-screen state: registers the destructor record
 * sDbgTimesDtorRecord, resets the sDbgTimesEndMenuItem sentinel to
 * {label=0, type=0x7B, value=0, flags=0, id=0} and sets sDbgTimesStateStatus to 0x7F000000. */
void ctorInitDbgTimesScreenState(void) {
    s32 itemType;
    s32 *unusedBase;
    fn_8000D838(&sDbgTimesDtorRecord);
    unusedBase = sDbgTimesEndMenuItem + 1;
    sDbgTimesEndMenuItem[0] = 0;
    itemType = 0x7B;
    sDbgTimesEndMenuItem[1] = itemType;
    sDbgTimesEndMenuItem[2] = 0;
    sDbgTimesEndMenuItem[3] = 0;
    sDbgTimesEndMenuItem[4] = 0;
    sDbgTimesStateStatus = 0x7F000000;
}

DECL_SECTION(".ctors") funcptr_t D_802ED46C = ctorInitDbgTimesScreenState;
