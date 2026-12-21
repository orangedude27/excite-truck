// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord55F780[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: pushes this unit's zero-at-boot record sStaticDtorRecord55F780 onto the gStaticDtorListHead chain via fn_8000D838. */ void registerStaticDtorRecord55F780(void) {
#define gStaticObject sStaticDtorRecord55F780
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802971A8_0)(void) = registerStaticDtorRecord55F780;
#pragma force_active reset
