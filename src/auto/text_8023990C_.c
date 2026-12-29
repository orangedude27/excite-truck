// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern int sUnitStaticDtorRecord_8023990C_;
extern unsigned int sModuleStateBlock_8023990C_[];
extern unsigned int sModuleStateFlag_8023990C_;
extern int fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
// Initializes the global state block and resets its associated counter array.
void initStaticStateBlock3(void) {
    int paramValue;
    unsigned int *parameterBase;
    fn_8000D838(&sUnitStaticDtorRecord_8023990C_);
    parameterBase = sModuleStateBlock_8023990C_ + 1;
    sModuleStateBlock_8023990C_[0] = 0;
    paramValue = 0x7B;
    sModuleStateBlock_8023990C_[1] = paramValue;
    sModuleStateBlock_8023990C_[2] = 0;
    sModuleStateBlock_8023990C_[3] = 0;
    sModuleStateBlock_8023990C_[4] = 0;
    sModuleStateFlag_8023990C_ = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3EC = initStaticStateBlock3;
