// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
extern void fn_8000D838(void *);
extern unsigned char sDtorRecord_8055F120;
extern u32 sModuleStateBlock_80498758[];
extern u32 sModuleStateFlag_8055F128;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static initializer of this module (.ctors entry D_802ED3FC): register the
 * module's static record with the runtime, then clear the five-word state block
 * sModuleStateBlock_80498758 (slot 1 gets 0x7B, the empty-entry type) and set the trailing
 * flag sModuleStateFlag_8055F128 to 0x7F000000 -- same shape as initStateBlock. */
void initModuleStateBlock(void) {
    u32 emptyType;
    u32 *state;

    fn_8000D838(&sDtorRecord_8055F120);
    state = sModuleStateBlock_80498758 + 1; /* dead base store, kept by opt_dead_assignments off */
    sModuleStateBlock_80498758[0] = 0;
    emptyType = 0x7B;
    sModuleStateBlock_80498758[1] = emptyType;
    sModuleStateBlock_80498758[2] = 0;
    sModuleStateBlock_80498758[3] = 0;
    sModuleStateBlock_80498758[4] = 0;
    sModuleStateFlag_8055F128 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3FC = initModuleStateBlock;
