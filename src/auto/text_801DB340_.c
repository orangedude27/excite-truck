#include "math.h"

extern void Abend_Log(const char *, ...);
extern void initSurfaceRecTable(void);
extern void initGroundData(int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float unityOne;
extern float lbl_80562BB8;
extern int gFlatHeightmap[];
extern int gGroundDesc;
extern void (*gGroundCleanupCallback)(int);
extern char gGroundActive;
extern int lbl_8055E998;
extern char sLoadGroundLogMsg[];
extern unsigned char pendingEntries[];
extern int freeNewArrayBlock(void);
extern int clearSurfaceRecInitFlag(void);
extern int gGroundMinX;
extern int gGroundMinZ;
extern unsigned short gGroundTileIndex[];
extern float terrainWeights[];
extern double lbl_80562B78;
extern int sampleFlatHeightmap();
extern float interpolateGridHeight(float grid[4][4], float, float);
extern void *memset(void *, int, unsigned int);
extern char sGroundGridLogMsg[];
extern char sGroundOutOfRangeMsg[];
extern void Abend_Panic(const char *, ...);

/* The ground descriptor block gGroundDesc points at (0x34 bytes).  It comes
 * from the "track.gnd" resource, byte-swapped and rebased by byteswapGroundResource, or
 * is built procedurally by buildProceduralGround (which leaves the tile tables empty,
 * so only the flat heightmap at gFlatHeightmap is used). */
typedef struct GroundDesc {
    /* 0x00 */ float offsetX;   /* world X added before scaling to grid cells */
    /* 0x04 */ float offsetZ;   /* world Z added before scaling to grid cells */
    /* 0x08 */ float scaleX;    /* grid cells per world unit, X */
    /* 0x0C */ float scaleZ;    /* grid cells per world unit, Z */
    /* 0x10 */ int tiled;       /* 0: flat heightmap only, see sampleFlatHeightmap */
    /* 0x14 */ int nodeCount;   /* height tiles at nodes, 0x894 bytes each */
    /* 0x18 */ void *nodes;
    /* 0x1C */ int layerCount;  /* overlay layers at layers, 0x810 bytes each */
    /* 0x20 */ void *layers;
    /* 0x24 */ int recordCount; /* 16-byte records at records */
    /* 0x28 */ void *records;
    /* 0x30 */ unsigned char *typeRuns; /* per tile: (type, X length) runs */
} GroundDesc;

typedef struct GroundLayer {
    float baseHeight;
    float heightScale;
    unsigned short samples[32][32];
    int tableIndex;
    int next;
} GroundLayer;

static inline void swap32(unsigned char *p) {
    unsigned char t;
    t = p[0]; p[0] = p[3]; p[3] = t;
    t = p[1]; p[1] = p[2]; p[2] = t;
}

static inline void swap16(unsigned char *p) {
    unsigned char t = p[0];
    p[0] = p[1];
    p[1] = t;
}

static inline void swap16idx(unsigned char *r, int c) {
    unsigned char t = r[c];
    r[c] = r[c + 1];
    r[c + 1] = t;
}
extern float interpolateGridHeightAndNormal(float grid[4][4], void *, float, float);

static inline int sample_tile(int x, int y, float *out_h, int *out_type, void *arg4) {
    int tileX, tileZ, remX, remZ, divX, divY;
    char *node;
    char *layer;
    unsigned char *type_p;
    unsigned short tile;
    int next, sum;
    float h;

    if (x < 0 || y < 0) {
        return 0;
    }
    if (*(int *)((char *)gGroundDesc + 0x10) == 0) {
        return sampleFlatHeightmap(x, y, out_h, out_type, arg4);
    }
    divX = x / 32;
    divY = y / 32;
    tileX = divX - gGroundMinX;
    remX = x - divX * 32;
    remZ = y - divY * 32;
    tileZ = divY - gGroundMinZ;
    if (tileX < 0 || tileZ < 0) {
        node = 0;
    } else if (tileX >= 0x60 || tileZ >= 0x60) {
        node = 0;
    } else {
        tile = ((unsigned short (*)[0x60])gGroundTileIndex)[tileX][tileZ];
        if (tile == 0xFFFF) {
            node = 0;
        } else {
            node = *(char **)((char *)gGroundDesc + 0x18) + tile * 0x894;
        }
    }
    if (node == 0) {
        return 0;
    }
    next = *(int *)(node + 0x890);
    h = ((GroundLayer *)node)->baseHeight + ((GroundLayer *)node)->heightScale * (float)((GroundLayer *)node)->samples[remX][remZ];
    if (next >= 0) {
        layer = *(char **)((char *)gGroundDesc + 0x20) + next * 0x810;
        while (layer != 0) {
            GroundLayer *overlay = (GroundLayer *)layer;
            int weightIndex = overlay->tableIndex;
            unsigned short heightSample = overlay->samples[remX][remZ];
            h += terrainWeights[weightIndex] * (overlay->baseHeight + overlay->heightScale * (float)heightSample);
            next = overlay->next;
            layer = next >= 0 ? *(char **)((char *)gGroundDesc + 0x20) + next * 0x810 : 0;
        }
    }
    sum = 0;
    type_p = *(unsigned char **)((char *)gGroundDesc + 0x30) + *(int *)(node + 0x810 + remZ * 4);
    for (;;) {
        int len = type_p[1];
        if (sum + len > remX) {
            next = type_p[0];
            break;
        }
        sum += len;
        type_p += 2;
    }
    if (next != 0xFF) {
        *out_h = h;
        if (out_type != 0) {
            *out_type = next;
        }
        return 1;
    }
    return 0;
}

/* Console path-command callback: run runPathConsoleCommand on the structure starting 4 bytes before the entry pointer. */
void pathCommandCallback(void *entryPtr, const char *text) { runPathConsoleCommand((char *)entryPtr - 4, text); }

#pragma auto_inline off
#pragma dont_inline on
#pragma scheduling invalid_target
/* Sample the flat heightmap (gFlatHeightmap: width, height, data) at grid cell
 * (x, y) with power-of-two wrapping: write the height to *outHeight, 0 to *outType
 * (no surface types in the flat map) and return 1. */
int sampleFlatHeightmap(int x, int y, float *outHeight, int *outType, void *unused) {
    int width, height;
    float *data;
    (void)unused;
    if (outType != 0) {
        *outType = 0;
    }
    width = gFlatHeightmap[0];
    height = gFlatHeightmap[1];
    data = (float *)gFlatHeightmap[2];
    x &= width - 1;
    y &= height - 1;
    y *= width;
    *outHeight = data[x + y];
    return 1;
}
#pragma dont_inline reset
#pragma auto_inline reset
#pragma scheduling reset

extern float lbl_80562B64;
extern float lbl_80562B68;
extern float lbl_80562B6C;
#pragma processor 750
#pragma scheduling 603
float interpolateGridHeight(float grid[4][4], float t, float u) {
    float t3;
    float values[4];
    float *src = (float *)grid;
    int qq;
    for (qq = 0; qq < 4; qq++) {
        float p2 = src[8];
        float p0 = src[0];
        float m0 = 0.5f * (p2 - p0);
        float p1 = src[4];
        float dp = p2 - p1;
        float p3 = src[12];
        float m1 = 0.5f * (p3 - p1);
        float a = (m0 + m1) - 2.0f * dp;
        float b = (3.0f * dp - 2.0f * m0) - m1;
        float t2 = t * t;
        float t3 = t2 * t;
        values[qq] = p1 + (m0 * t + (a * t3 + b * t2));
        src++;
    }
    {
        float p2 = values[2];
        float p0 = values[0];
        float m0 = 0.5f * (p2 - p0);
        float p1 = values[1];
        float p3 = values[3];
        float dp = p2 - p1;
        float m1 = 0.5f * (p3 - p1);
        float a = (m0 + m1) - 2.0f * dp;
        float b = (3.0f * dp - 2.0f * m0) - m1;
        float u2 = u * u;
        t3 = u2 * u;
        return p1 + (m0 * u + (a * t3 + b * u2));
    }
}
static inline float eval_spline(const float *p, int stride, float t, float *out_deriv) {
    float p2 = p[stride * 2];
    float p0 = p[0];
    float p1 = p[stride];
    float dp20 = p2 - p0;
    float p3 = p[stride * 3];
    float dp21 = p2 - p1;
    float dp31 = p3 - p1;
    float half20 = lbl_80562B64 * dp20;
    float c3_term = lbl_80562B6C * dp21;
    float half31 = lbl_80562B64 * dp31;
    float twice20 = lbl_80562B68 * half20;
    float twice21 = lbl_80562B68 * dp21;
    float sum = half20 + half31;
    float coeff3 = c3_term - twice20;
    float coeff2 = sum - twice21;
    float t2 = t * t;
    float t3 = t2 * t;
    coeff3 = coeff3 - half31;
    if (out_deriv != 0) {
        *out_deriv = (lbl_80562B6C * coeff2 * t2 + lbl_80562B68 * coeff3 * t) + half20;
    }
    return (coeff2 * t3 + coeff3 * t2) + half20 * t + p1;
}

#pragma push
#pragma processor 750
#pragma opt_common_subs off
#pragma scheduling invalid_target
float interpolateGridHeightAndNormal(float grid[4][4], void *out, float t, float u)
{
  float b[4];
  float a[4];
  float normal[3];
  float deriv_u;
  float *pa = a;
  float *pb = b;
  int i;
  float height;
  float temp;
  float temp2;
  for (i = 0; i < 4; i++)
  {
    const float *p = &grid[0][i];
    float *out_deriv = &a[i];
    float t2 = t * t;
    float t3 = t2 * t;
    float p2 = p[4 * 2];
    float p0 = p[0];
    float p1 = p[4];
    float dp20 = p2 - p0;
    float p3 = p[4 * 3];
    float dp21 = p2 - p1;
    float dp31 = p3 - p1;
    float half20 = lbl_80562B64 * dp20;
    float half31 = lbl_80562B64 * dp31;
    float coeff2 = (half20 + half31) - lbl_80562B68 * dp21;
    float coeff3 = (lbl_80562B6C * dp21 - lbl_80562B68 * half20) - half31;
    if (out_deriv != 0) {
      temp2 = (lbl_80562B6C * coeff2 * t2 + lbl_80562B68 * coeff3 * t) + half20;
      *out_deriv = temp2;
    }
    b[i] = (coeff2 * t3 + coeff3 * t2) + half20 * t + p1;
  }

  height = eval_spline(b, 1, u, &deriv_u);
  temp = unityOne / (*((float *) (((char *) gGroundDesc) + 8)));
  normal[1] = temp;
  normal[2] = (0, -deriv_u);
  normal[0] = -eval_spline(a, 1, u, 0);
  PSVECNormalize(normal, normal);
  ((float *) out)[0] = normal[0];
  ((float *) out)[1] = normal[1];
  ((float *) out)[2] = normal[2];
  return height;
}
extern int sampleFlatHeightmap(int, int, float *, int *, void *);
#pragma opt_common_subs on
#pragma use_lmw_stmw off
int interpolateGroundCells(int arg0, int arg1, float *arg2, int *arg3, void *arg4, void *arg5, float farg0, float farg1) {
    float grid[4][4];
    float sp8;
    int j, i;

    if (!sample_tile(arg0, arg1, &sp8, arg3, arg4) &&
        !sample_tile(arg0 + 1, arg1, &sp8, arg3, arg4) &&
        !sample_tile(arg0, arg1 + 1, &sp8, arg3, arg4) &&
        !sample_tile(arg0 + 1, arg1 + 1, &sp8, arg3, arg4)) {
        return 0;
    }

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            if (!sample_tile(arg0 - 1 + i, arg1 - 1 + j, &grid[i][j], 0, 0)) {
                grid[i][j] = sp8;
            }
        }
    }

    if (arg5 != 0) {
        *arg2 = interpolateGridHeightAndNormal(grid, arg5, farg0, farg1);
    } else {
        *arg2 = interpolateGridHeight(grid, farg0, farg1);
    }
    return 1;
}
/* Ground height at a world position: turns (world_x, world_z) into the ground
 * descriptor's grid cells, and has interpolateGroundCells bicubically interpolate the 4x4
 * cells around the floor of that point with the fraction inside the cell.
 * Also reports the terrain type and, when out_normal is set, the surface
 * normal.  Returns 0 when no tile covers the position. */
/* Ground height at a world position: bicubically interpolates the 4x4 ground-tile patch around the cell containing (world_x, world_z). */ int sampleGroundHeight(float *out_height, int *out_type, void *unused, float *out_normal, float world_x, float world_z) {
    GroundDesc *desc = (GroundDesc *)gGroundDesc;
    float cellX, floorX, cellZ, floorZ;
    cellX = (world_x + desc->offsetX) * desc->scaleX;
    cellZ = (world_z + desc->offsetZ) * desc->scaleZ;
    floorX = floor(cellX);
    floorZ = floor(cellZ);
    return interpolateGroundCells((int)floorX, (int)floorZ, out_height, out_type, unused, out_normal, cellX - floorX, cellZ - floorZ);
}
#pragma pop

#pragma use_lmw_stmw off
#pragma opt_unroll_loops off
void byteswapGroundResource(void *base)
{
  unsigned char *arg0 = base;
  unsigned char *node;
  unsigned char *p;
  unsigned char *q;
  int i;
  long j;
  long k;
  int minX;
  int minZ;
  int maxX;
  int maxZ;
  p = arg0;
  for (i = 0; i < 13; i++)
  {
    swap32(p);
    p += 4;
  }

  *((unsigned char **) (arg0 + 0x18)) = arg0 + *((int *) (arg0 + 0x18));
  *((unsigned char **) (arg0 + 0x20)) = arg0 + *((int *) (arg0 + 0x20));
  *((unsigned char **) (arg0 + 0x28)) = arg0 + *((int *) (arg0 + 0x28));
  *((unsigned char **) (arg0 + 0x30)) = arg0 + *((int *) (arg0 + 0x30));
  memset(gGroundTileIndex, -1, 0x4800);
  gGroundMinZ = 0;
  gGroundMinX = 0;
  minZ = 0;
  minX = 0;
  maxX = 0;
  maxZ = 0;
  for (i = 0; i < (*((int *) (arg0 + 0x14))); i++)
  {
    node = (*((unsigned char **) (arg0 + 0x18))) + (i * 0x894);
    swap32(node);
    swap32(node + 4);
    for (k = 0; k < 32; k++)
    {
      q = node + 8;
      for (j = 0; j < 32; j++)
      {
        swap16(q + (k * 2));
        q += 0x40;
      }
    }

    swap32(node + 0x808);
    swap32(node + 0x80C);
    p = node + 0x810;
    for (k = 0; k < 32; k++)
    {
      swap32(p);
      p += 4;
    }

    swap32(node + 0x890);
    if (i == 0)
    {
      gGroundMinX = (minX = (maxX = *((int *) (node + 0x808))));
      gGroundMinZ = (minZ = (maxZ = *((int *) (node + 0x80C))));
    }
    else
    {
      minX = gGroundMinX;
      if ((*((int *) (node + 0x808))) < minX)
      {
        minX = *((int *) (node + 0x808));
      }
      gGroundMinX = minX;
      minZ = gGroundMinZ;
      if ((*((int *) (node + 0x80C))) < minZ)
      {
        minZ = *((int *) (node + 0x80C));
      }
      gGroundMinZ = minZ;
      if ((*((int *) (node + 0x808))) > maxX)
      {
        maxX = *((int *) (node + 0x808));
      }
      if ((*((int *) (node + 0x80C))) > maxZ)
      {
        maxZ = *((int *) (node + 0x80C));
      }
    }
  }

  Abend_Log(sGroundGridLogMsg, minX, minZ, maxX, maxZ, maxX - minX, maxZ - minZ);
  for (i = 0; i < (*((int *) (arg0 + 0x14))); i++)
  {
    node = (*((unsigned char **) (arg0 + 0x18))) + (i * 0x894);
    if (((((*((int *) (node + 0x808))) < gGroundMinX) || ((*((int *) (node + 0x80C))) < gGroundMinZ)) || (((*((int *) (node + 0x808))) - gGroundMinX) >= 0x60)) || (((*((int *) (node + 0x80C))) - gGroundMinZ) >= 0x60))
    {
      Abend_Panic(sGroundOutOfRangeMsg, (*((int *) (node + 0x808))) - gGroundMinX, (*((int *) (node + 0x80C))) - gGroundMinZ, 0x60, 0x60);
    }
    ((unsigned short (*)[0x60]) gGroundTileIndex)[(*((int *) (node + 0x808))) - gGroundMinX][(*((int *) (node + 0x80C))) - gGroundMinZ] = i;
  }

  for (i = 0; i < (*((int *) (arg0 + 0x1C))); i++)
  {
    node = (*((unsigned char **) (arg0 + 0x20))) + (i * 0x810);
    swap32(node);
    swap32(node + 4);
    for (j = 0; j < 32; j++)
    {
      q = node + 8;
      for (k = 0; k < 32; k++)
      {
        swap16(q + (j * 2));
        q += 0x40;
      }
    }

    swap32(node + 0x808);
    swap32(node + 0x80C);
  }

  for (i = 0; i < (*((int *) (arg0 + 0x24))); i++)
  {
    p = (*((unsigned char **) (arg0 + 0x28))) + (i * 16);
    swap32(p);
    swap32(p + 4);
    swap32(p + 8);
    swap32(p + 12);
  }
}
extern void *ensureResourceLoaded(const char *);
extern void *getResourceData(const char *, u32, s32 *, void *, void *, u8 *);
extern void Abend_Panic(const char *, ...);
extern void byteswapGroundResource(void *);
extern char sTrackGndPath[];
extern char sGroundVersionMismatchMsg[];
#pragma auto_inline off
#pragma scheduling invalid_target
/* Load the ground resource "track.gnd" (tag 'Grnd' = 0x47726E64): wait for it via the
 * resource manager, fetch its data, panic on a version/size mismatch, byte-swap the
 * big-endian buffer when flagged, and return it (0 on failure). */
int loadTrackGround(void) {
    char *path = sTrackGndPath;
    s32 size = 0;
    u8 flag;
    int ground;

    ensureResourceLoaded(path);
    ground = (int)getResourceData(path, 0x47726E64, &size, 0, 0, &flag);
    if (ground != 0) {
        if (size != 0) {
            Abend_Panic(sGroundVersionMismatchMsg, path, size, 0);
        }
        if (flag != 0) {
            byteswapGroundResource((void *)ground);
        }
    }
    return ground;
}
#pragma scheduling on

#pragma paired_single reset
/* Release a resource reference (tail-calls the resource manager's release path). */
/* Tail-call alias of releaseResource. */ /* Tail-call alias dropping one reference to a loaded resource via releaseResource. */ void releaseResourceAlias2(void) {
    releaseResource();
}

extern char lbl_80339444[], lbl_80339458[];
extern float lbl_80562B60, lbl_80562B64, lbl_80562B80, lbl_80562B84, lbl_80562B88, lbl_80562B8C, lbl_80562B90, lbl_80562B94, lbl_80562B98, lbl_80562B9C, lbl_80562BA0, lbl_80562BA4, lbl_80562BA8;
extern void *operatorNew(int, const char *);
extern void *operatorNewArray(int, const char *);
extern void *memset(void *, int, unsigned int);
extern double mslSqrt(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma opt_propagation on
int buildProceduralGround(void)
{
    float *object;
    float scale;
    float halfScale;
    float invScale;
    int col;
    int row;

    gFlatHeightmap[1] = 256;
    gFlatHeightmap[0] = 256;
    object = (float *)operatorNew(0x34, lbl_80339444);
    memset(object, 0, 0x34);
    scale = lbl_80562B80 * 2.0f;
    halfScale = scale * lbl_80562B64;
    object[0] = halfScale;
    object[1] = halfScale;
    invScale = (float)*(volatile int *)gFlatHeightmap / scale;
    object[3] = invScale;
    object[2] = invScale;
    gFlatHeightmap[2] = (int)operatorNewArray(gFlatHeightmap[0] * gFlatHeightmap[1] * 4, lbl_80339458);

    for (col = 0; col < gFlatHeightmap[0]; col++) {
        int dz = col - 128;
        for (row = 0; row < gFlatHeightmap[1]; row++) {
            int dx = row - 128;
            double val = lbl_80562B84;
            float factor = 1.0f;
            float dx2 = (float)dx * (float)dx;
            float dz2 = (float)dz * (float)dz;
            float radius = dz2 + dx2;
            if (radius > 1314.0625f && radius < 2025.0f) {
                radius = (float)mslSqrt(radius);
                if (radius > 40.625f) {
                    radius = 40.625f - (radius - 40.625f);
                }
                radius = radius - 36.25f;
                radius = radius / 1.875f;
                if (1.0f < radius) {
                    radius = 1.0f;
                }
                radius = (radius > 0.0f) ? radius : 0.0f;
                radius *= (0.8f - 1.0f);
                factor = 1.0f + radius;
            }
            {
                int width = gFlatHeightmap[0];
                float amp = 15.0f;
                int octave = width / 2;
                while (octave > 16) {
                    val = (float)val + amp * (1.0f + (float)sin(6.2831855f * ((float)(col * 2) / (float)octave)));
                    val = (float)val + amp * (1.0f + (float)cos(6.2831855f * ((float)(row * 2) / (float)octave)));
                    amp *= 0.6f * factor;
                    octave /= 2;
                }
                ((float *)gFlatHeightmap[2])[width * row + col] = (float)val;
            }
        }
    }

    return (int)object;
}
#pragma opt_propagation reset

/* Free the ground description block through the shared ring-buffer delete helper. */ void freeGroundDescThunk(void) {
    /* Thunk: calls the shared free/deallocate helper. */
    fn_80128668();
}

#pragma scheduling invalid_target
/* Initialize ground/terrain data: load track.gnd when arg0 is 0, otherwise generate terrain; set update callback and flags. */
/* Initialize ground data: load track.gnd when generate is 0, else build it procedurally; set the cleanup callback, mark active, and init surface types. */ void initGroundData(int generate) {
    lbl_8055E998 = 0;
    if (generate == 0) {
        Abend_Log(sLoadGroundLogMsg, gGroundDesc = loadTrackGround());
        gGroundCleanupCallback = (void (*)(int))releaseResourceAlias2;
    } else {
        gGroundDesc = buildProceduralGround();
        gGroundCleanupCallback = (void (*)(int))freeGroundDescThunk;
    }
    gGroundActive = 1;
    initSurfaceRecTable();
}
#pragma scheduling on
/* Empty stub / no-op placeholder. */
/* Empty post-queue hook of the track-loading module: queueTrackEffectSetLoads calls it after queueing the track/resource/weather effect set TOC loads, and it does nothing. */ void noopTrackEffectQueueHook(void) {

}

/* Free the ground heightmap block, run the descriptor's cleanup callback, and clear the ground state. */ void shutdownGround(void) {
    /* Shut down the ground: free the heightmap pixel block, run the descriptor's cleanup callback, then clear the ground state. */
    #define heightmapData   gFlatHeightmap[2]
    #define cleanupCallback gGroundCleanupCallback
    #define groundDesc      gGroundDesc
    #define groundActive    gGroundActive

    if (heightmapData != 0) {
        ((void (*)(void *))freeNewArrayBlock)((void *)heightmapData);
        heightmapData = 0;
    }
    cleanupCallback(groundDesc);
    cleanupCallback = 0;
    groundDesc = 0;
    groundActive = 0;
    clearSurfaceRecInitFlag();

    #undef groundActive
    #undef groundDesc
    #undef cleanupCallback
    #undef heightmapData
}

/* Load the ground from the track file: forward to initGroundData's non-generate path. */
void initGroundFromTrackFile(int generate) {
    initGroundData(generate);
}

/* No-op stub. */
/* No-op stub called by endWorldCommon after the object/wobject tables are freed. */ void noopWobjectTableCleanupStub(void) {

}

#pragma push
#pragma scheduling invalid_target
/* Resolve a world point to the ground surface: clear the caller's ground-index
 * field, sample the height and terrain type at (x, z), and return the resolved
 * (x, ground height, z) in outPos. */
int resolveGroundSurface(short *groundIndex, const float *queryPos, float *outPos, int outNormal, int *outType) {
    float height;
    int type;
    float worldX;
    float worldZ;
    float outX;
    float outHeight;
    float outZ;

    if (groundIndex != 0) {
        *groundIndex = 0;
    }
    type = 0xFF;
    worldX = queryPos[0];
    worldZ = queryPos[2];
    if (sampleGroundHeight(&height, &type, groundIndex, (float *)outNormal, worldX, worldZ) != 0) {
        if (outType != 0) {
            *outType = type;
        }
        outHeight = height;
        outZ = queryPos[2];
        outX = queryPos[0];
        outPos[1] = outHeight;
        outPos[0] = outX;
        outPos[2] = outZ;
        return 1;
    }
    return 0;
}
#pragma pop
/* Return the shared constant 1.0f, the unity/default factor used by this terrain-overlay code. */
/* Returns the shared 1.0f unity factor (unityOne) used by the terrain-overlay code. */ float getUnityFactor(void) {
    return unityOne;
}

extern float terrainWeights[];
/* Sets the ground-layer blend weight at the given table index. */
/* Sets the ground-layer blend weight at the given table index. */ void setTerrainWeight(int index, float weight) {
    terrainWeights[index] = weight;
}

extern float terrainWeightsAlt[];
/* Store the height-layer weight for an index; getGroundHeight uses it to scale
 * each ground overlay layer's contribution to the sampled terrain height. */
/* Sets the alt ground-layer blend weight at the given index in terrainWeightsAlt. */ void setTerrainWeightAlt(int index, float weight) {
    terrainWeightsAlt[index] = weight;
}

/* Empty stub / no-op placeholder. */
/* Empty no-op placeholder; fn_80202718 calls it when the car-record field is set, and it does nothing. */ void noopStub801DCEF0(void) {

}

extern void *pendingEntryCount;
/* Reset the pending entry count (pendingEntryCount, .sdata2) to 0, emptying the pending queue. */
void resetPendingEntryCount(void) {
    pendingEntryCount = 0;
}

extern void *pendingEntryCount;
/* Reset the active-entry count, emptying the pending value-accumulation queue. */
void clearPendingGroundEntries(void) {
    extern void *pendingEntryCount;
    /* Reset the active-entry count, emptying the pending ground-entry queue. */
    pendingEntryCount = 0;
}

#pragma scheduling invalid_target
#pragma dont_inline on
float groundHeightAt(void) {
    /* Ground-height lookup: returns -1000.0f when no ground is found; surface
       type and normal outputs are not requested.  The target only sets r3-r6,
       leaving the float world coordinates (f1/f2) as whatever the caller left,
       so this calls sampleGroundHeight through a four-argument prototype
       instead of filling in its last two float parameters. */
    float height = -1000.0f;
    ((int (*)(float *, int, int, int))sampleGroundHeight)(&height, 0, 0, 0);
    return height;
}
#pragma dont_inline reset
#pragma scheduling on
 extern double fabs(double);
 extern double lbl_80562B78;
#pragma paired_single off
#pragma opt_common_subs on
#pragma scheduling invalid_target
float getGroundHeightAndNormal(void *arg0, float farg0, float farg1)
{
  extern float lbl_80562B84;
  extern float lbl_80562BBC;
  char *state = (char *) gGroundDesc;
  char *node;
  
  float sp8;
  float var_f31;
  float var_f7;
  float x;
  float z;
  float roundedX;
  float roundedZ;
  float var_f8;
  float normalY;
  float factorZ;
  float factorX;
  int tileX;
  int ix;
  int iz;
  int tileZ;
  int remX;
  
  
  int otherX;
  int deltaZ;
  int deltaX;
  unsigned short tile;
  if ((*((int *) (state + 0x10))) == 0)
  {
    sp8 = 0.0f;
    if (((int (*)(float *, int, int, void *)) sampleGroundHeight)(&sp8, 0, 0, arg0) == 0)
    {
      sp8 = 0.0f;
      if (arg0 != 0)
      {
        ((float *) arg0)[0] = 0.0f;
        ((float *) arg0)[1] = 1.0f;
        ((float *) arg0)[2] = 0.0f;
      }
    }
    var_f31 = sp8;
    goto done;
  }
  x = (*((float *) (state + 8))) * (farg0 + (*((float *) (state + 0))));
  z = (*((float *) (state + 0xC))) * (farg1 + (*((float *) (state + 4))));
  if (x < 0.0f)
  {
    roundedX = x - 0.5f;
  }
  else
  {
    roundedX = 0.5f + x;
  }
  ix = (int) roundedX;
  if (z < 0.0f)
  {
    roundedZ = z - 0.5f;
  }
  else
  {
    roundedZ = 0.5f + z;
  }
  iz = (int) roundedZ;
  tileX = (ix / 32) - gGroundMinX;
  remX = ix - ((ix / 32) * 32);
  ix = iz - ((iz / 32) * 32);
  tileZ = (iz / 32) - gGroundMinZ;
  if ((tileX < 0) || (tileZ < 0))
  {
    node = 0;
  }
  else
    if ((tileX >= 0x60) || (tileZ >= 0x60))
  {
    node = 0;
  }
  else
  {
    tile = *((unsigned short *) ((((char *) gGroundTileIndex) + (tileX * 0xC0)) + (tileZ * 2)));
    if (tile == 0xFFFF)
    {
      node = 0;
    }
    else
    {
      node = ((char *) (*((void **) (state + 0x18)))) + (tile * 0x894);
    }
  }
  if (node == 0)
  {
    if (arg0 != 0)
    {
      float one;
      float zero;
      zero = lbl_80562B84;
      one = unityOne;
      ((float *) arg0)[0] = zero;
      ((float *) arg0)[1] = one;
      ((float *) arg0)[2] = zero;
    }
    var_f31 = lbl_80562B84;
    goto done;
  }
  if (arg0 != 0)
  {
    int deltaX_arm;
    int deltaZ_arm;
    deltaX_arm = remX;
    deltaX_arm <<= 6;
    iz = ((ix ^ 1)) << 1;
    otherX = (remX ^ 1);
    otherX <<= 6;
    deltaZ_arm = ix;
    deltaZ_arm <<= 1;
    var_f31 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaX_arm) + deltaZ_arm) + 8)))));
    var_f8 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaX_arm) + iz) + 8)))));
    var_f7 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + otherX) + deltaZ_arm) + 8)))));
    if ((*((int *) (node + 0x890))) >= 0)
    {
char *layer;

      layer = ((char *) (*((void **) ((char *)gGroundDesc + 0x20)))) + ((*((int *) (node + 0x890))) * 0x810);
      while (layer != 0)
      {
        var_f31 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX_arm + deltaZ_arm) + layer) + 8))))));
        var_f7 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((otherX + deltaZ_arm) + layer) + 8))))));
        var_f8 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX_arm + iz) + layer) + 8))))));
        layer = ((*((int *) (layer + 0x80C))) >= 0) ? (((char *) (*((void **) ((char *)gGroundDesc + 0x20)))) + ((*((int *) (layer + 0x80C))) * 0x810)) : (0);
      }
    }
    var_f7 -= var_f31;
    var_f8 -= var_f31;
    factorX = (remX & 1) ? (lbl_80562BBC) : (unityOne);
    factorX /= *((float *) (state + 8));
    if (ix & 1)
    {
      factorZ = lbl_80562BBC;
    }
    else
    {
      factorZ = unityOne;
    }
    factorZ /= *((float *) (state + 0xC));
    normalY = (float) fabs(factorX * factorZ);
    ((float *) arg0)[0] = (-var_f7) * factorX;
    ((float *) arg0)[2] = (-var_f8) * factorZ;
    ((float *) arg0)[1] = normalY;
    PSVECNormalize((float *) arg0, (float *) arg0);
  }
  else
  {
    deltaZ = ix;
    deltaZ <<= 1;
    deltaX = remX;
    deltaX <<= 6;
    var_f31 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaZ) + deltaX) + 8)))));
    if ((*((int *) (node + 0x890))) >= 0)
    {
char *layer;

      layer = ((char *) (*((void **) ((char *)gGroundDesc + 0x20)))) + ((*((int *) (node + 0x890))) * 0x810);
      while (layer != 0)
      {
        int wIdx = *((int *) (layer + 0x808));
        float h = (*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX + deltaZ) + layer) + 8)))));
        int next = *((int *) (layer + 0x80C));
        var_f31 += terrainWeights[wIdx] * h;
        layer = (next >= 0) ? (((char *) (*((void **) ((char *)gGroundDesc + 0x20)))) + (next * 0x810)) : (0);
      }
    }
  }
  done:
  return var_f31;

}
extern float s_floatEpsilon[];
#pragma push
#pragma cplusplus on
#pragma scheduling 603
#pragma opt_propagation on
#pragma opt_unroll_loops on
#pragma use_lmw_stmw off
#pragma auto_inline on
#pragma dont_inline off
#pragma inline_depth(8)
static inline double fabs_msl(double x) { return __fabs(x); }
static inline float fabsf_msl(float x) { return fabs_msl(x); }
/* Queue one pending ground entry at world (x, z): probe every one of the 75
 * terrain overlay layers (each alone, the others zeroed), keep the 3 whose
 * height deltas are largest, and store the caller's value adjusted from the
 * current height to the layer-free base height. flushPendingGroundEntries later flushes
 * the queue with the live weights. When no layer affects the point (all
 * deltas within float epsilon), the taken slot is released right away. */
extern "C" void queueGroundLayerInfluence(float *value, int flag, float x, float z)
{
    /* One 0x20-byte slot of the pending queue (pendingEntries): the float
     * flushPendingGroundEntries accumulates into, the base height, and the 3 terrain
     * layers with the largest influence. */
    struct Slot {
        float *value;
        float base;
        struct {
            int layer;
            float weight;
        } layers[3];
    };
    Slot *slot;
    float savedWeights[75];
    float heightWithLayers;
    float baseHeight;
    float layerDelta;
    int i, j;
    int fillCount;
    int hasInfluence;

    /* Take the next queue slot. */
    {
        int depth = (int)pendingEntryCount;
        pendingEntryCount = (void *)(depth + 1);
        slot = (Slot *)(pendingEntries + depth * 0x20);
    }
    slot->value = value;
    heightWithLayers = ((float (*)(float, float))groundHeightAt)(x, z);

    /* Zero every overlay weight so groundHeightAt returns the layer-free
       base height; the old weights are saved for the restore below. */
    for (i = 0; i < 75; i++) {
        savedWeights[i] = terrainWeights[i];
        terrainWeights[i] = 0.0f;
    }

    baseHeight = ((float (*)(float, float))groundHeightAt)(x, z);
    if (flag == 0) {
        heightWithLayers = baseHeight;
    }
    /* The caller's value, shifted from the current height to the base one. */
    slot->base = baseHeight + (*value - heightWithLayers);

    fillCount = 0;
    for (i = 0; i < 3; i++) {
        slot->layers[i].layer = fillCount;
        slot->layers[i].weight = 0.0f;
    }

    /* Enable one layer at a time and measure its height delta; keep the 3
       largest |deltas|, replacing the smallest when the entry set is full. */
    for (flag = 0; flag < 75; flag++) {
        terrainWeights[flag] = 1.0f;
        layerDelta = ((float (*)(float, float))groundHeightAt)(x, z) - baseHeight;
        if (!(fabsf_msl(layerDelta) <= s_floatEpsilon[0])) {
            if (fillCount >= 3) {
                int smallest = -1;
                float minimum = 0.0f;
                for (j = 0; j < 3; j++) {
                    if (smallest < 0 || fabsf_msl(slot->layers[j].weight) < fabsf_msl(minimum)) {
                        smallest = j;
                        minimum = slot->layers[j].weight;
                    }
                }
                if (fabsf_msl(slot->layers[smallest].weight) < fabsf_msl(layerDelta)) {
                    slot->layers[smallest].weight = layerDelta;
                    slot->layers[smallest].layer = flag;
                }
            } else if (fillCount < 3) {
                slot->layers[fillCount].layer = flag;
                slot->layers[fillCount].weight = layerDelta;
                fillCount++;
            }
        }
        terrainWeights[flag] = 0.0f;
    }

    for (i = 0; i < 75; i++) {
        terrainWeights[i] = savedWeights[i];
    }

    hasInfluence = 0;
    for (i = 0; i < 3; i++) {
        if (!(fabsf_msl(slot->layers[i].weight) <= s_floatEpsilon[0])) {
            hasInfluence = 1;
        }
    }
    if (!hasInfluence) {
        /* No layer touches this point: release the slot just taken. */
        pendingEntryCount = (void *)((int)pendingEntryCount - 1);
    }
}
#pragma pop

extern int loadTrackGround(void);
extern int buildProceduralGround(void);
/* For each queued 0x20-byte slot, recompute the caller's value as its base height plus the three stored layer weights times the live terrainWeights of their layers, and store it through the slot's value pointer. */ void flushPendingGroundEntries(void) {
    /* Write out computed float values for each 0x20-byte entry by combining a base
       value with three indexed terms from terrainWeights. */
    unsigned char *entry = pendingEntries;
    int i = 0;
    while (i < (int)pendingEntryCount) {
        int index0 = *(int *)(entry + 8);
        int index1 = *(int *)(entry + 0x10);
        int index2 = *(int *)(entry + 0x18);
        float value = *(float *)(entry + 4);
        value += *(float *)(entry + 0xC) * terrainWeights[index0];
        value += *(float *)(entry + 0x14) * terrainWeights[index1];
        value += *(float *)(entry + 0x1C) * terrainWeights[index2];
        *(float *)*(int *)entry = value;
        entry += 0x20;
        i++;
    }
}

extern float lbl_80562B84;
extern float groundHeightAt(void);
#pragma scheduling invalid_target
// Query the base ground height at (x, z) with every terrain weight temporarily
// zeroed, then restore the weights. With the weights cleared, the height lookup
// (groundHeightAt) returns the unmodified terrain height, which is what this
// function hands back (in f1 from the call).
/* Sample the base ground height at (x, z) with terrain weights temporarily zeroed, then restore them. */ float sampleBaseGroundHeight(float x, float z) {
    float savedWeights[75];
    int i, j;

    for (i = 0; i < 72; i += 8) {
        savedWeights[i + 0] = terrainWeights[i + 0];
        terrainWeights[i + 0] = 0.0f;
        savedWeights[i + 1] = terrainWeights[i + 1];
        terrainWeights[i + 1] = 0.0f;
        savedWeights[i + 2] = terrainWeights[i + 2];
        terrainWeights[i + 2] = 0.0f;
        savedWeights[i + 3] = terrainWeights[i + 3];
        terrainWeights[i + 3] = 0.0f;
        savedWeights[i + 4] = terrainWeights[i + 4];
        terrainWeights[i + 4] = 0.0f;
        savedWeights[i + 5] = terrainWeights[i + 5];
        terrainWeights[i + 5] = 0.0f;
        savedWeights[i + 6] = terrainWeights[i + 6];
        terrainWeights[i + 6] = 0.0f;
        savedWeights[i + 7] = terrainWeights[i + 7];
        terrainWeights[i + 7] = 0.0f;
    }
    {
        float *p = terrainWeights + i;
        float *q = savedWeights + i;
        q[0] = p[0];
        p[0] = 0.0f;
        q[1] = p[1];
        p[1] = 0.0f;
        q[2] = p[2];
        p[2] = 0.0f;
    }

    ((float (*)(float, float))groundHeightAt)(x, z);

    for (j = 0; j < 72; j += 24) {
        terrainWeights[j + 0] = savedWeights[j + 0];
        terrainWeights[j + 1] = savedWeights[j + 1];
        terrainWeights[j + 2] = savedWeights[j + 2];
        terrainWeights[j + 3] = savedWeights[j + 3];
        terrainWeights[j + 4] = savedWeights[j + 4];
        terrainWeights[j + 5] = savedWeights[j + 5];
        terrainWeights[j + 6] = savedWeights[j + 6];
        terrainWeights[j + 7] = savedWeights[j + 7];
        terrainWeights[j + 8] = savedWeights[j + 8];
        terrainWeights[j + 9] = savedWeights[j + 9];
        terrainWeights[j + 10] = savedWeights[j + 10];
        terrainWeights[j + 11] = savedWeights[j + 11];
        terrainWeights[j + 12] = savedWeights[j + 12];
        terrainWeights[j + 13] = savedWeights[j + 13];
        terrainWeights[j + 14] = savedWeights[j + 14];
        terrainWeights[j + 15] = savedWeights[j + 15];
        terrainWeights[j + 16] = savedWeights[j + 16];
        terrainWeights[j + 17] = savedWeights[j + 17];
        terrainWeights[j + 18] = savedWeights[j + 18];
        terrainWeights[j + 19] = savedWeights[j + 19];
        terrainWeights[j + 20] = savedWeights[j + 20];
        terrainWeights[j + 21] = savedWeights[j + 21];
        terrainWeights[j + 22] = savedWeights[j + 22];
        terrainWeights[j + 23] = savedWeights[j + 23];
    }
    {
        float *p = terrainWeights + j;
        float *q = savedWeights + j;
        p[0] = q[0];
        p[1] = q[1];
        p[2] = q[2];
    }
}
extern int gGroundMinX;
extern int gGroundMinZ;
extern unsigned short gGroundTileIndex[];
extern float lbl_80562B64, lbl_80562B84;
extern double lbl_80562B78;
#pragma push
#pragma paired_single off
#pragma opt_common_subs on
#pragma scheduling invalid_target
/* Collect the ids (GroundLayer.tableIndex) of the overlay layers covering the
 * ground cell under world (worldX, worldZ) that stand taller than `threshold`
 * there, writing at most `maxIds` of them to outIds and returning how many were
 * written.  Returns 0 for untiled ground or a point no tile covers. */
int collectGroundLayersAboveHeight(int context, int *outIds, int maxIds, float worldX, float worldZ, float threshold)
{
  int mapX;
  int mapZ;
  int cellX;
  int cellZ;
  GroundDesc *ground = (GroundDesc *) gGroundDesc;
  int tileCoordX;
  int tileCoordZ;
  int cellInTileX;
  int cellInTileZ;
  unsigned short tileId;
  char *node;
  int firstLayer;
  int nextLayer;
  int count;
  float gridX;
  float gridZ;
  float roundedX;
  float roundedZ;
  char *layer;
  if (ground->tiled == 0)
  {
    return 0;
  }
  gridX = ground->scaleX * (worldX + ground->offsetX);
  gridZ = ground->scaleZ * (worldZ + ground->offsetZ);
  roundedX = (gridX < lbl_80562B84) ? (gridX - lbl_80562B64) : (lbl_80562B64 + gridX);
  cellX = (int) roundedX;
  roundedZ = (gridZ < lbl_80562B84) ? (gridZ - lbl_80562B64) : (lbl_80562B64 + gridZ);
  cellZ = (int) roundedZ;
  if ((cellX < 0) || (cellZ < 0))
  {
    return 0;
  }

  tileCoordX = (cellX / 32);
  tileCoordZ = cellZ / 32;
  mapX = tileCoordX - gGroundMinX;
  cellInTileX = cellX - (tileCoordX * 32);
  cellInTileZ = cellZ - (tileCoordZ * 32);
  mapZ = tileCoordZ - gGroundMinZ;
  if ((mapX < 0) || (mapZ < 0))
  {
    node = 0;
  }
  else if ((mapX >= 0x60) || (mapZ >= 0x60))
  {
    node = 0;
  }
  else
  {
    tileId = ((unsigned short (*)[0x60])gGroundTileIndex)[mapX][mapZ];
    if (tileId == 0xFFFF)
    {
      node = 0;
    }
    else
    {
      int nodeOffset;
      nodeOffset = tileId * 0x894;
      node = (char *) ground->nodes + nodeOffset;
    }
  }
  if (node == 0)
  {
    return 0;
  }
  firstLayer = *((int *) (node + 0x890));
  count = 0;
  if (firstLayer >= 0)
  {
    layer = (char *) ground->layers + firstLayer * 0x810;
    do {
      GroundLayer *overlay = (GroundLayer *) layer;
      float layerHeight = (float) fabs(overlay->baseHeight + overlay->heightScale * (float) overlay->samples[cellInTileX][cellInTileZ]);
      if ((layerHeight > threshold) && (count < maxIds))
      {
        outIds[count++] = overlay->tableIndex;
      }
      nextLayer = overlay->next;
      if (nextLayer < 0) { break; }
      layer = *((char **)((char *) gGroundDesc + 0x20)) + (nextLayer * 0x810);
    } while (1);
  }
  return count;
}
/* Ground height at a world X/Z position: rounds the scaled coordinates into a
 * grid cell, finds the covering tile's node, and sums the weighted overlay
 * layers chained from that node.  Returns 0 when no tile covers the point. */
float getGroundHeight(float worldX, float worldZ)
{
  int mapX;
  int mapZ;
  int cellX;
  int cellZ;
  int tileCoordX;
  int tileCoordZ;
  GroundDesc *ground = (GroundDesc *) gGroundDesc;
  int cellInTileX;
  int cellInTileZ;
  unsigned short tileId;
  char *node;
  int firstLayer;
  unsigned short heightSample;
  int nextLayer;
  int weightIndex;
  float gridX;
  float gridZ;
  float roundedX;
  float roundedZ;
  float layerContribution;
  float height;
  char *layer;
  if (ground->tiled == 0)
  {
    return lbl_80562B84;
  }
  gridX = ground->scaleX * (worldX + ground->offsetX);
  gridZ = ground->scaleZ * (worldZ + ground->offsetZ);
  roundedX = (gridX < lbl_80562B84) ? (gridX - lbl_80562B64) : (lbl_80562B64 + gridX);
  cellX = (int) roundedX;
  roundedZ = (gridZ < lbl_80562B84) ? (gridZ - lbl_80562B64) : (lbl_80562B64 + gridZ);
  cellZ = (int) roundedZ;
  if ((cellX < 0) || (cellZ < 0))
  {
    return lbl_80562B84;
  }
  tileCoordX = cellX / 32;
  tileCoordZ = cellZ / 32;
  mapX = tileCoordX - gGroundMinX;
  cellInTileX = cellX - (tileCoordX * 32);
  cellInTileZ = cellZ - (tileCoordZ * 32);
  mapZ = tileCoordZ - gGroundMinZ;
  if ((mapX < 0) || ((tileCoordZ - gGroundMinZ) < 0))
  {
    node = 0;
  }
  else if ((mapX >= 0x60) || (mapZ >= 0x60))
  {
    node = 0;
  }
  else
  {
    tileId = ((unsigned short (*)[0x60])gGroundTileIndex)[mapX][mapZ];
    if (tileId == 0xFFFF)
    {
      node = 0;
    }
    else
    {
      node = (char *) ground->nodes + (tileId * 0x894);
    }
  }
  if (node == 0)
  {
    return lbl_80562B84;
  }
  firstLayer = *((int *) (node + 0x890));
  height = lbl_80562B84;
  if (firstLayer >= 0)
  {
    layer = (char *) ground->layers + firstLayer * 0x810;
    do {
      GroundLayer *overlay = (GroundLayer *) layer;
      weightIndex = overlay->tableIndex;
      heightSample = overlay->samples[cellInTileX][cellInTileZ];
      nextLayer = overlay->next;
      layerContribution = overlay->baseHeight + overlay->heightScale * (float) heightSample;
      height += layerContribution * terrainWeightsAlt[weightIndex];
      if (nextLayer < 0) { break; }
      layer = *((char **)((char *) ground + 0x20)) + (nextLayer * 0x810);
    } while (1);
  }
  return height;
}
#pragma pop

extern float unityOne;
extern float lbl_80562BB8;
extern int freeNewArrayBlock(void);
extern int clearSurfaceRecInitFlag(void);
extern int gFlatHeightmap[];
extern int gGroundDesc;
extern void (*gGroundCleanupCallback)(int);
extern char gGroundActive;
