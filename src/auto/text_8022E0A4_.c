// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_8022E0A4_[4];
extern int sModuleStateBlock_8022E0A4_[5];
extern int fn_8000D838(void*);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize the global state block at sModuleStateBlock_8022E0A4_ (all zero except field 1 = 123). */
void initModuleState(void) {
#define moduleInitRecord sUnitStaticDtorRecord_8022E0A4_
#define moduleState      sModuleStateBlock_8022E0A4_
    /* Register this module's static-destructor record and initialize its state
     * block: all zero except field 1 = 123. */
    int initialValue;
    fn_8000D838(&moduleInitRecord);
    moduleState[0] = 0;
    initialValue = 123;
    moduleState[1] = initialValue;
    moduleState[2] = 0;
    moduleState[3] = 0;
    moduleState[4] = 0;
#undef moduleInitRecord
#undef moduleState
}
#pragma opt_propagation reset
#pragma scheduling on
