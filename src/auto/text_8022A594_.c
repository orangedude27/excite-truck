// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sUnitStaticDtorRecord_8022A594_;
extern s32 lbl_8055EFB8;
extern s32 sModuleStateBlock_8022A594_[];
void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static initializer: registers the state block's static-dtor node, resets the five value slots (slot 1 defaults to 0x7B) and sets the trailing flag to 0x7F000000. */ void initStateBlock(void) {
    s32 defaultValue;
    s32 *state;
    fn_8000D838(&sUnitStaticDtorRecord_8022A594_);
    state = sModuleStateBlock_8022A594_ + 1;
    sModuleStateBlock_8022A594_[0] = 0;
    defaultValue = 0x7B;
    sModuleStateBlock_8022A594_[1] = defaultValue;
    sModuleStateBlock_8022A594_[2] = 0;
    sModuleStateBlock_8022A594_[3] = 0;
    sModuleStateBlock_8022A594_[4] = 0;
    lbl_8055EFB8 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3B8 = initStateBlock;
