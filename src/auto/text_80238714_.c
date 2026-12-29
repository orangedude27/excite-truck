// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sUnitStaticDtorRecord_80238714_;
extern int sModuleStateBlock_80238714_[5];
extern void fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize this module's state and global init flag (constructor). */
/* Register this module's static-destructor record and initialize its state block: all zero except field 1 = 123. */ void initModuleState5(void) {
#define moduleInitFlag sUnitStaticDtorRecord_80238714_
#define moduleState    sModuleStateBlock_80238714_

    int initialValue;
    fn_8000D838(&moduleInitFlag);
    moduleState[0] = 0;
    initialValue = 123;
    moduleState[1] = initialValue;
    moduleState[2] = 0;
    moduleState[3] = 0;
    moduleState[4] = 0;

#undef moduleInitFlag
#undef moduleState
}
#pragma opt_propagation reset
#pragma scheduling on
