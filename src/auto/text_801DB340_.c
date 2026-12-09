#include "math.h"

extern void Abend_Log(const char *, ...);
extern void fn_801D02B0(void);
extern void fn_801DCD28(int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80562B70;
extern float lbl_80562BB8;
extern int lbl_80446F08[];
extern int lbl_8055E990;
extern void (*lbl_8055E994)(int);
extern char lbl_8055E9A4;
extern int lbl_8055E998;
extern char lbl_80339468[];
extern unsigned char lbl_80446F18[];
extern int freeNewArrayBlock(void);
extern int fn_801D049C(void);
extern int lbl_8055E99C;
extern int lbl_8055E9A0;
extern unsigned short lbl_80442708[];
extern float terrainWeights[];
extern double lbl_80562B78;
extern int fn_801DB348();
extern float fn_801DB398(float grid[4][4], float, float);
extern void *memset(void *, int, unsigned int);
extern char lbl_803393B8[];
extern char lbl_803393E0[];
extern void Abend_Panic(const char *, ...);

/* The ground descriptor block lbl_8055E990 points at (0x34 bytes).  It comes
 * from the "track.gnd" resource, byte-swapped and rebased by fn_801DC32C, or
 * is built procedurally by fn_801DCA60 (which leaves the tile tables empty,
 * so only the flat heightmap at lbl_80446F08 is used). */
typedef struct GroundDesc {
    /* 0x00 */ float offsetX;   /* world X added before scaling to grid cells */
    /* 0x04 */ float offsetZ;   /* world Z added before scaling to grid cells */
    /* 0x08 */ float scaleX;    /* grid cells per world unit, X */
    /* 0x0C */ float scaleZ;    /* grid cells per world unit, Z */
    /* 0x10 */ int tiled;       /* 0: flat heightmap only, see fn_801DB348 */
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
extern float fn_801DB514(float grid[4][4], void *, float, float);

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
    if (*(int *)((char *)lbl_8055E990 + 0x10) == 0) {
        return fn_801DB348(x, y, out_h, out_type, arg4);
    }
    divX = x / 32;
    divY = y / 32;
    tileX = divX - lbl_8055E99C;
    remX = x - divX * 32;
    remZ = y - divY * 32;
    tileZ = divY - lbl_8055E9A0;
    if (tileX < 0 || tileZ < 0) {
        node = 0;
    } else if (tileX >= 0x60 || tileZ >= 0x60) {
        node = 0;
    } else {
        tile = ((unsigned short (*)[0x60])lbl_80442708)[tileX][tileZ];
        if (tile == 0xFFFF) {
            node = 0;
        } else {
            node = *(char **)((char *)lbl_8055E990 + 0x18) + tile * 0x894;
        }
    }
    if (node == 0) {
        return 0;
    }
    h = *(float *)(node + 0) + *(float *)(node + 4) * (float)*(unsigned short *)((remX * 64 + (remZ * 2 + node)) + 8);
    next = *(int *)(node + 0x890);
    if (next >= 0) {
        layer = *(char **)((char *)lbl_8055E990 + 0x20) + next * 0x810;
        while (layer != 0) {
            h += terrainWeights[*(int *)(layer + 0x808)] * (*(float *)(layer + 0) + *(float *)(layer + 4) * (float)*(unsigned short *)(((remX * 64 + remZ * 2) + layer) + 8));
            next = *(int *)(layer + 0x80C);
            layer = next >= 0 ? *(char **)((char *)lbl_8055E990 + 0x20) + next * 0x810 : 0;
        }
    }
    sum = 0;
    type_p = *(unsigned char **)((char *)lbl_8055E990 + 0x30) + *(int *)(node + 0x810 + remZ * 4);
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

/* Callback wrapper: forward to fn_801DB13C with the pointer backed up to its enclosing structure (userData - 4). */
void fn_801DB340(int userData) { fn_801DB13C(userData - 4); }

#pragma auto_inline off
#pragma dont_inline on
#pragma scheduling invalid_target
/* Sample the flat heightmap at grid cell (x, y) with power-of-two wrapping: write the height to *outHeight and 0 to *outType, returning 1. */
int fn_801DB348(int x, int y, float *outHeight, int *outType, void *unused) {
    int width, height;
    float *data;
    (void)unused;
    if (outType != 0) {
        *outType = 0;
    }
    width = lbl_80446F08[0];
    height = lbl_80446F08[1];
    data = (float *)lbl_80446F08[2];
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
#pragma push
#pragma processor 750
#pragma opt_common_subs off
float fn_801DB398(float grid[4][4], float t, float u) {
    float values[4];
    float *src = (float *)grid;
    int qq;
    float dp21;
    for (qq = 0; qq < 4; qq++) {
        float c3t, p0, p1, dp20, sum, dp31, half20, twice20, half31, twice21, p2, p3, coeff3, coeff2, t3, t2;
        p2 = src[8];
        p0 = src[0];
        p1 = src[4];
        dp20 = p2 - p0;
        p3 = src[12];
        dp31 = p3 - p1;
        half20 = lbl_80562B64 * dp20;
        twice20 = lbl_80562B68 * half20;
        half31 = lbl_80562B64 * dp31;
        c3t = lbl_80562B6C * (dp21 = p2 - p1);
        sum = half20 + half31;
        twice21 = lbl_80562B68 * dp21;
        coeff3 = c3t - twice20;
        coeff2 = sum - twice21;
        t2 = t * t;
        t3 = t2 * t;
        coeff3 = coeff3 - half31;
        values[qq] = (coeff2 * t3 + coeff3 * t2) + half20 * t + p1;
        src++;
    }
    {
        float p2 = values[2];
        float u2 = u * u;
        float p0 = values[0];
        float p1 = values[1];
        float dp20 = p2 - p0;
        float half20 = lbl_80562B64 * dp20;
        float dp21b = p2 - p1;
        float p3 = values[3];
        float u3 = u2 * u;
        float dp31 = p3 - p1;
        float twice20 = lbl_80562B68 * half20;
        float half31 = lbl_80562B64 * dp31;
        float c3t = lbl_80562B6C * dp21b;
        float sum = half20 + half31;
        float twice21 = lbl_80562B68 * dp21b;
        float coeff3 = c3t - twice20;
        float coeff2 = sum - twice21;
        coeff3 = coeff3 - half31;
        return (coeff2 * u3 + coeff3 * u2) + half20 * u + p1;
    }
}
#pragma pop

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
float fn_801DB514(float grid[4][4], void *out, float t, float u)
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
  for (i = 0; i < 4; i++)
  {
    b[i] = eval_spline(&grid[0][i], 4, t, &a[i]);
  }

  height = eval_spline(b, 1, u, &deriv_u);
  temp = lbl_80562B70 / (*((float *) (((char *) lbl_8055E990) + 8)));
  normal[1] = temp;
  normal[2] = (0, -deriv_u);
  normal[0] = -eval_spline(a, 1, u, 0);
  PSVECNormalize(normal, normal);
  ((float *) out)[0] = normal[0];
  ((float *) out)[1] = normal[1];
  ((float *) out)[2] = normal[2];
  return height;
}
extern int fn_801DB348(int, int, float *, int *, void *);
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
        *arg2 = fn_801DB514(grid, arg5, farg0, farg1);
    } else {
        *arg2 = fn_801DB398(grid, farg0, farg1);
    }
    return 1;
}
/* Ground height at a world position: turns (world_x, world_z) into the ground
 * descriptor's grid cells, and has interpolateGroundCells bicubically interpolate the 4x4
 * cells around the floor of that point with the fraction inside the cell.
 * Also reports the terrain type and, when out_normal is set, the surface
 * normal.  Returns 0 when no tile covers the position. */
/* Ground height at a world position: bicubically interpolates the 4x4 ground-tile patch around the cell containing (world_x, world_z). */ int sampleGroundHeight(float *out_height, int *out_type, void *unused, float *out_normal, float world_x, float world_z) {
    GroundDesc *desc = (GroundDesc *)lbl_8055E990;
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
void fn_801DC32C(void *base)
{
  unsigned char *arg0 = base;
  int i;
  long j;
  long k;
  int minX;
  int minZ;
  int maxX;
  int maxZ;
  unsigned char *node;
  unsigned char *p;
  unsigned char *q;
  p = arg0;
  for (i = 0; i < 13; i++)
  {
    swap32(p);
    p += 4;
  }

  *((int *) (arg0 + 0x18)) += (int) arg0;
  *((int *) (arg0 + 0x20)) += (int) arg0;
  *((int *) (arg0 + 0x28)) += (int) arg0;
  *((int *) (arg0 + 0x30)) += (int) arg0;
  memset(lbl_80442708, -1, 0x4800);
  lbl_8055E9A0 = 0;
  lbl_8055E99C = 0;
  minX = 0;
  minZ = 0;
  maxX = 0;
  maxZ = 0;
  for (i = 0; i < (*((int *) (arg0 + 0x14))); i++)
  {
    node = (*((unsigned char **) arg0)) + ((i + 0x18) * 0x894);
    swap32(node);
    swap32(node + 4);
    for (j = 0; j < 32; j++)
    {
      q = (void *) (8 + ((s32) node));
      for (k = 0; k < 32; k++)
      {
        swap16(q + (j * 2));
        q += 0x40;
      }

    }

    swap32(node + 0x808);
    swap32(node + 0x80C);
    p = (void *) ((0x810) + (s32) node);
    for (k = 0; k < 8; k++)
    {
      swap32(p);
      swap32(p + 4);
      swap32(p + 8);
      swap32(p + 12);
      p += 16;
    }

    swap32(node + 0x890);
    if (i == 0)
    {
      lbl_8055E99C = (minX = (maxX = *((int *) (node + 0x808))));
      lbl_8055E9A0 = (minZ = (maxZ = *((int *) (node + 0x80C))));
    }
    else
    {
      minX = lbl_8055E99C;
      if ((*((int *) (node + 0x808))) < minX)
      {
        minX = *((int *) (node + 0x808));
      }
      lbl_8055E99C = minX;
      minZ = lbl_8055E9A0;
      if ((*((int *) (node + 0x80C))) < minZ)
      {
        minZ = *((int *) (node + 0x80C));
      }
      lbl_8055E9A0 = minZ;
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

  Abend_Log(lbl_803393B8, maxX - minX, maxZ - minZ);
  for (i = 0; i < (*((int *) (arg0 + 0x14))); i++)
  {
    node = (*((unsigned char **) (arg0 + 0x18))) + (i * 0x894);
    if (((((*((int *) (node + 0x808))) < lbl_8055E99C) || ((*((int *) (node + 0x80C))) < lbl_8055E9A0)) || (((*((int *) (node + 0x808))) - lbl_8055E99C) >= 0x60)) || (((*((int *) (node + 0x80C))) - lbl_8055E9A0) >= 0x60))
    {
      fn_802E317C(lbl_803393E0, (*((int *) (node + 0x808))) - lbl_8055E99C, (*((int *) (node + 0x80C))) - lbl_8055E9A0, 0x60, 0x60);
    }
    ((unsigned short (*)[0x60]) lbl_80442708)[(*((int *) (node + 0x808))) - lbl_8055E99C][(*((int *) (node + 0x80C))) - lbl_8055E9A0] = i;
  }

  for (i = 0; i < (*((int *) (arg0 + 0x1C))); i++)
  {
    node = (*((unsigned char **) (arg0 + 0x20))) + (i * 0x810);
    swap32(node);
    swap32(node + 4);
    for (j = 0; j < 32; j++)
    {
      q = (void *) ((8) + (s32) node);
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
#pragma opt_unroll_loops reset
extern void *fn_8012E96C(const char *);
extern void *getResourceData(const char *, u32, s32 *, void *, void *, u8 *);
extern void Abend_Panic(const char *, ...);
extern void fn_801DC32C(void *);
extern char lbl_8033940C[];
extern char lbl_80339418[];
#pragma auto_inline off
#pragma scheduling invalid_target
/* Load the ground resource "track.gnd" (tag 'Grnd'), log a version/size mismatch if reported, and free the buffer when flagged. */
int fn_801DC9B0(void) {
    char *path = lbl_8033940C;
    s32 size = 0;
    u8 flag;
    int result;

    fn_8012E96C(path);
    result = (int)getResourceData(path, 0x47726E64, &size, 0, 0, &flag);
    if (result != 0) {
        if (size != 0) {
            Abend_Panic(lbl_80339418, path, size, 0);
        }
        if (flag != 0) {
            fn_801DC32C((void *)result);
        }
    }
    return result;
}
#pragma scheduling on

#pragma paired_single reset
/* Release a resource reference (tail-calls the resource manager's release path). */
void fn_801DCA5C(void) {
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
#pragma opt_propagation off
int fn_801DCA60(void)
{
  float *object;
  float pi;
  float amplitude;
  float zero;
  float range;
  float offset;
  float one;
  float peak;
  float maxR;
  float minR;
  float falloff;
  float scale;
  float val;
  float size;
  float power;
  float radius;
  float factor;
  float sum;
  float amp;
  float base;
  int col;
  int row2;
  int row;
  int col2;
  int offsetRow;
  int dx;
  int dz;
  int octave;
  lbl_80446F08[1] = 256;
  lbl_80446F08[0] = 256;
  object = (float *) operatorNew(0x34, lbl_80339444);
  memset(object, 0, 0x34);
  scale = lbl_80562B80 * lbl_80562B60;
  size = scale * lbl_80562B64;
  object[0] = size;
  object[1] = size;
  size = ((float) ((0, lbl_80446F08))[0]) / scale;
  object[3] = size;
  object[2] = size;
  do
  {
    lbl_80446F08[2] = (int) operatorNewArray((lbl_80446F08[0] * lbl_80446F08[1]) * 4, lbl_80339458);  falloff = lbl_80562BA8; range = lbl_80562B98; peak = lbl_80562B90; offset = lbl_80562B94; one = lbl_80562B70; zero = lbl_80562B84; amplitude = lbl_80562B9C; maxR = lbl_80562B8C; minR = lbl_80562B88; row = 0;
  }
  while (0);
  row2 = 0; offsetRow = 0;
  while (row < lbl_80446F08[0])
  { pi = lbl_80562BA4;
    dz = row - 128;
    col2 = 0; col = 0;
    while (col < lbl_80446F08[1])
    {
      dx = col - 128;
      val = lbl_80562B84;
      factor = lbl_80562B70;
      radius = (((float) dx) * ((float) dx)) + (((float) dz) * ((float) dz));
      if ((radius > minR) && (radius < maxR))
      {
        radius = (float) mslSqrt(radius);
        if (radius > peak)
        {
          if (1)
          {
          }
          radius = peak - (radius - peak);
        }
        radius = (radius - offset) / range;
        if (one < radius)
        {
          radius = one;
        }
        radius = (radius > zero) ? (radius) : (zero);
        factor = one + (radius * amplitude);
      }
      dx = lbl_80446F08[0];
      amp = lbl_80562BA0;
      octave = dx / 2;
      power = falloff * factor;
      while (octave > 16)
      {
        base = val;
        sum = amp * (one + ((float) sin(pi * (((float) row2) / ((float) octave)))));
        val = sum + base;
        val += amp * (one + ((float) cos(((double) pi) * (((float) col2) / ((float) octave)))));
        amp *= power;
        octave /= 2;
      }

      col2 += 2;
      ((float *) lbl_80446F08[2])[(col * dx) + row] = (double) val;
      col++;
    }

    row2 += 2;
    row++;
    offsetRow += (0, 4);
  }

  return (int) object;
}
#pragma opt_propagation reset

void fn_801DCD24(void) {
    /* Thunk: calls the shared free/deallocate helper. */
    fn_80128668();
}

#pragma scheduling invalid_target
/* Initialize ground/terrain data: load track.gnd when arg0 is 0, otherwise generate terrain; set update callback and flags. */
void fn_801DCD28(int arg0) {
    lbl_8055E998 = 0;
    if (arg0 == 0) {
        Abend_Log(lbl_80339468, lbl_8055E990 = fn_801DC9B0());
        lbl_8055E994 = (void (*)(int))fn_801DCA5C;
    } else {
        lbl_8055E990 = fn_801DCA60();
        lbl_8055E994 = (void (*)(int))fn_801DCD24;
    }
    lbl_8055E9A4 = 1;
    fn_801D02B0();
}
#pragma scheduling on
/* Empty stub / no-op placeholder. */
void fn_801DCDA0(void) {

}

void fn_801DCDA4(void) {
    /* Shut down the ground: free the heightmap pixel block, run the descriptor's cleanup callback, then clear the ground state. */
    #define heightmapData   lbl_80446F08[2]
    #define cleanupCallback lbl_8055E994
    #define groundDesc      lbl_8055E990
    #define groundActive    lbl_8055E9A4

    if (heightmapData != 0) {
        ((void (*)(void *))freeNewArrayBlock)((void *)heightmapData);
        heightmapData = 0;
    }
    cleanupCallback(groundDesc);
    cleanupCallback = 0;
    groundDesc = 0;
    groundActive = 0;
    fn_801D049C();

    #undef groundActive
    #undef groundDesc
    #undef cleanupCallback
    #undef heightmapData
}

/* Wrapper that calls the ground/collision init routine with no explicit argument. */
void fn_801DCE0C(void) {
    ((void (*)(void))fn_801DCD28)();
}

/* No-op stub. */
void fn_801DCE10(void) {

}

#pragma push
#pragma scheduling invalid_target
int resolveGroundSurface(short *groundIndex, const float *queryPos, float *outPos, int outNormal, int *outType) {
    float height;
    int type;
    float worldX;
    float worldZ;
    float outX;
    float outHeight;
    float outZ;

    /* Resolve a world point to the ground surface: clear the caller's ground-index
     * field, sample the height and terrain type at (x, z), and return the resolved
     * (x, ground height, z) in outPos. */
    if (groundIndex != 0) {
        *groundIndex = 0;
    }
    type = 0xFF;
    worldX = queryPos[0];
    worldZ = queryPos[2];
    if (((int (*)(float *, int *, short *, int, float, float))sampleGroundHeight)((float *)&height, &type, groundIndex, outNormal, worldX, worldZ) != 0) {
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
float fn_801DCEC0(void) {
    return lbl_80562B70;
}

extern float terrainWeights[];
/* Sets the ground-layer blend weight at the given table index. */
void fn_801DCEC8(int index, float weight) {
    terrainWeights[index] = weight;
}

extern float lbl_804425DC[];
/* Store the height-layer weight for an index; getGroundHeight uses it to scale
 * each ground overlay layer's contribution to the sampled terrain height. */
void fn_801DCEDC(int weightIndex, float weight) {
    lbl_804425DC[weightIndex] = weight;
}

/* Empty stub / no-op placeholder. */
void fn_801DCEF0(void) {

}

extern void *lbl_8055E9A8;
void fn_801DCEF4(void) {
    /* Reset the active-entry count, emptying the pending value-accumulation queue. */
#define sActiveEntryCount lbl_8055E9A8
    sActiveEntryCount = 0;
#undef sActiveEntryCount
}

extern void *lbl_8055E9A8;
/* Reset the active-entry count, emptying the pending value-accumulation queue. */
void fn_801DCF00(void) {
    #define sActiveEntryCount lbl_8055E9A8
    sActiveEntryCount = 0;
    #undef sActiveEntryCount
}

#pragma scheduling invalid_target
#pragma dont_inline on
float fn_801DCF0C(void) {
    /* Ground-height lookup at the incoming world (x, z): returns -1000.0f when
       no ground is found. Surface type and normal outputs are not requested. */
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
float fn_801DCF48(void *arg0, float farg0, float farg1)
{
  extern float lbl_80562B84;
  extern float lbl_80562BBC;
  char *state = (char *) lbl_8055E990;
  char *layer;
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
  int remZ;
  int otherZ;
  int otherX;
  int deltaZ;
  int deltaX;
  unsigned short tile;
  if ((*((int *) (state + 0x10))) == 0)
  {
    sp8 = lbl_80562B84;
    if (((int (*)(float *, int, int, void *)) sampleGroundHeight)(&sp8, 0, 0, arg0) == 0)
    {
      sp8 = lbl_80562B84;
      if (arg0 != 0)
      {
        float zero;
        float one;
        zero = lbl_80562B84;
        one = lbl_80562B70;
        ((float *) arg0)[0] = zero;
        ((float *) arg0)[1] = one;
        ((float *) arg0)[2] = zero;
      }
    }
    var_f31 = sp8;
    goto done;
  }
  x = (*((float *) (state + 8))) * (farg0 + (*((float *) (state + 0))));
  z = (*((float *) (state + 0xC))) * (farg1 + (*((float *) (state + 4))));
  if (x < lbl_80562B84)
  {
    do { do { roundedX = x - lbl_80562B64; } while (0); } while (0);
  }
  else
  {
    do { roundedX = lbl_80562B64 + x; } while (0);
  }
  ix = (int) roundedX;
  if (z < lbl_80562B84)
  {
    roundedZ = z - lbl_80562B64;
  }
  else
  {
    roundedZ = lbl_80562B64 + z;
  }
  iz = (int) roundedZ;
  tileX = (ix / 32) - lbl_8055E99C;
  remX = ix - ((ix / 32) * 32);
  remZ = iz - ((iz / 32) * 32);
  tileZ = (iz / 32) - lbl_8055E9A0;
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
    tile = *((unsigned short *) ((((char *) lbl_80442708) + (tileX * 0xC0)) + (tileZ * 2)));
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
      one = lbl_80562B70;
      ((float *) arg0)[0] = zero;
      ((float *) arg0)[1] = one;
      ((float *) arg0)[2] = zero;
    }
    var_f31 = lbl_80562B84;
    goto done;
  }
  if (arg0 != 0)
  {
    deltaX = remX << 6;
    otherZ = (remZ ^ 1) << 1;
    otherX = (remX ^ 1) << 6;
    deltaZ = remZ << 1;
    var_f31 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaX) + deltaZ) + 8)))));
    var_f8 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaX) + otherZ) + 8)))));
    var_f7 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + otherX) + deltaZ) + 8)))));
    if ((*((int *) (node + 0x890))) >= 0)
    {
      layer = ((char *) (*((void **) ((char *)lbl_8055E990 + 0x20)))) + ((*((int *) (node + 0x890))) * 0x810);
      while (layer != 0)
      {
        var_f31 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX + deltaZ) + layer) + 8))))));
        var_f7 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((otherX + deltaZ) + layer) + 8))))));
        var_f8 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX + otherZ) + layer) + 8))))));
        layer = ((*((int *) (layer + 0x80C))) >= 0) ? (((char *) (*((void **) ((char *)lbl_8055E990 + 0x20)))) + ((*((int *) (layer + 0x80C))) * 0x810)) : (0);
      }
    }
    var_f7 -= var_f31;
    var_f8 -= var_f31;
    factorX = (remX & 1) ? (lbl_80562BBC) : (lbl_80562B70);
    factorX /= *((float *) (state + 8));
    if (remZ & 1)
    {
      factorZ = lbl_80562BBC;
    }
    else
    {
      factorZ = lbl_80562B70;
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
    deltaZ = remZ << 1;
    deltaX = remX << 6;
    var_f31 = (*((float *) (node + 0))) + ((*((float *) (node + 4))) * ((float) (*((unsigned short *) (((node + deltaZ) + deltaX) + 8)))));
    if ((*((int *) (node + 0x890))) >= 0)
    {
      layer = ((char *) (*((void **) ((char *)lbl_8055E990 + 0x20)))) + ((*((int *) (node + 0x890))) * 0x810);
      while (layer != 0)
      {
        var_f31 += terrainWeights[*((int *) (layer + 0x808))] * ((*((float *) (layer + 0))) + ((*((float *) (layer + 4))) * ((float) (*((unsigned short *) (((deltaX + deltaZ) + layer) + 8))))));
        layer = ((*((int *) (layer + 0x80C))) >= 0) ? (((char *) (*((void **) ((char *)lbl_8055E990 + 0x20)))) + ((*((int *) (layer + 0x80C))) * 0x810)) : (0);
      }
    }
  }
  done:
  return var_f31;

}
extern float s_floatEpsilon[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_propagation off
void fn_801DD3BC(float *value, int flag, float x, float z)
{
  float saved[75];
  float before;
  float base;
  float delta;
  float minimum;
  float t;
  float t1;
  float zero;
  float one;
  float *p;
  float *q;
  float *weights;
  int layer;
  unsigned char *pair;
  unsigned char *slot;
  int i;
  int count;
  int smallest;
  int depth = (int) lbl_8055E9A8;
  lbl_8055E9A8 = (void *) (depth + 1);
  slot = lbl_80446F18 + (depth * 0x20);
  *((float **) slot) = value;
  before = ((float (*)(float, float)) fn_801DCF0C)(x, z);
  for (i = 0; i < 72; i += 8)
  {
    saved[i + 0] = terrainWeights[i + 0]; terrainWeights[i + 0] = lbl_80562B84;
    saved[i + 1] = terrainWeights[i + 1]; terrainWeights[i + 1] = lbl_80562B84;
    saved[i + 2] = terrainWeights[i + 2]; terrainWeights[i + 2] = lbl_80562B84;
    saved[i + 3] = terrainWeights[i + 3]; terrainWeights[i + 3] = lbl_80562B84;
    saved[i + 4] = terrainWeights[i + 4]; terrainWeights[i + 4] = lbl_80562B84;
    saved[i + 5] = terrainWeights[i + 5]; terrainWeights[i + 5] = lbl_80562B84;
    saved[i + 6] = terrainWeights[i + 6]; terrainWeights[i + 6] = lbl_80562B84;
    saved[i + 7] = terrainWeights[i + 7]; terrainWeights[i + 7] = lbl_80562B84;
  }

  zero = lbl_80562B84;
  p = terrainWeights;
  q = saved;
  p += i;
  q += i;
  t = p[0];
  p[0] = zero;
  t1 = p[1];
  q[0] = t;
  p[1] = zero;
  q[1] = t1;
  q[2] = p[2];
  p[2] = zero;
  base = ((float (*)(float, float)) fn_801DCF0C)(x, z);
  if (flag == 0)
  {
    before = base;
  }
  *((float *) (slot + 4)) = base + ((*value) - before);
  count = 0;
  *((int *) (slot + 8)) = count;
  *((float *) (slot + 12)) = lbl_80562B84;
  *((int *) (slot + 16)) = count;
  *((float *) (slot + 20)) = lbl_80562B84;
  *((int *) (slot + 24)) = count;
  *((float *) (slot + 28)) = lbl_80562B84;
  pair = slot; zero = lbl_80562B84; one = lbl_80562B70;
  weights = terrainWeights;
  for (flag = 0; flag < 75; flag++, weights++)
  {
    *weights = one;
    delta = ((float (*)(float, float)) fn_801DCF0C)(x, z) - base;
    if (!(((float) fabs(delta)) <= s_floatEpsilon[0]))
    {
      if (count >= 3)
      {
        smallest = -1; minimum = lbl_80562B84;
        if ((smallest < 0) || (((float) fabs(*((float *) (slot + 12)))) < ((float) ((0, fabs(minimum))))))
        {
          smallest = 0; minimum = *((float *) (slot + 12));
        }
        if ((smallest < 0) || (((float) fabs(*((float *) (slot + 20)))) < ((float) fabs(minimum))))
        {
          smallest = 1; minimum = *((float *) (slot + 20));
        }
        if ((smallest < 0) || (((float) fabs(*((float *) (slot + 28)))) < ((float) fabs(minimum))))
        {
          smallest = 2;
        }
        {
          float magnitude = (float) fabs(delta);
          float *best = (float *) ((slot + 12) + (smallest * 8));
          if (((float) fabs(*best)) < magnitude)
          {
            *best = delta;
            *((int *) ((slot + 8) + (smallest * 8))) = flag;
          }
        }
      }
      else
        if (count < 3)
      {
        *((int *) (pair + 8)) = flag;
        *((float *) (pair + 12)) = delta;
        count++;
        pair += 8;
      }
      else
      {
      }
    }
    *weights = zero;
  }

  for (i = 0; i < 72; i += 24)
  {
    terrainWeights[i + 0] = saved[i + 0];
    terrainWeights[i + 1] = saved[i + 1];
    terrainWeights[i + 2] = saved[i + 2];
    terrainWeights[i + 3] = saved[i + 3];
    terrainWeights[i + 4] = saved[i + 4];
    terrainWeights[i + 5] = saved[i + 5];
    terrainWeights[i + 6] = saved[i + 6];
    terrainWeights[i + 7] = saved[i + 7];
    terrainWeights[i + 8] = saved[i + 8];
    terrainWeights[i + 9] = saved[i + 9];
    terrainWeights[i + 10] = saved[i + 10];
    terrainWeights[i + 11] = saved[i + 11];
    terrainWeights[i + 12] = saved[i + 12];
    terrainWeights[i + 13] = saved[i + 13];
    terrainWeights[i + 14] = saved[i + 14];
    terrainWeights[i + 15] = saved[i + 15];
    terrainWeights[i + 16] = saved[i + 16];
    terrainWeights[i + 17] = saved[i + 17];
    terrainWeights[i + 18] = saved[i + 18];
    terrainWeights[i + 19] = saved[i + 19];
    terrainWeights[i + 20] = saved[i + 20];
    terrainWeights[i + 21] = saved[i + 21];
    terrainWeights[i + 22] = saved[i + 22];
    terrainWeights[i + 23] = saved[i + 23];
  }

  {
    float threshold = s_floatEpsilon[0];
    int any = 0;
    float magnitude = (float) fabs(*((float *) (slot + 12)));
    p = terrainWeights + i;
    q = saved + i;
    p[0] = q[0];
    p[1] = q[1];
    p[2] = q[2];
    if (!(magnitude <= threshold))
    {
      any = 1;
    }
    if (!(((float) fabs(*((float *) (slot + 20)))) <= threshold))
    {
      any = 1;
    }
    if (!(((float) fabs(*((float *) (slot + 28)))) <= threshold))
    {
      any = 1;
    }
    if (!any)
    {
      lbl_8055E9A8 = (void *) (((int) lbl_8055E9A8) - 1);
    }
  }
}
#pragma pop

extern int fn_801DC9B0(void);
extern int fn_801DCA60(void);
void fn_801DD808(void) {
    /* Write out computed float values for each 0x20-byte entry by combining a base
       value with three indexed terms from terrainWeights. */
    unsigned char *entry = lbl_80446F18;
    int i = 0;
    while (i < (int)lbl_8055E9A8) {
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
extern float fn_801DCF0C(void);
#pragma scheduling invalid_target
// Query the base ground height at (x, z) with every terrain weight temporarily
// zeroed, then restore the weights. With the weights cleared, the height lookup
// (fn_801DCF0C) returns the unmodified terrain height, which is what this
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

    ((float (*)(float, float))fn_801DCF0C)(x, z);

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
extern int lbl_8055E99C;
extern int lbl_8055E9A0;
extern unsigned short lbl_80442708[];
extern float lbl_80562B64, lbl_80562B84;
extern double lbl_80562B78;
#pragma push
#pragma paired_single off
#pragma opt_common_subs on
#pragma scheduling invalid_target
int fn_801DDA84(int unused, int *out, int max, float x, float z, float thr)
{
  GroundDesc *ground = (GroundDesc *) lbl_8055E990;
  int ix;
  int iz;
  int qz;
  int qx;
  int tileX;
  int tileZ;
  int remX;
  int remZ;
  unsigned short tile;
  int count;
  int idx;
  char *node;
  char *map;
  if (ground->tiled == 0)
  {
    return 0;
  }
  x = (x + ground->offsetX) * ground->scaleX;
  z = (z + ground->offsetZ) * ground->scaleZ;
  ix = (int) ((x < lbl_80562B84) ? (x - lbl_80562B64) : (lbl_80562B64 + x));
  iz = (int) ((z < lbl_80562B84) ? (z - lbl_80562B64) : (lbl_80562B64 + z));
  if ((ix < 0) || (iz < 0))
  {
    return 0;
  }
  qx = ix / 32;
  qz = iz / 32;
  tileX = qx - lbl_8055E99C;
  remX = ix - (qx * 32);
  remZ = iz - (qz * 32);
  tileZ = qz - lbl_8055E9A0;
  if ((tileX < 0) || (tileZ < 0))
  {
    return 0;
  }
  if ((tileX >= 0x60) || (tileZ >= 0x60))
  {
    if (1)
    {
    }
    return 0;
  }
  tile = ((unsigned short (*)[0x60]) lbl_80442708)[tileX][tileZ];
  if ((tile == 0xFFFF) & 0xFFFFFFFFu)
  {
    node = 0;
  }
  else
  {
    node = ((char *) ground->nodes) + (tile * 0x894);
  }
  if (node == 0)
  {
    return 0;
  }
  idx = *((int *) (node + 0x890));
  count = 0;
  if ((idx - 1) < (0 - 1))
  {
    goto done;
  }
  map = ((char *) ground->layers) + (idx * 0x810);
  while (1)
  {
    GroundLayer *layer = (GroundLayer *) map;
    float h = (float) fabs(layer->baseHeight + (layer->heightScale * ((float) layer->samples[remX][remZ])));
    if ((thr > h) && (count < max))
    {
      out[count] = *((int *) (map + 0x808));
      count++;
    }
    idx = layer->next;
    if (0 > idx)
    {
      if (lbl_80562B84)
      {
        break;
      }
      else
      {
        break;
      }
    }
    map = ((char *) ground->layers) + (idx * 0x810);
  }

  done:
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
  GroundDesc *ground = (GroundDesc *) lbl_8055E990;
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
  mapX = tileCoordX - lbl_8055E99C;
  cellInTileX = cellX - (tileCoordX * 32);
  cellInTileZ = cellZ - (tileCoordZ * 32);
  mapZ = tileCoordZ - lbl_8055E9A0;
  if ((mapX < 0) || ((tileCoordZ - lbl_8055E9A0) < 0))
  {
    node = 0;
  }
  else if ((mapX >= 0x60) || (mapZ >= 0x60))
  {
    node = 0;
  }
  else
  {
    tileId = ((unsigned short (*)[0x60])lbl_80442708)[mapX][mapZ];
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
      height += layerContribution * lbl_804425DC[weightIndex];
      if (nextLayer < 0) { break; }
      layer = *((char **)((char *) ground + 0x20)) + (nextLayer * 0x810);
    } while (1);
  }
  return height;
}
#pragma pop

extern float lbl_80562B70;
extern float lbl_80562BB8;
extern int freeNewArrayBlock(void);
extern int fn_801D049C(void);
extern int lbl_80446F08[];
extern int lbl_8055E990;
extern void (*lbl_8055E994)(int);
extern char lbl_8055E9A4;
