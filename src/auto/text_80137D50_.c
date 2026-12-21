// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern char gRegisteredDtorRecord[4];
void fn_8000D838(void *arg0);

void registerStaticDtorObject(void) {
    // Static constructor listed in .ctors$00: register the destructor record gRegisteredDtorRecord.
    fn_8000D838(gRegisteredDtorRecord);
}

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00")
funcptr_t D_802ED184 = registerStaticDtorObject;
