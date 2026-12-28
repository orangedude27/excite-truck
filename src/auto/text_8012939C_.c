// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055DFA0[4];
extern void fn_8000D838(void *queue);
/* .ctors thunk: chain this unit's static-destructor record onto the global list (tag 0x31 via registerStaticDtor). */ void linkThisUnitDtorRecord(void) {
#define sThisUnitDtorRecord sUnitDtorRecord8055DFA0
    /* Startup (.ctors) thunk: register this unit's static-destructor record on the global chain. */
    fn_8000D838(sThisUnitDtorRecord);
#undef sThisUnitDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012939C_0)(void) = linkThisUnitDtorRecord;
#pragma force_active reset
