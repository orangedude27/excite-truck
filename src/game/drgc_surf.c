// drgc_surf — GC surface drawing ("drgc/surf:", drDrawSurface).
// Recovered TU window 0x802D3F30..0x802D755C+thunk (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord8055FDD8 (+ .ctors slot 0x802ED5C4) remains in
// auto/text_802D755C_.c pending a promotion pass.
#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/GX/GXTypes.h"
#include "revolution/OS/OSFastCast.h"
extern void Abend_Panic(const char *, ...);
extern s32 getBoneHandleAllocStatus(void);
extern void drApplySurfStateCommand(void *);
extern const char lbl_8034C2F8[];
extern const char lbl_8034C334[];
typedef struct CacheEntry {
    u32 id;
    u8 key;
    u8 unk05[3];
    s32 start;
    s32 size;
} CacheEntry;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern u8 gVertexFormatCache[];
extern s32 gxRenderStateFlags;
extern u8 s_cullModeSwap;
extern f32 gExtrudeScale;
/* Vertex-format display-list cache: a table of CacheEntry at gVertexFormatCache,
 * a 0x4000-byte recording buffer and the number of lists cached so far. */
extern s32 gVertexFormatCount;  // number of cached vertex-format lists
extern s32 gVertexFormatDlStart;  // start of the display-list recording buffer
extern s32 gVertexFormatDlEnd;  // next free byte in that buffer
extern u8 sVertexFormatDlBufTag[];
extern void setHeapPendingSize(s32);
extern void *operatorNewArray(s32, void *);
extern void DCInvalidateRange(void *, u32);
extern void drInvalidateVertexFormatCache(void);
extern void gxPrepareFrame(void);
extern void gxApplyRenderRequest(void);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(int, int);
extern void GXSetVtxAttrFmt(int, int, int, int, int);
extern void GXBegin(int, int, int);
extern volatile u8 gLightingEnabled;
extern u8 gRenderRequest[16];

typedef struct {
    u8 unk00;
    u8 pad[3];
    u32 unk04;
    u8 unk08;
    u8 unk09;
    u8 unk0A;
    u8 unk0B;
    u8 unk0C;
    u8 unk0D;
} UnkStruct_804C5700;
extern void GXSetArray(u32, void *, u32);
extern void GXLoadPosMtxImm(void *, u32);
extern void PSMTXRotTrig(void *, void *, f32, f32, f32);
extern f32 lbl_80565008;
extern long gxAllocDisplayListBuffer(long);
extern u8 lbl_804D6C44[];
extern f32 lbl_804C56F0[];
extern f32 gSurfAngleTable[];
extern f32 lbl_80564FF0;
extern f64 lbl_80564FF8;
extern f64 lbl_80565000;

static inline f32 fn_fast_s16f(s16 v) {
    union { f64 d; u32 w[2]; } conv;
    conv.w[0] = 0x43300000;
    conv.w[1] = (u32)((s32)v ^ 0x8000);
    return (f32)conv.d - (f32)lbl_80565000;
}
extern u8 sSurfaceMtxActive;
extern u32 lbl_804C5650[];
extern u32 gCachedVertexFormat;
extern u8 gCachedVertexMode;
/* The FIFO vertex drawFifoTriangles pushes to the graphics processor: a position, one
   RGBA8 color and one texture coordinate, 24 bytes. */
typedef struct { f32 x, y, z; } FifoVec3;
typedef struct { FifoVec3 pos; u32 color; f32 u, v; } FifoVtx;
/* Writing a value here sends it to the GX FIFO. */
#define GX_FIFO_ADDR 0xCC008000
/* The per-surface draw record every drawer in this file is handed.  Byte +0x08
 * selects the vertex layout (drDrawSurfByLayout dispatches on it); +0x1C counts the
 * vertices of the layouts that rebuild an array, and +0x20..+0x28 are the three
 * vertex arrays the drawer binds -- which GX attribute each one becomes depends
 * on the layout, and each array has its own stride.  +0x2C/+0x30 are the size
 * in bytes of the prebuilt display list that indexes them, and the list. */
struct SurfDraw {
    u8 pad00[0x1C];
    /* 0x1C */ s32 vertexCount;   // vertices the rebuilding drawers transform into a fresh array
    /* 0x20 */ void *positions;   // GX_VA_POS array
    /* 0x24 */ void *normals;     // GX_VA_NRM (or GX_VA_CLR0) array
    /* 0x28 */ void *colors;      // GX_VA_CLR1 (or GX_VA_TEX0) array
    /* 0x2C */ u32 listSize;      // display list size in bytes
    /* 0x30 */ void *displayList; // prebuilt display list
    /* 0x34 */ u32 pad34;         // unused gap; only the layout-20 drawer reads the two angles below
    /* 0x38 */ f32 rot0;          // layout 20: rotation angle of the first position matrix
    /* 0x3C */ f32 rot1;          // layout 20: rotation angle of the second position matrix
};

/* One deferred vertex transform: `count` source vertices at `src`, rebuilt into the
   position array at `dst`.  The last word is left 0; the pass that walks the queue
   (drRunDeferredSurfTransforms) never reads it. */
struct SurfXform {
    s32 count;
    void *src;
    void *dst;
    s32 flag;
};

/* A drawer's deferred-transform queue: 0x400 entries, with the number queued in the
   word after them (+0x4000).  While there is room a draw only queues its transform,
   which drRunDeferredSurfTransforms then runs in chunks out of the L2 cache at the start of the next
   frame; once the queue is full the drawer transforms its vertices itself.
   lbl_804CEC3C is the queue of the layout-26 drawer drDrawSurfLayout26. */
struct SurfXformQueue {
    struct SurfXform entry[0x400];
    s32 queued;
};
extern f32 gViewMtx[];
extern f32 lbl_804C56C0[];
extern f32 cpuLightParams[];
extern f32 lbl_8056500C;
extern f32 PSVECSquareDistance(void *, void *);
/* No-op constructor: the static-init thunk staticInitRenderState passes this as the ctor callback for the 7 0x14-byte scene-light entries at gSceneLightEntries; these objects need no setup. */
void noOpSceneLightCtor(void) {
}

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
void drDrawSurfLayout11(struct SurfDraw *surface) {
    /* Draw a surface with 12-byte positions, a 2-byte color0 array and 4-byte
     * texcoords: bind the three vertex arrays, then run its display list. */
    GXSetArray(GX_VA_POS, surface->positions, 0xC);
    GXSetArray(GX_VA_CLR0, surface->normals, 2);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Bind this surface object's position, normal, and color vertex arrays, then
 * submit its prebuilt display list. */
void drDrawSurfLayout28(struct SurfDraw *surface) {
    /* Draw a surface with 12-byte positions, a 4-byte color0 array and 4-byte
     * texcoords: bind the three vertex arrays, then run its display list. */
    GXSetArray(GX_VA_POS, surface->positions, 0xC);
    GXSetArray(GX_VA_CLR0, surface->normals, 4);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
void drDrawSurfLayout12(struct SurfDraw *surface) {
    /* Draw a surface with 12-byte positions and two 4-byte texcoord arrays,
     * binding GX_VA_POS/TEX0/TEX1 before submitting its display list. */
    GXSetArray(GX_VA_POS, surface->positions, 0xC);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXSetArray(GX_VA_TEX1, surface->normals, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma scheduling invalid_target
/* Draw a layout-13 surface: rebuild each 16-byte vertex record (3-float position, two direction-table indices at +0xC/+0xD and two 0..255 weights at +0xE/+0xF) into a fresh 12-byte position array by adding both weighted direction vectors from the cpuLightParams table, then bind POS/TEX0/TEX1 and run the display list. */ void drDrawSurfLayout13(struct SurfDraw *surface) {
    register void *surfaceRaw = surface;
    register u8 *src = (u8 *)surface->positions;
    register s32 count = surface->vertexCount;
    f32 *base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 vertex;
    if (base == 0) {
        return;
    }
    {
        register f32 *out = base;
        for (vertex = 0; vertex < count; vertex++) {
            u8 weightA, dirAIndex, dirBIndex, weightB;
            f32 weight2, weight1;
            f32 *dirA, *dirB;
            weightA = src[0xE];
            dirAIndex = src[0xC];
            dirA = (f32 *)((u8 *)cpuLightParams + dirAIndex * 12);
            dirBIndex = src[0xD];
            weightB = src[0xF];
            dirB = (f32 *)((u8 *)cpuLightParams + dirBIndex * 12);
            weight1 = (1.0f / 255.0f) * (f32)weightA;
            weight2 = (1.0f / 255.0f) * (f32)weightB;
            out[0] = *(f32 *)((u8 *)src + 0x0) + dirA[0] * weight1;
            out[1] = *(f32 *)((u8 *)src + 0x4) + dirA[1] * weight1;
            out[2] = *(f32 *)((u8 *)src + 0x8) + dirA[2] * weight1;
            src += 0x10;
            out[0] += dirB[0] * weight2;
            out[1] += dirB[1] * weight2;
            out[2] += dirB[2] * weight2;
            out += 3;
        }
    }
    GXSetArray(GX_VA_POS, base, 12);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXSetArray(GX_VA_TEX1, surface->normals, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
/* Draw a layout-10 surface: bind 12-byte position, 3-byte normal and 4-byte color arrays, then submit its display list. */
void drDrawSurfLayout10(void *surface) {
    GXSetArray(9, *(void **)((char *)surface + 0x20), 0xC);
    GXSetArray(0xA, *(void **)((char *)surface + 0x24), 3);
    GXSetArray(0xD, *(void **)((char *)surface + 0x28), 4);
    GXCallDisplayList(*(void **)((char *)surface + 0x30), *(u32 *)((char *)surface + 0x2C));
}
#pragma pop
/* Draw vertex layout 30 (drDrawSurfByLayout case 20): bind this textured surface's 12-byte position records as GX_VA_POS and its 4-byte texcoords as GX_VA_TEX0, then submit the prebuilt display list that supplies the lighting and color state. */
void drDrawSurfLayout30(struct SurfDraw *surface) {
    GXSetArray(GX_VA_POS, surface->positions, 0xC); /* stride of the position records */
    GXSetArray(GX_VA_TEX0, surface->colors, 4);     /* stride of the texture coordinates */
    GXCallDisplayList(surface->displayList, surface->listSize);
}

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
void drDrawSurfLayout14(struct SurfDraw *surface) {
    /* Draw a surface with 16-byte positions, 3-byte normals and 4-byte
     * texcoords, binding GX_VA_POS/NRM/TEX0 before submitting its display list. */
    GXSetArray(GX_VA_POS, surface->positions, 0x10);
    GXSetArray(GX_VA_NRM, surface->normals, 3);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Rebuild a skinned surface's 12-byte position array by blending each 16-byte vertex between two direction-table vectors with its 0..255 weights, then bind POS/NRM/TEX0 and submit the display list. */ void drDrawSurfLayout14Skinned(struct SurfDraw *surface) {
    extern f32 cpuLightParams[];
    register void *surf = surface;
    register u8 *vertex = (u8 *)surface->positions;
    register s32 count = surface->vertexCount;
    f32 *posBuffer = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 i;
    /* Rebuild a skinned surface's 12-byte position array by blending each 16-byte vertex between two direction-table vectors with its 0..255 weights, then bind POS/NRM/TEX0 and submit the display list. */
    if (posBuffer == 0) {
        drDrawSurfLayout14(surf);
        return;
    }
    {
        register f32 *dstVertex = posBuffer;
        for (i = 0; i < count; i++) {
            u8 weightA, dirAIndex, dirBIndex, weightB;
            f32 normWeightB, normWeightA;
            f32 *dirA, *dirB;
            weightA = vertex[0xE];
            dirAIndex = vertex[0xC];
            dirA = (f32 *)((u8 *)cpuLightParams + dirAIndex * 12);
            dirBIndex = vertex[0xD];
            weightB = vertex[0xF];
            dirB = (f32 *)((u8 *)cpuLightParams + dirBIndex * 12);
            normWeightA = (1.0f / 255.0f) * (f32)weightA;
            normWeightB = (1.0f / 255.0f) * (f32)weightB;
            dstVertex[0] = *(f32 *)((u8 *)vertex + 0x0) + dirA[0] * normWeightA;
            dstVertex[1] = *(f32 *)((u8 *)vertex + 0x4) + dirA[1] * normWeightA;
            dstVertex[2] = *(f32 *)((u8 *)vertex + 0x8) + dirA[2] * normWeightA;
            vertex += 0x10;
            dstVertex[0] += dirB[0] * normWeightB;
            dstVertex[1] += dirB[1] * normWeightB;
            dstVertex[2] += dirB[2] * normWeightB;
            dstVertex += 3;
        }
    }
    GXSetArray(GX_VA_POS, posBuffer, 12);
    GXSetArray(GX_VA_NRM, surface->normals, 3);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma dont_inline reset
#pragma scheduling on
#pragma pop

/* Layout-19 drawer (drDrawSurfByLayout case 9): rebuild the 12-byte GX_VA_POS array by
 * displacing each 16-byte source vertex along the two cpuLightParams direction vectors
 * (indices at +0xC/+0xD) with its u8 weights (+0xE/+0xF) scaled to 0..1, then bind the
 * normals array as GX_VA_CLR0 and the colors array as GX_VA_TEX0 and call the surface's
 * prebuilt display list. */
void drDrawSurfLayout19(struct SurfDraw *surface) {
    register void *surf = surface;
    register u8 *vertex = (u8 *)surface->positions;
    register s32 count = surface->vertexCount;
    f32 *posBuffer = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 i;
    if (posBuffer == 0) {
        return;
    }
    {
        register f32 *dstVertex = posBuffer;
        for (i = 0; i < count; i++) {
            u8 weightA, dirAIndex, dirBIndex, weightB;
            f32 normWeightB, normWeightA;
            f32 *dirA, *dirB;
            weightA = vertex[0xE];
            dirAIndex = vertex[0xC];
            dirA = (f32 *)((u8 *)cpuLightParams + dirAIndex * 12);
            dirBIndex = vertex[0xD];
            weightB = vertex[0xF];
            dirB = (f32 *)((u8 *)cpuLightParams + dirBIndex * 12);
            normWeightA = (1.0f / 255.0f) * (f32)weightA;
            normWeightB = (1.0f / 255.0f) * (f32)weightB;
            dstVertex[0] = *(f32 *)((u8 *)vertex + 0x0) + dirA[0] * normWeightA;
            dstVertex[1] = *(f32 *)((u8 *)vertex + 0x4) + dirA[1] * normWeightA;
            dstVertex[2] = *(f32 *)((u8 *)vertex + 0x8) + dirA[2] * normWeightA;
            vertex += 0x10;
            dstVertex[0] += dirB[0] * normWeightB;
            dstVertex[1] += dirB[1] * normWeightB;
            dstVertex[2] += dirB[2] * normWeightB;
            dstVertex += 3;
        }
    }
    GXSetArray(GX_VA_POS, posBuffer, 12);
    GXSetArray(GX_VA_CLR0, surface->normals, 2);
    GXSetArray(GX_VA_TEX0, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma opt_unroll_loops off
/* Layout-26 (0x1A) surface drawer (drDrawSurfByLayout case 16): build a fresh position array by
 * displacing each weighted source vertex along the shared offset direction, queue
 * that transform for the next frame's streaming pass when there is room (or do it
 * inline when the queue is full), then bind the arrays and submit the prebuilt list. */
/* Rebuild displaced positions for a format-16 surface and queue or apply the transform before binding its arrays and drawing. */ void drDrawSurfLayout26(void *surface) {
    /* Source vertices of this layout: a position plus how far along lbl_804C56F0
       (the renderer's shared normalized offset direction) to push it. */
    struct WeightedPos { f32 x, y, z, weight; };
    extern s32 gxAllocDisplayListBuffer(s32);
    extern u8 lbl_804CEC3C[];
    extern f32 lbl_804C56F0[];
    register void *object = surface;
    register struct WeightedPos *src = ((struct SurfDraw *)object)->positions;
    register s32 count = ((struct SurfDraw *)object)->vertexCount;
    /* Fresh position array for this frame's vertices, 12 bytes each. */
    f32 *newPositions = (f32 *)(u32)gxAllocDisplayListBuffer(count * 12);
    s32 queueIndex;
    s32 didQueue;
    f32 *dest;
    s32 vertexIndex;

    if (newPositions == 0) return;
    {
        register struct SurfXformQueue *queue = (struct SurfXformQueue *)lbl_804CEC3C;
        queueIndex = queue->queued;
        if (queueIndex < 0x400) {
            /* Room in the queue: drRunDeferredSurfTransforms rebuilds the array from L2 cache
               before the list is drawn, so nothing is transformed here. */
            struct SurfXform *xform;
            queue->queued = queueIndex + 1;
            xform = &queue->entry[queueIndex];
            xform->count = count;
            xform->src = src;
            xform->dst = newPositions;
            xform->flag = 0;
            didQueue = 1;
        } else {
            didQueue = 0;
        }
        if (didQueue == 0) {
            /* Queue full: rebuild the array here instead. */
            dest = newPositions;
            for (vertexIndex = count; vertexIndex > 0; vertexIndex--) {
                f32 weight = src->weight;
                dest[0] = src->x + lbl_804C56F0[0] * weight;
                dest[1] = src->y + lbl_804C56F0[1] * weight;
                dest[2] = src->z + lbl_804C56F0[2] * weight;
                src++;
                dest += 3;
            }
        }
    }
    GXSetArray(GX_VA_POS, newPositions, 0xC);
    GXSetArray(GX_VA_CLR0, ((struct SurfDraw *)object)->normals, 2);
    GXSetArray(GX_VA_TEX0, ((struct SurfDraw *)object)->colors, 4);
    GXCallDisplayList(((struct SurfDraw *)object)->displayList,
                      ((struct SurfDraw *)object)->listSize);
}
#pragma opt_unroll_loops reset

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Layout-21 drawer: displace each 0x1C-byte vertex along two gSurfAngleTable
 * directions (indices +0x18/+0x19) with the s16 weights at +0xC..+0x17. */
void drDrawSurfLayout21(void *arg0)
{
    f32 __repair_pin_0 = .0039215686f;
  s32 count = *((s32 *) (((u8 *) arg0) + 0x1C));
  u8 *src = *((u8 **) (((u8 *) arg0) + 0x20));
  f32 b[3];
  f32 *base = (f32 *) gxAllocDisplayListBuffer(count * 12);
  u32 i;
  u8 *vertex;
  f32 *out;
  float temp;
  f32 temp3;
  if (base != 0)
  {
    f32 *table = gSurfAngleTable;
    vertex = src;
    out = base;
    for (i = 0; i < count; i++)
    {
      f32 a[3];
      f32 t0 = table[vertex[0x18]];
      f32 t1 = table[vertex[0x19]];
      float temp2;
      temp3 = (f32) (*((s16 *) (vertex + 0xE)));
      temp = 0.0039215686f * temp3;
      a[1] = temp;
      temp2 = (__repair_pin_0 = .0039215686f) * ((f32) (*((s16 *) (vertex + 0x10))));
      a[2] = temp2;
      a[0] = 0.0039215686f * ((f32) (*((s16 *) (vertex + 0xC))));
      b[0] = 0.0039215686f * ((f32) (*((s16 *) (vertex + 0x12))));
      b[1] = 0.0039215686f * ((0, (f32) (*((s16 *) (vertex + 0x14)))));
      b[2] = 0.0039215686f * ((f32) (*((s16 *) (vertex + 0x16))));
      out[0] = (*((f32 *) (src + 0))) + (a[0] * t0);
      out[1] = (*((f32 *) (src + 4))) + (a[1] * t0);
      out[2] = (*((f32 *) (src + 8))) + (a[2] * t0);
      out[0] += b[0] * t1;
      out[1] += ((double) b[1]) * t1;
      out[2] += b[2] * t1;
      vertex += 0x1C;
      src += 0x1C;
      out += 3;
    }

    GXSetArray(9, base, 0xC);
    GXSetArray(0xB, *((void **) (((u8 *) arg0) + 0x24)), 2);
    GXSetArray(0xD, *((void **) (((u8 *) arg0) + 0x28)), 4);
    GXCallDisplayList(*((void **) (((u8 *) arg0) + 0x30)), *((u32 *) (((u8 *) arg0) + 0x2C)));
  }
}

#pragma push
#pragma processor 750
/* Layout-24 y-morph drawer: multiply the surface quaternion into lbl_804C56C0, count
 * gTotalYmorphVerts, then queue (or inline) a y-only displacement from two angle-table
 * terms weighted by the s16 halves at +0x0C/+0x0E. */
void drDrawSurfLayout24(void *surf) {
    extern s32 gTotalYmorphVerts;
    extern u8 lbl_804D2C40[];
    extern void PSQUATMultiply(void *, void *);
    struct SourceVertex { f32 x; f32 y; f32 z; s16 half0; s16 half1; u8 index0; u8 index1; u16 pad; };
    struct CacheEntry { s32 count; void *src; void *dst; s32 flag; };
    register void *object = surf;
    register struct SourceVertex *src = *(struct SourceVertex **)((u8 *)object + 0x20);
    register s32 count;
    f32 *base;
    s32 index;
    s32 cached;

    PSQUATMultiply(lbl_804C56C0 + 9, src);
    count = *(s32 *)((u8 *)object + 0x1C);
    gTotalYmorphVerts += count;
    base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    if (base != 0) {
        register u8 *cache = lbl_804D2C40;
        index = *(s32 *)(cache + 0x4000);
        if (index < 0x400) {
            struct CacheEntry *entry;
            *(s32 *)(cache + 0x4000) = index + 1;
            entry = (struct CacheEntry *)cache + index;
            entry->count = count;
            entry->src = src;
            entry->dst = base;
            entry->flag = 0;
            cached = 1;
        } else {
            cached = 0;
        }
        if (cached == 0) {
            struct SourceVertex *vertex = src;
            f32 *out = base;
            s32 i;
            for (i = count; i > 0; i--) {
                s16 h0, h1;
                f32 y, t1, t0, z, x, a, b;
                h0 = vertex->half0;
                h1 = vertex->half1;
                t0 = gSurfAngleTable[vertex->index0];
                t1 = gSurfAngleTable[vertex->index1];
                y = src->y;
                z = src->z;
                x = src->x;
                a = (f32)h0 * (1.0f / 255.0f);
                b = (f32)h1 * (1.0f / 255.0f);
                vertex = (struct SourceVertex *)((u8 *)vertex + 0x14);
                src = (struct SourceVertex *)((u8 *)src + 0x14);
                out[0] = x;
                out[1] = y + a * t0 + b * t1;
                out[2] = z;
                out += 3;
            }
        }
        GXSetArray(9, base, 0xC);
        GXSetArray(0xB, *(void **)((u8 *)object + 0x24), 2);
        GXSetArray(0xD, *(void **)((u8 *)object + 0x28), 4);
        GXCallDisplayList(*(void **)((u8 *)object + 0x30), *(u32 *)((u8 *)object + 0x2C));
    }
}
#pragma pop

#pragma pop

#pragma scheduling on
#pragma pop

#pragma push
#pragma scheduling 603
#pragma processor 750
/* Layout-22 drawer: cpuLightParams direction displacement (u8 weights, lbl_80564FF0
 * scale) plus two gSurfAngleTable displacements from the s16 vectors at +0x10..+0x1B. */
void drDrawSurfLayout22(void *surf) {
    extern s32 gxAllocDisplayListBuffer(s32);
    extern f32 cpuLightParams[];
    register void *object = surf;
    register u8 *src = *(u8 **)((u8 *)object + 0x20);
    register s32 count = *(s32 *)((u8 *)object + 0x1C);
    f32 *base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    register f32 *out;
    s32 i;
    f32 t0, t1;
    f32 d0[3], d1[3], r[3];

    if (base != 0) {
        out = base;
        for (i = 0; i < count; i++) {
            f32 wA = (1.0f / 255.0f) * (f32)src[0xE];
            f32 wB = (1.0f / 255.0f) * (f32)src[0xF];
            f32 *first = (f32 *)((u8 *)cpuLightParams + src[0xC] * 12);
            f32 *second = (f32 *)((u8 *)cpuLightParams + src[0xD] * 12);
            r[0] = *(f32 *)(src + 0) + first[0] * wA;
            r[1] = *(f32 *)(src + 4) + first[1] * wA;
            r[2] = *(f32 *)(src + 8) + first[2] * wA;
            r[0] += second[0] * wB;
            r[1] += second[1] * wB;
            r[2] += second[2] * wB;
            d0[2] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x14);
            d0[1] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x12);
            d0[0] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x10);
            t0 = gSurfAngleTable[src[0x1C]];
            t1 = gSurfAngleTable[src[0x1D]];
            r[0] += d0[0] * t0;
            r[1] += d0[1] * t0;
            r[2] += d0[2] * t0;
            d1[2] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x1A);
            d1[0] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x16);
            d1[1] = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x18);
            out[0] = r[0] + d1[0] * t1;
            out[1] = r[1] + d1[1] * t1;
            out[2] = r[2] + d1[2] * t1;
            src += 0x20;
            out += 3;
        }
        GXSetArray(9, base, 0xC);
        GXSetArray(0xB, *(void **)((u8 *)object + 0x24), 2);
        GXSetArray(0xD, *(void **)((u8 *)object + 0x28), 4);
        GXCallDisplayList(*(void **)((u8 *)object + 0x30), *(u32 *)((u8 *)object + 0x2C));
    }
}
#pragma push
#pragma processor 750
/* Layout-25 drawer: displace each 0x18-byte vertex along two cpuLightParams
 * directions, then add two y-only gSurfAngleTable displacements (s16 weights). */
void drDrawSurfLayout25(struct SurfDraw *surface) {
    extern f32 cpuLightParams[];
    register void *surfaceRaw = surface;
    register u8 *src = (u8 *)surface->positions;
    register s32 count = surface->vertexCount;
    f32 *base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 vertex;
    if (base == 0) {
        return;
    }
    {
        register f32 *out = base;
        for (vertex = 0; vertex < count; vertex++) {
            FifoVec3 pos;
            u8 dirAIndex, dirBIndex, weightA, weightB;
            f32 weight1, weight2;
            f32 *dirA, *dirB;
            f32 dispA, dispB;
            f32 scaleA, scaleB;
            weightA = src[0xE];
            weightB = src[0xF];
            dirAIndex = src[0xC];
            dirA = (f32 *)((u8 *)cpuLightParams + dirAIndex * 12);
            dirBIndex = src[0xD];
            dirB = (f32 *)((u8 *)cpuLightParams + dirBIndex * 12);
            weight1 = (1.0f / 255.0f) * (f32)weightA;
            weight2 = (1.0f / 255.0f) * (f32)weightB;
            pos.x = *(f32 *)(src + 0x0) + dirA[0] * weight1;
            pos.y = *(f32 *)(src + 0x4) + dirA[1] * weight1;
            pos.z = *(f32 *)(src + 0x8) + dirA[2] * weight1;
            scaleA = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x10);
            scaleB = (1.0f / 255.0f) * (f32)*(s16 *)(src + 0x12);
            pos.x += dirB[0] * weight2;
            pos.y += dirB[1] * weight2;
            pos.z += dirB[2] * weight2;
            dispA = scaleA * gSurfAngleTable[src[0x14]];
            dispB = scaleB * gSurfAngleTable[src[0x15]];
            out[0] = pos.x;
            out[1] = pos.y + dispA + dispB;
            out[2] = pos.z;
            src += 0x18;
            out += 3;
        }
    }
    GXSetArray(GX_VA_POS, base, 12);
    GXSetArray(0xB, surface->normals, 2);
    GXSetArray(0xD, surface->colors, 4);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma pop
/* Layout-27 drawer: displace each 0x18-byte vertex along lbl_804C56F0 by the float
 * scale at +0xC, queue the transform in lbl_804D6C44 (or inline it when full), plus
 * two y-only angle-table displacements from the s16 halves at +0x10/+0x12. */
void drDrawSurfLayout27(void *surf) {
    register void *object = surf;
    register u8 *src = (u8 *)((struct SurfDraw *)object)->positions;
    register s32 count = ((struct SurfDraw *)object)->vertexCount;
    f32 *base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 index;
    s32 cached;
    s32 i;

    if (base != 0) {
        register struct SurfXformQueue *cache = (struct SurfXformQueue *)lbl_804D6C44;
        index = cache->queued;
        if (index < 0x400) {
            cache->queued = index + 1;
            cache->entry[index].count = count;
            cache->entry[index].src = src;
            cache->entry[index].dst = base;
            cache->entry[index].flag = 0;
            cached = 1;
        } else {
            cached = 0;
        }

        if (cached == 0) {
            register f32 *out = base;
            for (i = count; i > 0; i--) {
                FifoVec3 pos;
                f32 scale;
                f32 dispA, dispB;
                s16 half0 = *(s16 *)(src + 0x10);
                s16 half1 = *(s16 *)(src + 0x12);
                u8 index0 = src[0x14];
                u8 index1 = src[0x15];
                scale = *(f32 *)(src + 0xC);
                pos.y = *(f32 *)(src + 0x4) + lbl_804C56F0[1] * scale;
                pos.x = *(f32 *)(src + 0x0) + lbl_804C56F0[0] * scale;
                pos.z = *(f32 *)(src + 0x8) + lbl_804C56F0[2] * scale;
                dispA = ((1.0f / 255.0f) * (f32)half0) * gSurfAngleTable[index0];
                dispB = ((1.0f / 255.0f) * (f32)half1) * gSurfAngleTable[index1];
                out[0] = pos.x;
                out[1] = pos.y + dispA + dispB;
                out[2] = pos.z;
                src += 0x18;
                out += 3;
            }
        }

        GXSetArray(GX_VA_POS, base, 0xC);
        GXSetArray(GX_VA_CLR0, ((struct SurfDraw *)object)->normals, 2);
        GXSetArray(GX_VA_TEX0, ((struct SurfDraw *)object)->colors, 4);
        GXCallDisplayList(((struct SurfDraw *)object)->displayList,
                          ((struct SurfDraw *)object)->listSize);
    }
}
#pragma push
#pragma processor 750
/* Layout-15 drawer: skinned positions — each 0x10-byte source carries two bone-matrix
 * indices (+0xC/+0xD, >>2 selects a 0x30-byte matrix in gBoneMatrixTable) and u8
 * weights; blend the two matrix transforms into a fresh position array. */
void drDrawSurfLayout15(struct SurfDraw *surface) {
    extern f32 gBoneMatrixTable[];
    register u8 *src;
    struct SurfDraw *surf;
    register s32 count;
    f32 *dst;
    surf = surface;
    count = surf->vertexCount;
    src = (u8 *)surf->positions;
    dst = (f32 *)gxAllocDisplayListBuffer(count * 12);
    if (dst != 0) {
        u8 *posPtr = src;
        f32 *out = dst;
        s32 i;
        for (i = 0; i < count; i++) {
            FifoVec3 v2;
            FifoVec3 v1;
            f32 w2, w1;
            f32 *m1;
            f32 *m2;
            FifoVec3 *pos = (FifoVec3 *)src;
            w1 = (1.0f / 255.0f) * (f32)src[0xE];
            w2 = (1.0f / 255.0f) * (f32)src[0xF];
            m1 = (f32 *)((u8 *)gBoneMatrixTable + (((s32)src[0xC] >> 2) * 0x30));
            m2 = (f32 *)((u8 *)gBoneMatrixTable + (((s32)src[0xD] >> 2) * 0x30));

            if ((u8 *)&v1 == posPtr) {
                f32 m3, x, m0, y, m4, m1v, z, m6, m7, m2v, m5, m8;
                m3 = m1[3];
                y = pos->y;
                m4 = m1[4];
                m5 = m1[5];
                m0 = m1[0];
                x = pos->x;
                m1v = m1[1];
                m2v = m1[2];
                m6 = m1[6];
                z = pos->z;
                m7 = m1[7];
                m8 = m1[8];
                v1.x = (z * m6) + ((x * m0) + (y * m3));
                v1.y = (z * m7) + ((x * m1v) + (y * m4));
                v1.z = (z * m8) + ((x * m2v) + (y * m5));
            } else {
                f32 m0, m3, m6, m1v, m4, m7, m2v, m5, m8;
                m3 = m1[3]; m0 = m1[0]; m6 = m1[6];
                m4 = m1[4]; m1v = m1[1]; m7 = m1[7];
                m5 = m1[5]; m2v = m1[2]; m8 = m1[8];
                v1.x = (pos->z * m6) + ((pos->x * m0) + (pos->y * m3));
                { f32 y = pos->y, x = pos->x, z = pos->z; v1.y = (z * m7) + ((x * m1v) + (y * m4)); }
                { f32 y = pos->y, x = pos->x, z = pos->z; v1.z = (z * m8) + ((x * m2v) + (y * m5)); }
            }
            v1.x += m1[9];
            v1.y += m1[10];
            v1.z += m1[11];

            if ((u8 *)&v2 == posPtr) {
                f32 m3, x, m0, y, m4, m1v, z, m6, m7, m2v, m5, m8;
                m3 = m2[3];
                y = pos->y;
                m4 = m2[4];
                m5 = m2[5];
                m0 = m2[0];
                x = pos->x;
                m1v = m2[1];
                m2v = m2[2];
                m6 = m2[6];
                z = pos->z;
                m7 = m2[7];
                m8 = m2[8];
                v2.x = (z * m6) + ((x * m0) + (y * m3));
                v2.y = (z * m7) + ((x * m1v) + (y * m4));
                v2.z = (z * m8) + ((x * m2v) + (y * m5));
            } else {
                f32 m0, m3, m6, m1v, m4, m7, m2v, m5, m8;
                m3 = m2[3]; m0 = m2[0]; m6 = m2[6];
                m4 = m2[4]; m1v = m2[1]; m7 = m2[7];
                m5 = m2[5]; m2v = m2[2]; m8 = m2[8];
                v2.x = (pos->z * m6) + ((pos->x * m0) + (pos->y * m3));
                { f32 y = pos->y, x = pos->x, z = pos->z; v2.y = (z * m7) + ((x * m1v) + (y * m4)); }
                { f32 y = pos->y, x = pos->x, z = pos->z; v2.z = (z * m8) + ((x * m2v) + (y * m5)); }
            }
            v2.x += m2[9];
            v2.y += m2[10];
            v2.z += m2[11];

            src += 0x10;
            posPtr += 0x10;
            out[0] = v1.x * w1;
            out[1] = v1.y * w1;
            out[2] = v1.z * w1;
            out[0] += v2.x * w2;
            out[1] += v2.y * w2;
            out[2] += v2.z * w2;
            out += 3;
        }
        GXSetArray(9, dst, 12);
        GXSetArray(10, surf->normals, 3);
        GXSetArray(13, surf->colors, 4);
        GXCallDisplayList(surf->displayList, surf->listSize);
    }
}
/* Static draw of a surface with 16-byte position records and 3-byte s8 normals but no color array: bind both arrays and run the surface's prebuilt display list. Unlike drDrawSurfPosNormalsMorph, which y-morphs positions into a scratch buffer when getBoneHandleAllocStatus() reports the bone-handle status byte clear, this draws the raw stored positions. */ void drDrawSurfPosNormals(struct SurfDraw *surface) {
    /* Static draw of a surface laid out as 16-byte position records (three
     * floats plus four y-morph bytes GX ignores) followed by 3-byte s8 normals,
     * with no color array: bind the arrays and run the surface's prebuilt
     * display list.  drDrawSurfPosNormalsMorph is the variant used when getBoneHandleAllocStatus() reports
     * the bone-handle allocator's status byte clear, y-morphing the positions
     * into a scratch buffer first; this one draws the raw stored positions. */
    GXSetArray(GX_VA_POS, surface->positions, 0x10);
    GXSetArray(GX_VA_NRM, surface->normals, 3);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma pop

extern s32 gxAllocDisplayListBuffer(s32);
extern f32 cpuLightParams[];
extern f32 lbl_80564FF0;
extern f64 lbl_80564FF8;
#pragma scheduling invalid_target
#pragma dont_inline on
void drDrawSurfPosNormalsMorph(struct SurfDraw *surface) {
    /* Static draw of a layout 6/8 surface whose 16-byte position records end in
     * two morph pairs (direction index + weight byte): add each record's stored
     * position plus dirA*weightA + dirB*weightB from the global direction table
     * into a scratch buffer, bind it as GX_VA_POS with the 3-byte s8 normals and
     * run the surface's display list.  Falls back to the raw drDrawSurfPosNormals
     * draw when the display-list buffer cannot be allocated. */
    register void *object = surface;
    register u8 *src = (u8 *)surface->positions;
    register s32 count = surface->vertexCount;
    f32 *base = (f32 *)gxAllocDisplayListBuffer(count * 12);
    s32 i;
    if (base == 0) {
        drDrawSurfPosNormals(object);
        return;
    }
    {
        register f32 *out = base;
        for (i = 0; i < count; i++) {
            u8 weightA, dirAIndex, dirBIndex, weightB;
            f32 weight2, weight1;
            f32 *dirA, *dirB;
            weightA = src[0xE];
            dirAIndex = src[0xC];
            dirA = (f32 *)((u8 *)cpuLightParams + dirAIndex * 12);
            dirBIndex = src[0xD];
            weightB = src[0xF];
            dirB = (f32 *)((u8 *)cpuLightParams + dirBIndex * 12);
            weight1 = (1.0f / 255.0f) * (f32)weightA;
            weight2 = (1.0f / 255.0f) * (f32)weightB;
            out[0] = *(f32 *)((u8 *)src + 0x0) + dirA[0] * weight1;
            out[1] = *(f32 *)((u8 *)src + 0x4) + dirA[1] * weight1;
            out[2] = *(f32 *)((u8 *)src + 0x8) + dirA[2] * weight1;
            src += 0x10;
            out[0] += dirB[0] * weight2;
            out[1] += dirB[1] * weight2;
            out[2] += dirB[2] * weight2;
            out += 3;
        }
    }
    GXSetArray(GX_VA_POS, base, 12);
    GXSetArray(GX_VA_NRM, surface->normals, 3);
    GXCallDisplayList(surface->displayList, surface->listSize);
}
#pragma dont_inline reset
#pragma scheduling on

extern f32 *gxGetDefaultLightDirection(void);
extern f32 PSVECDotProduct(const f32 *, const f32 *);
extern void GXSetCullMode(u32);
extern void GXSetBlendMode(u32,u32,u32,u32);
extern f32 gViewMtx[9];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drDrawSurfLightExtrude(struct SurfDraw *surface)
{
  /* Light-extruded surface: transform the default light direction by the view matrix, then rebuild each
     vertex into a fresh 12-byte position buffer — offset along that direction by gExtrudeScale when its
     normal faces away from the light (dot product < 0), unchanged otherwise — and run the surface's
     display list once per cull/blend pass. */
  f32 *dst; f32 *src; f32 *normals; s32 count; f32 lightY; f32 *buf; s32 i; f32 *light; f32 dir[3]; f32 *view; f32 threshold; s32 cullMode;
  count = surface->vertexCount;
  src = (f32 *) surface->positions;
  normals = (f32 *) surface->normals;
  buf = (f32 *) gxAllocDisplayListBuffer(count * 12);
  if (buf)
  {
    light = gxGetDefaultLightDirection();
    view = gViewMtx;
    if (dir == light) /* never true (stack array vs callee pointer); kept for codegen parity */
    {
      f32 v0, v1, v2;
      f32 m0, m1, m2, m3, m4, m5, m6, m7, m8;
      f32 r0, r1, r2;
      m1 = view[1]; m4 = view[4]; m7 = view[7];
      m0 = view[0]; m3 = view[3]; m6 = view[6];
      m2 = view[2]; m5 = view[5]; m8 = view[8];
      v0 = light[0]; v1 = light[1]; v2 = light[2];
      r0 = (v2 * m2) + ((v0 * m0) + (v1 * m1));
      r1 = (v2 * m5) + ((v0 * m3) + (v1 * m4));
      r2 = (v2 * m8) + ((v0 * m6) + (v1 * m7));
      dir[0] = r0;
      dir[1] = r1;
      dir[2] = r2;
    }
    else
    {
      f32 m0, m1, m2, m3, m4, m5, m6, m7, m8;
      m1 = view[1]; m0 = view[0]; m2 = view[2]; m4 = view[4]; m3 = view[3]; m5 = view[5]; m7 = view[7]; m6 = view[6]; m8 = view[8];
      dir[0] = (light[2] * m2) + ((light[0] * m0) + (light[1] * m1));
      lightY = light[1];
      dir[1] = (light[2] * m5) + ((light[0] * m3) + (lightY * m4));
      lightY = light[1];
      dir[2] = (light[2] * m8) + ((light[0] * m6) + (lightY * m7));
    }
    threshold = lbl_80565008; /* 0.0f */
    dst = buf;
    for (i = 0; i < count; i++)
    {
      if (PSVECDotProduct(normals, dir) < threshold)
      {
        f32 scale = gExtrudeScale;
        dst[0] = src[0] + (dir[0] * scale);
        dst[1] = src[1] + (dir[1] * scale);
        dst[2] = src[2] + (dir[2] * scale);
      }
      else { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }
      normals += 3; src += 3; dst += 3;
    }
    GXSetArray(GX_VA_POS, buf, 12);
    cullMode = 1; if (s_cullModeSwap) cullMode = 2;
    GXSetCullMode(cullMode);
    GXSetBlendMode(1, 1, 1, 5);
    GXCallDisplayList(surface->displayList, surface->listSize);
    cullMode = 2; if (s_cullModeSwap) cullMode = 1;
    GXSetCullMode(cullMode);
    GXSetBlendMode(3, 1, 1, 5);
    GXCallDisplayList(surface->displayList, surface->listSize);
  }
}
#pragma pop
void drDrawSurfLayout20(struct SurfDraw *surface) {
    /* Draw a layout-20 surface: bind its 12-byte position, 2-byte color0 and 4-byte
     * tex0 vertex arrays, load two rotation matrices built from rot0/rot1 as immediate
     * position matrices 3 and 6, run the prebuilt display list, then flag that a surface
     * matrix is active. */
    register struct SurfDraw *data = surface;
    register void *array = data->positions;
    f32 matrix[3][4];

    GXSetArray(GX_VA_POS, array, 0xC);
    GXSetArray(GX_VA_CLR0, data->normals, 2);
    GXSetArray(GX_VA_TEX0, data->colors, 4);

    PSMTXRotTrig(lbl_804C5650, matrix, data->rot0, lbl_80565008, lbl_80565008);
    GXLoadPosMtxImm(matrix, 3);
    PSMTXRotTrig(lbl_804C5650, matrix, data->rot1, lbl_80565008, lbl_80565008);
    GXLoadPosMtxImm(matrix, 6);

    GXCallDisplayList(data->displayList, data->listSize);
    sSurfaceMtxActive = 1;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Layout-23 drawer: per-vertex alpha fade — scale each color's alpha by 1 minus the
 * squared distance to the light position (lbl_804C56C0 vs gViewMtx, cpuLightParams[5]
 * falloff), clamped to 0..0xFF, and offset the UVs by cpuLightParams[3]/[4]. */
void drDrawSurfLayout23(void *surf)
{
  s32 count = *((s32 *) (((char *) surf) + 0x1C));
  u32 *colors = (u32 *) gxAllocDisplayListBuffer(count * 4);
  f32 *uvs = (0, (f32 *) gxAllocDisplayListBuffer(count * 8));
  volatile unsigned int pad;
  f32 temp;
  f32 temp3;
  if ((colors != 0) && (uvs != 0))
  {
    f32 *pos = *((f32 **) (((char *) surf) + 0x20));
    u32 *srcColor = *((u32 **) (((char *) surf) + 0x24));
    f32 scale = cpuLightParams[5];
    f32 d0 = lbl_804C56C0[9] - gViewMtx[9];
    f32 d1 = ((0, lbl_804C56C0[10])) - gViewMtx[10];
    u32 *outC = colors;
    f32 *srcUv = *((f32 **) (((char *) surf) + 0x28));
    f32 d2 = lbl_804C56C0[11] - gViewMtx[11];
    f32 vec[5];
    f64 uRaw = cpuLightParams[3];
    f64 vRaw = cpuLightParams[4];
    f32 offU = (f32) uRaw;
    f32 offV = (f32) vRaw;
    f32 *outUv = uvs;
    f32 one = 1.0f;
    s32 i;
    temp = (f32) uRaw;
    vec[0] = temp;
    vec[1] = (f32) vRaw;
    vec[2] = ((d1 * gViewMtx[1]) + (gViewMtx[0] * ((0, d0)))) + (d2 * gViewMtx[2]);
    vec[3] = ((d0 * gViewMtx[3]) + (d1 * gViewMtx[4])) + (d2 * gViewMtx[5]);
    temp3 = (d0 * gViewMtx[6]) + (d1 * gViewMtx[7]);
    vec[4] = temp3 + (d2 * gViewMtx[8]);
    for (i = 0; i < count; i++)
    {
      f32 factor = one - (PSVECSquareDistance(pos, &vec[2]) * scale);
      u32 c = *srcColor;
      s32 a;
      f32 temp2;
      temp2 = ((f32) ((u8) c)) * factor;
      if (((s32) temp2) > 0)
      {
        if (d2)
        {
          a = (s32) (((f32) ((u8) c)) * factor);
        }
        else
        {
          a = (s32) (((f32) ((u8) c)) * factor);
        }
      }
      else
      {
        a = 0;
      }
      a = (a < 0xFF) ? a : 0xFF;
      *outC = (c & ~0xFF) | (a & 0xFF);
      srcColor++;
      outC++;
      pos += 3;
      outUv[0] = srcUv[0] + offU;
      outUv[1] = srcUv[1] + offV;
      srcUv += 2;
      outUv += 2;
    }

    GXSetArray(9, *((void **) (((char *) surf) + 0x20)), 0xC);
    GXSetArray(0xB, colors, 4);
    GXSetArray(0xD, uvs, 8);
    GXCallDisplayList(*((void **) (((char *) surf) + 0x30)), *((u32 *) (((char *) surf) + 0x2C)));
  }
}
#pragma pop

/* Build and set the GX vertex descriptor list for an indexed display list from
 * the surface attribute flags: PNMTXIDX is direct, POS/NRM/CLR0/TEX0/TEX1 are
 * INDEX8 or INDEX16 per flag, terminated by GX_VA_NULL. */
/* Build and install the GX vertex descriptor list for an indexed display list from the surface attribute flags. */ void drSetVtxDescFromFlags(u32 surfaceFlags) {
    int vtxDescList[54];
    int *desc;
    memset(vtxDescList, 0, 0xD8);
    desc = vtxDescList;
    if (surfaceFlags & 1) { desc[0] = GX_VA_PNMTXIDX; desc[1] = GX_DIRECT; desc += 2; }
    if (surfaceFlags & 2) { desc[0] = GX_VA_POS; desc[1] = GX_INDEX8; desc += 2; }
    else if (surfaceFlags & 4) { desc[0] = GX_VA_POS; desc[1] = GX_INDEX16; desc += 2; }
    if (surfaceFlags & 8) { desc[0] = GX_VA_NRM; desc[1] = GX_INDEX8; desc += 2; }
    else if (surfaceFlags & 0x10) { desc[0] = GX_VA_NRM; desc[1] = GX_INDEX16; desc += 2; }
    if (surfaceFlags & 0x20) { desc[0] = GX_VA_CLR0; desc[1] = GX_INDEX8; desc += 2; }
    else if (surfaceFlags & 0x40) { desc[0] = GX_VA_CLR0; desc[1] = GX_INDEX16; desc += 2; }
    if (surfaceFlags & 0x80) { desc[0] = GX_VA_TEX0; desc[1] = GX_INDEX8; desc += 2; }
    else if (surfaceFlags & 0x100) { desc[0] = GX_VA_TEX0; desc[1] = GX_INDEX16; desc += 2; }
    if (surfaceFlags & 0x200) { desc[0] = GX_VA_TEX1; desc[1] = GX_INDEX8; desc += 2; }
    else if (surfaceFlags & 0x400) { desc[0] = GX_VA_TEX1; desc[1] = GX_INDEX16; desc += 2; }
    desc[0] = GX_VA_NULL; desc[1] = GX_NONE;
    GXClearVtxDesc();
    GXSetVtxDescv(vtxDescList);
}

#pragma dont_inline on
/* Replay a surface's vertex-format display list when its normalized format word
 * (+0xC with bit 18 cleared) differs from the cached gCachedVertexFormat; record the
 * new format/mode. Called before every layout dispatch and from drUpdateDisplayList. */
void drDrawSurfVertexFormat(const void *surf) {
    u32 normalized = *(const u32 *)((const u8 *)surf + 0xC) & 0xFFCFFFFF;
    if (normalized != gCachedVertexFormat) {
        GXCallDisplayList(*(void * const *)((const u8 *)surf + 0x10), (u32)*(const u8 *)((const u8 *)surf + 0xB) << 5);
        gCachedVertexFormat = normalized;
        gCachedVertexMode = *(const u8 *)((const u8 *)surf + 9);
    }
}

#pragma push
#pragma dont_inline on
#pragma push
#pragma opt_lifetimes off
/* Dispatch a surface to the drawer for its vertex layout byte (+8, numbered from 10); unsupported layouts raise a panic. */ /* Dispatches surface drawing to the routine for the descriptor's vertex layout byte (+8, numbered from 10), warning on unsupported layouts. */ void drDrawSurfByLayout(void *surf) {
    /* Dispatch display-list surface drawing by the surface descriptor's vertex format
       (byte at +8, numbered from 10); some formats fall back to conventional handling. */
    register void *surface = surf;
    register int layout;
    ((void (*)(const void *))drDrawSurfVertexFormat)(surface);
    layout = (int)((u8 *)surface)[8];
    switch (layout - 10) {
    case 0: drDrawSurfLayout10(surface); break;
    case 4: if (getBoneHandleAllocStatus()) drDrawSurfLayout14(surface); else drDrawSurfLayout14Skinned(surface); break;
    case 9: drDrawSurfLayout19(surface); break;
    case 16: drDrawSurfLayout26(surface); break;
    case 17: drDrawSurfLayout27(surface); break;
    case 5: drDrawSurfLayout15(surface); break;
    case 1: drDrawSurfLayout11(surface); break;
    case 18: drDrawSurfLayout28(surface); break;
    case 2: drDrawSurfLayout12(surface); break;
    case 3: drDrawSurfLayout13(surface); break;
    case 6:
    case 8: if (getBoneHandleAllocStatus()) drDrawSurfPosNormals(surface); else drDrawSurfPosNormalsMorph(surface); break;
    case 7: drDrawSurfLightExtrude(surface); break;
    case 10: drDrawSurfLayout20(surface); break;
    case 11: drDrawSurfLayout21(surface); break;
    case 14: drDrawSurfLayout24(surface); break;
    case 12: drDrawSurfLayout22(surface); break;
    case 15: drDrawSurfLayout25(surface); break;
    case 13: drDrawSurfLayout23(surface); break;
    case 19: Abend_Panic(lbl_8034C2F8); break;
    case 20: drDrawSurfLayout30(surface); break;
    default: Abend_Panic(lbl_8034C334, layout); break;
    }
}
#pragma pop
extern void drSetPassAlphaZState(int);
/* Draw a CPU-lit surface: set transparent draw state, rebuild its vertex format, switch to opaque state, then submit its prebuilt display list. */
/* Draw a surface lit by the CPU-side light tables: first rebuild its vertex arrays with the transparent pass state, then flip to the opaque pass state and replay the display list built from those arrays. */ void drDrawSurfCpuLit(struct SurfDraw *surface) {
    drSetPassAlphaZState(0);
    drDrawSurfByLayout(surface);
    drSetPassAlphaZState(1);
    GXCallDisplayList(surface->displayList, surface->listSize);
}

#pragma pop

/* Apply a surf packet's render state to the pending GX render request, then flush it.
 * Packet byte 8 selects the TEV pipeline class (0x10 = two-stage tex, 0x12 = simple
 * TEV, anything else = classic surf state); byte 0xA then carries the classic class
 * select in bits 0-1, a "new TEV colour 2" bit (bit 2), hardware lighting (bit 3) and
 * detail texture (bit 4), and byte 0x14 is the packed TEV colour 2 value to upload. */
void drApplySurfStateCommand(void *packet) {
    #define pktPipelineClass cmd[8]
    #define pktStateFlags    cmd[0xA]
    #define pktTevColor2     (*(u32 *)(cmd + 0x14))
    extern u8 gRenderRequest[16];
    extern s32 gGxDirtyStateMask;
    extern volatile u8 gLightingEnabled;
    extern u32 gTevColor2;
    extern u8 gUseReflectionTevPipeline;
    extern void gxPrepareFrame(void);
    extern void gxApplyRenderRequest(void);
    u8 *cmd = (u8 *)packet;
    u8 stateFlags;
    u8 detailTexMode;

    /* Render request layout: +4 = pipeline class, +9 = detail-texture mode. */
    gLightingEnabled = (pktStateFlags >> 3) & 1;
    detailTexMode = (pktStateFlags >> 4) & 1;
    *(volatile s32 *)(gRenderRequest + 4) = 6;
    gRenderRequest[9] = detailTexMode;

    switch (pktPipelineClass) {
    case 0x10:
        *(s32 *)(gRenderRequest + 4) = 2;
        break;
    case 0x12:
        *(s32 *)(gRenderRequest + 4) = 1;
        break;
    default:
        stateFlags = pktStateFlags;
        if (stateFlags & 1) {
            *(s32 *)(gRenderRequest + 4) = 3;          /* default (bump) TEV pipeline */
        } else if (stateFlags & 2) {
            if (gUseReflectionTevPipeline != 0)
                *(s32 *)(gRenderRequest + 4) = 5;      /* reflection / env-map pipeline */
            else
                *(s32 *)(gRenderRequest + 4) = 4;      /* scene-lit pipeline */
        } else {
            *(s32 *)(gRenderRequest + 4) = 0;          /* plain textured pipeline */
        }
        break;
    }

    if (pktStateFlags & 4) {
        if (gTevColor2 != pktTevColor2)
            gGxDirtyStateMask |= 0x20;                 /* TEV colour 2 needs re-upload */
        gTevColor2 = pktTevColor2;
    }

    gxPrepareFrame();
    gxApplyRenderRequest();

    #undef pktPipelineClass
    #undef pktStateFlags
    #undef pktTevColor2
}

#pragma scheduling on
/* Return the surface pointer when its type word is the known 'NDL2' surface-format magic (0x4E444C32), or 0 otherwise; callers use it as a known-format predicate. */
s32 drIsKnownSurfFormat(void *surface) {
    if ((u32)(*(u32 *)surface + 0xB1BC0000) != 0x4C32U) {
        return 0;
    }
    return (s32)surface;
}

#pragma scheduling on
/* Look up (or build) the cached vertex-format display list for this surface:
 * the cache is keyed by the descriptor's format byte and flag word.  A hit
 * returns the stored list offset and size; a miss records a new GX display
 * list into the shared buffer and appends it to the cache. */
void drGetVertexFormatDisplayList(void *__restrict surface, s32 *outOffset, s32 *outSize) {
    extern s32 gVertexFormatCount;
    extern s32 gVertexFormatDlStart;
    extern s32 gVertexFormatDlEnd;
    extern void GXBeginDisplayList(void *, u32);
    extern u32 GXEndDisplayList(void);
    extern void drSetVtxDescFromFlags(u32);
    register u8 *desc = (u8 *)surface;
    register CacheEntry *scan = (CacheEntry *)gVertexFormatCache;
    register u8 key = desc[9];
    register u32 id = *(u32 *)(desc + 0xC);
    s32 count = gVertexFormatCount;
    s32 i;
    CacheEntry *write;
    s32 size;

    /* Cache key is the surface descriptor's format byte (key) and flag word (id). */
    for (i = 0; i < count; i++, scan++) {
        if (scan->id == id && scan->key == key) {
            *outOffset = scan->start;
            *outSize = scan->size;
            return;
        }
    }

    count = gVertexFormatCount;
    write = (CacheEntry *)gVertexFormatCache + count;
    write->id = id;
    gVertexFormatCount = count + 1;
    write->key = key;
    GXBeginDisplayList((void *)gVertexFormatDlEnd, gVertexFormatDlStart + 0x4000 - gVertexFormatDlEnd);
    drSetVtxDescFromFlags(id);
    size = GXEndDisplayList();
    write->start = gVertexFormatDlEnd;
    write->size = size;
    gVertexFormatDlEnd += size;
    *outOffset = write->start;
    *outSize = write->size;
}
#pragma push
#pragma use_lmw_stmw off
/* Byte-swap the surface record's 16-bit header fields in place (+0x0C..+0x13,
 * +0x18..+0x1B, +0x1C..+0x1F and the three array pointers), relocate those pointers
 * by modelBase, and (re)build the record's vertex-format display list (+0x0B = size/0x20). */
void drPrepareSurfRecord(void *surf, s32 modelBase)
{
    extern void drGetVertexFormatDisplayList(void *, s32 *, s32 *);
    extern void drRelocateSurfacePtr(s32 *, s32);
    u8 *p = (u8 *)surf;
    u8 *p20 = p + 0x20;
    u32 sp8;
    u8 t_1;
    u8 t_3;
    u8 t_5;
    u8 t_7;
    u8 t_9;
    u8 t_11;
    u8 t_13;
    u8 t_2;
    u8 t_4;
    u8 t_6;
    u8 t_8;
    u8 t_10;
    u8 t_12;
    u8 t_14;

    t_1 = p[0x1C]; p[0x1C] = p[0x1F]; p[0x1F] = t_1;
    t_2 = p[0x1D]; p[0x1D] = p[0x1E]; p[0x1E] = t_2;
    t_3 = p20[0]; p20[0] = p20[3]; p20[3] = t_3;
    t_4 = p20[1]; p20[1] = p20[2]; p20[2] = t_4;
    t_5 = p[0x24]; p[0x24] = p[0x27]; p[0x27] = t_5;
    t_6 = p[0x25]; p[0x25] = p[0x26]; p[0x26] = t_6;
    t_7 = p[0x28]; p[0x28] = p[0x2B]; p[0x2B] = t_7;
    t_8 = p[0x29]; p[0x29] = p[0x2A]; p[0x2A] = t_8;
    t_9 = p[0x18]; p[0x18] = p[0x1B]; p[0x1B] = t_9;
    t_10 = p[0x19]; p[0x19] = p[0x1A]; p[0x1A] = t_10;
    t_11 = p[0x0C]; p[0x0C] = p[0x0F]; p[0x0F] = t_11;
    t_12 = p[0x0D]; p[0x0D] = p[0x0E]; p[0x0E] = t_12;
    t_13 = p[0x10]; p[0x10] = p[0x13]; p[0x13] = t_13;
    t_14 = p[0x11]; p[0x11] = p[0x12]; p[0x12] = t_14;

    drRelocateSurfacePtr((s32 *)p20, modelBase);
    drRelocateSurfacePtr((s32 *)(p + 0x24), modelBase);
    drRelocateSurfacePtr((s32 *)(p + 0x28), modelBase);
    drGetVertexFormatDisplayList(surf, (s32 *)(p + 0x10), (s32 *)(&sp8));
    *(u32 *)((u8 *)&sp8) >>= 5;
    p[0x0B] = (u8)sp8;
}
#pragma pop
/* Relocate a stored surface-table pointer by adding delta, leaving a zero (null) field untouched. */ void drRelocateSurfacePtr(s32 *value, s32 delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* For layout-0x1A surface records: byte-swap the 32-bit count at +0x34 in place
 * (so it reads correctly as the loop bound), then reverse the bytes of every
 * 32-bit element in the array at +0x38. */
void drSwapSurfaceExt1A(void *surf) {
    unsigned char *bytes = (unsigned char *)surf;
    unsigned char firstByte = bytes[0x34];
    unsigned char *entry = bytes + 0x38;
    unsigned char secondByte = bytes[0x35];
    int i;
    unsigned char otherByte;

    bytes[0x34] = bytes[0x37];
    bytes[0x37] = firstByte;
    bytes[0x35] = bytes[0x36];
    bytes[0x36] = secondByte;
    for (i = 0; i < *(int *)(bytes + 0x34); i++) {
        firstByte = entry[0];
        otherByte = entry[3];
        entry[0] = otherByte;
        entry[3] = firstByte;
        firstByte = entry[1];
        otherByte = entry[2];
        entry[1] = otherByte;
        entry[2] = firstByte;
        entry += 4;
    }
}

extern const char lbl_8034C3B4[];
extern f32 lbl_80565010;
extern f32 lbl_80565014;
/* Convert a loaded surface record to the runtime layout: drPrepareSurfRecord byte-swaps
 * the header, then the +0x2C..+0x33 words are swapped and the +0x30 pointer relocated;
 * type-0x13/0x19 records with 0x4C/0x4D weight entries are upgraded to type-0x1A/0x1B
 * with the weight byte scaled to a signed float (10.0/255 per gSurfAngleTable unit). */
void drConvertSurfData(s32 surfRaw, s32 modelBase) {
    f32 __repair_pin_0;
    f32 __repair_pin_1;
    struct {
        u8 pad0[8];
        s8 type;
        u8 pad9[0x13];
        s32 count;
        u8 *entries;
        u8 pad24[8];
        u8 b2c[4];
        u8 b30[4];
    } *surf = (void *)surfRaw;
    volatile u8 *bytes = (volatile u8 *)surfRaw;
    u8 a, b, c, d, e, f, g, h;
    s32 i;
    u8 *entries;
    extern void drPrepareSurfRecord(void *, s32);
    drPrepareSurfRecord((void *)surfRaw, modelBase);
    a = bytes[0x2C]; b = bytes[0x2F]; c = bytes[0x2D]; d = bytes[0x2E];
    e = bytes[0x30]; f = bytes[0x33]; g = bytes[0x31]; h = bytes[0x32];
    bytes[0x2C] = b; bytes[0x2F] = a; bytes[0x2D] = d; bytes[0x2E] = c;
    bytes[0x30] = f; bytes[0x33] = e; bytes[0x31] = h; bytes[0x32] = g;
    ((void (*)(s32 *, s32, u8, u8, u8, u8, u8, u8))drRelocateSurfacePtr)((s32 *)(surfRaw + 0x30), modelBase, f, d, b, a, e, c);
    if ((s8)surf->type == 0x1A) drSwapSurfaceExt1A((void *)surf);
    if (surf->type == 0x13) {
        entries = surf->entries;
        for (i = 0; i < surf->count; i++) {
            if ((entries[0xC] != 0x4C && entries[0xC] != 0x4D) || entries[0xD] != 0) goto done;
            entries += 0x10;
        }
        Abend_Panic(lbl_8034C3B4);
        surf->type = 0x1A;
        entries = surf->entries;
        for (i = 0; i < surf->count; ++i) {
            f32 value = (__repair_pin_0 = 10.0f) * (f32)entries[0xE] / (__repair_pin_1 = 255.0f);
            if (entries[0xC] == 0x4C) *(f32 *)(entries + 0xC) = value;
            else *(f32 *)(entries + 0xC) = -value;
            entries += 0x10;
        }
    }
    if (surf->type == 0x19) {
        entries = surf->entries;
        for (i = 0; i < surf->count; i++) {
            if ((entries[0xC] != 0x4C && entries[0xC] != 0x4D) || entries[0xD] != 0) goto done;
            entries += 0x18;
        }
        surf->type = 0x1B;
        entries = surf->entries;
        for (i = 0; i < surf->count; ++i) {
            f32 value = (__repair_pin_0 = 10.0f) * (f32)entries[0xE] / (__repair_pin_1 = 255.0f);
            if (entries[0xC] == 0x4C) *(f32 *)(entries + 0xC) = value;
            else *(f32 *)(entries + 0xC) = -value;
            entries += 0x18;
        }
    }
done: ;
}

#pragma push
#pragma small_data off
/* Allocate the 0x4000-byte vertex-format display-list buffer and reset the vertex-format state. */
void drVertexFormatCacheInit(void) {
    void *displayListBuffer;

    /* Reset the cache, then allocate the 0x4000-byte recording buffer.  Both
     * the start and the next-free pointer begin at the buffer's base; the
     * buffer is invalidated for the GPU and the cached format is cleared. */
    gVertexFormatCount = 0;
    setHeapPendingSize(0x20);
    displayListBuffer = operatorNewArray(0x4000, sVertexFormatDlBufTag);
    gVertexFormatDlStart = (s32)displayListBuffer;
    gVertexFormatDlEnd = (s32)displayListBuffer;
    DCInvalidateRange(displayListBuffer, 0x4000);
    drInvalidateVertexFormatCache();
}
extern u32 gCachedVertexFormat;
extern u8 gCachedVertexMode;
extern s32 gTotalYmorphVerts;
extern const char sVertexFormatDlLogMsg[];
extern const char sTotalYmorphVertsLogMsg[];
extern void Abend_Log(const char *, ...);
extern void freeNewArrayBlock(s32);
#pragma scheduling invalid_target
/* Shut down the vertex-format display-list cache: log the recording-buffer usage and
   cached-format count, free the buffer, clear the cache state and report total ymorph verts. */
void drVertexFormatCacheShutdown(void) {
    s32 savedYmorphVertCount;

    Abend_Log(sVertexFormatDlLogMsg, gVertexFormatDlEnd - gVertexFormatDlStart, gVertexFormatCount);
    freeNewArrayBlock(gVertexFormatDlStart);
    savedYmorphVertCount = gTotalYmorphVerts;
    gVertexFormatDlStart = 0;
    gVertexFormatDlEnd = 0;
    Abend_Log(sTotalYmorphVertsLogMsg, savedYmorphVertCount);
}
#pragma scheduling on
/* Apply a surface's state command, then draw it through the CPU-lighting path when bit 3 of gxRenderStateFlags is set, otherwise through the standard vertex-layout dispatcher. */
void drRenderSurface(struct SurfDraw *surface) {
    drApplySurfStateCommand(surface);
    if (gxRenderStateFlags & 8) {
        drDrawSurfCpuLit(surface);
        return;
    }
    drDrawSurfByLayout(surface);
}

#pragma pop
extern s32 drIsKnownSurfFormat(void *);
/* Periodic callback: filter the alarm, then apply the resulting display-list update. */
void drUpdateDisplayList(void *displayList) {
    /* Validate the display-list object (NDL2 magic) and replay its GX display list when its normalized state flags changed. */
    ((void (*)(const void *))drDrawSurfVertexFormat)(((const void *(*)(void *))drIsKnownSurfFormat)(displayList));
}


extern s32 gxRenderStateFlags;
/* Default (non-CPU-lighting) surface redraw callback: forwards the surface
 * descriptor to drDrawSurfByLayout, which dispatches drawing by its vertex format. */
/* Standard surface draw path: forward the surface descriptor to drDrawSurfByLayout, which dispatches on the layout byte at +8 (the sibling drDrawSurfCpuLitThunk is the CPU-lit variant). */ void drDrawSurfStandard(void *surface) {
    drDrawSurfByLayout(surface);
}

/* CPU-lighting callback thunk: forwards to drDrawSurfCpuLit to rebuild and draw
 * this light-map surface's display list. */
/* CPU-lighting thunk: forwards to drDrawSurfCpuLit so the two-pass-alpha path rebuilds and draws this light-map surface's display list. */ void drDrawSurfCpuLitThunk(void *surface) {
    drDrawSurfCpuLit(surface);
}

extern void drConvertSurfData(s32, s32);
extern void Abend_Panic(const char *, ...);
extern const char lbl_8034C440[];
#pragma scheduling invalid_target
/* Byte-swap a surface's 4-byte type code in place; if the type is the known
   format convert the surface data, otherwise panic reporting the bad type
   as a string. */
void drLoadSurface(u8 *surface, s32 modelBase, s32 name) {
    extern s32 drIsKnownSurfFormat(void *);
    extern void drConvertSurfData(s32, s32);
    extern void Abend_Panic(const char *, ...);
    extern const char lbl_8034C440[];
#define IsKnownSurfFormat drIsKnownSurfFormat
#define ConvertSurfData   drConvertSurfData
#define Panic             Abend_Panic
#define kBadSurfTypeMsg   lbl_8034C440 /* "gx: %s has bad surf type %s" */
    /* typeCodeBuf holds the surface's 4-byte type code plus a NUL, ready to
       print as the %s in the panic message. */
    union TypeCodeBuf { u32 word; u8 bytes[5]; } typeCodeBuf;
    s32 knownFormat;
    u8 swap;
    swap = surface[0];
    surface[0] = surface[3];
    surface[3] = swap;
    swap = surface[1];
    surface[1] = surface[2];
    surface[2] = swap;
    knownFormat = IsKnownSurfFormat(surface);
    if (knownFormat != 0) {
        ((void (*)(s32, s32, s32))ConvertSurfData)(knownFormat, modelBase, name);
    } else {
        u8 *typeBytes = typeCodeBuf.bytes;
        u8 swap0, swap1;
        typeCodeBuf.word = *(u32 *)surface;
        swap0 = typeBytes[0];
        typeBytes[0] = typeBytes[3];
        typeBytes[3] = swap0;
        swap1 = typeBytes[1];
        typeBytes[1] = typeBytes[2];
        typeBytes[2] = swap1;
        typeCodeBuf.bytes[4] = 0;
        Panic(kBadSurfTypeMsg, name, &typeCodeBuf);
    }
#undef IsKnownSurfFormat
#undef ConvertSurfData
#undef Panic
#undef kBadSurfTypeMsg
}
#pragma scheduling on
/* No-op constructor: the static-init thunk staticInitRenderState passes this as the ctor callback for the 7 0x14-byte scene-light entries at gSceneLightEntries; these objects need no setup. */ void mrModelNoopGroupHook(void) {
    /* No-op per-group hook passed to VisitGroupIds during group-list traversal:
       the caller only needs to walk the groups, so this does nothing. */
}

/* No-op per-group hook passed to VisitGroupIds by the model texture-registration helper
 * (mrModelRegisterTextures) while it walks a model's group list: the traversal itself is
 * all the caller needs, so this does nothing. */
/* No-op constructor: the static-init thunk staticInitRenderState passes this as the ctor callback for the 7 0x14-byte scene-light entries at gSceneLightEntries; these objects need no setup. */ void mrModelEmptyGroupHook(void) {
}

void drSetExtrudeScale(f32 extrudeScale) {
    /* Store the global vertex-extrusion scale that drDrawSurfLightExtrude offsets vertices along their normals by. */
    gExtrudeScale = extrudeScale;
}

extern float gSurfAngleTable[];
/* Write one entry of the surface angle/deformation LUT used by the vertex drawers. */
void drSetSurfAngleTableEntry(int index, float value) {
    gSurfAngleTable[index] = value;
}

/* Reset the cached vertex-format descriptor and mode byte so the next draw reconfigures the format. */ void drInvalidateVertexFormatCache(void) {
    /* Invalidate the renderer's cached vertex-format descriptor and mode byte. */
#define sCachedFormat gCachedVertexFormat
#define sCachedMode   gCachedVertexMode
    sCachedFormat = 0;
    sCachedMode = 0;
#undef sCachedMode
#undef sCachedFormat
}

#pragma inline on
#pragma dont_inline off
#pragma processor 750
#pragma use_lmw_stmw off
/* Start-of-frame deferred-transform pass (called from gx.c): run each queued
 * SurfXformQueue entry's light-direction displacement, then stream any pending
 * position rebuilds through the L2 cache in 0x100-vertex chunks (double-buffered
 * LCLoadData/LCStoreData) so the GPU never waits on a full rebuild. */
void drRunDeferredSurfTransforms(void) {
    extern f32 gSurfAngleTable[];
    extern f32 cpuLightParams[];
    extern f32 lbl_804C56F0[];
    extern void LCLoadData(void*, const void*, unsigned long);
    extern void LCStoreData(void*, const void*, unsigned long);
    extern void LCQueueWait(unsigned long);
    unsigned char *g = (unsigned char *)gSurfAngleTable;
    {
        unsigned char *base = g + 0x930;
        unsigned char *e = base;
        s32 i;
        for (i = 0; i < *(s32 *)(base + 0x4000); i++, e += 0x10) {
            s32 k;
            s32 count = *(s32 *)e;
            for (k = 0; k < count; k++) {
                unsigned char *s = *(unsigned char **)(e + 4) + k * 0x10;
                f32 *d = *(f32 **)(e + 8) + k * 3;
                f32 w1 = (1.0f / 255.0f) * (f32)s[0xE];
                f32 *db = (f32 *)((unsigned char *)cpuLightParams + s[0xC] * 0xC);
                f32 w2 = (1.0f / 255.0f) * (f32)s[0xF];
                unsigned char c = s[0xD];
                f32 *dc;
                f32 x, y, z;
                x = *(f32 *)(s + 0x0) + db[0] * w1;
                d[0] = x;
                y = *(f32 *)(s + 0x4) + db[1] * w1;
                d[1] = y;
                z = *(f32 *)(s + 0x8) + db[2] * w1;
                d[2] = z;
                dc = (f32 *)((unsigned char *)cpuLightParams + c * 0xC);
                d[0] = x + dc[0] * w2;
                d[1] = y + dc[1] * w2;
                d[2] = z + dc[2] * w2;
            }
        }
        *(s32 *)(base + 0x4000) = 0;
    }
    OSSetGQR6(7, 8);
    OSSetGQR6(7, 8);
    if (*(s32 *)(g + 0x8938 + 0x4000) != 0) {
        s32 chunkLeft;
        unsigned char *chunk;
        s32 rest;
        unsigned char *src;
        float *dst;
        s32 cur;
        void *lc;
        s32 toggle;
        s32 n;
        float *storedst;
        float *lcbuf;
        rest = *(s32 *)(g + 0x8938 + 0x0);
        chunkLeft = *(s32 *)(g + 0x8938 + 0x4000) - 1;
        src = *(unsigned char **)(g + 0x8938 + 0x4);
        chunk = g + 0x8938 + 0x10;
        dst = *(float **)(g + 0x8938 + 0x8);
        cur = rest <= 0x100 ? rest : 0x100;
        lc = (void *)0xE0000000;
        toggle = 1;
        LCLoadData((void *)0xE0000000, src, (unsigned long)(cur * 0x14));
        rest -= cur;
        src += cur * 0x14;
        n = 0;
        storedst = 0;
        lcbuf = 0;
        for (;;) {
            float *out;
            LCQueueWait(0);
            if (n > 0) LCStoreData(storedst, lcbuf, (unsigned long)(((n * 12) + 0x1F) & ~0x1F));
            storedst = dst;
            n = cur;
            lcbuf = (float *)lc;
            dst += cur * 3;
            if (rest == 0 && chunkLeft > 0) {
                rest = *(s32 *)(chunk + 0x0);
                chunkLeft--;
                src = *(unsigned char **)(chunk + 0x4);
                dst = *(float **)(chunk + 0x8);
                chunk += 0x10;
            }
            cur = rest <= 0x100 ? rest : 0x100;
            if (rest > 0) {
                void *nlc = (void *)((toggle << 13) + 0xE0000000);
                toggle = 1 - toggle;
                LCLoadData(nlc, src, (unsigned long)(((cur * 0x14) + 0x1F) & ~0x1F));
                src += cur * 0x14;
                rest -= cur;
                lc = nlc;
            }
            if (n == 0) break;
            out = (float *)((toggle << 13) + 0xE0001400);
            {
                s32 j;
                f32 *s = lcbuf;
                f32 *d = out;
                lcbuf = out;
                for (j = 0; j < n; j++) {
                    f32 z = s[2];
                    f32 y = s[1];
                    f32 x = s[0];
                    d[0] = x;
                    d[1] = y;
                    d[2] = z;
                    s += 5; d += 3;
                }
            }
        }
        LCQueueWait(0);
        *(s32 *)(g + 0x8938 + 0x4000) = 0;
    }
    OSSetGQR6(7, 8);
    if (*(s32 *)(g + 0xC93C + 0x4000) != 0) {
        s32 chunkLeft;
        unsigned char *chunk;
        s32 rest;
        unsigned char *src;
        float *dst;
        s32 cur;
        void *lc;
        s32 toggle;
        s32 n;
        float *storedst;
        float *lcbuf;
        rest = *(s32 *)(g + 0xC93C + 0x0);
        chunkLeft = *(s32 *)(g + 0xC93C + 0x4000) - 1;
        src = *(unsigned char **)(g + 0xC93C + 0x4);
        chunk = g + 0xC93C + 0x10;
        dst = *(float **)(g + 0xC93C + 0x8);
        cur = rest <= 0xE0 ? rest : 0xE0;
        lc = (void *)0xE0000000;
        toggle = 1;
        LCLoadData((void *)0xE0000000, src, (unsigned long)(cur * 0x18));
        rest -= cur;
        src += cur * 0x18;
        n = 0;
        storedst = 0;
        lcbuf = 0;
        for (;;) {
            float *out;
            LCQueueWait(0);
            if (n > 0) LCStoreData(storedst, lcbuf, (unsigned long)(((n * 12) + 0x1F) & ~0x1F));
            storedst = dst;
            n = cur;
            lcbuf = (float *)lc;
            dst += cur * 3;
            if (rest == 0 && chunkLeft > 0) {
                rest = *(s32 *)(chunk + 0x0);
                chunkLeft--;
                src = *(unsigned char **)(chunk + 0x4);
                dst = *(float **)(chunk + 0x8);
                chunk += 0x10;
            }
            cur = rest <= 0xE0 ? rest : 0xE0;
            if (rest > 0) {
                void *nlc = (void *)((toggle << 13) + 0xE0000000);
                toggle = 1 - toggle;
                LCLoadData(nlc, src, (unsigned long)(((cur * 0x18) + 0x1F) & ~0x1F));
                src += cur * 0x18;
                rest -= cur;
                lc = nlc;
            }
            if (n == 0) break;
            out = (float *)((toggle << 13) + 0xE0001500);
            {
                s32 j;
                unsigned char *s = (unsigned char *)lcbuf;
                float *d = out;
                lcbuf = out;
                for (j = 0; j < n; j++) {
                    f32 w1 = (1.0f / 255.0f) * (f32)*(s16 *)(s + 0x10);
                    f32 w2 = (1.0f / 255.0f) * (f32)*(s16 *)(s + 0x12);
                    FifoVec3 sc = *(FifoVec3 *)lbl_804C56F0;
                    f32 gg = *(f32 *)(s + 0xC);
                    FifoVec3 t;
                    t.x = *(f32 *)(s + 0x0) + sc.x * gg;
                    t.y = *(f32 *)(s + 0x4) + sc.y * gg;
                    t.z = *(f32 *)(s + 0x8) + sc.z * gg;
                    d[0] = t.x;
                    d[1] = t.y + w1 * ((f32 *)g)[s[0x14]] + w2 * ((f32 *)g)[s[0x15]];
                    d[2] = t.z;
                    s += 0x18; d += 3;
                }
            }
        }
        LCQueueWait(0);
        *(s32 *)(g + 0xC93C + 0x4000) = 0;
    }
    OSSetGQR6(7, 8);
    if (*(s32 *)(g + 0x4934 + 0x4000) != 0) {
        s32 chunkLeft;
        unsigned char *chunk;
        s32 rest;
        unsigned char *src;
        float *dst;
        s32 cur;
        void *lc;
        s32 toggle;
        s32 n;
        float *storedst;
        float *lcbuf;
        rest = *(s32 *)(g + 0x4934 + 0x0);
        chunkLeft = *(s32 *)(g + 0x4934 + 0x4000) - 1;
        src = *(unsigned char **)(g + 0x4934 + 0x4);
        chunk = g + 0x4934 + 0x10;
        dst = *(float **)(g + 0x4934 + 0x8);
        cur = rest <= 0x100 ? rest : 0x100;
        lc = (void *)0xE0000000;
        toggle = 1;
        LCLoadData((void *)0xE0000000, src, (unsigned long)(cur * 0x10));
        rest -= cur;
        src += cur * 0x10;
        n = 0;
        storedst = 0;
        lcbuf = 0;
        for (;;) {
            float *out;
            LCQueueWait(0);
            if (n > 0) LCStoreData(storedst, lcbuf, (unsigned long)(((n * 12) + 0x1F) & ~0x1F));
            storedst = dst;
            n = cur;
            lcbuf = (float *)lc;
            dst += cur * 3;
            if (rest == 0 && chunkLeft > 0) {
                rest = *(s32 *)(chunk + 0x0);
                chunkLeft--;
                src = *(unsigned char **)(chunk + 0x4);
                dst = *(float **)(chunk + 0x8);
                chunk += 0x10;
            }
            cur = rest <= 0x100 ? rest : 0x100;
            if (rest > 0) {
                void *nlc = (void *)((toggle << 13) + 0xE0000000);
                toggle = 1 - toggle;
                LCLoadData(nlc, src, (unsigned long)(((cur * 0x10) + 0x1F) & ~0x1F));
                src += cur * 0x10;
                rest -= cur;
                lc = nlc;
            }
            if (n == 0) break;
            out = (float *)((toggle << 13) + 0xE0001000);
            {
                s32 j;
                f32 *s = lcbuf;
                f32 *d = out;
                lcbuf = out;
                for (j = 0; j < n; j++) {
                    f32 z = s[2];
                    f32 y = s[1];
                    f32 x = s[0];
                    d[0] = x;
                    d[1] = y;
                    d[2] = z;
                    s += 4; d += 3;
                }
            }
        }
        LCQueueWait(0);
        *(s32 *)(g + 0x4934 + 0x4000) = 0;
    }
}
/* Set the global flag that swaps the two GX cull modes used when drawing surf surfaces. */
/* Set the global flag that swaps the two GX cull modes used when drawing surf surfaces. */ void drSetCullModeSwap(u8 value) {
    s_cullModeSwap = value;
}

extern u8 gUseReflectionTevPipeline;
/* Sets the reflection-TEV flag that drApplySurfStateCommand consults when applying surf packet state. */ void setUseReflectionTevPipeline(u8 enabled) {
    // Sets the global byte flag consulted by the surf packet handler (drApplySurfStateCommand).
    gUseReflectionTevPipeline = enabled;
}
extern s32 gTotalYmorphVerts;
extern const char sVertexFormatDlLogMsg[];
extern const char sTotalYmorphVertsLogMsg[];
extern u32 gCachedVertexFormat;
extern u8 gCachedVertexMode;
extern u32 gCachedVertexFormat;
extern u8 gCachedVertexMode;
extern s32 gTotalYmorphVerts;
extern const char sVertexFormatDlLogMsg[];
extern const char sTotalYmorphVertsLogMsg[];
extern void drDrawSurfByLayout(void *);
extern void Abend_Log(const char *, ...);
extern void freeNewArrayBlock(s32);

/* Draw an indexed triangle list by pushing its vertices straight into the GX
   FIFO.  The vertex array holds FifoVtx records and the index array says which
   of them to send, `count` of them as GX_TRIANGLES in vertex format 0, which is
   set up here to take position, color 0 and texture coordinate 0 directly from
   the FIFO.  Each color is rotated left by eight on the way out, and the
   renderer's own cached state is set to mode 0 and applied before the draw and
   cleared again after it.  The vertex count the callers pass is not used. */
/* Draw an indexed GX_TRIANGLES list by streaming FifoVtx records straight into the GX FIFO, after setting up vertex format 0 for direct position/colour0/texcoord0 and clearing the renderer's cached state around the draw. */ void drawFifoTriangles(FifoVtx *__restrict vertices, s32 vertexCount,
                 u16 *__restrict indices, s32 count) {
    register s32 i;

    gLightingEnabled = 0;
    gRenderRequest[9] = 0;
    *(u32 *)(gRenderRequest + 4) = 0;
    gxPrepareFrame();
    gxApplyRenderRequest();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16)count);
    for (i = 0; i < count; i++) {
        register FifoVtx *vertex = &vertices[indices[i]];
        FifoVtx vtx;
        f32 x;
        f32 y;
        f32 z;
        vtx.pos = vertex->pos;
        vtx.color = vertex->color;
        vtx.u = vertex->u;
        vtx.v = vertex->v;
        x = vtx.pos.x;
        y = vtx.pos.y;
        z = vtx.pos.z;
        *(volatile f32 *)GX_FIFO_ADDR = x;
        *(volatile f32 *)GX_FIFO_ADDR = y;
        *(volatile f32 *)GX_FIFO_ADDR = z;
        *(volatile u32 *)GX_FIFO_ADDR = (vtx.color << 8) | (vtx.color >> 24);
        *(volatile f32 *)GX_FIFO_ADDR = vtx.u;
        *(volatile f32 *)GX_FIFO_ADDR = vtx.v;
    }
    drInvalidateVertexFormatCache();
}
#pragma scheduling on
