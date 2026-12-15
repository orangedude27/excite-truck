#include <math.h>
extern void *DrawList_getCurrentMatrix(void);
extern void DrawList_SubmitTriangles(void *, int, void *, int);
extern void DrawList_resetAlpha(void);
extern unsigned short lbl_80562D20, lbl_80562D22, lbl_80562D24;
extern float PSVECMag(float *);
extern float s_floatEpsilon[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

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
#pragma scheduling on
void fn_801E3640(void *arg0, float *arg1)
{
  float basis[3];
  float x = *((float *) arg0);
  float y = *((float *) (((char *) arg0) + 4));
  float z = *((float *) (((char *) arg0) + 8));
  float *temp;
  arg1[8] = z;
  arg1[7] = y;
  arg1[6] = x;
  if ((__fabs(x) < lbl_80562CF0) && (((0, __fabs(z))) < lbl_80562CF0))
  {
    basis[0] = lbl_80562CF4;
    basis[1] = lbl_80562CF4;
    basis[2] = lbl_80562CF8;
  }
  else
  {
    basis[0] = lbl_80562CF4;
    basis[1] = lbl_80562CF8;
    basis[2] = lbl_80562CF4;
  }
  temp = arg1 + 6;
  PSVECCrossProduct(basis, temp, arg1);
  PSVECCrossProduct(arg1 + 6, arg1, arg1 + 3);
}
/* Halve the red, green and blue bytes of a packed 0xAARRGGBB colour, passing the alpha byte through. */
#pragma push
#pragma dont_inline on
int fn_801E36F0(int color) {
    return (((unsigned int)color >> 1) & 0x7F7F7F) | ((unsigned int)color & 0xFF000000);
}
#pragma pop
#pragma dont_inline off

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
void drawTransformAxisFrame(const float *arg0, int arg1, int arg2)
{
  float outbuf[3];
  float inbuf[3];
  float *in;
  float *out;
  float c;
  float half;
  int i;
  DrawList_ResetAndBeginMode2(gWhiteTextureId);
  if (beginDrawListPass(0x11) != 0)
  {
    out = outbuf;
    in = inbuf;
    c = lbl_80562CFC;
    half = lbl_80562D00;
    out[0] = lbl_80562CF4;
    out[1] = lbl_80562CF4;
    out[2] = lbl_80562CF4;
    i = 0;
    do
    {
      in[0] = ((i + (i >> 1)) & 1) ? lbl_80562CF8 : lbl_80562CFC;
      in[1] = (float)((i & 2) ? lbl_80562CF8 : lbl_80562CFC);
      in[2] = c;
      if (out == in)
      {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        y = in[1];
        m3 = arg0[3]; m4 = arg0[4]; m5 = arg0[5];
        m0 = arg0[0]; m1 = arg0[1]; m2 = arg0[2];
        m6 = arg0[6]; m7 = arg0[7]; m8 = arg0[8];
        x = in[0];
        z = in[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
      }
      else
      {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        y = in[1];
        m3 = arg0[3]; m4 = arg0[4]; m5 = arg0[5];
        m0 = arg0[0]; m1 = arg0[1]; m2 = arg0[2];
        m6 = arg0[6]; m7 = arg0[7]; m8 = arg0[8];
        x = in[0];
        z = in[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
      }
      {
        float x = out[0] + arg0[9];
        float y = out[1] + arg0[10];
        float z = out[2] + arg0[11];
        out[0] = x;
        out[1] = y;
        out[2] = z;
      }
      updateDrawListActiveFlag(arg1, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
      {
        float x = out[0] + (arg0[6] * half);
        float y = out[1] + (arg0[7] * half);
        float z = out[2] + (arg0[8] * half);
        out[0] = x;
        out[1] = y;
        out[2] = z;
      }
      updateDrawListActiveFlag(arg2, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
      ++i;
    }
    while (i < 5);
    {
      float x = out[0] + (arg0[0] * lbl_80562D00);
      float y = out[1] + (arg0[1] * lbl_80562D00);
      float z = out[2] + (arg0[2] * lbl_80562D00);
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg2, 0, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[3] * lbl_80562D00);
      float y = out[1] + (arg0[4] * lbl_80562D00);
      float z = out[2] + (arg0[5] * lbl_80562D00);
      x += arg0[0] * lbl_80562D04;
      z += arg0[2] * lbl_80562D04;
      y += arg0[1] * lbl_80562D04;
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg2, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[0] * lbl_80562D00);
      float y = out[1] + (arg0[1] * lbl_80562D00);
      float z = out[2] + (arg0[2] * lbl_80562D00);
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg2, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[6] * lbl_80562D04);
      float y = out[1] + (arg0[7] * lbl_80562D04);
      float z = out[2] + (arg0[8] * lbl_80562D04);
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg1, 0, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[0] * lbl_80562D04);
      float y = out[1] + (arg0[1] * lbl_80562D04);
      float z = out[2] + (arg0[2] * lbl_80562D04);
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg1, 0, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[3] * lbl_80562D04);
      float y = out[1] + (arg0[4] * lbl_80562D04);
      float z = out[2] + (arg0[5] * lbl_80562D04);
      x += arg0[0] * lbl_80562D00;
      z += arg0[2] * lbl_80562D00;
      y += arg0[1] * lbl_80562D00;
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg1, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
    {
      float x = out[0] + (arg0[0] * lbl_80562D04);
      float y = out[1] + (arg0[1] * lbl_80562D04);
      float z = out[2] + (arg0[2] * lbl_80562D04);
      out[0] = x;
      out[1] = y;
      out[2] = z;
    }
    updateDrawListActiveFlag(arg1, 1, out[0], out[1], out[2], lbl_80562CF4, lbl_80562CF4);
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
#define s_whiteTex    gWhiteTextureId
#define s_sphereModel gSphereModel
    releaseTextureRef(s_whiteTex);
    MRModel_ReleaseModel(s_sphereModel);
#undef s_sphereModel
#undef s_whiteTex
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_801E3CB4(void *arg0, void *arg1, int arg2, float farg0) {
    extern float s_floatEpsilon[];
    extern float lbl_80562CF4;
    extern float lbl_80562CF8;
    extern float lbl_80562CFC;
    extern float lbl_80562D0C;
    extern float lbl_80562D10;
    extern float PSVECMag(float *);
    extern void fn_801E3640(void *, float *);
    extern int fn_801E36F0(int);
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
    result = fn_801E36F0(arg2);
    p = pts;
    for (i = 0; i < 5; i++, p++) {
        float ax = ((float *)arg0)[0];
        float ay = ((float *)arg0)[1];
        float az = ((float *)arg0)[2];
        p->id = arg2;
        p->u = lbl_80562D10 * i;
        p->v = lbl_80562D10 * i;
        p->x = p->x + ax;
        p->y = p->y + ay;
        p->z = p->z + az;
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
#pragma scheduling reset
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
int fn_801E4040(void *arg0, void *arg1, int arg2, int arg3, float farg0) {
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
    float temp2;

    temp2 = a[0];
    temp = temp2;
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
extern int fn_801E4040(void *, void *, int, int, float);
#pragma dont_inline drawSolidBeam
void drawSolidBeam(void *arg0, void *arg1, int arg2, float farg0);
#pragma dont_inline drawSolidBeam
/* Draw a solid-colour 3D beam between the two points: the fn_801E4040 convenience
   form that passes the same RGBA colour for both ends of the beam's colour
   gradient. `width` is the beam's cross-section size, applied half-and-half. */
void drawSolidBeam(void *from, void *to, int color, float width) {
    fn_801E4040(from, to, color, color, width);
}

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

