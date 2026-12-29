// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sUnitStaticDtorRecord_8023B590_;
extern int sModuleStateFlag_8023B590_;
extern int sModuleStateBlock_8023B590_[];
void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initStaticStateBlock4(void) {
    int paramValue;
    int *parameterBase;

    /* Initialize/reset this module's state and its parameter block. */
    fn_8000D838(&sUnitStaticDtorRecord_8023B590_);
    parameterBase = sModuleStateBlock_8023B590_ + 1;
    sModuleStateBlock_8023B590_[0] = 0;
    paramValue = 0x7B;
    sModuleStateBlock_8023B590_[1] = paramValue;
    sModuleStateBlock_8023B590_[2] = 0;
    sModuleStateBlock_8023B590_[3] = 0;
    sModuleStateBlock_8023B590_[4] = 0;
    sModuleStateFlag_8023B590_ = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023B590_0)(void) = initStaticStateBlock4;
#pragma force_active reset
