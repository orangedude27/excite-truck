// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern char sUnitStaticDtorRecord_8022D1E0_;
extern int sModuleStateBlock_8022D1E0_[];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initializes a 5-int state block (sets index 1 to 123) after clearing/resetting sUnitStaticDtorRecord_8022D1E0_. */
/* Module static initializer: register this unit's static-destructor node, then set its 5-word state block (sModuleStateBlock_8022D1E0_) to {0, 123, 0, 0, 0}. */ void initModuleStateBlockDefaults(void) {
    int defaultCount;
    fn_8000D838(&sUnitStaticDtorRecord_8022D1E0_);
    sModuleStateBlock_8022D1E0_[0] = 0;
    defaultCount = 123;
    sModuleStateBlock_8022D1E0_[1] = defaultCount;
    sModuleStateBlock_8022D1E0_[2] = 0;
    sModuleStateBlock_8022D1E0_[3] = 0;
    sModuleStateBlock_8022D1E0_[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8022D1E0_0)(void) = initModuleStateBlockDefaults;
#pragma force_active reset
