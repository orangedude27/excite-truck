// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void fn_8000D838(void *);
extern int sModuleDtorRecord_8055E368;
extern int sModuleState_8055E370;
extern int sModuleParams_80430358[5];


extern void fn_8000D838(void *);
extern int sModuleDtorRecord_8055E368;
extern int sModuleState_8055E370;
extern int sModuleParams_80430358[5];

extern void fn_8000D838(void *);
extern int sModuleDtorRecord_8055E368;
extern int sModuleState_8055E370;
extern int sModuleParams_80430358[5];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Static constructor (.ctors) of this module: register its static-destructor
 * record, then seed the module's state word and its five-entry parameter table. */
void initModuleStaticState(void) {
#define sStaticDtorRecord sModuleDtorRecord_8055E368 /* this module's static-destructor record */
#define sModuleState      sModuleState_8055E370 /* module state word, 0xFFFF0000 at startup */
#define sModuleParams     sModuleParams_80430358 /* five state parameters, {0, 0x7B, 0, 0, 0} */
    int value;

    fn_8000D838(&sStaticDtorRecord);
    *(volatile int *)&sModuleState = 0xFFFF0000;
    ((volatile int *)sModuleParams)[0] = 0;
    value = 0x7B;
    ((volatile int *)sModuleParams)[1] = value;
    ((volatile int *)sModuleParams)[2] = 0;
    ((volatile int *)sModuleParams)[3] = 0;
    ((volatile int *)sModuleParams)[4] = 0;
#undef sModuleParams
#undef sModuleState
#undef sStaticDtorRecord
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80171648_0)(void) = initModuleStaticState;
#pragma force_active reset
