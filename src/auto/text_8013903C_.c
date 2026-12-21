// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern char sModuleDtorRecord_8055E0F8[4];
void fn_8000D838(void *arg0);

void registerDtor_8055E0F8(void) {
    /* Static initializer: register the destructor record at sModuleDtorRecord_8055E0F8 with the
       global static-destructor chain. */
    fn_8000D838(sModuleDtorRecord_8055E0F8);
}

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED18C = registerDtor_8055E0F8;

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013903C_0)(void) = registerDtor_8055E0F8;
#pragma force_active reset
