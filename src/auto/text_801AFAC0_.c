// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801AFAC0[4];
extern void fn_8000D838(void *queue);
/* Local aliases for readability: fn_8000D838 tags a record 0x31 and pushes it on the
   gStaticDtorListHead chain; sUnitStaticDtorRecord_801AFAC0 is this unit's .sbss record. */
#define registerStaticDtorRecord fn_8000D838
#define sUnitStaticDtorRecord sUnitStaticDtorRecord_801AFAC0
/* .ctors thunk: chain this unit's static-destructor record onto the global exit list. */
void linkUnitStaticDtorRecord(void) {
    registerStaticDtorRecord(sUnitStaticDtorRecord);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AFAC0_0)(void) = linkUnitStaticDtorRecord;
#pragma force_active reset
