// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} RenderMenuState;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[1184];
} RenderList1;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[32];
} RenderList2;

static RenderMenuState sRenderState = {0};
static int sDtorLink1[3] = {0};
static RenderList1 sRenderList1 = {0};
static int sDtorLink2[3] = {0};
static RenderList2 sRenderList2 = {0};

extern void fn_8000D838(void *);
extern void destroyRenderGlobalObject(void);
extern void destroyRenderEntryCache(void);
extern void __register_global_object(void *, void *, void *, void *, void *, void *, void *, void *, float, float, float);
__declspec(section ".sdata") extern unsigned char sRenderDtorNode[];
__declspec(section ".sdata") extern int sRenderStateWord0;
__declspec(section ".sdata") extern int sRenderStateWord1;
extern unsigned char sRenderGlobalsBlock[];
__declspec(section ".sdata") extern float sRefSeconds[];
__declspec(section ".sdata") extern float gBrushRefreshWindow[];
__declspec(section ".sdata") extern float gDebugTextureRefreshTimer[];
__declspec(section ".sdata") extern float gTerrainRebuildTimer[];
__declspec(section ".sdata") extern float kInvalidRefSeconds;
__declspec(section ".sdata") extern float lbl_80564C88;
__declspec(section ".sdata") extern float lbl_80564CA8;
__declspec(section ".sdata") extern float gTerrainRebuildInterval;

#pragma push
#pragma scheduling 603
/* Static initializer for the render globals: link the destructor record, reset the state words, seed the reference/refresh/rebuild timer pairs, and register the two render lists for static destruction. */ void initRenderGlobals(void) {
    fn_8000D838(sRenderDtorNode);
    sRenderStateWord0 = -65536;
    sRenderState.unk0 = 0;
    sRenderState.unk4 = 0x7b;
    sRenderState.unk8 = 0;
    sRenderState.unkC = 0;
    sRenderState.unk10 = 0;
    sRenderStateWord1 = 0x7f000000;
    sRefSeconds[0] = -100.0f;
    sRefSeconds[1] = 2.0f;
    gBrushRefreshWindow[0] = -100.0f;
    gBrushRefreshWindow[1] = 2.0f;
    gDebugTextureRefreshTimer[0] = -100.0f;
    gDebugTextureRefreshTimer[1] = 5.0f;
    gTerrainRebuildTimer[0] = -100.0f;
    gTerrainRebuildTimer[1] = 0.05f;

    sRenderList1.data = sRenderList1.storage;
    sRenderList1.capacity = 0x10;
    sRenderList1.count = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&sRenderList1, destroyRenderGlobalObject, sDtorLink1);

    sRenderList2.data = sRenderList2.storage;
    sRenderList2.count = 0;
    sRenderList2.capacity = 0x20;
    ((void (*)(void *, void *, void *))__register_global_object)(&sRenderList2, destroyRenderEntryCache, sDtorLink2);
}
#pragma pop

#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED564 = initRenderGlobals;
