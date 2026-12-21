// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sModuleDtorRecord8055E028[4];
extern void fn_8000D838(void *queue);
void linkDtor_8055E028(void) {
#define RegisterStaticDtor fn_8000D838
#define s_dtorRecord sModuleDtorRecord8055E028
    /* C++ static initializer (a .ctors entry): chain this module's
     * static-destructor record onto the global list headed by lbl_8055D450. */
    RegisterStaticDtor(s_dtorRecord);
#undef s_dtorRecord
#undef RegisterStaticDtor
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012F7D8_0)(void) = linkDtor_8055E028;
#pragma force_active reset
