#include <math.h>
extern void *DrawList_getCurrentMatrix(void);
extern void DrawList_SubmitTriangles(void *, int, void *, int);
extern void DrawList_resetAlpha(void);
extern unsigned short lbl_80562D20, lbl_80562D22, lbl_80562D24;
extern float PSVECMag(float *);
extern float s_floatEpsilon[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* .sdata2 constants shared by the debug-draw helpers in this unit:
   lbl_80562CF0 = 0.01f, lbl_80562CF4 = 0.0f, lbl_80562CF8 = 1.0f,
   lbl_80562CFC = -1.0f, lbl_80562D00 = 2.0f, lbl_80562D04 = -2.0f,
   lbl_80562D10 = 0.1f, lbl_80562D28 = 0.866f. */
extern float lbl_80562CF4, lbl_80562CF8, lbl_80562CFC, lbl_80562D00, lbl_80562D04, lbl_80562D28;
extern int beginDrawListPass(int);
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern void updateDrawListActiveFlag(int, int, float, float, float, float, float);
extern void DrawList_endMeshPass(void);

typedef struct {
    float x, y, z;
    int id;
    float u, v;
} TrailPt;

typedef struct {
    float x, y, z;
} Vec3;

extern int gWhiteTextureId;
extern int gSphereModel;
extern int releaseTextureRef(int);
extern int MRModel_ReleaseModel(int);
extern int gWhiteTextureId, gSphereModel;
extern float gSphereHalfHeight, halfFactor;
extern char sWhiteTextureName[], sSphereModelPath[];
extern int RegisterTextureByName(char *, int);
extern int mrModelCreateFromPath(char *, int, int);
extern int MRModel_GetBoundingBox(void *, float *, float *, float *, float *, float *, float *);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
extern float lbl_80562CF0;
extern void PSVECCrossProduct(const float *, const float *, float *);
#pragma push
#pragma scheduling 603
void fn_801E3640(const void *arg0, float *arg1) {
    const float *in = (const float *)arg0;
    float basis[3];
    float temp;
    temp = in[1];
    arg1[6] = in[0];
    arg1[7] = temp;
    arg1[8] = in[2];
    if (0.01f > (float)__fabs(in[0]) && 0.01f > (float)__fabs(in[2])) {
        basis[0] = 0.0f;
        basis[1] = 0.0f;
        basis[2] = 1.0f;
    } else {
        basis[0] = 0.0f;
        basis[1] = 1.0f;
        basis[2] = 0.0f;
    }
    PSVECCrossProduct(basis, arg1 + 6, arg1);
    PSVECCrossProduct(arg1 + 6, arg1, arg1 + 3);
}
#pragma pop
/* Halve the red, green and blue bytes of a packed 0xAARRGGBB colour, passing the alpha byte through. */
#pragma push
#pragma dont_inline on
/* Halve each RGB channel of a packed color, keeping the alpha byte (debug-draw dimming). */ int dimColorRGB(int color) {
    return (((unsigned int)color >> 1) & 0x7F7F7F) | ((unsigned int)color & 0xFF000000);
}
#pragma pop
#pragma dont_inline off

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
/* Draw the axes of a 3x4 transform (three basis columns at 0..8, translation at
 * 9..11) as debug strips: a square in the transform's local z = -1 plane and then
 * the three basis axes as beams of length 2, each vertex appended to the mesh
 * pass opened here with one of the two packed vertex colours. */
void drawTransformAxisFrame(const float *transform, int colorA, int colorB)
{
  float pointBuf[3];
  float cornerBuf[3];
  float *corner;
  float *point;
  float planeZ;
  float axisSpan;
  int step;
  DrawList_ResetAndBeginMode2(gWhiteTextureId);
  if (beginDrawListPass(0x11) != 0)
  {
    point = pointBuf;
    corner = cornerBuf;
    planeZ = lbl_80562CFC;
    axisSpan = lbl_80562D00;
    point[0] = 0.0f;
    point[1] = 0.0f;
    point[2] = 0.0f;
    step = 0;
    do
    {
      /* Corner of the local z = planeZ square: x flips every step, y every two
         steps, z stays at planeZ; the fifth step closes the outline. */
      corner[0] = ((step + (step >> 1)) & 1) ? lbl_80562CF8 : lbl_80562CFC;
      corner[1] = (float)((step & 2) ? lbl_80562CF8 : lbl_80562CFC);
      corner[2] = planeZ;
      if (point == corner)
      {
        /* Both arms are identical: the original inlined this matrix multiply
           twice, and the pointer test is part of the matched instruction stream. */
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        y = corner[1];
        m3 = transform[3]; m4 = transform[4]; m5 = transform[5];
        m0 = transform[0]; m1 = transform[1]; m2 = transform[2];
        m6 = transform[6]; m7 = transform[7]; m8 = transform[8];
        x = corner[0];
        z = corner[2];
        point[0] = z * m6 + (x * m0 + y * m3);
        point[1] = z * m7 + (x * m1 + y * m4);
        point[2] = z * m8 + (x * m2 + y * m5);
      }
      else
      {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        y = corner[1];
        m3 = transform[3]; m4 = transform[4]; m5 = transform[5];
        m0 = transform[0]; m1 = transform[1]; m2 = transform[2];
        m6 = transform[6]; m7 = transform[7]; m8 = transform[8];
        x = corner[0];
        z = corner[2];
        point[0] = z * m6 + (x * m0 + y * m3);
        point[1] = z * m7 + (x * m1 + y * m4);
        point[2] = z * m8 + (x * m2 + y * m5);
      }
      /* Move the corner into world space. */
      {
        float x = point[0] + transform[9];
        float y = point[1] + transform[10];
        float z = point[2] + transform[11];
        point[0] = x;
        point[1] = y;
        point[2] = z;
      }
      /* Append the vertex (position, u, v); 0 starts and 1 continues the strip. */
      updateDrawListActiveFlag(colorA, 1, point[0], point[1], point[2], 0.0f, 0.0f);
      /* ... and the matching corner pushed one axis span along the local Y axis. */
      {
        float x = point[0] + (transform[6] * axisSpan);
        float y = point[1] + (transform[7] * axisSpan);
        float z = point[2] + (transform[8] * axisSpan);
        point[0] = x;
        point[1] = y;
        point[2] = z;
      }
      updateDrawListActiveFlag(colorB, 1, point[0], point[1], point[2], 0.0f, 0.0f);
      ++step;
    }
    while (step < 5);
    /* From the last corner, run the local X axis: two vertices an axis span apart. */
    {
      float x = point[0] + (transform[0] * lbl_80562D00);
      float y = point[1] + (transform[1] * lbl_80562D00);
      float z = point[2] + (transform[2] * lbl_80562D00);
      point[0] = x;
      point[1] = y;
      point[2] = z;
    }
    updateDrawListActiveFlag(colorB, 0, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      point[0] += transform[3] * lbl_80562D00;
      point[1] += transform[4] * lbl_80562D00;
      point[2] += transform[5] * lbl_80562D00;
      point[0] += transform[0] * lbl_80562D04;
      point[1] += transform[1] * lbl_80562D04;
      point[2] += transform[2] * lbl_80562D04;
    }
    updateDrawListActiveFlag(colorB, 1, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      float x = point[0] + (transform[0] * lbl_80562D00);
      float y = point[1] + (transform[1] * lbl_80562D00);
      float z = point[2] + (transform[2] * lbl_80562D00);
      point[0] = x;
      point[1] = y;
      point[2] = z;
    }
    updateDrawListActiveFlag(colorB, 1, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      float x = point[0] + (transform[6] * lbl_80562D04);
      float y = point[1] + (transform[7] * lbl_80562D04);
      float z = point[2] + (transform[8] * lbl_80562D04);
      point[0] = x;
      point[1] = y;
      point[2] = z;
    }
    updateDrawListActiveFlag(colorA, 0, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      float x = point[0] + (transform[0] * lbl_80562D04);
      float y = point[1] + (transform[1] * lbl_80562D04);
      float z = point[2] + (transform[2] * lbl_80562D04);
      point[0] = x;
      point[1] = y;
      point[2] = z;
    }
    updateDrawListActiveFlag(colorA, 0, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      point[0] += transform[3] * lbl_80562D04;
      point[1] += transform[4] * lbl_80562D04;
      point[2] += transform[5] * lbl_80562D04;
      point[0] += transform[0] * lbl_80562D00;
      point[1] += transform[1] * lbl_80562D00;
      point[2] += transform[2] * lbl_80562D00;
    }
    updateDrawListActiveFlag(colorA, 1, point[0], point[1], point[2], 0.0f, 0.0f);
    {
      float x = point[0] + (transform[0] * lbl_80562D04);
      float y = point[1] + (transform[1] * lbl_80562D04);
      float z = point[2] + (transform[2] * lbl_80562D04);
      point[0] = x;
      point[1] = y;
      point[2] = z;
    }
    updateDrawListActiveFlag(colorA, 1, point[0], point[1], point[2], 0.0f, 0.0f);
    DrawList_endMeshPass();
  }
  DrawList_RestoreNormalMode();
}
#pragma scheduling on
#pragma pop
/* Loads the white texture and sphere model used by menu drawing and caches half of the
 * model's bounding extent (computed from the returned minZ and maxX) for scaling the
 * sphere to a radius. */
void initWhiteTextureAndSphereModel(void) {
    float minX, maxX, maxY, minZ, minY, maxZ;
    float halfExtent;
    int handle;
    handle = RegisterTextureByName(sWhiteTextureName, 0);
    gWhiteTextureId = handle;
    handle = mrModelCreateFromPath(sSphereModelPath, 0, 0);
    gSphereModel = handle;
    MRModel_GetBoundingBox((void *)handle, &minX, &maxX, &minY, &maxY, &minZ, &maxZ);
    halfExtent = (float)fabs(minZ - maxX);
    gSphereHalfHeight = halfExtent * halfFactor;
}

/* Release the white_zr.tex texture and sphere.mod model handles cached by initWhiteTextureAndSphereModel. */
void releaseWhiteTextureAndSphereModel(void) {
    releaseTextureRef(gWhiteTextureId);
    MRModel_ReleaseModel(gSphereModel);
}

void fn_801E3CB4(void *arg0, void *arg1, int arg2, float farg0) {
    extern float s_floatEpsilon[];
    extern float lbl_80562CF4;
    extern float lbl_80562CF8;
    extern float lbl_80562CFC;
    extern float lbl_80562D0C;
    extern float lbl_80562D10;
    extern float PSVECMag(float *);
    extern int dimColorRGB(int);
    extern unsigned short lbl_802F99E8[];
    extern void DrawList_ResetAndBeginMode2(int);
    extern void DrawList_SubmitTriangles(void *, int, void *, int);
    extern void DrawList_RestoreNormalMode(void);
    extern void DrawList_resetAlpha(void);
    float vec[9];
    TrailPt pts[5];
    unsigned short frame[6];
    float scale;
    float mag;
    float s;
    int result;
    TrailPt *p;
    int i;

    fn_801E3640(arg1, vec);
    scale = lbl_80562D0C * farg0;
    mag = PSVECMag(&vec[6]);
    if (!((float)__fabs((double)mag) <= s_floatEpsilon[0])) {
        s = -farg0 / mag;
        vec[6] = vec[6] * s;
        vec[7] = vec[7] * s;
        vec[8] = vec[8] * s;
    }
    mag = PSVECMag(&vec[0]);
    if (!((float)__fabs((double)mag) <= s_floatEpsilon[0])) {
        s = (scale * halfFactor) / mag;
        vec[0] = vec[0] * s;
        vec[1] = vec[1] * s;
        vec[2] = vec[2] * s;
    }
    mag = PSVECMag(&vec[3]);
    if (!((float)__fabs((double)mag) <= s_floatEpsilon[0])) {
        s = (scale * halfFactor) / mag;
        vec[3] = vec[3] * s;
        vec[4] = vec[4] * s;
        vec[5] = vec[5] * s;
    }
    pts[0].x = lbl_80562CF4;
    pts[0].y = lbl_80562CF4;
    pts[0].z = lbl_80562CF4;
    pts[1].x = vec[6] + vec[0] * lbl_80562CFC;
    pts[1].y = vec[7] + vec[1] * lbl_80562CFC;
    pts[1].z = vec[8] + vec[2] * lbl_80562CFC;
    pts[2].x = vec[6] + vec[0] * lbl_80562CF8;
    pts[2].y = vec[7] + vec[1] * lbl_80562CF8;
    pts[2].z = vec[8] + vec[2] * lbl_80562CF8;
    pts[3].x = vec[6] + vec[3] * lbl_80562CFC;
    pts[3].y = vec[7] + vec[4] * lbl_80562CFC;
    pts[3].z = vec[8] + vec[5] * lbl_80562CFC;
    pts[4].x = vec[6] + vec[3] * lbl_80562CF8;
    pts[4].y = vec[7] + vec[4] * lbl_80562CF8;
    pts[4].z = vec[8] + vec[5] * lbl_80562CF8;
    result = dimColorRGB(arg2);
    p = pts;
    for (i = 0; i < 5; i++, p++) {
        register float ax = ((float *)arg0)[0];
        register float ay = ((float *)arg0)[1];
        register float az = ((float *)arg0)[2];
        p->id = arg2;
        p->u = lbl_80562D10 * i;
        p->v = lbl_80562D10 * i;
        p->x = ax + p->x;
        p->y = ay + p->y;
        p->z = az + p->z;
    }
    pts[0].id = result;
    {
        unsigned short *up = lbl_802F99E8;
        for (i = 0; i < 6; i++) {
            frame[i] = *up++;
        }
    }
    DrawList_ResetAndBeginMode2(gWhiteTextureId);
    DrawList_SubmitTriangles(pts, 5, frame, 6);
    DrawList_RestoreNormalMode();
    DrawList_resetAlpha();
}
/* Draws the cached sphere model at position, scaled uniformly to radius (relative to gSphereHalfHeight) via an affine instance transform. */ void drawSphereAt(void *__restrict position, float radius) {
    /* Place the cached sphere model (gSphereModel) at `position`, scaling it by
     * `radius` over the cached half-height gSphereHalfHeight. Builds a 4x3 affine
     * transform (uniform scale on the diagonal, translation in the last column)
     * and applies it to the model instance with MRModel_SetInstanceTransform. */
    f32 transform[12];
    float posZ;
    float posY;
    float posX;
    float zero;
    float scale;
    int sphereModel;

    zero = 0.0f;
    *(volatile f32 *)&transform[9] = zero;
    posX = ((f32 *)position)[0];
    posZ = ((f32 *)position)[2];
    scale = radius / gSphereHalfHeight;
    posY = ((f32 *)position)[1];
    *(volatile f32 *)&transform[10] = zero;
    sphereModel = gSphereModel;
    transform[0] = scale;
    transform[1] = zero;
    transform[2] = zero;
    transform[3] = zero;
    transform[4] = scale;
    transform[5] = zero;
    transform[6] = zero;
    transform[7] = zero;
    transform[8] = scale;
    transform[9] = posX;
    transform[10] = posY;
    transform[11] = posZ;
    MRModel_SetInstanceTransform(sphereModel, transform);
}
#pragma push
#pragma processor 750
int drawGradientBeam(void *arg0, void *arg1, int arg2, int arg3, float farg0) {
    float *a = (float *)arg0;
    float *b = (float *)arg1;
    float delta[3];
    float matrix[4][3];
    float mag;
    float scale;
    float tx;
    float ty;
    float tz;
    float temp;

    temp = a[0];
    { __typeof__(a[1]) t0 = a[1], t1 = b[1]; delta[1] = t1 - t0; }
    delta[2] = b[2] - a[2];
    delta[0] = b[0] - temp;
    fn_801E3640(delta, &matrix[0][0]);
    matrix[2][0] = delta[0] * halfFactor;
    matrix[2][1] = delta[1] * halfFactor;
    matrix[2][2] = delta[2] * halfFactor;
    mag = PSVECMag(&matrix[0][0]);
    if (!((float)__fabs((double)mag) <= s_floatEpsilon[0])) {
        scale = (farg0 * halfFactor) / mag;
        matrix[0][0] *= scale;
        matrix[0][1] *= scale;
        matrix[0][2] *= scale;
    }
    mag = PSVECMag(&matrix[1][0]);
    if (!((float)__fabs((double)mag) <= s_floatEpsilon[0])) {
        scale = (farg0 * halfFactor) / mag;
        matrix[1][0] *= scale;
        matrix[1][1] *= scale;
        matrix[1][2] *= scale;
    }
    tx = a[0] + matrix[2][0];
    ty = a[1] + matrix[2][1];
    tz = a[2] + matrix[2][2];
    matrix[3][0] = tx;
    matrix[3][1] = ty;
    matrix[3][2] = tz;
    drawTransformAxisFrame(&matrix[0][0], arg2, arg3);
}
#pragma pop
extern float gSphereHalfHeight, lbl_80562CF4;
extern int MRModel_SetInstanceTransform(int, float *);
extern int drawGradientBeam(void *, void *, int, int, float);
#pragma dont_inline drawSolidBeam
void drawSolidBeam(void *arg0, void *arg1, int arg2, float farg0);
#pragma dont_inline drawSolidBeam
/* Draw a solid-colour beam between two 3D points: the gradient-beam convenience
   form (drawGradientBeam) with the same RGBA colour passed for both beam ends.
   `width` is the beam's cross-section size, applied half-and-half. */
void drawSolidBeam(void *from, void *to, int color, float width) {
    drawGradientBeam(from, to, color, color, width);
}

#pragma push
#pragma processor 750
#pragma scheduling 750
void fn_801E41E0(void *arg0, char arg1, float farg0)
{
  struct LocalData
  {
    unsigned short frame[3];
    unsigned short padding;
    TrailPt seed;
    TrailPt points[3];
  };
  volatile struct LocalData local;
  float *base = (float *) arg0;
  float *matrix;
  f64 seedXY = *((volatile f64 *) (&local.seed.x));
  s32 seedZ = *((volatile s32 *) (&local.seed.z));
  float zero = lbl_80562CF4;
  float x;
  float y;
  float z;
  float sidePositive;
  float depthNegative;
  float temp;
  float sideNegative;
  float temp2;
  local.seed.v = zero;
  local.seed.u = zero;
  local.seed.id = arg1 & 0xFFu;
  *((volatile f64 *) (&local.points[0].x)) = seedXY;
  *((volatile s32 *) (&local.points[0].z)) = seedZ;
  local.points[0].id = arg1;
  local.points[0].u = zero;
  local.points[0].v = zero;
  *((volatile f64 *) (&local.points[1].x)) = seedXY;
  *((volatile s32 *) (&local.points[1].z)) = seedZ;
  local.points[1].id = arg1;
  local.points[1].u = zero;
  local.points[1].v = zero;
  *((volatile f64 *) (&local.points[2].x)) = seedXY;
  *((volatile s32 *) (&local.points[2].z)) = seedZ;
  local.points[2].id = arg1;
  local.points[2].u = zero;
  local.points[2].v = zero;
  local.frame[0] = lbl_80562D20;
  local.frame[1] = lbl_80562D22;
  local.frame[2] = lbl_80562D24;
  matrix = (float *) DrawList_getCurrentMatrix();
  temp2 = lbl_80562D28 * farg0;
  sidePositive = temp2;
  depthNegative = (-farg0) * halfFactor;
  sideNegative = (-farg0) * lbl_80562D28;
  temp = base[0];
  x = temp;
  y = base[1];
  z = base[2];
  ((TrailPt *) ((void *) local.points))[0].x = x + (matrix[3] * farg0);
  ((TrailPt *) ((void *) local.points))[0].y = y + (matrix[4] * farg0);
  ((TrailPt *) ((void *) local.points))[0].z = z + (matrix[5] * farg0);
  ((TrailPt *) ((void *) local.points))[1].x = x + (matrix[3] * depthNegative);
  ((TrailPt *) ((void *) local.points))[1].y = y + (matrix[4] * depthNegative);
  ((TrailPt *) ((void *) local.points))[1].z = z + (matrix[5] * depthNegative);
  ((TrailPt *) ((void *) local.points))[1].x += sidePositive * matrix[0];
  ((TrailPt *) ((void *) local.points))[1].y += sidePositive * matrix[1];
  ((TrailPt *) ((void *) local.points))[1].z += sidePositive * matrix[2];
  ((TrailPt *) ((void *) local.points))[2].x = x + (matrix[3] * depthNegative);
  ((TrailPt *) ((void *) local.points))[2].y = (float) (y + (matrix[4] * depthNegative));
  ((TrailPt *) ((void *) local.points))[2].z = z + (depthNegative * matrix[5]);
  ((TrailPt *) ((void *) local.points))[2].x += matrix[0] * sideNegative;
  ((TrailPt *) ((void *) local.points))[2].y += matrix[1] * sideNegative;
  ((TrailPt *) ((void *) local.points))[2].z += matrix[2] * sideNegative;
  DrawList_ResetAndBeginMode2(gWhiteTextureId);
  DrawList_SubmitTriangles((void *) local.points, 3, (void *) local.frame, 3);
  DrawList_RestoreNormalMode();
  DrawList_resetAlpha();
}
#pragma pop
#pragma push
#pragma opt_common_subs off
/* Draw the three basis axes of a 3x4 transform (three axis vectors followed by
 * a translation) as red/green/blue debug beams from the translation point, each
 * scaled by `scale` and `width` wide. */
void drawFrameAxes(const void *mat, float scale, float width)
{
  typedef void (*LineCall)(void *, void *, int, float);
  float point[3];
  float *matrix = (float *) mat;
  point[0] = matrix[9] + (matrix[0] * scale);
  point[1] = matrix[10] + (matrix[1] * scale);
  point[2] = matrix[11] + (matrix[2] * scale);
  ((LineCall) drawSolidBeam)(((char *) mat) + 0x24, point, 0xFFFF0000, width);
  point[0] = (matrix[3] * scale) + matrix[9];
  point[1] = matrix[10] + (matrix[4] * scale);
  point[2] = (matrix[5] * scale) + matrix[11];
  ((LineCall) drawSolidBeam)(((char *) mat) + 0x24, point, 0xFF00FF00, width);
  point[0] = matrix[9] + (matrix[6] * scale);
  point[1] = matrix[10] + (matrix[7] * scale);
  point[2] = (matrix[8] * scale) + matrix[11];
  ((LineCall) drawSolidBeam)(((char *) mat) + 0x24, point, 0xFF0000FF, width);
}
#pragma pop
extern void drawTransformAxisFrame();
#pragma processor 7400
#pragma scheduling on
/* Scale the three basis columns of a 3x4 transform (three axis vectors followed
 * by a translation) by xScale/yScale/zScale, keep the translation, and pass the
 * result to the debug line drawer drawTransformAxisFrame with the packed colour `color`. */
void debugDrawScaledTransformAxes(const void *transform, void *packedColor, float xScale, float yScale, float zScale) {
    const float *src = (const float *)transform;
    float scaled[12];

    scaled[9] = src[0x09];
    scaled[10] = src[0x0A];
    scaled[11] = src[0x0B];
    scaled[0] = src[0x00] * xScale;
    scaled[1] = src[0x01] * xScale;
    scaled[2] = src[0x02] * xScale;
    scaled[3] = src[0x03] * yScale;
    scaled[4] = src[0x04] * yScale;
    scaled[5] = src[0x05] * yScale;
    scaled[6] = src[0x06] * zScale;
    scaled[7] = src[0x07] * zScale;
    scaled[8] = src[0x08] * zScale;
    drawTransformAxisFrame(scaled, (int)packedColor, (int)packedColor);
}

