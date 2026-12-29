// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_8000D838(int *);
extern int sUnitStaticDtorRecord_802314B4_;
extern int sModuleStateFlag_802314B4_;
extern int sModuleStateBlock_802314B4_[];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize a small state block and reset its 5-word parameter array to {0, 0x7B, 0, 0, 0}. */
void initStaticStateBlock2(void) {
    int paramValue;
    fn_8000D838(&sUnitStaticDtorRecord_802314B4_);
    *(volatile int *)&sModuleStateFlag_802314B4_ = 0x7F000000;
    ((volatile int *)sModuleStateBlock_802314B4_)[0] = 0;
    paramValue = 0x7B;
    ((volatile int *)sModuleStateBlock_802314B4_)[1] = paramValue;
    ((volatile int *)sModuleStateBlock_802314B4_)[2] = 0;
    ((volatile int *)sModuleStateBlock_802314B4_)[3] = 0;
    ((volatile int *)sModuleStateBlock_802314B4_)[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802314B4_0)(void) = initStaticStateBlock2;
#pragma force_active reset
