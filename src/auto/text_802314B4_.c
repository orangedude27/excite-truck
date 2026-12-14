// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_8000D838(int *);
extern int gStateDtorRecord2;
extern int lbl_8055F020;
extern int lbl_80497EF0[];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize a small state block and reset its 5-word parameter array to {0, 0x7B, 0, 0, 0}. */
void initStaticStateBlock2(void) {
    int initialValue;
    fn_8000D838(&gStateDtorRecord2);
    *(volatile int *)&lbl_8055F020 = 0x7F000000;
    ((volatile int *)lbl_80497EF0)[0] = 0;
    initialValue = 0x7B;
    ((volatile int *)lbl_80497EF0)[1] = initialValue;
    ((volatile int *)lbl_80497EF0)[2] = 0;
    ((volatile int *)lbl_80497EF0)[3] = 0;
    ((volatile int *)lbl_80497EF0)[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802314B4_0)(void) = initStaticStateBlock2;
#pragma force_active reset
