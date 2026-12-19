// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecordHighBlob[4];
extern int fn_8000D838(void*);
extern unsigned int sDtorRecordHighWord;
void initStaticDtorRecordHighWord(void)
{
    /* Static initializer: register sDtorRecordHighBlob as a static-destructor record,
       then set the adjacent large-float sentinel (sDtorRecordHighWord) to 0x7f000000. */
    fn_8000D838(&sDtorRecordHighBlob);
    sDtorRecordHighWord = 0x7f000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80265DA0_0)(void) = initStaticDtorRecordHighWord;
#pragma force_active reset
