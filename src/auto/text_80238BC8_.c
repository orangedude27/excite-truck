// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char s_staticDtorNode[4];
extern int fn_8000D838(void*);
extern unsigned int s_initSentinelWord;
/* Static initializer: registers a static-destructor record, then sets its associated word. */
void initStaticSentinel(void)
{
#define s_initRecord s_staticDtorNode
#define s_value      s_initSentinelWord
    fn_8000D838(&s_initRecord);
    s_value = 0x7f000000;
#undef s_value
#undef s_initRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80238BC8_0)(void) = initStaticSentinel;
#pragma force_active reset
