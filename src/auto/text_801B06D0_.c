// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055E658[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: chain this unit's static-destructor record (tagged 0x31 and pushed on the global list by fn_8000D838) at startup. */
void chainUnitDtorRecord(void) {
    fn_8000D838(sUnitDtorRecord8055E658);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_chainUnitDtorRecord_0)(void) = chainUnitDtorRecord;
#pragma force_active reset
