// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055F770[4];
extern int fn_8000D838(void*);
extern unsigned int sSentinelWord_8055F778;
/* Static initializer: register the destructor record at sDtorRecord_8055F770, then seed its associated state word with the 0x7f000000 sentinel. */
void initDtorRecordAndSentinel(void)
{
    fn_8000D838(&sDtorRecord_8055F770);
    sSentinelWord_8055F778 = 0x7f000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80296074_0)(void) = initDtorRecordAndSentinel;
#pragma force_active reset
