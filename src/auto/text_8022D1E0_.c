// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern char sUnitStaticDtorRecord_8022D1E0_;
extern int lbl_80497DE0[];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initializes a 5-int state block (sets index 1 to 123) after clearing/resetting sUnitStaticDtorRecord_8022D1E0_. */
/* Module static initializer: register this unit's static-destructor node, then set its 5-word state block (lbl_80497DE0) to {0, 123, 0, 0, 0}. */ void initModuleStateBlockDefaults(void) {
    int defaultCount;
    fn_8000D838(&sUnitStaticDtorRecord_8022D1E0_);
    lbl_80497DE0[0] = 0;
    defaultCount = 123;
    lbl_80497DE0[1] = defaultCount;
    lbl_80497DE0[2] = 0;
    lbl_80497DE0[3] = 0;
    lbl_80497DE0[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8022D1E0_0)(void) = initModuleStateBlockDefaults;
#pragma force_active reset
