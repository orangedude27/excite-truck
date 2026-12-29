// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sGlobalStateDtorRecord;
extern s32 sGlobalStateListEnd;
extern s32 sGlobalStateWords[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor: registers the destructor record sGlobalStateDtorRecord, resets the
 * sGlobalStateWords state block to {0, 0x7B, 0, 0, 0} and sets sGlobalStateListEnd to 0x7F000000. */
void ctorInitGlobalStateBlock(void) {
    s32 stateValue;
    s32 *unusedBase;
    fn_8000D838(&sGlobalStateDtorRecord);
    unusedBase = sGlobalStateWords + 1;
    sGlobalStateWords[0] = 0;
    stateValue = 0x7B;
    sGlobalStateWords[1] = stateValue;
    sGlobalStateWords[2] = 0;
    sGlobalStateWords[3] = 0;
    sGlobalStateWords[4] = 0;
    sGlobalStateListEnd = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
