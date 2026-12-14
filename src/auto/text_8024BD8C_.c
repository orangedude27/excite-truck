#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern s32 sModuleParameterBlock[];
extern s32 sModuleParameterDtorRecord;
extern s32 sModuleParameterFlags;
void fn_8000D838(void*);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initModuleParameters(void) {
    /* Static constructor: register this module's destructor record, then reset the global
       state block to defaults (index 1 = 0x7B, all other words zero) and flags to 0x7F000000. */
    s32 defaultValue;
    s32 *fields;
    fn_8000D838(&sModuleParameterDtorRecord);
    fields = sModuleParameterBlock + 1;
    sModuleParameterBlock[0] = 0;
    defaultValue = 0x7B;
    sModuleParameterBlock[1] = defaultValue;
    sModuleParameterBlock[2] = 0;
    sModuleParameterBlock[3] = 0;
    sModuleParameterBlock[4] = 0;
    sModuleParameterFlags = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED434 = initModuleParameters;
