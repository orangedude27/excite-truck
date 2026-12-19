// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "types.h"

typedef struct {
    f32 x, y, z;
    s32 unk_0xC;
    f32 unk_0x10, unk_0x14;
} Unk801E4E44Vertex;

typedef struct {
    f32 unk_0x0, unk_0x4, unk_0x8, unk_0xC, unk_0x10, unk_0x14;
    f32 unk_0x18, unk_0x1C, unk_0x20, unk_0x24;
    s32 unk_0x28, unk_0x2C, unk_0x30;
    f32 unk_0x34;
} Unk801E4E44State;

Unk801E4E44Vertex batchVertices[60];
u16 lbl_80487B18[176];
#define sMeshIndices lbl_80487B18 /* u16 triangle-index buffer of the active mesh batch */
f32 batchCenter[4];
Unk801E4E44State lbl_80487C88;
extern s32 batchVertexCount, batchIndexCount, batchDrawMode;
void flushMeshBatch(void);

extern void drawFifoTriangles(s32, s32, s32, s32);
#pragma push
#pragma scheduling 603
#pragma cplusplus on
#pragma auto_inline off
/* Flush the mesh batch: draw the pending indexed triangle list, then compact the vertex buffer to its last two vertices and reset both counters. */ extern "C" void flushMeshBatch(void)
{
  struct Vec3 {
    f32 x, y, z;
  };
  struct BatchVertex {
    Vec3 pos;
    s32 c;
    f32 u, v;
  };
  if (batchVertexCount > 2)
  {
    if (batchIndexCount > 2)
    {
      drawFifoTriangles((s32) (&batchVertices), batchVertexCount, (s32) (&lbl_80487B18), batchIndexCount);
    }
    ((BatchVertex *) batchVertices)[0] = ((BatchVertex *) batchVertices)[batchVertexCount - 2];
    ((BatchVertex *) batchVertices)[1] = ((BatchVertex *) batchVertices)[batchVertexCount - 1];
    batchVertexCount = 2;
    batchIndexCount = 0;
  }
}
#pragma cplusplus off
#pragma pop
/* Begin a mode-1 mesh pass: clear the vertex/index counters, set the mesh mode to 1, and report success. */
s32 beginMeshPass(void) {
    batchVertexCount = 0;
    batchIndexCount = 0;
    batchDrawMode = 1;
    return 1;
}

#pragma scheduling invalid_target
#pragma scheduling on
/* Appends a vertex to the active mesh buffer and emits a triangle index strip when requested, flushing if buffers fill. */
s32 addMeshVertex(s32 color, s32 emitTriangle, f32 x, f32 y, f32 z, f32 u, f32 v) {
    struct MeshVertex {
        f32 x, y, z;
        s32 color;
        f32 u, v;
    } *vertex;
    s32 vertexCount;
    vertex = (struct MeshVertex *)&batchVertices[batchVertexCount++];
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->u = u;
    vertex->v = v;
    vertex->color = color;
    vertexCount = batchVertexCount;
    if (emitTriangle && vertexCount > 2) {
        sMeshIndices[batchIndexCount++] = vertexCount - 3;
        sMeshIndices[batchIndexCount++] = vertexCount - 2;
        sMeshIndices[batchIndexCount++] = vertexCount - 1;
    }
    if (vertexCount == 60 || batchIndexCount == 174) flushMeshBatch();
    return 0;
}
/* End the current mesh pass: flush/compact the vertex and index buffers
 * (flushMeshBatch) and reset the mesh mode (batchDrawMode) to 0 (idle). */
void endMeshPass(void) {
    flushMeshBatch();
    batchDrawMode = 0;
}

extern f32 pointScaleHalf;
extern f32 batchCenter[];
#pragma scheduling invalid_target
#pragma scheduling on
/* Begin a point/particle batch: reset vertex+index counts, set all 60 vertex colors to alpha-over-white, store center position and scaled point size, and set draw mode to point (2). */ s32 beginPointBatch(s32 count, const void *position, u8 alpha, f32 scale) {
    f32 size, z, y, x;
    u32 packedColor;
    s32 i;
    s32 resetCount = 0;
    x = *(f32 *)((char *)position + 0);
    size = pointScaleHalf * scale;
    y = *(f32 *)((char *)position + 4);
    z = *(f32 *)((char *)position + 8);
    packedColor = ((u32)alpha << 24) | 0x00FFFFFF;
    batchVertexCount = resetCount;
    batchIndexCount = resetCount;
    for (i = 0; i < 60; i++) batchVertices[i].unk_0xC = packedColor;
    batchCenter[0] = x;
    batchCenter[1] = y;
    batchCenter[2] = z;
    batchCenter[3] = size;
    batchDrawMode = 2;
    return 1;
}
extern f32 lbl_80562D44, lbl_80562D48;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void addBatchQuad(f32 x, f32 y, f32 z) {
    /* Add a 2-triangle quad to the active mesh batch: four vertices spanning +/- batchCenter[3]
     * (half size) in x around the point, offset by batchCenter[0..2], with UV corners 0 and 1;
     * flushes the batch first if the extra 4 vertices / 6 indices would overflow it. */
    Unk801E4E44Vertex *nearLeft, *nearRight, *farLeft, *farRight;
    f32 dx;

    if (batchVertexCount + 4 > 60 || batchIndexCount + 6 > 174) {
        flushMeshBatch();
    }

    nearLeft = &batchVertices[batchVertexCount];
    dx = x - batchCenter[3];
    nearLeft->x = dx;
    nearLeft->y = y;
    nearLeft->z = z;

    nearRight = &batchVertices[batchVertexCount + 1];
    nearRight->x = x + batchCenter[3];
    nearRight->y = y;
    nearRight->z = z;

    farLeft = &batchVertices[batchVertexCount + 2];
    farLeft->x = nearLeft->x + batchCenter[0];
    farLeft->y = nearLeft->y + batchCenter[1];
    farLeft->z = nearLeft->z + batchCenter[2];

    farRight = &batchVertices[batchVertexCount + 3];
    farRight->x = nearRight->x + batchCenter[0];
    farRight->y = nearRight->y + batchCenter[1];
    farRight->z = nearRight->z + batchCenter[2];

    /* UV corners: u = 0 / 1, v = 1 / 0 across the quad (lbl_80562D44 = 0.0f, lbl_80562D48 = 1.0f). */
    nearLeft->unk_0x10 = farLeft->unk_0x10 = lbl_80562D44;
    nearRight->unk_0x10 = farRight->unk_0x10 = lbl_80562D48;
    nearLeft->unk_0x14 = nearRight->unk_0x14 = lbl_80562D48;
    farLeft->unk_0x14 = farRight->unk_0x14 = lbl_80562D44;

    batchVertexCount += 3;
    if (batchVertexCount > 2) {
        sMeshIndices[batchIndexCount++] = batchVertexCount - 3;
        sMeshIndices[batchIndexCount++] = batchVertexCount - 2;
        sMeshIndices[batchIndexCount++] = batchVertexCount - 1;
    }

    batchVertexCount++;
    if (batchVertexCount > 2) {
        sMeshIndices[batchIndexCount++] = batchVertexCount - 3;
        sMeshIndices[batchIndexCount++] = batchVertexCount - 2;
        sMeshIndices[batchIndexCount++] = batchVertexCount - 1;
    }
}
#pragma pop
/* End the current mesh pass: flush/compact the vertex and index buffers
 * (flushMeshBatch) and reset the mesh mode (batchDrawMode) to 0 (idle). */
/* End the current mesh pass: flush/compact the vertex and index buffers (flushMeshBatch) and return the draw mode to idle (0). */ void endPointBatch(void) {
    flushMeshBatch();
    batchDrawMode = 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Begin a mode-3 mesh pass: reset the vertex/index counters, seed the state (skid type, index limit + 1, width scale) and return success. */ s32 beginMeshPassMode3(s32 skidType, s32 indexLimit, f32 widthScale) {
    /* Begin a mode-3 mesh pass: clear the vertex/index counters, seed the state (value, index limit + 1, scale), and report success. */
    batchVertexCount = 0;
    batchIndexCount = 0;
    lbl_80487C88.unk_0x2C = skidType;
    lbl_80487C88.unk_0x28 = 0;
    lbl_80487C88.unk_0x30 = indexLimit + 1;
    lbl_80487C88.unk_0x34 = widthScale;
    batchDrawMode = 3;
    return 1;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801E53A8(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, f32 arg4) {
    extern char lbl_803399F8[];
    extern void Abend_Panic(const char *, ...);
    extern f32 DrawList_distanceToCamera(void *);
    extern f32 lbl_80562D44, lbl_80562D48, lbl_80562D4C, lbl_80562D50, lbl_80562D54, lbl_80562D58;
    Unk801E4E44Vertex *verts = batchVertices;
    Unk801E4E44State *state = (Unk801E4E44State *)((u8 *)batchVertices + 0x710);
    Unk801E4E44Vertex *vtx;
    f32 delta[3];
    f32 sum[3];
    f32 mid[3];
    f32 step, t, t2, t3, h10, h11;
    f32 p0x, p0y, p0z, p1x, p1y, p1z, prev4, range, speed;
    s32 n, i, a, c, alpha, count, index, color;

    if (state->unk_0x28 >= state->unk_0x2C) {
        Abend_Panic(lbl_803399F8);
    }

    delta[0] = arg0[0] - arg2[0];
    delta[1] = arg0[1] - arg2[1];
    delta[2] = arg0[2] - arg2[2];
    sum[0] = arg0[0] + arg2[0];
    sum[1] = arg0[1] + arg2[1];
    sum[2] = arg0[2] + arg2[2];

    if (state->unk_0x28 > 0 && arg3 != 0) {
        speed = DrawList_distanceToCamera(state);
        n = state->unk_0x30;
        a = (s32)((f32)n - speed * state->unk_0x34);
        c = 1;
        if (a > 1) {
            c = a;
            if (c < n) {
                n = c;
            }
        }

        step = lbl_80562D48 / (f32)n;
        if (batchVertexCount + n * 2 + 2 > 60 || batchIndexCount + n * 6 > 174) {
            flushMeshBatch();
        }

        a = (s32)(lbl_80562D4C * state->unk_0x24);
        a = a & (((-a) & ~a) >> 31);
        alpha = 0xFF;
        if (a < 0xFF) {
            alpha = a;
        }
        color = (alpha << 24) | 0xFFFFFF;

        p0x = state->unk_0x0;
        p0y = state->unk_0x4;
        p0z = state->unk_0x8;
        p1x = state->unk_0xC;
        p1y = state->unk_0x10;
        p1z = state->unk_0x14;

        count = batchVertexCount;
        vtx = &verts[count];
        vtx->x = p0x;
        vtx->y = p0y;
        vtx->z = p0z;
        vtx->unk_0x10 = lbl_80562D44;
        vtx->unk_0x14 = lbl_80562D44;
        vtx->unk_0xC = color;
        count++;
        vtx = &verts[count];
        vtx->x = p1x;
        vtx->y = p1y;
        vtx->z = p1z;
        vtx->unk_0x10 = lbl_80562D48;
        vtx->unk_0x14 = lbl_80562D44;
        vtx->unk_0xC = color;
        count++;
        batchVertexCount = count;

        index = batchIndexCount;
        prev4 = state->unk_0x24;
        range = arg4 - prev4;
        for (i = 1; i <= n; i++) {
            t = (f32)i * step;
            t2 = t * t;
            t3 = t2 * t;
            h11 = t3 - t2;
            h10 = t + (t3 - lbl_80562D50 * t2);

            a = (s32)(lbl_80562D4C * (prev4 + t * range));
            a = a & (((-a) & ~a) >> 31);
            alpha = 0xFF;
            if (a < 0xFF) {
                alpha = a;
            }
            color = (alpha << 24) | 0xFFFFFF;

            mid[0] = state->unk_0x18 * h10 + arg1[0] * h11;
            mid[1] = state->unk_0x1C * h10 + arg1[1] * h11;
            mid[2] = state->unk_0x20 * h10 + arg1[2] * h11;

            vtx = &verts[count];
            vtx->x = mid[0] + p0x * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + delta[0] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->y = mid[1] + p0y * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + delta[1] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->z = mid[2] + p0z * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + delta[2] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->unk_0x10 = lbl_80562D44;
            vtx->unk_0x14 = t;
            vtx->unk_0xC = color;
            count++;
            if (count > 2) {
                s32 i0 = index;
                s32 i1 = i0 + 1;
                s32 i2 = i1 + 1;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i0 * 2) = count - 3;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i1 * 2) = count - 2;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i2 * 2) = count - 1;
                index = i2 + 1;
                batchIndexCount = index;
            }

            vtx = &verts[count];
            vtx->x = mid[0] + p1x * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + sum[0] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->y = mid[1] + p1y * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + sum[1] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->z = mid[2] + p1z * (lbl_80562D48 + (lbl_80562D50 * t3 - lbl_80562D54 * t2)) + sum[2] * (lbl_80562D58 * t3 + lbl_80562D54 * t2);
            vtx->unk_0x10 = lbl_80562D48;
            vtx->unk_0x14 = t;
            vtx->unk_0xC = color;
            count++;
            if (count > 2) {
                s32 i0 = index;
                s32 i1 = i0 + 1;
                s32 i2 = i1 + 1;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i0 * 2) = count - 3;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i1 * 2) = count - 2;
                *(u16 *)((u8 *)batchVertices + 0x5a0 + i2 * 2) = count - 1;
                index = i2 + 1;
                batchIndexCount = index;
            }
        }
        batchVertexCount = count;
    }

    state->unk_0x20 = arg1[2];
    state->unk_0x0 = delta[0];
    state->unk_0x4 = delta[1];
    state->unk_0x8 = delta[2];
    state->unk_0xC = sum[0];
    state->unk_0x10 = sum[1];
    state->unk_0x14 = sum[2];
    state->unk_0x18 = arg1[0];
    state->unk_0x1C = arg1[1];
    state->unk_0x24 = arg4;
    state->unk_0x28 = state->unk_0x28 + 1;
}
#pragma pop
/* End the current mesh pass: flush/compact the vertex and index buffers
 * (flushMeshBatch) and reset the mesh mode (batchDrawMode) to 0 (idle). */
/* End a mode-3 (skid mark) mesh pass: flush/compact the vertex and index buffers and return the draw mode to idle. */ void endMeshPassMode3(void) {
    flushMeshBatch();
    batchDrawMode = 0;
}

