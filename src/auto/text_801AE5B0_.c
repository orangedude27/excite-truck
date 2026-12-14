// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sCtorDtorRecord;
extern int sCtorStateWord;
extern int sCtorStateBlock[];
extern int fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
void initStaticModuleState2(void) {
    /* Register this module's static-destructor record, then clear its state block (slot 1 = 123). */
    int stateValue;
    fn_8000D838(&sCtorDtorRecord); /* static-destructor record registrar */
    *(volatile int *)&sCtorStateWord = 0x7F000000;
    ((volatile int *)sCtorStateBlock)[0] = 0;
    stateValue = 0x7B;
    ((volatile int *)sCtorStateBlock)[1] = stateValue;
    ((volatile int *)sCtorStateBlock)[2] = 0;
    ((volatile int *)sCtorStateBlock)[3] = 0;
    ((volatile int *)sCtorStateBlock)[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AE5B0_0)(void) = initStaticModuleState2;
#pragma force_active reset
