// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed short s16;
typedef unsigned int u32;
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, u32, u32, u32);
extern s16 gNoBlendMode, gDefaultRequestedBlendMode, gDefaultPipelineBlendMode;
extern unsigned char sDtorRecord_8055FD00;
extern unsigned char gSceneLightEntries[];
extern void noOpSceneLightCtor(void);
#pragma push
#pragma scheduling invalid_target
/* Static-init thunk: registers the blend-state block at sDtorRecord_8055FD00 as a dtor record, sets the blend globals, and constructs 7 scene-light entries at gSceneLightEntries. */ void staticInitRenderState(void) {
    /* Static-init thunk: initialize sDtorRecord_8055FD00 block (fn_8000D838), set related globals
     * at gNoBlendMode/0A/0C, then construct 7 elements of 0x14 bytes at gSceneLightEntries
     * via fn_8002F53C using noOpSceneLightCtor as ctor. */
    register int blendStateWord;
    fn_8000D838(&sDtorRecord_8055FD00);
    blendStateWord = 0x405;
    gNoBlendMode = 0x100;
    gDefaultRequestedBlendMode = blendStateWord;
    gDefaultPipelineBlendMode = 0x401;
    fn_8002F53C(gSceneLightEntries, &noOpSceneLightCtor, 0, 0x14, 7);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802D3ED4_0)(void) = staticInitRenderState;
#pragma force_active reset
