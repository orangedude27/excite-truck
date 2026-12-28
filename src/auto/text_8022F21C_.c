// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sInitDtorRecord[4];
extern int gModuleInitSentinel;
void fn_8000D838(void *);
void setupModuleStatics(void) {
    /* Static initializer (the .ctors entry at 0x802ED3CC): hang this module's
     * static-destructor node (sInitDtorRecord) on the runtime's global chain via
     * fn_8000D838 (tag 0x31, head at gDtorChainHead), then bring up the module's
     * other static gModuleInitSentinel to 0x7F000000 (1.7e38 when read as a float). */
    fn_8000D838(&sInitDtorRecord);
    gModuleInitSentinel = 0x7F000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8022F21C_0)(void) = setupModuleStatics;
#pragma force_active reset
