// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern char sUnitStaticDtorRecord_80209D04_;
extern int sModuleStateBlock_80209D04_[];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initializes the module state block (sModuleStateBlock_80209D04_) and registers its init
 * guard with fn_8000D838. */
/* Module static initializer: register this unit's static-destructor node, then set the module state block (sModuleStateBlock_80209D04_) to its defaults {0, 123, 0, 0, 0}. */ void initModuleStateDefaults(void) {
#define moduleInitState sUnitStaticDtorRecord_80209D04_
#define moduleState     sModuleStateBlock_80209D04_
    int defaultCount;
    fn_8000D838(&moduleInitState);
    moduleState[0] = 0;
    defaultCount = 123;
    moduleState[1] = defaultCount;
    moduleState[2] = 0;
    moduleState[3] = 0;
    moduleState[4] = 0;
#undef moduleInitState
#undef moduleState
}
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED384 = initModuleStateDefaults;
