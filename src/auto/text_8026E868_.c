// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_8026E868_[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: register this unit's static-destructor record sUnitStaticDtorRecord_8026E868_ (zero at boot), pushing it onto the gStaticDtorListHead chain via fn_8000D838. */ void registerStaticDtorRecord55F518(void) {
#define gStaticObject sUnitStaticDtorRecord_8026E868_
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8026E868_0)(void) = registerStaticDtorRecord55F518;
#pragma force_active reset
