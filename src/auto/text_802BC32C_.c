// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FA98[4];
extern void fn_8000D838(void *queue);
#define registerRecordForShutdown fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
/* Startup (.ctors) initializer: push this unit's destructor record sDtorRecord_8055FA98 on the global static-destructor chain (head gStaticDtorListHead). */ void registerStaticDtorRecord8055FA98(void) {
#define sStaticDtorRecord sDtorRecord_8055FA98
    /* .ctors thunk: chain this unit's static-destructor record (tag 0x31) onto the global list headed by gStaticDtorListHead. */
    registerRecordForShutdown(sStaticDtorRecord);
#undef sStaticDtorRecord
}
#undef registerRecordForShutdown

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802BC32C_0)(void) = registerStaticDtorRecord8055FA98;
#pragma force_active reset
