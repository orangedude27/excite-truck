// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055EE60[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: push this unit's static-destructor record sDtorRecord_8055EE60 onto the
 * global dtor chain (head gStaticDtorListHead) with the shared registrar. */
void registerStaticDtorRecord55EE60(void) {
#define gStaticObject sDtorRecord_8055EE60
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8020CF60_0)(void) = registerStaticDtorRecord55EE60;
#pragma force_active reset
