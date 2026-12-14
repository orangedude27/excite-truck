// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef unsigned int u32;
extern void fn_8000D838(void *);
extern s32 sGlobalStateBlock[];
extern s32 sStateDtorRecord;
extern s32 sStateFlags;

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initStateBlockDefaults(void) {
    /* Static constructor: register this module's destructor record, then reset the global
       state block to defaults (index 1 = 0x7B, all other words zero) and flags to 0x7F000000. */
    s32 defaultValue;
    s32 *fields;
    fn_8000D838(&sStateDtorRecord);
    fields = sGlobalStateBlock + 1;
    sGlobalStateBlock[0] = 0;
    defaultValue = 0x7B;
    sGlobalStateBlock[1] = defaultValue;
    sGlobalStateBlock[2] = 0;
    sGlobalStateBlock[3] = 0;
    sGlobalStateBlock[4] = 0;
    sStateFlags = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023995C_0)(void) = initStateBlockDefaults;
#pragma force_active reset
