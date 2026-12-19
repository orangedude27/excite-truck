// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char staticDtorRecordStateBuf[4];
extern int fn_8000D838(void*);
extern unsigned int staticDtorRecordStateWord;
/* Static initializer: register the destructor record at staticDtorRecordStateBuf, then seed its associated state word with the 0x7f000000 sentinel. */
void initStaticDtorRecordState(void)
{
    fn_8000D838(&staticDtorRecordStateBuf);
    staticDtorRecordStateWord = 0x7f000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80236524_0)(void) = initStaticDtorRecordState;
#pragma force_active reset
