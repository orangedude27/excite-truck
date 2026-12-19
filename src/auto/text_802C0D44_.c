// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordNegOneBlob;
extern int sDtorRecordNegOneWord;
void fn_8000D838(void *);
void initStaticDtorRecordNegOneSentinel(void) {
    /* Static initializer: register sDtorRecordNegOneBlob as a static-destructor record,
       then set the adjacent float sentinel (sDtorRecordNegOneWord) to 0xFFFF0000 (-1.0f). */
    fn_8000D838(&sDtorRecordNegOneBlob);
    sDtorRecordNegOneWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802C0D44_0)(void) = initStaticDtorRecordNegOneSentinel;
#pragma force_active reset
