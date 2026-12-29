// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int sDtorRecord_8055F1A0;
extern int sModuleStateFlag_8055F1A8;
extern int sModuleStateBlock_804987E0[5];
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Static initializer of this module (.ctors entry): register the module's
 * static record with the runtime, set the flag sModuleStateFlag_8055F1A8 to 0x7F000000,
 * then clear the five-word block sModuleStateBlock_804987E0 (slot 1 gets 0x7B, the
 * empty-entry type) -- same shape as initStateBlock. */
void initStateRecordStatics(void) {
    int emptyType;
    fn_8000D838(&sDtorRecord_8055F1A0);
    *(volatile int *)&sModuleStateFlag_8055F1A8 = 0x7F000000;
    ((volatile int *)sModuleStateBlock_804987E0)[0] = 0;
    emptyType = 0x7B;
    ((volatile int *)sModuleStateBlock_804987E0)[1] = emptyType;
    ((volatile int *)sModuleStateBlock_804987E0)[2] = 0;
    ((volatile int *)sModuleStateBlock_804987E0)[3] = 0;
    ((volatile int *)sModuleStateBlock_804987E0)[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023FA00_0)(void) = initStateRecordStatics;
#pragma force_active reset
