// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055D458[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: chain this unit's static-destructor record onto the global destructor list. */
void ctorChainUnitDtorRecord(void) {
#define sThisUnitDtorRecord lbl_8055D458
    fn_8000D838(sThisUnitDtorRecord);
#undef sThisUnitDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8000DFA0_0)(void) = ctorChainUnitDtorRecord;
#pragma force_active reset
