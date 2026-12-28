// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8012F314[4];
extern void fn_8000D838(void *queue);
/* Static initializer (.ctors entry): chain this module's static-destructor record (sDtorRecord_8012F314) onto the global list. */ void registerDtorRecord_8012F314(void) {
#define RegisterStaticDtor fn_8000D838
#define s_dtorRecord sDtorRecord_8012F314
    /* C++ static initializer (a .ctors entry): chain this module's
     * static-destructor record onto the global list headed by gDtorChainHead. */
    RegisterStaticDtor(s_dtorRecord);
#undef s_dtorRecord
#undef RegisterStaticDtor
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012F314_0)(void) = registerDtorRecord_8012F314;
#pragma force_active reset
