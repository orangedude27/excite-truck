// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <static_dtor.h>

extern void fn_8000D838(void *);
extern StaticDtorRecord sDtorRecord8055E150;

/* .ctors static initializer: chain this unit's static-destructor record onto the
   global registration list, so the unit's statics are destroyed at exit. */
void registerDtorRecord8055E150(void) {
    fn_8000D838(&sDtorRecord8055E150);
}

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED1A0 = registerDtorRecord8055E150;

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013A658_0)(void) = registerDtorRecord8055E150;
#pragma force_active reset
