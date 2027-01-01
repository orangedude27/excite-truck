// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void destroyModelHandle(void*);
extern void MRModel_ReleaseModel(void*);
extern void fn_80128668(void*);
extern void *operatorNew(int, const char *);
extern void *mrModelCreateFromPath(void *, int, int);
extern void *createModelHandle(void *, const char *, int);
extern void *createLinkedModelHandle(void *, const char *, int);
extern int getModelObjectFromHandle(void *);
extern float getBoundingBoxHeight(int);
extern void MRModel_GetBoundingBox(void *, float *, float *, float *, float *, float *, float *);
extern float lbl_80562EE0;
extern float lbl_80562EE4;
extern char lbl_8033A380[];
typedef struct { char s0[0x10], s10[0xC], s1C[0xC], s28[0xC], s34[0xC], s40[0xC], s4C[0xC], s58[0xC], s64[0xC]; } Lbl801EF;
extern char strShaft[4];
extern char strSpring[4];
extern char strSpringL[4];
extern char strSpringR[4];
extern float lbl_80562EE8;
extern float lbl_80562EEC;
typedef struct { float x, y, z; } Vec801EF;
typedef struct { Vec801EF x, y, z, pos; } Matrix801EF;
#pragma scheduling invalid_target
#pragma dont_inline on
/* Returns the span between the queried bounds' fourth and third values, or a default for invalid id. */
/* Returns the bounding-box height (maxY - minY) of model boundsId; 0.1 for the invalid id -1. */ float getBoundingBoxHeight(int boundsId) {
    float out1, out3, out5, out2, out4, out6;
    if (boundsId == -1) {
        return lbl_80562EE0;
    }
    out3 = lbl_80562EE4;
    out4 = lbl_80562EE4;
    MRModel_GetBoundingBox((void *)boundsId, &out1, &out2, &out3, &out4, &out5, &out6);
    return out4 - out3;
}
#pragma push
#pragma readonly_strings off
#pragma pool_strings off
/* Build the xray (view-through-body) context: load the truck model plus spin_l/spin_r, attach UL/UR mount_ll/lr/ll mount handles with shaft/spring link children and springl/springr shock models, and record each shock's bounding-box height. */ void **createXrayContext(void **out, void *modelPath) {
    *out = operatorNew(0x4C, "xray_context");
    *(void **)*out = mrModelCreateFromPath(modelPath, 0, 0);
    *((float *)*out + 9) = -1.0f;
    *((void **)*out + 1) = mrModelCreateFromPath("spin_l.mod", 0, 0);
    *((void **)*out + 10) = mrModelCreateFromPath("spin_r.mod", 0, 0);
    *((void **)*out + 2) = createModelHandle(**(void ***)out, "mount_ul", -1);
    *((void **)*out + 3) = createModelHandle(**(void ***)out, "mount_ll", -1);
    *((void **)*out + 6) = createLinkedModelHandle(*((void **)*out + 3), strShaft, -1);
    *((void **)*out + 4) = createLinkedModelHandle(*((void **)*out + 3), strSpring, -1);
    *((void **)*out + 5) = createModelHandle(**(void ***)out, "shock_ul", -1);
    *((void **)*out + 7) = createModelHandle(**(void ***)out, strSpringL, -1);
    *((float *)*out + 8) = getBoundingBoxHeight(getModelObjectFromHandle(*((void **)*out + 4)));
    *((float *)*out + 18) = 1.0f;
    *((void **)*out + 11) = createModelHandle(**(void ***)out, "mount_ur", -1);
    *((void **)*out + 12) = createModelHandle(**(void ***)out, "mount_lr", -1);
    *((void **)*out + 15) = createLinkedModelHandle(*((void **)*out + 12), strShaft, -1);
    *((void **)*out + 13) = createLinkedModelHandle(*((void **)*out + 12), strSpring, -1);
    *((void **)*out + 14) = createModelHandle(**(void ***)out, "shock_ur", -1);
    *((void **)*out + 16) = createModelHandle(**(void ***)out, strSpringR, -1);
    *((float *)*out + 17) = getBoundingBoxHeight(getModelObjectFromHandle(*((void **)*out + 13)));
    return out;
}
#pragma pop
/* Destroy the xray_context object referenced by *contextPtr: release all of its
   model handles (spin/mount/shock parts) in the original order, free the context,
   clear the handle pointer, and optionally free the pointer itself. */
int *destroyXrayContext(int *contextPtr, int freeContext) {
    if (contextPtr != 0) {
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[2]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[3]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[6]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[4]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[5]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[7]);
        MRModel_ReleaseModel((void *)((int *)(*(volatile int *)contextPtr))[1]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[11]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[12]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[15]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[13]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[14]);
        destroyModelHandle((void *)((int *)(*(volatile int *)contextPtr))[16]);
        MRModel_ReleaseModel((void *)((int *)(*(volatile int *)contextPtr))[10]);
        MRModel_ReleaseModel((void *)((int *)(*(volatile int *)contextPtr))[0]);
        fn_80128668((void *)*(volatile int *)contextPtr);
        *contextPtr = 0;
        if (freeContext > 0) fn_80128668(contextPtr);
    }
    return contextPtr;
}

extern float lbl_80562EE4;
extern float lbl_80562EF0, lbl_80562EF4, lbl_80562EF8, lbl_80562EFC, lbl_80562F00;
extern void buildEulerRotationMatrix(void *, Vec801EF *);
extern void mat33Mul(void *, void *, void *);
extern void MRModel_SetInstanceTransform(void *, void *);
extern void computeNodeWorldTranslation(Vec801EF *, void *, Matrix801EF *);
extern void setTransformZRotation(void *, float);
extern void setInstanceWorldTransform(void *, Matrix801EF *);
extern void PSVECNormalize(Vec801EF *, Vec801EF *);
extern float PSVECDotProduct(Vec801EF *, Vec801EF *);
extern double atan2Thunk(float, float);
extern float dotProduct3(float, float, float, float, float, float);
extern void setTransformMatrix(void *, void *);
extern double cos(double);
extern double sin(double);
#pragma push
#pragma processor 750
void fn_801EF53C(void *p0, Matrix801EF *arg1, void *p2)
{
  void **arg0 = (void **) p0;
  Vec801EF d;
  Matrix801EF *arg2 = (Matrix801EF *) p2;
  Matrix801EF m;
  Vec801EF zv;
  Vec801EF a;
  Vec801EF S[3];
  Vec801EF b;
  Vec801EF out[3];
  Vec801EF R[3];
  float scale = *((float *) (((char *) ((void **) p0)) + 0x20));
  float k = (-scale) * lbl_80562EF0;
  float s;
  float r;
  float f31;
  m = *arg2;
  m.pos.x += arg1->x.x * k;
  m.pos.y += arg1->x.y * k;
  m.pos.z += arg1->x.z * k;
  if ((((((scale + 1) - 1) - 1) + 1) + 1) > ((((((0, ((lbl_80562EE4 - (-1)) + -1) - ((0, 1)))) + 1) - 1) + 1) + 1))
  {
    zv.x = lbl_80562EE4; zv.y = lbl_80562EF4; zv.z = lbl_80562EE4;
    buildEulerRotationMatrix(&d, &zv);
    mat33Mul(&m, &d, &m);
  }
  MRModel_SetInstanceTransform(((void **) p0)[0], &m);
  a.x = m.pos.x + (m.y.x * lbl_80562EFC);
  a.y = m.pos.y + (m.y.y * lbl_80562EFC);
  a.z = m.pos.z + (m.z.y * lbl_80562EFC);
  computeNodeWorldTranslation(&b, ((void **) p0)[1], arg1);
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  PSVECNormalize(&d, &d);
  s = scale * PSVECDotProduct(&d, &arg1->x);
  r = (float) atan2Thunk(s, PSVECDotProduct(&d, &arg1->y));
  f31 = lbl_80562EF8;
  setTransformZRotation(((void **) p0)[1], (r * scale) - (scale * f31));
  a.x = m.pos.x + (m.y.x * lbl_80562F00);
  a.y = (m.y.y * lbl_80562F00) + m.pos.y;
  a.z = m.pos.z + (m.z.y * lbl_80562F00);
  computeNodeWorldTranslation(&b, ((void **) p0)[2], arg1);
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  PSVECNormalize(&d, &d);
  s = scale * PSVECDotProduct(&d, &arg1->x);
  r = (float) atan2Thunk(s, PSVECDotProduct(&d, &arg1->y));
  f31 = r * scale;
  setTransformZRotation(((void **) p0)[2], f31);
  computeNodeWorldTranslation(&b, ((void **) p0)[5], arg1);
  computeNodeWorldTranslation(&a, ((void **) p0)[4], arg1);
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  PSVECNormalize(&d, &d);
  {
    float f24 = PSVECDotProduct(&d, &arg1->y);
    float dotx = PSVECDotProduct(&d, &arg1->x);
    float fv = (-scale) * ((float) atan2Thunk(scale * dotx, f24));
    setTransformZRotation(arg0[5], fv - f31);
    setTransformZRotation(arg0[4], fv);
  }
  computeNodeWorldTranslation(&b, ((void **) p0)[3], arg1);
  computeNodeWorldTranslation(&a, ((void **) p0)[6], arg1);
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  {
    float f25 = PSVECDotProduct(&d, &arg1->y) / (*((float *) (((char *) arg0) + 0x1C)));
    float cc = cos(-f31);
    float ss = sin(-f31);
    float e4 = lbl_80562EE4;
    float eC = lbl_80562EEC;
    R[0].x = cc; R[0].y = ss; R[0].z = e4;
    R[1].x = -ss; R[1].y = cc; R[1].z = e4;
    R[2].x = e4; R[2].y = e4; R[2].z = eC;
    S[0].x = eC; S[0].y = e4; S[0].z = e4;
    S[1].x = e4; S[1].y = f25; S[1].z = e4;
    S[2].x = e4; S[2].y = e4; S[2].z = eC;
    out[0].x = dotProduct3(R[0].x, S[0].x, R[1].x, S[0].y, R[2].x, S[0].z);
    out[1].x = (unsigned int) dotProduct3(R[0].x, S[1].x, R[1].x, S[1].y, R[2].x, S[1].z);
    out[2].x = dotProduct3(R[0].x, S[2].x, R[1].x, (0, S[2].y), R[2].x, S[2].z);
    out[0].y = dotProduct3(R[0].y, S[0].x, R[1].y, S[0].y, R[2].y, S[0].z);
    out[1].y = dotProduct3(R[0].y, S[1].x, R[1].y, S[1].y, R[2].y, S[1].z);
    out[2].y = dotProduct3(R[0].y, (0, S[2].x), R[1].y, S[2].y, R[2].y, S[2].z);
    out[0].z = dotProduct3(R[0].z, S[0].x, R[1].z, S[0].y, R[2].z, S[0].z);
    out[1].z = dotProduct3(R[0].z, S[1].x, R[1].z, S[1].y, R[2].z, S[1].z);
    out[2].z = dotProduct3(R[0].z, S[2].x, R[1].z, S[2].y, R[2].z, S[2].z);
  }
  setTransformMatrix(((void **) p0)[3], out);
  setInstanceWorldTransform(((void **) p0)[1], arg1);
  setInstanceWorldTransform(((void **) p0)[2], arg1);
  setInstanceWorldTransform(((void **) p0)[5], arg1);
  setInstanceWorldTransform(((void **) p0)[3], arg1);
  setInstanceWorldTransform(((void **) p0)[4], arg1);
}
#pragma pop

extern float lbl_80562EE4, lbl_80562F04, lbl_80562F08, lbl_80562F0C;
extern float GetWheelTireRadius(void **);
extern void fn_801EF53C(void *, Matrix801EF *, void *);
extern int queueVec3Thunk(int, Vec801EF *, int);
extern void MRModel_SubmitInstanceAt(void *, Matrix801EF *, int, int);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801EFC90(void **arg0, const void *arg1, void **arg2)
{
  typedef struct { Vec801EF x, y, z; } Mat33;
  typedef struct { Mat33 rot; Vec801EF pos; } Mat43;
  float z = (*((float *) (((char *) arg1) + 0xf0))) - lbl_80562F04;
  Mat43 base = *((Mat43 *) arg1);
  float y = GetWheelTireRadius((void **) arg2[1]) - lbl_80562F08;
  float x = (*((float *) (((char *) arg1) + 0xe8))) - lbl_80562F0C;
  Mat43 left;
  Mat43 right;
  Mat33 tmp_rot;
  Vec801EF offsets[2];
  Vec801EF tmp_pos;
  unsigned int n;
  base.pos.x += base.rot.z.x * z;
  base.pos.y += base.rot.z.y * z;
  base.pos.z += base.rot.z.z * z;
  base.pos.x += base.rot.y.x * y;
  base.pos.y += base.rot.y.y * y;
  base.pos.z += base.rot.y.z * y;
  left.pos = base.pos;
  tmp_rot = base.rot;
  left.rot = tmp_rot;
  tmp_pos = base.pos;
  left.pos.x = base.pos.x + (base.rot.x.x * (-x));
  left.pos.y = base.pos.y + (base.rot.x.y * (-x));
  left.pos.z = base.pos.z + (base.rot.x.z * (-x));
  right.pos = tmp_pos;
  right.rot = tmp_rot;
  right.pos.x = base.pos.x + (base.rot.x.x * x);
  right.pos.y = base.pos.y + (base.rot.x.y * x);
  right.pos.z = base.pos.z + (base.rot.x.z * x);
  offsets[0].x = x;
  offsets[0].y = lbl_80562EE4;
  offsets[0].z = lbl_80562EE4;
  offsets[1].x = -x;
  offsets[1].y = lbl_80562EE4;
  offsets[1].z = lbl_80562EE4;
  n = queueVec3Thunk(1, offsets, 2);
  MRModel_SubmitInstanceAt(*((void **) (*arg0)), (Matrix801EF *)&base, n, -1);
  fn_801EF53C(((char *) (*arg0)) + 4, (Matrix801EF *)&left, ((char *) arg2[0]) + 0x18);
  fn_801EF53C(((char *) (*arg0)) + 0x28, (Matrix801EF *)&right, ((char *) arg2[1]) + 0x18);
}
#pragma pop

