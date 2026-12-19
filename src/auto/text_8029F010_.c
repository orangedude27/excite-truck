// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sRecordWord;
extern int sSentinelWord;
void fn_8000D838(void *);
void initRecordAndSentinelWord(void) {
    /* Static initializer: register sRecordWord as a static-destructor record,
       then set the adjacent float sentinel (sSentinelWord) to 0xFFFF0000 (-1.0f). */
    fn_8000D838(&sRecordWord);
    sSentinelWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8029F010_0)(void) = initRecordAndSentinelWord;
#pragma force_active reset
