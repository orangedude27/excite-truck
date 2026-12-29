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

// No-op callback registered by initTrackEffectGlobals via fn_8002F53C for the global at
// gTrackEffectTable (size 0x78, alignment 0x40); the object needs no cleanup, so it
// just returns.
/* No-op reset callback registered for the gTrackEffectTable global (size 0x78, alignment 0x40) by initTrackEffectGlobals via fn_8002F53C; the table needs no cleanup, so it just returns. */ void noopTrackEffectTableReset(void) {
}

#pragma push
#pragma scheduling 603
/* Event-handler type 6: copies a 0x54-byte record into a chainLinkRecords slot; record type 1 mirrors the slot index (63 - index), returns the record size. */ s32 chainLinkEventHandler(void *record) {
    s32 slot;
    Rec54 *srcRecord = (Rec54 *)record;
    Rec54 *slotTable = (Rec54 *)chainLinkRecords;
    if (*(s32 *)record != 1)
        slot = ((s32 *)record)[1];
    else
        slot = 0x3F - ((s32 *)record)[1];
    slotTable[slot].w[0] = srcRecord->w[0];
    slotTable[slot].w[1] = srcRecord->w[1];
    slotTable[slot].w[2] = srcRecord->w[2];
    *(Rec48 *)&slotTable[slot].w[3] = *(Rec48 *)&srcRecord->w[3];
    return 0x54;
}
#pragma pop
extern void operatorNewArray(void *, void *);
extern void *constructNewArray(void *, int, int, int);
extern int RegisterTextureByName(void *, int);
extern void Event_RegisterHandler(int, unsigned int);
extern void noopChainLinkRecordInit(void);
extern char lbl_803498E0[];
extern char lbl_803498EC[];
#pragma push
#pragma scheduling 603
/* Allocate the 64-record chain-link fence table (0x54-byte records), clear each
   record's word 2, register the fence texture and hook event type 6 so the
   handler updates the record table. */
void initChainLinkFence(void) {
    s32 i;
    chainLinkRecords = (u8 *)((void *(*)(void *, void (*)(void), int, int, int))constructNewArray)(
        (void *)((s32 (*)(void *, void *))operatorNewArray)((void *)0x1510, lbl_803498E0),
        noopChainLinkRecordInit, 0, 0x54, 0x40);
    for (i = 0; i < 64; i++) {
        ((Rec54 *)chainLinkRecords)[i].w[2] = 0;
    }
    fenceTextureHandle = RegisterTextureByName(lbl_803498EC, 0);
    Event_RegisterHandler((int)chainLinkEventHandler, 6);
}
#pragma pop
/* No-op per-element initializer for initChainLinkFence's 64 chain-link record array; compiles to a bare blr. */ void noopChainLinkRecordInit(void) {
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
/* No-op subsystem init step called from startupGameSubsystems; empty in this build. */ void noopSubsystemInitStep(void) {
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
#pragma scheduling 603
void drawChainLinkFence(void) {
    typedef struct {
        f32 x, y, z;
    } Vec3;
    typedef struct {
        Vec3 pos;
        u32 color;
        f32 u;
        f32 v;
    } FenceVertex;
    typedef struct {
        s32 type;
        s32 id;
        s32 count;
        Vec3 pts[6];
    } ChainLinkRecord;

    u16 indices[32];
    FenceVertex vertices[12];
    int outer;
    int i;

    DrawList_ResetAndBeginMode2(fenceTextureHandle);
    for (outer = 0; outer < 64; outer++) {
        ChainLinkRecord *record = &((ChainLinkRecord *)chainLinkRecords)[outer];
        if (record->count > 1) {
            f32 v0 = 0.25f * (f32)record->type;
            f32 uScale = 1.0f + (f32)(record->type * 6);
            for (i = 0; i < record->count; i++) {
                FenceVertex *v = &vertices[i * 2];
                f32 t = (f32)i / 5.0f;
                v[0].pos.x = record->pts[i].x;
                v[0].pos.y = record->pts[i].y;
                v[0].pos.z = record->pts[i].z;
                v[0].u = t * uScale;
                v[0].v = v0;
                v[0].color = 0xFFFFFFFF;

                v[1].pos = v[0].pos;
                v[1].color = 0xFFFFFFFF;
                v[1].u = v[0].u;
                v[1].pos.y += 0.15f;
                v[1].v = v0 + 0.25f;

                if (i > 0) {
                    u16 *idx = &indices[(i - 1) * 6];
                    int base = (i - 1) * 2;
                    idx[0] = (u16)((i - 1) * 2);
                    idx[1] = base + 2;
                    idx[2] = base + 1;
                    idx[3] = base + 1;
                    idx[4] = base + 2;
                    idx[5] = base + 3;
                }
            }
            DrawList_SubmitTriangles(vertices, record->count * 2, (short *)indices, (record->count - 1) * 6);
        }
    }
    DrawList_RestoreNormalMode();
}
#pragma pop
