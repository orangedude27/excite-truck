// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sCtorDtorRecord;
extern int sCtorStateWord;
extern int sCtorStateBlock[];
extern int fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
void initStaticModuleState2(void) {
    /* Initialize a small global state block and its associated flag word. */
#define stateWord  sCtorStateWord
#define stateBlock sCtorStateBlock
    int v;
    fn_8000D838(&sCtorDtorRecord);
    *(volatile int *)&stateWord = 0x7F000000;
    ((volatile int *)stateBlock)[0] = 0;
    v = 0x7B;
    ((volatile int *)stateBlock)[1] = v;
    ((volatile int *)stateBlock)[2] = 0;
    ((volatile int *)stateBlock)[3] = 0;
    ((volatile int *)stateBlock)[4] = 0;
#undef stateWord
#undef stateBlock
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AE5B0_0)(void) = initStaticModuleState2;
#pragma force_active reset
