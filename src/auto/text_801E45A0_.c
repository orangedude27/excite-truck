// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordTailBlob;
extern int sDtorRecordTailWord;
void fn_8000D838(void *);
void initStaticDtorRecordTail(void) {
    /* Static initializer: register sDtorRecordTailBlob as a static-destructor record,
       then set the adjacent float sentinel (sDtorRecordTailWord) to 0xFFFF0000 (-1.0f). */
    fn_8000D838(&sDtorRecordTailBlob);
    sDtorRecordTailWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E45A0_0)(void) = initStaticDtorRecordTail;
#pragma force_active reset
