// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord_80127B54[4];
extern void fn_8000D838(void *queue);
/* .ctors$00 static initializer: register this unit's static-destructor record
 * so its static object is destroyed at program exit (fn_8000D838 pushes the
 * record onto the global destructor chain). */
void registerUnitStaticDestructor(void) {
#define sStaticDtorRecord sStaticDtorRecord_80127B54
    fn_8000D838(sStaticDtorRecord);
#undef sStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80127B54_0)(void) = registerUnitStaticDestructor;
#pragma force_active reset
