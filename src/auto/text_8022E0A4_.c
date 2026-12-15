// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EFD8[4];
extern int lbl_80497DF8[5];
extern int fn_8000D838(void*);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize the global state block at lbl_80497DF8 (all zero except field 1 = 123). */
void initModuleState(void) {
#define moduleInitRecord lbl_8055EFD8
#define moduleState      lbl_80497DF8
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
