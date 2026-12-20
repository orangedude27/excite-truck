// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <static_dtor.h>

extern StaticDtorRecord sModuleDtorRecord8055D558; /* this module's record, in .sbss */
void fn_8000D838(void *record);
void registerModuleDtorRecord(void);

DECL_SECTION(".ctors") funcptr_t D_802ED0A8 = registerModuleDtorRecord;

/* Static constructor (its .ctors entry is D_802ED0A8): chain this module's
   static-destructor record onto the global list headed by gStaticDtorListHead
   so this module's objects are torn down when the game exits.  Registering it
   is all this module has to do at startup, so the call is a tail call. */
void registerModuleDtorRecord(void) {
#define RegisterStaticDtor fn_8000D838
#define sModuleDtorRecord  sModuleDtorRecord8055D558
    RegisterStaticDtor(&sModuleDtorRecord);
#undef sModuleDtorRecord
#undef RegisterStaticDtor
}

