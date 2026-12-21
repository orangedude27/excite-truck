// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EE60[4];
extern void fn_8000D838(void *queue);
void registerStaticDtorRecord55EE60(void) {
#define gStaticObject lbl_8055EE60
    /* Register the static-destructor record lbl_8055EE60 on the global dtor chain
       (head gStaticDtorListHead) via the shared registrar fn_8000D838. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8020CF60_0)(void) = registerStaticDtorRecord55EE60;
#pragma force_active reset
