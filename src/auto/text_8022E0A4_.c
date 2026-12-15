// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EFD8[4];
extern int lbl_80497DF8[5];
extern int fn_8000D838(void*);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize the global state block at lbl_80497DF8 (all zero except field 1 = 123). */
void initModuleState(void) {
    int initialValue;
    fn_8000D838(&lbl_8055EFD8);
    lbl_80497DF8[0] = 0;
    initialValue = 123;
    lbl_80497DF8[1] = initialValue;
    lbl_80497DF8[2] = 0;
    lbl_80497DF8[3] = 0;
    lbl_80497DF8[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on
