// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern void *sModuleDtorRecord_8055E130;

void registerDtor_8055E130(void) {
    /* .ctors thunk: chain this module's static-destructor record onto the global list so it runs at program exit. */
    fn_8000D838(&sModuleDtorRecord_8055E130);
}

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED198 = registerDtor_8055E130;

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013A1E0_0)(void) = registerDtor_8055E130;
#pragma force_active reset
