#include <types.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern u8 *chainLinkRecords;
typedef struct Rec54 { u32 w[21]; } Rec54;
typedef struct Rec48 { u32 w[18]; } Rec48;
extern int fenceTextureHandle;
extern int freeNewArrayBlock(int);
extern long EventUnInstallHandler(long (*)(void *));
extern void releaseTextureRef(int);
extern void fn_80128668(void*);
/* Zero the 3-word object header and free the global object (MemFreeRing id 3) when shouldDelete is set. */ void *resetAndFreeGlobalObject(void *object, s32 shouldDelete) {
    /* Clear three word fields and optionally free the object (destructor helper). */
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

// No-op callback registered by fn_802A086C via fn_8002F53C for the global at
// gTrackEffectTable (size 0x78, alignment 0x40); the object needs no cleanup, so it
// just returns.
void fn_802A0940(void) {
}

s32 chainLinkEventHandler(void *arg0) {
    s32 index;
    Rec54 *table = (Rec54 *)chainLinkRecords;
    if (*(s32 *)arg0 != 1)
        index = *((s32 *)arg0 + 1);
    else
        index = 0x3F - *((s32 *)arg0 + 1);
    table[index] = *(Rec54 *)arg0;
    return 0x54;
}

extern void operatorNewArray(void *, void *);
extern void *constructNewArray(void *, int, int, int);
extern int RegisterTextureByName(void *, int);
extern void Event_RegisterHandler(int, unsigned int);
extern void fn_802A0AF8(void);
extern char lbl_803498E0[];
extern char lbl_803498EC[];
#pragma push
#pragma scheduling off
void initChainLinkFence(void) {
    s32 i;
    chainLinkRecords = (u8 *)((void *(*)(void *, void (*)(void), int, int, int))constructNewArray)(
        (void *)((s32 (*)(void *, void *))operatorNewArray)((void *)0x1510, lbl_803498E0),
        fn_802A0AF8, 0, 0x54, 0x40);
    for (i = 0; i < 8; i++) {
        u8 *p = *(u8 * volatile *)&chainLinkRecords + i * 0x2A0;
        *(s32 *)(p + 8) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x5C) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0xB0) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x104) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x158) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x1AC) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x200) = 0;
        *(s32 *)(*(u8 * volatile *)&chainLinkRecords + i * 0x2A0 + 0x254) = 0;
    }
    fenceTextureHandle = RegisterTextureByName(lbl_803498EC, 0);
    Event_RegisterHandler((int)chainLinkEventHandler, 6);
}
#pragma pop
void fn_802A0AF8(void) {
    /* Empty per-element initializer callback passed to constructNewArray when
       initChainLinkFence allocates the 64-element array of 0x54-byte chain-link
       records (chainLinkRecords).  Invoked once per element, it does nothing;
       compiles to a bare 'blr'. */
}

/* Chain-link fence module shutdown (counterpart of initChainLinkFence, called from the
 * game's subsystem teardown list shutdownGameSubsystems): uninstalls the module's
 * event handler chainLinkEventHandler, releases its "fencepol.tex" texture and frees the
 * 64-record table that handler fills (the heap block carries a 0x10-byte header). */
void shutdownChainLinkFence(void) {
    EventUnInstallHandler(chainLinkEventHandler);
    releaseTextureRef(fenceTextureHandle);
    {
        int tableAddress = (int)chainLinkRecords;
        fenceTextureHandle = -2; /* RegisterTextureByName's "no texture" handle value */
        if (tableAddress != 0) freeNewArrayBlock(tableAddress - 0x10);
        chainLinkRecords = 0;
    }
}

/* No-op subsystem initialization step in startupGameSubsystems; this build leaves it empty. */
void fn_802A0B50(void) {
}

extern float lbl_805646D0, lbl_805646D4, lbl_805646D8, lbl_805646DC;
extern double lbl_805646E0;
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern void DrawList_SubmitTriangles(void *, int, short *, int);
typedef struct {
    float f0;
    float f4;
    float f8;
    int unk0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    int unk24;
    float f28;
    float f2C;
} Fn802A0B54Vertex;

typedef union {
    double value;
    struct {
        u32 high;
        u32 low;
    } words;
} Fn802A0B54FloatConv;

typedef struct {
    short indices[0x20];
    Fn802A0B54Vertex vertices[6];
} Fn802A0B54Work;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma ppc_psq_save off
void drawChainLinkFence(void) {
    typedef struct {
        f32 x, y, z;
    } Vec3Tmp;
    Fn802A0B54Work work;
    unsigned int offset;
    int outer;
    int first;
    int count;
    
    float size;
    float add;
    float scale;
    float base;
    float f3;
    float f4;
    u8 *record;
    int temp;
    DrawList_ResetAndBeginMode2(fenceTextureHandle);
    scale = lbl_805646D8;
    add = lbl_805646DC;
    outer = 0;
    size = lbl_805646D0;
    base = lbl_805646D4;
    offset = 0;
    do {
        record = chainLinkRecords + offset;
        count = *(int *)(record + 8);
        
        if (count > 1) {
            u8 *rec2 = record;
            int vOff = 0;
            int iOff = 0;
            int first_1;
            first = *(int *)record;
            f3 = size * (float)first;
            
            f4 = base + (float)(first * 6);
            for (first_1 = 0; first_1 < *(int *)(record + 8); first_1++) {
                Fn802A0B54Vertex *v = (Fn802A0B54Vertex *)((u8 *)work.vertices + vOff);
                float f = ((float)first_1 / scale) * f4;
                v->f0 = *(float *)(rec2 + 0xC);
                v->f4 = *(float *)(rec2 + 0x10);
                v->f8 = *(float *)(rec2 + 0x14);
                v->f10 = f;
                v->f14 = f3;
                v->unk0C = -1;
                *(Vec3Tmp *)((u8 *)v + 0x18) = *(Vec3Tmp *)((u8 *)v + 0x0);
                v->unk24 = -1;
                v->f28 = (float)f;
                *(float *)((u8 *)v + 0x1C) = *(float *)((u8 *)v + 0x1C) + add;
                v->f2C = (size + f3);
                if (first_1 > 0) {
                    int baseIdx = (first_1 - 1) * 2;
                    short *idx = work.indices + (iOff - 6);
                    idx[0] = (short)baseIdx;
                    idx[1] = (short)(baseIdx + 2);
                    idx[2] = (short)(baseIdx + 1);
                    idx[4] = (short)(baseIdx + 2);
                    idx[3] = (short)(baseIdx + 1);
                    idx[5] = (short)(baseIdx + 3);
                }
                vOff += 0x30;
                rec2 += 0xC;
                iOff += 6;
            }
            fn_802C8DB8(work.vertices, count * 2, work.indices, (count - 1) * 6);
        }
        outer++;
        offset += 0x54;
    } while (outer < 0x40);
    fn_802C8D74();
}
#pragma pop
