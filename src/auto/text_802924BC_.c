// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sStaticDtorNode;
extern int sStaticDtorNodeState;
extern void fn_8000D838(void *);
/* Register the static-destructor record at sStaticDtorNode and set its trailing word to 0xffff0000. */
/* .ctors entry: register the static-destructor record at sStaticDtorNode and set its trailing state word to 0xffff0000. */ void initStaticDtorNode(void)
{
    fn_8000D838(&sStaticDtorNode);
    sStaticDtorNodeState = 0xffff0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802924BC_0)(void) = initStaticDtorNode;
#pragma force_active reset
