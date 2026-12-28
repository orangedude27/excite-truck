// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sAuto10StaticDtorNode[4];
extern int fn_8000D838(void*);
extern unsigned int sAuto10StaticDtorState;
/* Register this module's static-destructor record on the runtime's global chain and initialize its static state. */ void initAuto10StaticDtor(void) {
    /* Static initializer (the .ctors entry at 0x802ED544): hang this module's
     * static-destructor node (sAuto10StaticDtorNode) on the runtime's global chain via
     * fn_8000D838 (tag 0x31, head at gDtorChainHead), then bring up the module's
     * other static sAuto10StaticDtorState to 0x7F000000 (1.7e38 when read as a float). */
    fn_8000D838(&sAuto10StaticDtorNode);
    sAuto10StaticDtorState = 0x7f000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802AE2B4_0)(void) = initAuto10StaticDtor;
#pragma force_active reset
