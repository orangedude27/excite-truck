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
    #define INIT_STATE sModuleParameterDtorRecord
    #define STATE_BLOCK sModuleParameterBlock
    #define INIT_FLAGS sModuleParameterFlags

    /* Static initializer: sets up the state block and initializes the associated state object. */
    s32 value;
    s32 *block;

    fn_8000D838(&INIT_STATE);
    block = STATE_BLOCK + 1;
    STATE_BLOCK[0] = 0;
    value = 0x7B;
    STATE_BLOCK[1] = value;
    STATE_BLOCK[2] = 0;
    STATE_BLOCK[3] = 0;
    STATE_BLOCK[4] = 0;
    INIT_FLAGS = 0x7F000000;

    #undef INIT_STATE
    #undef STATE_BLOCK
    #undef INIT_FLAGS
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED434 = initModuleParameters;
