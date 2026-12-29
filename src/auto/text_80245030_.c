// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern s32 sModuleStateBlock_80498878[];
extern s32 sDtorRecord_8055F228;
extern s32 sModuleStateFlag_8055F230;
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* RealName: Unknown_ctor_80245030
 * Initializes the global object at sDtorRecord_8055F228 and sets up associated state:
 * clears/initializes sModuleStateBlock_80498878[0..4] to {0, 0x7B, 0, 0, 0} and sets
 * sModuleStateFlag_8055F230 to 0x7F000000. */
void initGlobalStateStatics(void) {
/* Static initializer of this module: register the module's static record with
 * the runtime, clear the five-word block sModuleStateBlock_80498878 (slot 1 gets 0x7B, the
 * empty-entry type) and set the flag sModuleStateFlag_8055F230 to 0x7F000000 -- same shape
 * as initStateBlock. */
#define gStateArray sModuleStateBlock_80498878
#define gStateValue sModuleStateFlag_8055F230
    s32 emptyType;
    s32 *p;
    fn_8000D838(&sDtorRecord_8055F228);
    p = gStateArray + 1; /* dead base store, kept by opt_dead_assignments off */
    gStateArray[0] = 0;
    emptyType = 0x7B;
    gStateArray[1] = emptyType;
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

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80245030_0)(void) = initGlobalStateStatics;
#pragma force_active reset
