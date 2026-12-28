// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sModuleDtorRecord8055E058[4];
extern void fn_8000D838(void *queue);
/* .ctors thunk: chain this module's static-destructor record onto the global dtor list so it runs at program exit. */ void linkDtor_8055E058(void) {
#define RegisterStaticDtor fn_8000D838
#define s_dtorRecord sModuleDtorRecord8055E058
    /* C++ static initializer (a .ctors entry): chain this module's
     * static-destructor record onto the global list headed by gDtorChainHead. */
    RegisterStaticDtor(s_dtorRecord);
#undef s_dtorRecord
#undef RegisterStaticDtor
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80132E74_0)(void) = linkDtor_8055E058;
#pragma force_active reset
