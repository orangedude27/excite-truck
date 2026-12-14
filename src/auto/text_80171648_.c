// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void fn_8000D838(void *);
extern int lbl_8055E368;
extern int lbl_8055E370;
extern int lbl_80430358[5];


extern void fn_8000D838(void *);
extern int lbl_8055E368;
extern int lbl_8055E370;
extern int lbl_80430358[5];

extern void fn_8000D838(void *);
extern int lbl_8055E368;
extern int lbl_8055E370;
extern int lbl_80430358[5];
#pragma scheduling invalid_target
#pragma opt_propagation off
void initModuleStaticState(void) {
    int value;

    /* Initialize/reset this module's state and parameter slots. */
    fn_8000D838(&lbl_8055E368);
    *(volatile int *)&lbl_8055E370 = 0xFFFF0000;
    ((volatile int *)lbl_80430358)[0] = 0;
    value = 0x7B;
    ((volatile int *)lbl_80430358)[1] = value;
    ((volatile int *)lbl_80430358)[2] = 0;
    ((volatile int *)lbl_80430358)[3] = 0;
    ((volatile int *)lbl_80430358)[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80171648_0)(void) = initModuleStaticState;
#pragma force_active reset
