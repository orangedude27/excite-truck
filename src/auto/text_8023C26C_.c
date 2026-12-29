// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_8023C26C_[4];
extern int sModuleStateBlock_8023C26C_[5];
extern int fn_8000D838(void*);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Register this module's static-destructor record and initialize its state block: all zero except field 1 = 123. */ void initModuleState2(void) {
    /* InitializeModuleState: initialize state block and reset runtime fields (index 1 = 123). */
#define moduleInitState sUnitStaticDtorRecord_8023C26C_
#define moduleState     sModuleStateBlock_8023C26C_
    int initialValue;
    fn_8000D838(&moduleInitState);
    moduleState[0] = 0;
    initialValue = 123;
    moduleState[1] = initialValue;
    moduleState[2] = 0;
    moduleState[3] = 0;
    moduleState[4] = 0;
#undef moduleInitState
#undef moduleState
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023C26C_0)(void) = initModuleState2;
#pragma force_active reset
