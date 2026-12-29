// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { float x, y, z; } Vec3;

extern "C" float PSQUATMultiply(void *, void *, void *);
extern "C" float s_floatEpsilon[];
extern float lbl_80562928;
extern "C" {
void setLightAttenuation(void *, float, float, float);
void noopVec3ElementInit(float *);
float floatMax(float, float);
void transformVecByMatrix(float *, float *, int);
void intVec3Copy(int *, int *);
void vec3Copy(void *, float *);
float absFloat(float);
void transformPoint(int *, float *, int);
void scaleVec3(int, float *, float);
float vectorSquaredLength(float *);
void vec3_sub(float *, float *, int *);
void scaleAddVec3(float *, float *, float *, float);
extern float lbl_80562900, lbl_80562904, lbl_8056290C;
extern float lbl_80562934, lbl_80562938, lbl_8056293C, lbl_80562940, lbl_80562944;
}

extern "C" void integrateParticlePositions(void *);
extern "C" void solveParticleConstraints(int);
extern "C" void fillParticleSimOutputs(void*);
extern "C" void stepParticleSim(int);
extern "C" int operatorNew(int, int *);
extern int initParticleSim(int, int, int, int);
extern "C" int fn_80128668(int);
extern int sPpsysTag;
extern "C" int __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv(int, int);
extern "C" int freeNewArrayBlock(int);
#pragma dont_inline on
extern "C" int operatorNewArray(int, const char *);
extern "C" char lbl_80336AF0[];
extern "C" float lbl_80562908;
#pragma push
#pragma scheduling 603
extern "C" int initParticleSim(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int *base = (int *)arg0;
    register float a, b, c, d;
    int size1 = arg2 * 0x14;
    float *temp;
    base[2] = arg2;
    base[1] = arg1;
    int size2 = arg3 * 0x18;
    base[3] = arg3;
    int size3 = arg4 * 0x1C;
    base[4] = arg4;
    int size4 = arg1 * 0x30;
    int total = size3 + size4;
    int size = size2 + size1;
    int memory = operatorNewArray(size + total, lbl_80336AF0);
    base[0] = memory;
    base[9] = memory;
    int p = memory + arg1 * 0xC;
    base[10] = p;
    p += arg1 * 0xC;
    base[11] = p;
    p += arg1 * 0xC;
    base[12] = p;
    p += arg1 * 4;
    base[13] = p;
    p += arg1 * 4;
    base[14] = p;
    p += arg1 * 4;
    base[18] = p;
    p += size1;
    base[19] = p;
    p += size2;
    if (arg4 > 0) base[20] = p;
    else base[20] = 0;
    c = lbl_80562904;
    d = lbl_80562900;
    b = lbl_80562908;
    a = lbl_8056290C;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
    base[8] = 0;
    temp = (float *)(arg0 + 0x54);
    *temp = d;
    *(float *)(arg0 + 0x3C) = c;
    *(float *)(arg0 + 0x40) = b;
    *(float *)(arg0 + 0x44) = c;
    *(float *)(arg0 + 0x64) = c;
    *(float *)(arg0 + 0x68) = a;
    *(float *)(arg0 + 0x6C) = c;
    *(float *)(arg0 + 0x58) = c;
    *(float *)(arg0 + 0x5C) = c;
    *(float *)(arg0 + 0x60) = c;
    return arg0;
}
#pragma pop
/* J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer::~J2DAnmTexPatternTIMGPointer()
 * -- CodeWarrior's deleting destructor.  createParticleSimFromParams allocates the 0x70-byte
 * object and initParticleSim stores at +0 the one block operatorNewArray made for all
 * of its arrays; this frees that block (freeNewArrayBlock is the free routine for
 * operatorNewArray blocks) and, when the destructor was called through delete
 * (flag > 0), the object itself (fn_80128668).  destroyTexPatternAnimation is the release
 * helper that passes 0 here and frees the object itself afterwards. */
extern "C" int __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv(int self, int shouldDelete) {
    if (self != 0) {
        freeNewArrayBlock(*(int *)self);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}
#pragma dont_inline reset
extern float lbl_80562910, lbl_80562914;
#pragma push
#pragma scheduling 603
#pragma opt_common_subs on
void integrateParticlePositions(void *arg0) {
    struct ParticleSim {
        char pad00[0x14];
        int count;     // 0x14
        char pad18[0x0C];
        Vec3 *pos;     // 0x24
        Vec3 *prev;    // 0x28
        Vec3 *acc;     // 0x2C
        char pad30[0x24];
        float dt;      // 0x54
    };
    ParticleSim *sim = (ParticleSim *)arg0;
    for (int i = 0; i < sim->count; i++) {
        Vec3 *p0 = &sim->pos[i];
        Vec3 *p1 = &sim->prev[i];
        Vec3 *p2 = &sim->acc[i];
        Vec3 tmp = *p0;
        float a = 1.995f;
        float b = -0.995f;
        p0->x *= a;
        p0->y *= a;
        p0->z *= a;
        p0->x += p1->x * b;
        p0->y += p1->y * b;
        p0->z += p1->z * b;
        float dt2 = sim->dt * sim->dt;
        p0->x += p2->x * dt2;
        p0->y += p2->y * dt2;
        p0->z += p2->z * dt2;
        *p1 = tmp;
    }
}
#pragma pop
/* Fill all particle-sim output vectors (+0x2C array, count +0x14, stride 12) with the sim's fill vec3 (+0x3C). */
void fillParticleSimOutputs(void *sim) {
    #define outCount (*(int *)((char *)sim + 0x14))
    #define outBase  (*(char * volatile *)((char *)sim + 0x2C))
    #define fillX    (*(float *)((char *)sim + 0x3C))
    #define fillY    (*(float *)((char *)sim + 0x40))
    #define fillZ    (*(float *)((char *)sim + 0x44))

    int offset;
    int i;
    char *dst;
    i = 0;
    offset = 0;
    while (i < outCount) {
        dst = outBase;
        i++;
        *(float *)(dst + offset) = fillX;
        float *out = (float *)(dst + offset);
        offset += 12;
        out[1] = fillY;
        out[2] = fillZ;
    }

    #undef outCount
    #undef outBase
    #undef fillX
    #undef fillY
    #undef fillZ
}
extern "C" float PSVECDotProduct(float *, float *);
extern "C" float PSVECMag(float *);
extern "C" double mslSqrt();
extern "C" float lbl_80562904, lbl_8056290C, lbl_80562918, lbl_8056291C, lbl_80562920, lbl_80562924;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void solveParticleConstraints(int arg0)
{
  char *base = (char *) arg0;
  int iter;
  register float c90C;
  register float c924;
  register float c920;
  register float c904;
  register float c91C;
  c91C = lbl_8056291C;
  c924 = lbl_80562924;
  c90C = lbl_8056290C;
  c920 = lbl_80562920;
  c904 = lbl_80562904;
  float frame[3];
  float diffA[3];
  float scaled[3];
  float diffB[3];
  float d1[3];
  float d2[3];
  float *m;
  float *out;
  int offset;
  int i;
  char *e;
  float y;
  float x0;
  float z;
  float x1;
  float x2_1;
  float x2_2;
  float x;
  float y0;
  float y1;
  float y2;
  float z0;
  float z1;
  float z2;
  for (iter = 0; iter < 2; iter++)
  {
    for (i = 0, offset = 0; i < (*((int *) (base + 0x1C))); offset += 0x18, i++)
    {
      e = (*((char **) (base + 0x4C))) + offset;
      if ((*((unsigned char *) (e + 0x14))) != 0)
      {
        m = *((float **) (e + 4));
        out = (float *) (((char *) (*((float **) (base + 0x24)))) + ((*((int *) e)) * 12));
        if (((char *) out) == (e + 8))
        {
          x = *((float *) (e + 8));
          y = *((float *) (e + 0xC));
          z = *((float *) (e + 0x10));
          x0 = m[0] * x;
          y1 = m[4] * y;
          x1 = x * m[1];
          z0 = m[6] * z;
          x2_1 = m[2] * x;
          y2 = m[5] * y;
          z1 = z * m[7];
          z2 = m[8] * z;
          y0 = y * m[3];
          out[0] = z0 + (x0 + y0);
          out[1] = z1 + (x1 + y1);
          out[2] = z2 + (x2_1 + y2);
        }
        else
        {
          out[0] = (m[6] * (*((float *) (e + 0x10)))) + ((m[3] * (*((float *) (e + 0xC)))) + (m[0] * (*((float *) (e + 8)))));
          out[1] = (m[7] * (*((float *) (e + 0x10)))) + ((m[4] * (*((float *) (e + 0xC)))) + (((0, m[1])) * (*((float *) (e + 8)))));
          out[2] = (m[8] * (*((float *) (e + 0x10)))) + ((m[2] * (*((float *) (e + 8)))) + (m[5] * (*((float *) (e + 0xC)))));
        }
        out[0] += m[9];
        out[1] += m[10];
        out[2] += m[11];
      }
    }

    {
      int stride;
      int count;
      int i1;
      int i2;
      char *en;
      float w2;
      float w1;
      float *p1;
      float *p2;
      float *mat;
      float dot;
      float mag;
      float scale;
      float ratio;
      float fa;
      float fb;
      for (count = 0, stride = 0; count < (*((int *) (base + 0x20))); stride += 0x1C, count++)
      {
        en = ((char *) (*((int **) (base + 0x50)))) + stride;
        i1 = *((int *) en);
        i2 = *((int *) (en + 4));
        w1 = ((float *) (*((char **) (base + 0x34))))[i1];
        w2 = ((float *) (*((char **) (base + 0x34))))[i2];
        p1 = (float *) (((char *) (*((float **) base))) + ((i1 + 0x24) * 12));
        p2 = (float *) (((char *) (*((float **) (base + 0x24)))) + (i2 * 12));
        if (((int *) (*((char **) (base + 0x38))))[i1] == 0)
        {
          w2 = lbl_80562918;
        }
        if (((int *) (*((char **) (base + 0x38))))[i2] == 0)
        {
          w1 = lbl_80562918;
        }
        mat = *((float **) (en + 0x18));
        if (((char *) frame) == (en + 0xC))
        {
          y = *((float *) (en + 0x10));
          x = *((float *) (en + 0xC));
          z = *((float *) (en + 0x14));
          y1 = y * mat[4];
          y0 = y * mat[3];
          x0 = x * mat[0];
          z1 = z * mat[7];
          x1 = x * mat[1];
          x2_2 = x * mat[2];
          y2 = y * mat[5];
          z0 = z * mat[6];
          z2 = z * mat[8];
          frame[0] = z0 + (x0 + y0);
          frame[1] = z1 + (x1 + y1);
          frame[2] = z2 + (x2_2 + y2);
        }
        else
        {
          frame[0] = ((*((float *) (en + 0x14))) * mat[6]) + (((*((float *) (en + 0xC))) * mat[0]) + ((*((float *) (en + 0x10))) * mat[3]));
          frame[1] = ((*((float *) (en + 0x14))) * mat[7]) + (((*((float *) (en + 0xC))) * mat[1]) + ((*((float *) (en + 0x10))) * mat[4]));
          frame[2] = ((*((float *) (0x14 + en))) * mat[8]) + (((*((float *) (en + 0xC))) * mat[2]) + ((*((float *) (en + ((0, 0x10))))) * mat[5]));
        }
        diffA[0] = p2[0] - p1[0];
        diffA[1] = p2[1] - p1[1];
        diffA[2] = p2[2] - p1[2];
        dot = PSVECDotProduct(frame, diffA);
        scaled[0] = frame[0] * dot;
        scaled[1] = frame[1] * dot;
        scaled[2] = frame[2] * dot;
        mag = PSVECMag(scaled);
        scale = mag * (w2 + w1);
        scale = (scale > c91C) ? (scale) : (c91C);
        ratio = ((*((float *) (en + 8))) * mag) / scale;
        fa = w2 * ratio;
        p1[0] += scaled[0] * fa;
        p1[1] += scaled[1] * fa;
        fb = (-w1) * ratio;
        p1[2] += scaled[2] * fa;
        p2[0] += scaled[0] * fb;
        p2[1] += scaled[1] * fb;
        p2[2] += scaled[2] * fb;
      }

    }
    {
      int stride;
      int count;
      int i1;
      int i2;
      char *en;
      float w2;
      float w1;
      float *p1;
      float *p2;
      float mag;
      float scale;
      float ratio;
      float fa;
      float fb;
      for (count = 0, stride = 0; count < (*((int *) (base + 0x18))); stride += 0x14, count++)
      {
        en = ((char *) (*((int **) (base + 0x48)))) + stride;
        i1 = *((int *) en);
        i2 = *((int *) (en + 4));
        w1 = ((float *) (*((char **) (base + 0x34))))[i1];
        w2 = ((float *) (*((char **) (base + 0x34))))[i2];
        p1 = (float *) (((char *) (*((float **) base))) + ((i1 + 0x24) * 12));
        p2 = (float *) (((char *) (*((float **) (base + 0x24)))) + (i2 * 12));
        if (((int *) (*((char **) (base + 0x38))))[i1] == 0)
        {
          w2 = lbl_80562918;
        }
        if (((int *) (*((char **) (base + 0x38))))[i2] == 0)
        {
          w1 = lbl_80562918;
        }
        diffB[0] = p2[0] - p1[0];
        diffB[1] = p2[1] - p1[1];
        diffB[2] = p2[2] - p1[2];
        mag = PSVECMag(diffB);
        scale = mag * (w2 + w1);
        scale = (scale > c91C) ? (scale) : (c91C);
        ratio = ((*((float *) (en + 0x10))) * (mag - (*((float *) (en + 8))))) / scale;
        if (((*((unsigned char *) (en + 0xC))) == 0) || (ratio > c904))
        {
          do
          {
            fa = w1 * ratio;
            p1[0] += diffB[0] * fa;
            p1[1] += diffB[1] * fa;
          }
          while (0);
          fb = (-w2) * ratio;
          p1[2] += diffB[2] * fa;
          p2[0] += diffB[0] * fb;
          p2[1] += diffB[1] * fb;
          p2[2] += diffB[2] * fb;
        }
      }

    }
    {
      int stride;
      int count;
      float *p;
      float *q;
      float dot;
      float dm;
      for (count = 0, stride = 0, arg0 = 0; count < (*((int *) (base + 0x14))); stride += 0xC, arg0 += 4, count++)
      {
        p = (float *) (((char *) (*((float **) (base + 0x24)))) + stride);
        q = (float *) (((char *) (*((float **) (base + 0x28)))) + stride);
        d1[0] = p[0] - q[0];
        d1[1] = p[1] - q[1];
        d1[2] = p[2] - q[2];
        d2[0] = p[0] - (*((float *) (base + 0x58)));
        d2[1] = p[1] - (*((float *) (base + 0x5C)));
        d2[2] = p[2] - (*((float *) (base + 0x60)));
        dot = PSVECDotProduct(d2, (float *) (base + 0x64)) - (*((float *) (((char *) (*((char **) (base + 0x30)))) + arg0)));
        if (dot < c904)
        {
          dot = -dot;
          p[0] += (*((float *) (base + 0x64))) * dot;
          p[1] += (*((float *) (base + 0x68))) * dot;
          p[2] += (*((float *) (base + 0x6C))) * dot;
          dm = -PSVECDotProduct((float *) (base + 0x64), d1);
          d1[0] += (*((float *) (base + 0x64))) * dm;
          d1[1] += (*((float *) (base + 0x68))) * dm;
          d1[2] += (*((float *) (base + 0x6C))) * dm;
          if (PSVECDotProduct(d1, d1) > c920)
          {
            float denom = (float) mslSqrt();
            float r = c924 / denom;
            if (c90C < r)
            {
              r = c90C;
            }
            p[0] += d1[0] * (-r);
            p[1] += d1[1] * (-r);
            p[2] += d1[2] * (-r);
          }
          else
          {
            p[0] -= d1[0];
            p[1] -= d1[1];
            p[2] -= d1[2];
          }
        }
      }

    }
  }

}
#pragma pop
extern void stepParticleSim(int);
#pragma force_active on
void integrateParticlePositions(void *);
void solveParticleConstraints(int);
void fillParticleSimOutputs(void*);
void stepParticleSim(int arg0);
extern "C" void integrateParticlePositions(void *);
extern "C" void solveParticleConstraints(int);
extern "C" void fillParticleSimOutputs(void*);
#pragma dont_inline on
// Run one particle-simulation step: integrate positions, solve constraints, then write outputs.
extern "C" void stepParticleSim(int state) {
    integrateParticlePositions((void *)state);
    solveParticleConstraints(state);
    fillParticleSimOutputs((void *)state);
}
#pragma dont_inline reset
#pragma force_active reset
/* No-op hook in the particle-system module: the global startup sequence
 * (fn_80178DD4) calls it between loadFeedbackSfx and loadSoeventValueFiles, but
 * the body is empty. */
extern "C" void noopParticleStartupHook(void) {
}

/* No-op teardown hook: called by the global shutdown sequence (globalShutdown)
 * among the subsystem shutdown routines, but its body is empty. */
/* Empty teardown hook in the particle-system module: globalShutdown calls it with the other subsystem shutdown routines, but it does nothing. */ extern "C" void noopParticleShutdownHook(void) {
}

/* Allocates a 0x70-byte ppsys object and initializes it as a particle simulation with the three counts (no fourth group). */ extern "C" int createParticleSim(int count1, int count2, int count3) {
    /* Allocate a 0x70-byte object using the shared tag and initialize it with the given parameters. */
    int obj = operatorNew(0x70, &sPpsysTag);
    if (obj != 0) {
        initParticleSim(obj, count1, count2, count3, 0);
    }
    return obj;
}

extern "C" int initParticleSim(int, int, int, int);
extern "C" int initParticleSim(int, int, int, int, int);
/* Allocates a 0x70-byte object from the "ppsys" heap and initializes it
 * using the four 32-bit values stored at offsets 0x10-0x1C of params. */
/* Allocates a 0x70-byte ppsys object and initializes it with initParticleSim from the four counts at offsets 0x10-0x1C of params. */ extern "C" int createParticleSimFromParams(void *params) {
    int obj = operatorNew(0x70, &sPpsysTag);
    if (obj != 0) {
        initParticleSim(obj,
                    *(int *)((char *)params + 0x10),
                    *(int *)((char *)params + 0x14),
                    *(int *)((char *)params + 0x18),
                    *(int *)((char *)params + 0x1C));
    }
    return obj;
}

/* Destroys a J2DAnmTexPatternTIMGPointer object and frees its storage. */
/* Destroys a J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer animation object (frees its array block) and frees the object itself. */ extern "C" void destroyTexPatternAnimation(int texPatternAnim) {
    if (texPatternAnim != 0) {
        __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv(texPatternAnim, 0);
        fn_80128668(texPatternAnim);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_801C1CBC(void *arg0, int arg1, void *arg2, int arg3, void *arg4, int arg5, void *arg6) {
#pragma scheduling 603
    struct ParticleInit {
        float x, y, z;
        float rad;
        float invMass;
    };
    struct ConstraintInit {
        int first;
        int second;
        float len;
        float factor;
    };
    struct AnchorInit {
        int first;
        float *mat;
        Vec3 *pos;
    };
    struct Constraint {
        int first;
        int second;
        float restLen;
        unsigned char flag;
        float stiffness;
    };
    struct Anchor {
        int first;
        float *mat;
        Vec3 offset;
        unsigned char active;
    };
    struct ParticleSim {
        char pad00[0x14];
        int numParticles;   // 0x14
        int numConstraints; // 0x18
        int numAnchors;     // 0x1C
        int numOther;       // 0x20
        Vec3 *pos;          // 0x24
        Vec3 *prev;         // 0x28
        Vec3 *acc;          // 0x2C
        float *invMass;     // 0x30
        float *rad;         // 0x34
        int *active;        // 0x38
        char pad3C[0x0C];
        Constraint *constraints; // 0x48
        Anchor *anchors;    // 0x4C
    };

    ParticleSim *sim = (ParticleSim *)arg0;
    int i;
    sim->numParticles = 0;
    sim->numConstraints = 0;
    sim->numAnchors = 0;
    sim->numOther = 0;

    ParticleInit *pInit = (ParticleInit *)arg2;
    for (i = 0; i < arg1; i++) {
        int idx = sim->numParticles++;
        Vec3 *p = sim->pos;
        float x = pInit->x;
        float y = pInit->y;
        float z = pInit->z;
        float invMass = pInit->invMass;
        float rad = pInit->rad;
        p[idx].x = x;
        p[idx].y = y;
        p[idx].z = z;
        p = sim->prev;
        p[idx].x = x;
        p[idx].y = y;
        p[idx].z = z;
        p = sim->acc;
        p[idx].x = 0.0f;
        p[idx].y = 0.0f;
        p[idx].z = 0.0f;
        sim->invMass[idx] = invMass;
        sim->rad[idx] = rad;
        sim->active[idx] = 1;
        pInit++;
    }

    ConstraintInit *cInit = (ConstraintInit *)arg4;
    for (i = 0; i < arg3; i++) {
        float factor = cInit->factor;
        if ((float)__fabs(factor) <= s_floatEpsilon[0]) {
            factor = 1.0f;
        }
        int idx = sim->numConstraints;
        int first = cInit->first;
        int second = cInit->second;
        float len = cInit->len;
        sim->numConstraints = idx + 1;
        Constraint *arr = sim->constraints;
        arr[idx].first = first;
        Constraint *c = &arr[idx];
        c->second = second;
        float dist = ((float (*)(void *, void *))PSQUATMultiply)(&sim->pos[first], &sim->pos[second]);
        c->restLen = len + dist;
        c->stiffness = (float)__fabs(factor);
        c->flag = factor < -0.001f;
        cInit++;
    }

    AnchorInit *aInit = (AnchorInit *)arg6;
    for (i = 0; i < arg5; i++) {
        Vec3 *obj = aInit->pos;
        if (obj != 0) {
            float *mat = aInit->mat;
            int first = aInit->first;
            Vec3 v;
            v.x = obj->x - mat[9];
            v.y = obj->y - mat[10];
            v.z = obj->z - mat[11];
            float x = v.z * mat[2] + (v.x * mat[0] + v.y * mat[1]);
            float y = v.z * mat[5] + (v.x * mat[3] + v.y * mat[4]);
            float z = v.z * mat[8] + (v.x * mat[6] + v.y * mat[7]);
            v.x = x;
            v.y = y;
            v.z = z;
            int idx = sim->numAnchors++;
            Anchor *a = &sim->anchors[idx];
            a->active = 1;
            a->first = first;
            a->mat = mat;
            a->offset.x = v.x;
            a->offset.y = v.y;
            a->offset.z = v.z;
            sim->active[first] = 0;
        } else {
            float *mat = aInit->mat;
            int first = aInit->first;
            Vec3 v;
            v.x = sim->pos[first].x - mat[9];
            v.y = sim->pos[first].y - mat[10];
            v.z = sim->pos[first].z - mat[11];
            float x = v.z * mat[2] + (v.x * mat[0] + v.y * mat[1]);
            float y = v.z * mat[5] + (v.x * mat[3] + v.y * mat[4]);
            float z = v.z * mat[8] + (v.x * mat[6] + v.y * mat[7]);
            v.x = x;
            v.y = y;
            v.z = z;
            int idx = sim->numAnchors++;
            Anchor *a = &sim->anchors[idx];
            a->active = 1;
            a->first = first;
            a->mat = mat;
            a->offset.x = v.x;
            a->offset.y = v.y;
            a->offset.z = v.z;
            sim->active[first] = 0;
        }
        aInit++;
    }
}
#pragma pop
extern "C" double __fabs(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_801C2170(void *arg0, void *arg1, const float *m) {
#pragma scheduling 603
    struct B0 { float x, y, z, e, d; };
    struct B1 { int first, second; float d, e; };
    struct B2 { int first; int unk4; float *v; };
    struct B3 { int first, second; float d, f1, f2, f3; int unk18; };
    struct Arg1 {
        B0 *arr0;
        B1 *arr4;
        B2 *arr8;
        B3 *arrC;
        int count0;
        int count1;
        int count2;
        int count3;
    };
    char *a = (char *)arg0;
    Arg1 *b = (Arg1 *)arg1;
    char *q;
    float bound;
    float out[3], x, y, z, d, e, zero;
    const float *v;
    float *dst, *base;
    register int i;
    int index, first, second;
    int k;
    int count = b->count0;
    *(int *)(a + 0x14) = 0;
    *(int *)(a + 0x18) = 0;
    *(int *)(a + 0x1c) = 0;
    *(int *)(a + 0x20) = 0;
    i = 0;
    if (count > 0) {
        zero = lbl_80562904;
        for (; i < b->count0; i++) {
            B0 *p = &b->arr0[i];
            v = (const float *)p;
            if (out == v) {
                float m3, y_, x_, m0, m1, m4, z_, m6, m7, m2, m5, m8;
                m3 = m[3]; y_ = v[1]; m4 = m[4]; m5 = m[5];
                m0 = m[0]; x_ = v[0]; m1 = m[1]; m2 = m[2];
                m6 = m[6]; z_ = v[2]; m7 = m[7]; m8 = m[8];
                out[0] = (z_ * m6) + ((x_ * m0) + (y_ * m3));
                out[1] = (z_ * m7) + ((x_ * m1) + (y_ * m4));
                out[2] = (z_ * m8) + ((x_ * m2) + (y_ * m5));
            } else {
                float m0, m1, m3, m4, m6, m7, m2, m5, m8;
                m3 = m[3]; m0 = m[0]; m6 = m[6];
                m4 = m[4]; m1 = m[1]; m7 = m[7];
                m5 = m[5]; m2 = m[2]; m8 = m[8];
                out[0] = v[2]*m6 + (v[0]*m0 + v[1]*m3);
                out[1] = v[2]*m7 + (v[1]*m4 + v[0]*m1);
                out[2] = v[2]*m8 + (v[1]*m5 + v[0]*m2);
            }
            x = out[0] + m[9]; y = out[1] + m[10]; z = out[2] + m[11];
            out[0] = x; out[1] = y; out[2] = z;
            e = v[3]; d = v[4];
            index = (*(int *)(a + 0x14))++;
            dst = (float *)((char *)*(float **)(a + 0x24) + index * 12);
            dst[0] = out[0]; dst[1] = out[1]; dst[2] = out[2];
            dst = (float *)((char *)*(float **)(a + 0x28) + index * 12);
            dst[0] = out[0]; dst[1] = out[1]; dst[2] = out[2];
            dst = (float *)((char *)*(float **)(a + 0x2c) + index * 12);
            dst[0] = zero; dst[1] = zero; dst[2] = zero;
            (*(float **)(a + 0x30))[index] = d;
            (*(float **)(a + 0x34))[index] = e;
            (*(int **)(a + 0x38))[index] = 1;
        }
    }
    for (i = 0; i < b->count1; i++) {
        char *qbase = *(char **)(a + 0x48);
        B1 *p = &b->arr4[i];
        index = *(int *)(a + 0x18);
        e = p->e; d = p->d;
        second = p->second; first = p->first;
        *(int *)(a + 0x18) = index + 1;
        *(int *)(qbase + index * 0x14) = first;
        *(int *)(qbase + index * 0x14 + 4) = second;
        base = *(float **)(a + 0x24);
        x = ((float (*)(void *, void *))PSQUATMultiply)((float *)((char *)base + first*12), (float *)((char *)base + second*12));
        y = (float)__fabs(e);
        *(float *)(qbase + index * 0x14 + 8) = d + x;
        *(float *)(qbase + index * 0x14 + 0x10) = y;
        *(unsigned char *)(qbase + index * 0x14 + 0xc) = e < -0.001f;
    }
    for (i = 0; i < b->count2; i++) {
        index = *(int *)(a + 0x1c);
        q = *(char **)(a + 0x4c) + index * 0x18;
        first = b->arr8[i].first;
        v = b->arr8[i].v;
        *(int *)(a + 0x1c) = index + 1;
        *(unsigned char *)(q + 0x14) = 1;
        *(int *)q = first;
        *(float **)(q + 4) = (float *)m;
        *(float *)(q + 8) = v[0]; *(float *)(q + 0xc) = v[1]; *(float *)(q + 0x10) = v[2];
        (*(int **)(a + 0x38))[first] = 0;
    }
    for (i = 0; i < b->count3; i++) {
        B3 *p2 = &b->arrC[i];
        char *qbase = *(char **)(a + 0x50);
        index = *(int *)(a + 0x20);
        d = p2->d; second = p2->second; first = p2->first;
        *(int *)(a + 0x20) = index + 1;
        *(int *)(qbase + index * 0x1c) = first;
        *(int *)(qbase + index * 0x1c + 4) = second;
        *(float *)(qbase + index * 0x1c + 8) = d;
        *(float *)(qbase + index * 0x1c + 12) = p2->f1;
        *(float *)(qbase + index * 0x1c + 16) = p2->f2;
        *(float *)(qbase + index * 0x1c + 20) = p2->f3;
        *(float **)(qbase + index * 0x1c + 24) = (float *)m;
    }
}
#pragma pop

extern float lbl_8056292C;
extern "C" void PSVECCrossProduct(const float *, const float *, float *);
extern "C" void PSVECCrossProduct(const float *, const float *, float *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_801C256C(void *arg0, float *arg1, float *arg2, float *arg3) {
#pragma opt_common_subs off
#pragma scheduling invalid_target
    char *base = (char *)arg0;
    volatile float cross[3];
    float delta[3];
    int index = 0;
    int offset = 0;
    register float scale = lbl_8056292C;
    goto check;
loop:
    {
        char *sourceData = *(char **)(base + 0x24);
        float cy = arg2[1];
        float cx = arg2[0];
        float cz = arg2[2];
        float temp;
        temp = *(float *)(sourceData + offset);
        delta[0] = temp - cx;
        delta[1] = *(float *)(sourceData + offset + 4) - cy;
        delta[2] = *(float *)(sourceData + offset + 8) - cz;
        PSVECCrossProduct(arg3, delta, (float *)cross);
        ++index;
        float y = cross[1] + arg1[1];
        float x = cross[0] + arg1[0];
        float z = cross[2] + arg1[2];
        cross[0] = x;
        cross[1] = y;
        cross[2] = z;
        float xs = x * scale;
        char *srcBase = *(char **)(base + 0x24);
        char *dstBase = *(char **)(base + 0x28);
        char *dst = dstBase + offset;
        char *src = srcBase + offset;
        float sourceOutX = *(float *)(srcBase + offset);
        *(float *)(dstBase + offset) = sourceOutX + xs;
        offset += 0xC;
        *(float *)(dst + 4) = *(float *)(src + 4) + cross[1] * scale;
        *(float *)(dst + 8) = *(float *)(src + 8) + cross[2] * scale;
    }
check:
    if (index < *(int *)(base + 0x14))
        goto loop;
}
#pragma scheduling on
extern float lbl_80562930;
#define WAVE_PUSH_SCALE 0.0110011f   /* wave strength -> per-point accumulator kick */
extern "C" void updateFenceRopeSim(void *sim, float *outPoints, int *outCount, const Vec3 *anchorA, const Vec3 *anchorB, const Vec3 *push) {
    // sim: +0x14 point count, +0x24 positions, +0x2C per-point accumulators.
    // Stores the two anchors at +0x58/+0x64, adds push*0.0110011 to every
    // accumulator, steps the particle sim, then copies the point cloud out.
    float scaled[3];
    int n;
    int i;
    float *p;
    int off;
    float *q;
    int off2;
    int i2;
    float temp;

    *(Vec3 *)((char *)sim + 0x58) = *anchorA;
    *(Vec3 *)((char *)sim + 0x64) = *anchorB;
    float x = push->x;
    temp = WAVE_PUSH_SCALE;
    scaled[0] = x * temp;
    scaled[1] = push->y * temp;
    scaled[2] = push->z * temp;

    for (i = 0, off = 0; i < *(int *)((char *)sim + 0x14); i++, off += 0xC) {
        p = (float *)(*(char **)((char *)sim + 0x2C) + off);
        p[0] += scaled[0];
        p[1] += scaled[1];
        p[2] += scaled[2];
    }

    stepParticleSim((int)sim);

    n = *(int *)((char *)sim + 0x14);
    for (i2 = 0, off2 = 0; i2 < *(int *)((char *)sim + 0x14); i2++, off2 += 0xC) {
        q = (float *)(*(char **)((char *)sim + 0x24) + off2);
        outPoints[0] = q[0];
        outPoints[1] = q[1];
        outPoints[2] = q[2];
        outPoints += 3;
    }

    *outCount = n;
}
extern float lbl_80562930;
extern float lbl_80562928;
extern "C" float PSQUATMultiply(void *, void *, void *);
/** Kick a wave animation into a resource's particle sim: store the wave's two
    *  anchor points at +0x58/+0x64, add push*WAVE_PUSH_SCALE (the wave strength scale)
 *  to every per-point accumulator (+0x2C array, count +0x14, stride 0xC), then
 *  run one stepParticleSim step.  applyWaveAnimationOffsets calls it for the
 *  fall/up wave vectors; updateFenceRopeSim is the same kick that also copies
 *  the stepped point cloud back out. */
extern "C" void offsetResourceVertices(void *sim, const Vec3 *anchorA, const Vec3 *anchorB, const Vec3 *push) {
    float pushScaled[3];
    int i;
    float *acc;
    int byteOffset;
    float scale;

    *(Vec3 *)((char *)sim + 0x58) = *anchorA;
    *(Vec3 *)((char *)sim + 0x64) = *anchorB;
    float pushX = push->x;
    scale = WAVE_PUSH_SCALE;
    pushScaled[0] = pushX * scale;
    pushScaled[1] = push->y * scale;
    pushScaled[2] = push->z * scale;

    for (i = 0, byteOffset = 0; i < *(int *)((char *)sim + 0x14); i++, byteOffset += 0xC) {
        acc = (float *)(*(char **)((char *)sim + 0x2C) + byteOffset);
        acc[0] += pushScaled[0];
        acc[1] += pushScaled[1];
        acc[2] += pushScaled[2];
    }

    stepParticleSim((int)sim);
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Compute the averaged impact position and accumulated impact normal from the
 * visible elements of an effect list: transform each element into view space,
 * cull it against a frustum box, then weight its position into hitPos and its
 * direction into outNormal.  A negative count processes the whole list. */
extern "C" void ImpactEffect_calcHitAndNormal(void *effect, int mtx, float *origin, void *vecA, int vecB, int first, int count, int hitPos, int outNormal) {
    float dirVec[3], matVec[3], scaledVec[3], worldVec[3], viewPos[3], localPos[3], normalSum[3], hitSum[3];
    int end, vecIdx, vecOff, i;
    float f31, f30, f29, f28, f27, f26, f25, f24, f23, f22;

    end = count;
    if (count < 0)
        end = *(int *)((char *)effect + 0x14);
    setLightAttenuation(hitSum, lbl_80562904, lbl_80562904, lbl_80562904);
    setLightAttenuation(normalSum, lbl_80562904, lbl_80562904, lbl_80562904);
    f30 = lbl_80562904;
    vecOff = first * 0xC;
    f31 = lbl_80562934;
    f26 = f30;
    f25 = lbl_80562938;
    f27 = f30;
    f28 = f30;
    f29 = lbl_80562940;
    vecIdx = first * 4;
    i = first;
    for (; i < end; vecIdx += 4, vecOff += 0xC, i++) {
        if (*(int *)(*(int *)((char *)effect + 0x38) + vecIdx) == 0)
            continue;
        {
            float radius = *(float *)(*(int *)((char *)effect + 0x30) + vecIdx);
            float x, y, z;
            x = origin[0] + radius;
            y = origin[1] + radius;
            z = origin[2] + radius;
            f22 = f31 + x;
            f23 = f31 + y;
            f24 = f31 + z;
            intVec3Copy((int *)localPos, (int *)(*(int *)((char *)effect + 0x24) + vecOff));
            noopVec3ElementInit(viewPos);
            transformVecByMatrix(viewPos, localPos, mtx);
            noopVec3ElementInit(worldVec);
            noopVec3ElementInit(scaledVec);
            intVec3Copy((int *)matVec, (int *)vecA);
            scaleAddVec3(scaledVec, (float *)(*(int *)((char *)effect + 0x28) + vecOff), matVec, lbl_80562900);
            transformVecByMatrix(worldVec, scaledVec, mtx);
            if (!(absFloat(viewPos[0]) < f22))
                continue;
            if (!(absFloat(viewPos[1]) < f23))
                continue;
            if (!(absFloat(viewPos[2]) < f24))
                continue;
            if (absFloat(worldVec[0]) > f25 + f22) {
                if (viewPos[0] >= f26) {
                    f22 = f22;
                } else {
                    f22 = -f22;
                }
                viewPos[0] = f22;
            }
            if (absFloat(worldVec[1]) >= f25 + f23) {
                if (viewPos[1] > f27)
                    viewPos[1] = f23;
                else
                    viewPos[1] = -f23;
            }
            if (absFloat(worldVec[2]) >= f25 + f24) {
                if (viewPos[2] > f28)
                    viewPos[2] = f24;
                else
                    viewPos[2] = -f24;
            }
            transformPoint((int *)(*(int *)((char *)effect + 0x24) + vecOff), viewPos, mtx);
            noopVec3ElementInit(dirVec);
            vec3_sub(dirVec, localPos, (int *)(*(int *)((char *)effect + 0x24) + vecOff));
            f24 = floatMax(vectorSquaredLength(dirVec), lbl_8056293C);
            scaleAddVec3(normalSum, normalSum, dirVec, f29 * *(float *)(*(int *)((char *)effect + 0x34) + vecIdx));
            scaleAddVec3(hitSum, hitSum, (float *)(*(int *)((char *)effect + 0x24) + vecOff), f24);
            f30 += f24;
        }
    }
    if (hitPos != 0)
        scaleVec3(hitPos, hitSum, lbl_8056290C / floatMax(f30, lbl_80562944));
    if (outNormal != 0)
        vec3Copy((void *)outNormal, normalSum);
}
#pragma pop
/* Computes out = base + delta * scale component-wise for a 3D vector (Vec3 scale-and-add). */
/* Computes out = base + delta * scale component-wise for a 3D vector (Vec3 scale-and-add). */ void scaleAddVec3(float * __restrict out, float * __restrict base, float * __restrict delta, float scale) {
    float x = base[0] + delta[0] * scale;
    float y = base[1] + delta[1] * scale;
    float z = base[2] + delta[2] * scale;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* Extract three 32-bit fields from obj: the element count at +0x14, the data-list pointer at +0x24 and an extra value at +0x28. */
/* Copy a POLY shape's polygon count (+0x14), vertex-list pointer (+0x24, 12-byte stride) and extra field (+0x28) into the caller's outputs. */ extern "C" void extractPolyShapeData(void *obj, unsigned int *outCount, unsigned int *outList, unsigned int *outExtra) {
    *outCount = *(unsigned int *)((unsigned char *)obj + 0x14);
    *outList = *(unsigned int *)((unsigned char *)obj + 0x24);
    *outExtra = *(unsigned int *)((unsigned char *)obj + 0x28);
}

extern "C" const int gWireframeColor;
extern "C" float sSolidBeamWidth;
extern "C" void drawSolidBeam(float *, float *, int, float);
struct Vec3f { float x, y, z; };
static inline void Mtx43MultVec(const float *m, const Vec3f *src, Vec3f *dst) {
    if (dst == src) {
        float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
        m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
        m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
        m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
        dst->x = (z * m6) + ((x * m0) + (y * m3));
        dst->y = (z * m7) + ((x * m1) + (y * m4));
        dst->z = (z * m8) + ((x * m2) + (y * m5));
    } else {
        float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
        m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
        m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
        m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
        dst->x = (z * m6) + ((x * m0) + (y * m3));
        dst->y = (z * m7) + ((x * m1) + (y * m4));
        dst->z = (z * m8) + ((x * m2) + (y * m5));
    }
    {
        float x = dst->x + m[9];
        float y = dst->y + m[10];
        float z = dst->z + m[11];
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
}
#pragma push
#pragma opt_common_subs off
extern "C" void drawMeshWireframe(void *mesh, const float *xform) {
    // mesh: +0x18 edge count, +0x24 Vec3f vertex array, +0x48 edge list (20 bytes
    // per edge; its first two words are the edge's vertex indices).
    // xform: 4x3 affine transform (9 matrix floats, then a 3-float translation).
    int edgeCount = *(int *)((char *)mesh + 0x18);
    for (int i = 0; i < edgeCount; i++) {
        int *edge = (int *)(*(char **)((char *)mesh + 0x48) + i * 0x14);
        int ia = edge[0];
        int ib = edge[1];
        Vec3f a = (*(Vec3f **)((char *)mesh + 0x24))[ia];
        Vec3f b = (*(Vec3f **)((char *)mesh + 0x24))[ib];
        Vec3f outA;
        Vec3f outB;
        {
            const float *m = xform;
            const Vec3f *src = &a;
            Vec3f *dst = &outA;
            if (dst == src) {
                float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
                m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
                m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
                m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
                dst->x = (z * m6) + ((x * m0) + (y * m3));
                dst->y = (z * m7) + ((x * m1) + (y * m4));
                dst->z = (z * m8) + ((x * m2) + (y * m5));
            } else {
                float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
                m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
                m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
                m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
                dst->x = (z * m6) + ((x * m0) + (y * m3));
                dst->y = (z * m7) + ((x * m1) + (y * m4));
                dst->z = (z * m8) + ((x * m2) + (y * m5));
            }
            { float x = dst->x + m[9]; float y = dst->y + m[10]; float z = dst->z + m[11]; dst->x = x; dst->y = y; dst->z = z; }
        }
        {
            const float *m = xform;
            const Vec3f *src = &b;
            Vec3f *dst = &outB;
            if (dst == src) {
                float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
                m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
                m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
                m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
                dst->x = (z * m6) + ((x * m0) + (y * m3));
                dst->y = (z * m7) + ((x * m1) + (y * m4));
                dst->z = (z * m8) + ((x * m2) + (y * m5));
            } else {
                float m3, y, x, m0, m1, m4, z, m6, m7, m2, m5, m8;
                m3 = m[3]; y = src->y; m4 = m[4]; m5 = m[5];
                m0 = m[0]; x = src->x; m1 = m[1]; m2 = m[2];
                m6 = m[6]; z = src->z; m7 = m[7]; m8 = m[8];
                dst->x = (z * m6) + ((x * m0) + (y * m3));
                dst->y = (z * m7) + ((x * m1) + (y * m4));
                dst->z = (z * m8) + ((x * m2) + (y * m5));
            }
            { float x = dst->x + m[9]; float y = dst->y + m[10]; float z = dst->z + m[11]; dst->x = x; dst->y = y; dst->z = z; }
        }
        drawSolidBeam(&outA.x, &outB.x, gWireframeColor, sSolidBeamWidth);
    }
}
