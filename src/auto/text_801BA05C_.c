// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordNode;
extern int sDtorRecordStateWord;
void fn_8000D838(void *);
/* Register the static-destructor record at sDtorRecordNode, then mark its next link with the end-of-list sentinel. */
void initDtorRecordStateWord(void) {
#define STATIC_DTOR_LIST_END 0xFFFF0000
    fn_8000D838(&sDtorRecordNode);
    sDtorRecordStateWord = STATIC_DTOR_LIST_END;
#undef STATIC_DTOR_LIST_END
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801BA05C_0)(void) = initDtorRecordStateWord;
#pragma force_active reset
