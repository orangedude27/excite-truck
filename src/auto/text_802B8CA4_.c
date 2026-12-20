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
__declspec(section ".sdata") extern unsigned char lbl_8055F9F0[];
__declspec(section ".sdata") extern int lbl_8055F9F8;
__declspec(section ".sdata") extern int lbl_8055F9FC;
extern unsigned char lbl_804BE7B8[];
__declspec(section ".sdata") extern float sRefSeconds[];
__declspec(section ".sdata") extern float gBrushRefreshWindow[];
__declspec(section ".sdata") extern float lbl_8055FA18[];
__declspec(section ".sdata") extern float gTerrainRebuildTimer[];
__declspec(section ".sdata") extern float kInvalidRefSeconds;
__declspec(section ".sdata") extern float lbl_80564C88;
__declspec(section ".sdata") extern float lbl_80564CA8;
__declspec(section ".sdata") extern float gTerrainRebuildInterval;

void fn_802B8CA4(void) {
    unsigned int *base;
    unsigned int *q;
    base = (unsigned int *)lbl_804BE7B8;
    fn_8000D838(lbl_8055F9F0);
    base[1] = 0x7b;
    lbl_8055F9F8 = -65536;
    base[0] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    lbl_8055F9FC = 0x7f000000;
    sRefSeconds[0] = kInvalidRefSeconds;
    sRefSeconds[1] = lbl_80564C88;
    gBrushRefreshWindow[0] = kInvalidRefSeconds;
    gBrushRefreshWindow[1] = lbl_80564C88;
    lbl_8055FA18[0] = kInvalidRefSeconds;
    lbl_8055FA18[1] = lbl_80564CA8;
    gTerrainRebuildTimer[0] = kInvalidRefSeconds;
    gTerrainRebuildTimer[1] = gTerrainRebuildInterval;
    q = (unsigned int *)(lbl_804BE7B8 + 0x20);
    q[0] = (unsigned int)(q + 3);
    q[2] = 0x10;
    q[1] = 0;
    ((void (*)(void *, void *, void *, void *))__register_global_object)(q, destroyRenderGlobalObject, (void *)(base + 5), q + 3);
    q = (unsigned int *)(lbl_804BE7B8 + 0x12b8);
    q[1] = 0;
    q[0] = (unsigned int)(q + 3);
    q[2] = 0x20;
    ((void (*)(void *, void *, void *))__register_global_object)(q, destroyRenderEntryCache, (void *)(base + 0x12ac / 4));
}
