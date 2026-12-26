// One cloth distance constraint ("edge") between two grid vertices, built by
// fn_801F5508. restDistSq is the squared rest length (PSVECSquareDistance at build).
typedef struct ClothEdge {
    unsigned short from;
    unsigned short to;
    float restDistSq;
} ClothEdge;

// One vertex held at a fixed world position (grid index + that position); the
// array at ClothEntry::pins is re-applied after every simulation pass.
typedef struct ClothPin {
    unsigned short vertex;
    float x, y, z;
    unsigned short pad;
} ClothPin;

// One cloth in a fabric group: a columns x rows grid of vertices relaxed by
// relaxClothConstraints, drawn with textureId. The uniform group stores these 0x48 bytes
// apart, the manual group 0x54 (its extra 0xC are the anchor offset at +0x48).
typedef struct ClothEntry {
    float *vertexBlock;   // 0x00 both position buffers, 2 * vertexCount * 0xC
    float *positions;     // 0x04 buffer the pass writes
    float *prevPositions; // 0x08 other half of vertexBlock, swapped each pass
    float *texCoords;     // 0x0C per vertex: s, t, colour bits
    int vertexCount;      // 0x10
    ClothEdge *edges;     // 0x14 distance constraints, edgeCount of them
    int edgeCount;        // 0x18
    ClothPin *pins;       // 0x1C grid vertices pinned in the world
    int pinCount;         // 0x20
    int textureId;        // 0x24 texture table index (RegisterTextureByName / releaseTextureRef)
    float scale;          // 0x28 log10 of the grid's world size
    int columns;          // 0x2C grid width in vertices
    int rows;             // 0x30 grid height in vertices
    int id;               // 0x34 id the visibility test MlistIsObjectFlagged is given
    unsigned char active; // 0x38 simulated and drawn while non-zero
    float windOffset;     // 0x3C subtracted from the wind's vertical part
    float windScale;      // 0x40 scales the wind vector
    float windFactor;     // 0x44 how much of the wind a pass applies
} ClothEntry;

// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void *operatorNewArray();
extern float PSVECSquareDistance(float *, float *);
extern char lbl_8033AD94[];
// split_file divides it into the game's real files (file_status shows its range).

extern void *gFabricGroup;
extern void *gNonUniformClothGroup;
extern void *gUniformClothGroup;
extern void *gUniformFabricDrawEntry;
extern void *gNonUniformFabricDrawEntry;
extern char gMeshTableNotFoundMsg[32];
__declspec(section ".data") extern float s_floatEpsilon;
extern void getWindVector(float *);
extern void *operatorNew(int, void *);
extern char lbl_8033AC68[];
extern char *sAnchorStyleNames[5];
extern char sInvalidAnchorStyleMsg[];
extern int stricmp(const char *, const char *);
extern void decodeBase64(void *, void *, void *);
extern void simulateFabricGroup(void *);
extern void drawClothGroupMeshes(void *);
extern void *findParamObject(void);
extern void Abend_Panic(const char *, ...);
extern void addManualFabric(void *, void *, void *);
extern char lbl_8033AE54[], lbl_8033AE78[];
extern char gPropTexture[];
typedef int (*GetterI)(void *, const char *);
typedef void (*SetterV)(void *, const char *);
extern void snapshotClothSetup(void *, void *, void *);
typedef void *FN_801F70D0_RETURN;
extern FN_801F70D0_RETURN releaseFabricGroup(void *, int);
extern void *destroyNonUniformClothGroup(void *, int);
typedef void *FN_801F6A08_RETURN;
extern FN_801F6A08_RETURN destroyClothGroup(void *, int);
extern void addFabricEntry();
extern void *initUniformClothGroup(void *);
extern void *initNonUniformClothGroup(void *);
extern void *initFabricGroup(void *);
/* Allocate and initialize the three global cloth system pools/buffers and clear their state pointers. */
void initClothSystems(void) {
    char *poolData = lbl_8033AC68;
    void *allocated;

    allocated = operatorNew(0x904, poolData + 0x48);
    if (allocated != 0) {
        allocated = initUniformClothGroup(allocated);
    }
    gUniformClothGroup = allocated;

    allocated = operatorNew(0x2A4, poolData + 0x5C);
    if (allocated != 0) {
        allocated = initNonUniformClothGroup(allocated);
    }
    gNonUniformClothGroup = allocated;

    allocated = operatorNew(0x124, poolData + 0x70);
    if (allocated != 0) {
        allocated = initFabricGroup(allocated);
    }
    gFabricGroup = allocated;
    gUniformFabricDrawEntry = 0;
    gNonUniformFabricDrawEntry = 0;
}

/* Tears down the cloth subsystem: frees the fabric, non-uniform and uniform cloth groups and clears their global pointers and draw-entry state. */ void destroyClothSystems(void) {
    /* Destroy the cloth subsystem pools/buffers and clear their global pointers/state. */
    releaseFabricGroup(gFabricGroup, 1);
    gFabricGroup = 0;
    destroyNonUniformClothGroup(gNonUniformClothGroup, 1);
    gNonUniformClothGroup = 0;
    destroyClothGroup(gUniformClothGroup, 1);
    gUniformClothGroup = 0;
    gUniformFabricDrawEntry = 0;
    gNonUniformFabricDrawEntry = 0;
}

/* Run one wind/simulation pass (simulateFabricGroup) over the global cloth group held in gFabricGroup. */
/* Per-frame cloth step: runs one simulation pass (simulateFabricGroup) over the global cloth group gFabricGroup, after updateWind. */ void simulateClothSystems(void) {
    simulateFabricGroup(gFabricGroup);
}

/* Draw every 0x48-byte ClothEntry in the global cloth group (drawClothGroupMeshes calls drawClothMesh on each). */
/* Draw every cloth entry in the global cloth group via drawClothGroupMeshes(gFabricGroup). */ void drawClothEntries(void) {
    drawClothGroupMeshes(gFabricGroup);
}

#pragma scheduling invalid_target
void addManualFabricEntry(void *source, void *context) {
    /* Register the parameter table of the source mesh (findParamObject) as a manual
     * fabric of the global group gFabricGroup; a mesh without a table is fatal. */
    void *table;
    table = ((void *(*)(void *))findParamObject)(source);
    if (table == 0) {
        Abend_Panic(gMeshTableNotFoundMsg, source);
    }
    addManualFabric(gFabricGroup, table, context);
}
#pragma scheduling on
extern void *operatorNew(int, void *);
extern char lbl_8033AC68[];
extern char *sAnchorStyleNames[5];
extern char sInvalidAnchorStyleMsg[];
extern int stricmp(const char *, const char *);
extern void decodeBase64(void *, void *, void *);
extern void freeNewArrayBlock(int);
/* Look up an anchor style name in sAnchorStyleNames (5 entries); return 1-based index on match, or 0 after logging "mesh: invalid anchor style %s". */
/* Look up an anchor style name in the 5-entry anchor style table; return its 1-based index, or panic with "mesh: invalid anchor style %s" when unknown. */ int getAnchorStyleIndex(const char *styleName) {
    unsigned int styleIndex;
    styleIndex = 0;
    while (5 > styleIndex) {
        if (stricmp(styleName, sAnchorStyleNames[styleIndex]) == 0) {
            return styleIndex + 1;
        }
        styleIndex++;
    }
    Abend_Panic(sInvalidAnchorStyleMsg, styleName);
    return 0;
}

typedef struct Vec3_801F4F9C {
    float x, y, z;
} Vec3_801F4F9C;

typedef struct Vec2_801F4F9C {
    float x, y;
} Vec2_801F4F9C;

typedef struct Vertex_801F4F9C {
    Vec3_801F4F9C pos;
    unsigned int color;
    Vec2_801F4F9C uv;
} Vertex_801F4F9C;

static inline float lerp_f32(float a, float b, float t) {
    return a + t * (b - a);
}

static inline unsigned int lerp_color(unsigned int a, unsigned int b, float t) {
    unsigned int out;
    unsigned char *pa = (unsigned char *)&a;
    unsigned char *pb = (unsigned char *)&b;
    unsigned char *po = (unsigned char *)&out;
    po[0] = (unsigned char)lerp_f32(pa[0], pb[0], t);
    po[1] = (unsigned char)lerp_f32(pa[1], pb[1], t);
    po[2] = (unsigned char)lerp_f32(pa[2], pb[2], t);
    po[3] = (unsigned char)lerp_f32(pa[3], pb[3], t);
    return out;
}

static inline Vertex_801F4F9C lerp_vertex(const Vertex_801F4F9C *a, const Vertex_801F4F9C *b, float t) {
    Vertex_801F4F9C v;
    v.pos.x = lerp_f32(a->pos.x, b->pos.x, t);
    v.pos.y = lerp_f32(a->pos.y, b->pos.y, t);
    v.pos.z = lerp_f32(a->pos.z, b->pos.z, t);
    v.color = lerp_color(a->color, b->color, t);
    v.uv.x = lerp_f32(a->uv.x, b->uv.x, t);
    v.uv.y = lerp_f32(a->uv.y, b->uv.y, t);
    return v;
}

extern void *constructNewArray();
extern void noopVec3ElementInit();
extern char lbl_8033ADD4[];
extern char lbl_8033ADE8[];

#pragma cplusplus on
/* Property object for one cloth corner marker ("ul"/"ur"/"ll"/"lr"):
   vector-property getters used by buildClothCornerVertex. */
class ClothCornerObj {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual Vec3_801F4F9C d11(const char *);
    virtual Vec3_801F4F9C d12(const char *, Vec3_801F4F9C);
    virtual Vec2_801F4F9C d13(const char *);
};
typedef ClothCornerObj DummyObj_801F4F9C;
class DummyObj_801F7280 {
public:
  virtual void d0();
  virtual void d1();
  virtual void d2();
  virtual const char *d5(const char *);
  virtual void d6();
  virtual void d7();
  virtual void d8();
  virtual float d9(const char *);
};
class FabricPropertyObj {
 public:
     virtual void d0();
     virtual void d1();
     virtual void d2();
     virtual void d3();
     virtual void d4();
     virtual void d5();
     virtual void d6();
     virtual void d7();
     virtual void d8();
     virtual void d9();
     virtual int getValue(const char *, int);
 };
 class Getter_801F5344 {
 public:
     virtual void d0();
     virtual void d1();
     virtual void d2();
     virtual void d3();
     virtual void d4();
     virtual void d5();
     virtual void d6();
     virtual void d7();
     virtual void d8();
     virtual void d9();
     virtual void d10();
     virtual void d11();
     virtual void d12();
     virtual void d13();
     virtual void d14();
     virtual void d15();
     virtual void d16();
     virtual void d17();
     virtual void d18();
     virtual void d19();
     virtual void d20();
     virtual void *get(const char *);
 };
#pragma cplusplus on
extern "C" {
__declspec(section ".sdata") extern char gPropOffset[];
__declspec(section ".sdata") extern char gPropUv[];
__declspec(section ".sdata") extern char gPropColor[];
 __declspec(section ".sdata") extern char gPropUl[];
 __declspec(section ".sdata") extern char gPropUr[];
 __declspec(section ".sdata") extern char gPropLl[];
 __declspec(section ".sdata") extern char gPropLr[];
 extern float constOne;
 extern float lbl_80562FB8;
 extern void buildClothCornerVertex(Vertex_801F4F9C *, DummyObj_801F4F9C *, const float *);
extern float const255;
}
#pragma cplusplus off

extern char gPropCareerWin[];
extern char gMsgMeshFlagsCantBeRigid[];
__declspec(section ".sdata") extern char gPropFlag[];
__declspec(section ".sdata") extern char gPropRigid[];
#pragma cplusplus on
extern "C" int getPropertyFlags(void *fabric) {
    /* Query the fabric's "flag", "career_win" and "rigid" properties through the
     * vtable slot 0x30 getter and return them as a bitmask (1/2/4);
     * flag+rigid together is invalid. */
    int result = 0;
    FabricPropertyObj *fabricObj = (FabricPropertyObj *)fabric;

    if (fabricObj->getValue(gPropFlag, 0)) result |= 1;
    if (fabricObj->getValue(gPropCareerWin, 0)) result |= 2;
    if (fabricObj->getValue(gPropRigid, 0)) result |= 4;
    if ((result & 1) && (result & 4)) Abend_Panic(gMsgMeshFlagsCantBeRigid);
    return result;
}

#pragma cplusplus on
#pragma scheduling on
static inline Vec3_801F4F9C make_vec3_801F4F9C(float x, float y, float z) {
    Vec3_801F4F9C v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
extern "C" void buildClothCornerVertex(Vertex_801F4F9C *vertex, DummyObj_801F4F9C *corner, const float *matrix)
{
  /* Builds one cloth corner's render vertex: reads the corner's "offset", "uv"
     and "color" properties (color defaults to white), transforms the offset by
     the cloth matrix, adds the matrix translation, and packs the color with each
     channel scaled by 255.0f and clamped to 255. */
  Vec3_801F4F9C offset = corner->d11(gPropOffset);
  Vec2_801F4F9C uv;
  Vec2_801F4F9C cornerUV = corner->d13(gPropUv);
  *(double *)&uv = *(double *)&cornerUV;
  Vec3_801F4F9C color = corner->d12(gPropColor, make_vec3_801F4F9C(constOne, constOne, constOne));
  unsigned char blue;
  unsigned char green;
  int red;
  int nonNegative;
  int scaled;
  if (vertex == ((Vertex_801F4F9C *) (&offset)))
  {
    float x;
    float y;
    float z;
    float m00;
    float m10;
    float m20;
    float m01;
    float m11;
    float m21;
    float m02;
    float m12;
    float m22;
    m10 = matrix[3];
    if (1)
    {
      m11 = matrix[4];
      m12 = matrix[5];
      m00 = matrix[0];
      m01 = matrix[1];
      m02 = matrix[2];
      m20 = matrix[6];
      m21 = matrix[7];
    }
    m22 = matrix[8];
    x = offset.x;
    y = offset.y;
    z = offset.z;
    vertex->pos.x = (z * m20) + ((x * m00) + (y * m10));
    vertex->pos.y = (z * m21) + ((x * m01) + (y * m11));
    vertex->pos.z = (z * m22) + ((x * m02) + (y * m12));
  }
  else
  {
    float m00;
    float m10;
    float m20;
    float m01;
    float m11;
    float m21;
    float m02;
    float m12;
    float m22;
    m10 = matrix[3];
    m00 = matrix[0];
    m20 = matrix[6];
    m11 = matrix[4];
    m01 = matrix[1];
    m21 = matrix[7];
    m12 = matrix[5];
    m02 = matrix[2];
    m22 = matrix[8];
    vertex->pos.x = (offset.z * m20) + ((offset.x * m00) + (offset.y * m10));
    vertex->pos.y = (offset.z * m21) + ((offset.x * m01) + (((0, offset.y)) * m11));
    vertex->pos.z = (offset.z * m22) + ((offset.x * m02) + (((0, offset.y)) * m12));
  }
  {
    float shiftedX = vertex->pos.x + matrix[9];
    float shiftedY = vertex->pos.y + matrix[10];
    float shiftedZ = vertex->pos.z + matrix[11];
    vertex->pos.x = shiftedX;
    vertex->pos.y = shiftedY;
    vertex->pos.z = shiftedZ;
    vertex->uv.x = uv.x;
    vertex->uv.y = uv.y;
    scaled = (int) (255.0f * color.z);
  }
  nonNegative = scaled & (((-scaled) & (~scaled)) >> 31);
  blue = (nonNegative < 255) ? (nonNegative) : (255);
  scaled = (int) (const255 * color.y);
  nonNegative = scaled & (((-scaled) & (~scaled)) >> 31);
  green = (nonNegative < 255) ? (nonNegative) : (255);
  if (((int) (const255 * color.x)) > ((0 + 1) - 1))
  {
    red = (int) (const255 * color.x);
  }
  else
  {
    red = 0;
  }
  red = (red < 255) ? (red) : (255);
  vertex->color = (blue & 255) | (((green & 255) << 8) | (0xff000000 | ((red & 255) << 16)));
}
#pragma cplusplus off

#pragma cplusplus off
typedef int (*F0)(void);
typedef void *(*F2)(void *, void *);
#pragma cplusplus on
struct F52Obj {
    virtual void s0();
    virtual int vC();
    virtual void s4();
    virtual void *v14(int);
};
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Decode the base64 property string identified by propertyId from the object into outData (outSize bytes max); returns 1 on success, 0 when the object has no encoded values or decoding fails. */ extern "C" int decodeObjectProperty(void *object, int propertyId, int outData, int outSize) {
    /* If this object reports an encoded value, fetch the encoded string for sourceId
       (v14) and base64-decode it into outBuf (up to outMax bytes); 1 on success, 0 else. */
    int result = 0;
    if (((F52Obj *)object)->vC()) {
        result = ((int (*)(int, int, int))decodeBase64)(outData, outSize, (int)((F52Obj *)object)->v14(propertyId));
    }
    return result;
}
#pragma cplusplus on
#pragma scheduling on
/* Snapshots cloth/fabric setup: reads four required getter values into 0x18-byte slots of the output, then decodes two optional settings into floats with default fallbacks. */ extern "C" void snapshotClothSetup(void *setupOut, void *getterObject, void *context) {
    char *base = lbl_8033AC68;
    Getter_801F5344 *object = (Getter_801F5344 *)getterObject;
    volatile float *outFloats = (volatile float *)setupOut;

    /* Loads four getter results into 0x18-byte slots of out, logging an error if
     * any is missing, then fills out+0x60/0x64 via decodeObjectProperty or defaults. */
    if (object->get(gPropUl) == 0 ||
        object->get(gPropUr) == 0 ||
        object->get(gPropLl) == 0 ||
        object->get(gPropLr) == 0) {
        Abend_Panic(base + 0xE8);
    }

    ((void (*)(Vertex_801F4F9C *, DummyObj_801F4F9C *, const float *))buildClothCornerVertex)((Vertex_801F4F9C *)setupOut, (DummyObj_801F4F9C *)object->get(gPropUl), (const float *)context);
    ((void (*)(Vertex_801F4F9C *, DummyObj_801F4F9C *, const float *))buildClothCornerVertex)((Vertex_801F4F9C *)((char *)setupOut + 0x18), (DummyObj_801F4F9C *)object->get(gPropUr), (const float *)context);
    ((void (*)(Vertex_801F4F9C *, DummyObj_801F4F9C *, const float *))buildClothCornerVertex)((Vertex_801F4F9C *)((char *)setupOut + 0x30), (DummyObj_801F4F9C *)object->get(gPropLl), (const float *)context);
    ((void (*)(Vertex_801F4F9C *, DummyObj_801F4F9C *, const float *))buildClothCornerVertex)((Vertex_801F4F9C *)((char *)setupOut + 0x48), (DummyObj_801F4F9C *)object->get(gPropLr), (const float *)context);

    if (((int (*)(void *, int, void *, int))decodeObjectProperty)(
            getterObject, (int)(base + 0x114), (char *)setupOut + 0x60, 4) == 0) {
        outFloats[24] = lbl_80562FB8;
    }
    if (((int (*)(void *, int, void *, int))decodeObjectProperty)(
            getterObject, (int)(base + 0x120), (char *)setupOut + 0x64, 4) == 0) {
        outFloats[25] = lbl_80562FB8;
    }
}
#pragma scheduling invalid_target
#pragma cplusplus off

#pragma push
#pragma use_lmw_stmw off
void fn_801F5508(void *arg0)
{
  void *self = arg0;
  int temp_r5 = *((int *) (((char *) self) + 0x2C));
  int temp_r6 = *((int *) (((char *) self) + 0x30));
  int temp_r30 = ((temp_r6 - 1) * temp_r5) + (temp_r6 * (temp_r5 - 1));
  char *temp_r31 = (char *) ((void *(*)(int, void *)) operatorNewArray)(temp_r30 * 8, lbl_8033AD94);
  int temp_r28;
  int temp_r5_2;
  int var_r25;
  void *temp_r4_2;
  int temp_r0;
  int temp_r5_3;
  int temp_r0_2;
  int temp_r5_4;
  char *temp_r27;
  char *temp_r24;
  int var_r29;
  void *temp_r4;
  int var_r27;
  int var_r24;
  int temp;
  int temp2;
  var_r29 = 0; var_r24 = 0;
  goto loop_5;
  loop_3:
  temp = *((int *) (((char *) arg0) + 0x2C));

  temp_r5 = temp;
  var_r25 = var_r29 * (8 & 0xFFFFFFFF);
  temp = 1;
  temp_r28 = var_r24 * temp_r5;
  goto loop_1;
  loop_2:
  temp2 = temp_r28 + temp;

  temp_r5_2 = temp2;
  temp_r4 = *((void **) (((char *) arg0) + 4));
  ;
  *((short *) (temp_r31 + var_r25)) = (short) (temp_r5_2 - 1);
  temp_r27 = temp_r31 + var_r25;
  *((short *) (temp_r27 + 2)) = (short) temp_r5_2;
  var_r29 += 1;
  var_r25 += 8;
  *((float *) (temp_r27 + 4)) = PSVECSquareDistance((float *) (((char *) temp_r4) + ((temp_r5_2 - 1) * 0xC)), (float *) (((char *) temp_r4) + (temp_r5_2 * 0xC)));
  temp += 1;
  goto loop_1;
  loop_1:
  if (temp < (*((int *) (((char *) arg0) + 0x2C))))
  {
    goto loop_2;
  }

  var_r24 += 1;
  loop_5:
  if (var_r24 < (*((int *) (((char *) arg0) + 0x30))))
  {
    goto loop_3;
  }

  temp_r28 = 0;
  goto loop_11;
  loop_9:
  var_r25 = var_r29 * ((((((((8 & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF);

  var_r27 = 1;
  goto loop_8;
  loop_10:
  temp_r5_3 = *((int *) (((char *) arg0) + 0x2C));

  temp_r4_2 = *((void **) (((char *) arg0) + 4));
  temp_r24 = temp_r31 + var_r25;
  temp_r5_4 = temp_r28 + (var_r27 * temp_r5_3);
  temp_r0_2 = temp_r28 + ((var_r27 - 1) * temp_r5_3);
  *((short *) (temp_r31 + var_r25)) = (short) temp_r0_2;
  *((short *) (temp_r24 + 2)) = (short) temp_r5_4;
  var_r29 += 1;
  var_r25 += 8;
  *((float *) (temp_r24 + 4)) = PSVECSquareDistance((float *) (((char *) temp_r4_2) + ((temp_r0_2 * 2) * 6)), (float *) (((char *) temp_r4_2) + (temp_r5_4 * 0xC)));
  var_r27 += 1;
  goto loop_8;
  loop_8:
  if (var_r27 < (*((int *) (((char *) arg0) + 0x30))))
  {
    goto loop_10;
  }

  temp_r28 += 1;
  loop_11:
  if (temp_r28 < (*((int *) (((char *) arg0) + 0x2C))))
  {
    goto loop_9;
  }

  *((void **) (((char *) arg0) + 0x14)) = temp_r31;
  *((int *) (((char *) arg0) + 0x18)) = temp_r30;
}
#pragma pop
extern void *constructNewArray();
extern void *operatorNewArray();
extern char lbl_8033ADA4[];
extern char lbl_8033ADC4[];
extern void noopClothStub(void);
#pragma push
#pragma scheduling invalid_target
void fn_801F5664(void *arg0, int arg1) {
    int var_r31;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r4;
    void *temp_r4_10;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r7;
    int temp_r0;
    int temp_r0_2;
    int temp_r0_3;
    int temp_r0_4;
    int temp_r7_2;
    int var_r8;
    int temp_r0_5;
    int temp_r3_2;
    int temp_r4_3;
    int temp_r4_9;
    int temp_r5;
    int var_r4;
    int var_r5;
    int var_r6;
    int var_r6_2;
    int var_r8_2;
    int temp_r0_6;

    temp_r0_6 = *(int *)((char *)arg0 + 0x30);
    var_r31 = *(int *)((char *)arg0 + 0x2C);
    switch (arg1) {
    case 1:
    case 4:
        var_r31 = 2;
        break;
    case 2:
        var_r31 = 4;
        break;
    case 5:
        var_r31 = temp_r0_6;
        break;
    case 3:
        break;
    default:
        Abend_Panic(lbl_8033ADA4, arg1);
        var_r31 = 0;
        break;
    }
    temp_r3 = constructNewArray(operatorNewArray((var_r31 * 0x10) + 0x10, lbl_8033ADC4), noopClothStub, 0, 0x10, var_r31);
    var_r6 = 0;
    var_r4 = 0;
    var_r5 = 0;
    switch (arg1) {
    case 2:
        var_r6 = 2;
        temp_r0 = (*(int *)((char *)arg0 + 0x30) - 1) * *(int *)((char *)arg0 + 0x2C);
        temp_r4 = *(void **)((char *)arg0 + 4);
        temp_r5 = temp_r0 * 0xC;
        *(short *)temp_r3 = temp_r0;
        temp_r4_2 = (char *)temp_r4 + temp_r5;
        *(float *)((char *)temp_r3 + 4) = *(float *)temp_r4_2;
        *(float *)((char *)temp_r3 + 8) = *(float *)((char *)temp_r4_2 + 4);
        *(float *)((char *)temp_r3 + 0xC) = *(float *)((char *)temp_r4_2 + 8);
        temp_r5_2 = *(void **)((char *)arg0 + 4);
        temp_r0_2 = (*(int *)((char *)arg0 + 0x2C) * *(int *)((char *)arg0 + 0x30)) - 1;
        temp_r4_3 = temp_r0_2 * 0xC;
        *(short *)((char *)temp_r3 + 0x10) = temp_r0_2;
        temp_r4_4 = (char *)temp_r5_2 + temp_r4_3;
        *(float *)((char *)temp_r3 + 0x14) = *(float *)((char *)temp_r5_2 + temp_r4_3);
        *(float *)((char *)temp_r3 + 0x18) = *(float *)((char *)temp_r4_4 + 4);
        *(float *)((char *)temp_r3 + 0x1C) = *(float *)((char *)temp_r4_4 + 8);
        /* fallthrough */
    case 1:
        temp_r5_3 = *(void **)((char *)arg0 + 4);
        temp_r4_5 = (char *)temp_r3 + (var_r6 * 0x10);
        *(short *)temp_r4_5 = 0;
        temp_r6 = (char *)temp_r3 + ((var_r6 + 1) * 0x10);
        *(float *)((char *)temp_r4_5 + 4) = *(float *)((char *)temp_r5_3 + 0);
        *(float *)((char *)temp_r4_5 + 8) = *(float *)((char *)temp_r5_3 + 4);
        *(float *)((char *)temp_r4_5 + 0xC) = *(float *)((char *)temp_r5_3 + 8);
        temp_r4_6 = *(void **)((char *)arg0 + 4);
        temp_r0_3 = *(int *)((char *)arg0 + 0x2C) - 1;
        temp_r3_2 = temp_r0_3 * 0xC;
        *(short *)((char *)temp_r6 + 0) = temp_r0_3;
        temp_r3_3 = (char *)temp_r4_6 + temp_r3_2;
        *(float *)((char *)temp_r6 + 4) = *(float *)((char *)temp_r4_6 + temp_r3_2);
        *(float *)((char *)temp_r6 + 8) = *(float *)((char *)temp_r3_3 + 4);
        *(float *)((char *)temp_r6 + 0xC) = *(float *)((char *)temp_r3_3 + 8);
        break;
    case 3:
        var_r8 = 0;
        var_r6_2 = 0;
        while (var_r8 < *(int *)((char *)arg0 + 0x2C)) {
            temp_r4_7 = (char *)temp_r3 + var_r5;
            *(short *)temp_r4_7 = var_r8;
            temp_r7 = (char *)*(void **)((char *)arg0 + 4) + var_r6_2;
            var_r6_2 += 0xC;
            var_r5 += 0x10;
            var_r8 += 1;
            *(float *)((char *)temp_r4_7 + 4) = *(float *)temp_r7;
            *(float *)((char *)temp_r4_7 + 8) = *(float *)((char *)temp_r7 + 4);
            *(float *)((char *)temp_r4_7 + 0xC) = *(float *)((char *)temp_r7 + 8);
        }
        break;
    case 4:
        temp_r4_8 = *(void **)((char *)arg0 + 4);
        *(short *)temp_r3 = 0;
        *(float *)((char *)temp_r3 + 4) = *(float *)((char *)temp_r4_8 + 0);
        *(float *)((char *)temp_r3 + 8) = *(float *)((char *)temp_r4_8 + 4);
        *(float *)((char *)temp_r3 + 0xC) = *(float *)((char *)temp_r4_8 + 8);
        temp_r5_4 = *(void **)((char *)arg0 + 4);
        temp_r0_4 = (*(int *)((char *)arg0 + 0x30) - 1) * *(int *)((char *)arg0 + 0x2C);
        temp_r4_9 = temp_r0_4 * 0xC;
        *(short *)((char *)temp_r3 + 0x10) = temp_r0_4;
        temp_r4_10 = (char *)temp_r5_4 + temp_r4_9;
        *(float *)((char *)temp_r3 + 0x14) = *(float *)((char *)temp_r5_4 + temp_r4_9);
        *(float *)((char *)temp_r3 + 0x18) = *(float *)((char *)temp_r4_10 + 4);
        *(float *)((char *)temp_r3 + 0x1C) = *(float *)((char *)temp_r4_10 + 8);
        break;
    case 5:
        var_r8_2 = 0;
        while (var_r8_2 < *(int *)((char *)arg0 + 0x30)) {
            temp_r5_5 = (char *)temp_r3 + var_r4;
            temp_r6_2 = *(void **)((char *)arg0 + 4);
            temp_r7_2 = *(int *)((char *)arg0 + 0x2C) * var_r8_2;
            temp_r0_5 = temp_r7_2 * 0xC;
            *(short *)temp_r5_5 = temp_r7_2;
            temp_r6_3 = (char *)temp_r6_2 + temp_r0_5;
            var_r4 += 0x10;
            var_r8_2 += 1;
            *(float *)((char *)temp_r5_5 + 4) = *(float *)((char *)temp_r6_2 + temp_r0_5);
            *(float *)((char *)temp_r5_5 + 8) = *(float *)((char *)temp_r6_3 + 4);
            *(float *)((char *)temp_r5_5 + 0xC) = *(float *)((char *)temp_r6_3 + 8);
        }
        break;
    default:
        Abend_Panic(lbl_8033ADA4, arg1);
        break;
    }
    *(void **)((char *)arg0 + 0x1C) = temp_r3;
    *(int *)((char *)arg0 + 0x20) = var_r31;
}
#pragma pop
/* Empty stub. */
/* Empty placeholder in the cloth/fabric systems module; no callers found. */ void noopClothStub(void) {

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801F5970(void *arg0, void *arg1) {
    char *self = arg0;
    Vertex_801F4F9C *quad = arg1;
    int w = *(int *)(self + 0x2C);
    int h = *(int *)(self + 0x30);
    int count = h * w;
    int total = count * 2;
    int i, j;
    char *mem;
    int temp;
    float temp2;
    float temp3;

    temp = total * 12 + 0x10;
    mem = operatorNewArray(temp, lbl_8033ADD4);
    mem = constructNewArray(mem, noopVec3ElementInit, 0, 12, total);
    *(char **)(self + 0) = mem;
    *(char **)(self + 4) = mem;
    *(char **)(self + 8) = mem + count * 12;
    *(void **)(self + 0xC) = operatorNewArray(count * 12, lbl_8033ADE8);
    *(int *)(self + 0x10) = count;

    for (i = 0; i < *(int *)(self + 0x30); i++) {
        float t = (float)i / (float)(*(int *)(self + 0x30) - 1);
        Vertex_801F4F9C v0 = quad[0], v1 = quad[1], v2 = quad[2], v3 = quad[3];
        Vertex_801F4F9C left = lerp_vertex(&v0, &v2, t);
        Vertex_801F4F9C right = lerp_vertex(&v1, &v3, t);
        j = 0;
        loop_goto_1:
        if (j < *(int *)(self + 0x2C))
        {
            int n = (j + i * *(int *)(self + 0x2C)) * 12;
            float s = (float)j / (float)(*(int *)(self + 0x2C) - 1);
            float *pos = (float *)(*(char **)(self + 8) + n);
            float *cpy = (float *)(*(char **)(self + 4) + n);
            float *uvc = (float *)(*(char **)(self + 0xC) + n);
            Vertex_801F4F9C m = lerp_vertex(&left, &right, s);
            temp3 = m.pos.x;
            pos[0] = temp3;
            pos[1] = m.pos.y;
            cpy[0] = m.pos.x;
            pos[2] = m.pos.z;
            cpy[1] = (pos[1]);
            uvc[0] = m.uv.x;
            cpy[2] = pos[2];
            uvc[1] = m.uv.y;
            *(unsigned int *)(uvc + 2) = m.color;
            j++;
            goto loop_goto_1;
        }
    }
}
extern float PSQUATMultiply(void *, void *);
extern double mslLog2(float);
extern void fn_801F5970(void *, void *);
extern void fn_801F5508(void *);
extern void fn_801F5664(void *, int);
extern int RegisterTextureByName(int, int);
__declspec(section ".sdata") extern float lbl_80562FD0;
extern float __fabsf(float);
extern double __fabs(double);
#pragma push
#pragma processor 750
void fn_801F602C(void *arg0, int arg1, int arg2, int arg3, int arg4) {
    float var_f31, var_f30, temp_f1, temp_f1_2;
    float temp_f0, temp_f0_2, temp_f0_3, temp_f0_4;
    float var_f1, var_f1_2, var_f1_3, var_f1_4;
    float var_f0, var_f0_2, var_f0_3, var_f0_4;
    int temp_r0, temp_r0_2, temp_r0_3, temp_r0_4;
    float var_f29, var_f28, var_f27, var_f26, temp_f0_5, var_f1_5;
    int var_r0, var_r0_2, var_r0_3, var_r0_4, var_r3, var_r3_2, var_r3_3, var_r3_4;
    var_f31 = PSQUATMultiply((void *)(arg1 + 0x30), (void *)(arg1 + 0x48));
    temp_f1 = PSQUATMultiply((void *)arg1, (void *)(arg1 + 0x18));
    if (temp_f1 > var_f31) var_f31 = temp_f1;
    var_f30 = PSQUATMultiply((void *)(arg1 + 0x18), (void *)(arg1 + 0x48));
    temp_f1_2 = PSQUATMultiply((void *)arg1, (void *)(arg1 + 0x30));
    if (temp_f1_2 > var_f30) var_f30 = temp_f1_2;
    if (arg4 & 4) {
        *(int *)((char *)arg0 + 0x2C) = 2;
        *(int *)((char *)arg0 + 0x30) = 2;
    } else if (!(arg4 & 1)) {
        var_r3 = 2;
        temp_r0 = (int)(var_f31 * *(float *)(arg1 + 0x60));
        if (temp_r0 > 2) var_r3 = temp_r0;
        var_r0 = 8;
        if (var_r3 < 8) var_r0 = var_r3;
        temp_f1_2 = *(float *)(arg1 + 0x64);
        var_r3_2 = 2;
        *(int *)((char *)arg0 + 0x2C) = var_r0;
        temp_r0_2 = (int)(var_f30 * temp_f1_2);
        if (temp_r0_2 > 2) var_r3_2 = temp_r0_2;
        var_r0_2 = 4;
        if (var_r3_2 < 4) var_r0_2 = var_r3_2;
        *(int *)((char *)arg0 + 0x30) = var_r0_2;
    } else {
        var_r3_3 = 2;
        temp_r0_3 = (int)(lbl_80562FD0 * (var_f31 * *(float *)(arg1 + 0x60)));
        if (temp_r0_3 > 2) var_r3_3 = temp_r0_3;
        var_r0_3 = 8;
        if (8 > var_r3_3) var_r0_3 = var_r3_3;
        var_r3_4 = 2;
        temp_f1 = var_f30 * *(float *)(arg1 + 0x64);
        temp_f0_4 = lbl_80562FD0;
        *(int *)((char *)arg0 + 0x2C) = var_r0_3;
        temp_r0_4 = (int)(temp_f0_4 * temp_f1);
        if (temp_r0_4 > 2) var_r3_4 = temp_r0_4;
        var_r0_4 = 4;
        if (var_r3_4 < 4) var_r0_4 = var_r3_4;
        *(int *)((char *)arg0 + 0x30) = var_r0_4;
    }
    temp_f0 = *(float *)(arg1 + 0x58); var_f1 = *(float *)(arg1 + 0x40);
    var_f1 = (var_f1 < temp_f0) ? var_f1 : temp_f0;
    var_f0 = *(float *)(arg1 + 0x28); var_f0 = (var_f0 < var_f1) ? var_f0 : var_f1;
    var_f29 = *(float *)(arg1 + 0x10); var_f29 = (var_f29 < var_f0) ? var_f29 : var_f0;
    temp_f0_2 = *(float *)(arg1 + 0x58); var_f1_2 = *(float *)(arg1 + 0x40);
    var_f1_2 = (var_f1_2 > temp_f0_2) ? var_f1_2 : temp_f0_2;
    var_f0_2 = *(float *)(arg1 + 0x28); var_f0_2 = (var_f0_2 > var_f1_2) ? var_f0_2 : var_f1_2;
    var_f28 = *(float *)(arg1 + 0x10); var_f28 = (var_f28 > var_f0_2) ? var_f28 : var_f0_2;
    temp_f0_3 = *(float *)(arg1 + 0x5C); var_f1_3 = *(float *)(arg1 + 0x44);
    var_f1_3 = (var_f1_3 < temp_f0_3) ? var_f1_3 : temp_f0_3;
    var_f0_3 = *(float *)(arg1 + 0x2C); var_f0_3 = (var_f0_3 < var_f1_3) ? var_f0_3 : var_f1_3;
    var_f27 = *(float *)(arg1 + 0x14); var_f27 = (var_f27 < var_f0_3) ? var_f27 : var_f0_3;
    temp_f0_4 = *(float *)(arg1 + 0x5C); var_f1_4 = *(float *)(arg1 + 0x44);
    var_f1_4 = (var_f1_4 > temp_f0_4) ? var_f1_4 : temp_f0_4;
    var_f0_4 = *(float *)(arg1 + 0x2C); var_f0_4 = (var_f0_4 > var_f1_4) ? var_f0_4 : var_f1_4;
    var_f26 = *(float *)(arg1 + 0x14); var_f26 = (var_f26 > var_f0_4) ? var_f26 : var_f0_4;
    *(int *)((char *)arg0 + 0x24) = RegisterTextureByName(arg2, 0);
    {
        double dv = __fabs((double)(var_f26 - var_f27));
        double du = __fabs((double)(var_f28 - var_f29));
        temp_f0_5 = (float)dv;
        var_f1_5 = (float)du;
        var_f1_5 = (var_f1_5 > temp_f0_5) ? var_f1_5 : temp_f0_5;
        temp_f0_5 = var_f1_5;
    }
    var_f31 = (var_f31 > var_f30) ? var_f31 : var_f30;
    *(float *)((char *)arg0 + 0x28) = (float)mslLog2(temp_f0_5 / var_f31);
    fn_801F5970(arg0, (void *)arg1); fn_801F5508(arg0); fn_801F5664(arg0, arg3);
}
#pragma pop
/* Free the texture-coordinate buffer at +0xC and the paired position buffer block at +0x0 (cookie at -0x10). */
/* Free the cloth entry's texture-coordinate buffer at +0xC and its paired position buffer block at +0x0 (cookie at -0x10). */ void freeClothBuffers(void *clothEntry) {
    int positionBuffer;
    freeNewArrayBlock(*(int *)((char *)clothEntry + 0xC));
    positionBuffer = *(int *)clothEntry;
    if (positionBuffer != 0) {
        freeNewArrayBlock(positionBuffer - 0x10);
    }
}

#pragma dont_inline on
/* Release one cloth entry: the vertices pinned in the world (+0x1C, a C++ array
 * whose 0x10-byte cookie sits just before it) and its edge table (+0x14), then
 * its position and texture-coordinate buffers (freeClothBuffers) and finally the
 * texture it was given (+0x24), which is freed once nothing else uses it. */
/* Releases one cloth entry: its world pins, edge table, buffers and texture. */ void releaseClothEntry(void *clothEntry) {
    ClothEntry *entry = (ClothEntry *)clothEntry;
    ClothPin *pins = entry->pins;

    if (pins != 0) {
        freeNewArrayBlock((int)pins - 0x10);
    }
    freeNewArrayBlock((int)entry->edges);
    freeClothBuffers(entry);
    releaseTextureRef(entry->textureId);
}

void stepClothWithWind(void *arg0, float *arg1, float arg2)
{
  extern float constOne;
  extern float lbl_80562FD4;
  extern float lbl_80562FD8;
  float a;
  float b;
  float c;
  float x;
  float y;
  float z;
  float t;
  float u;
  float v;
  int off;
  int i;
  int r0;
  int r4;
  void *p;
  void *q;
  i = 0;
  off = arg2 * 0;
  x = constOne - arg2;
  t = lbl_80562FD8;
  a = arg1[0];
  b = arg1[1];
  c = (float) ((0, ((double) a) * ((double) t)));
  z = arg1[2];
  b = (float) (((double) b) * ((double) t));
  z = (float) (((double) z) * ((double) t));
  t = lbl_80562FD4;
  y = -x;
  v = c;
  u = b;
  x = t - arg2;
  a = b;
  b = z;
  goto check;
  loop:
  r4 = *((int *) (((char *) arg0) + 4));

  i++;
  r0 = *((int *) (((char *) arg0) + 8));
  p = ((char *) r4) + off; q = ((char *) r0) + off;
  c = *((float *) p); c = x * c;
  t = *((float *) q); t = t * y;
  a = v + c; b = *((float *) (((char *) p) + 4)); b = b * x;
  z = *((float *) (((char *) p) + 8)); z = z * x;
  t = a + t;
  *((float *) q) = t; c = *((float *) (((char *) q) + 4));
  c = c * y; b = u + b; z = v + z;
  *((float *) (((char *) (((char *) r0) + off)) + 4)) = b + c;
  off += 0xC;
  c = *((float *) (((char *) q) + 8)); c = c * y;
  *((float *) (((char *) q) + 8)) = z + c;
  check:
  if (i < (*((int *) (((char *) arg0) + 0x10))))
  {
    goto loop;
  }

  r4 = *((int *) (((char *) arg0) + 4));
  *((int *) (((char *) arg0) + 4)) = *((int *) (((char *) arg0) + 8));
  *((int *) (((char *) arg0) + 8)) = r4;
}
#pragma scheduling on
extern float constOne;
extern float lbl_80562FD4;
extern float lbl_80562FD8;
void fn_801F64E4(void *arg0, float *arg1, float arg2)
{
  float sp10;
  float spC;
  float f10;
  float sp8;
  float f0;
  float __repair_f0_2;
  float f1;
  float f2;
  float f3;
  float f4;
  float f5;
  float f6;
  float f7;
  float f8;
  float f9;
  int r0;
  int r4;
  int r6;
  int r7;
  void *r5;
  void *r8;
  float *p4;
  float temp;
  r7 = 0;
  r6 = 0;
  f9 = lbl_80562FD4 - arg2;
  f10 = -(constOne - arg2);
  p4 = arg1;
  while (r7 < (*((int *) (((char *) arg0) + 0x10))))
  {
    r5 = *((void **) (((char *) arg0) + 4));
    r7++;
    r0 = *((int *) (((char *) arg0) + 8));
    r8 = ((char *) r5) + r6;
    r5 = ((char *) r0) + r6;
    f3 = *((float *) r8);
    f0 = *p4;
    f8 = f3 * f9;
    temp = *((float *) (((char *) r8) + 4));
    f3 = temp;
    f1 = (*((float *) (((char *) r0) + r6))) * f10;
    f0 = *((float *) (((char *) r5) + 4));
    f7 = f3 * f9;
    f5 = f8 + f1;
    f6 = (*((float *) (((char *) r8) + 8))) * f9;
    f3 = (*((float *) (((char *) r5) + 8))) * f10;
    sp8 = f8;
    f2 = f5 + (f0 * lbl_80562FD8);
    f4 = (f0 * f10) + f7;
    f1 = (p4[1]) * lbl_80562FD8;
    *((float *) (((char *) r0) + r6)) = f2;
    f3 = f3 + f6;
    __repair_f0_2 = (p4[2]) * lbl_80562FD8;
    f1 = f4 + f1;
    spC = f7;
    __repair_f0_2 = f3 + __repair_f0_2;
    sp10 = f6;
    *((float *) (((char *) r5) + 4)) = f1;
    sp8 = f5;
    spC = f4;
    sp10 = f3;
    *((float *) (((char *) r5) + 8)) = __repair_f0_2;
    r6 += 0xC;
    p4 += 3;
  }

  r4 = *((int *) (((char *) arg0) + 4));
  *((int *) (((char *) arg0) + 4)) = *((int *) (((char *) arg0) + 8));
  *((int *) (((char *) arg0) + 8)) = r4;
}
#pragma scheduling on
#pragma push
#pragma paired off
#pragma paired_single off
extern float PSVECDotProduct(const void *, const void *);
#pragma pop
extern float clothSplitHalf;
extern float clothSplitNegHalf;
#pragma push
#pragma processor 750
#pragma paired reset
#pragma paired_single reset
void relaxClothConstraints(void *cloth) {
    // Relax one pass of the cloth's distance constraints: for every edge, pull
    // its two grid vertices toward each other in proportion to how far the edge
    // is stretched from its rest length (0.5 / -0.5 split between the two ends).
    float delta[3];
    float half, negHalf;
    float stiffness, distSq;
    int offset, i;
    ClothEdge *edge;
    float *vA, *vB;

    half = clothSplitHalf;
    negHalf = clothSplitNegHalf;
    i = 0;
    offset = 0;
    goto check;

loop:
    edge = (ClothEdge *)(*(unsigned char **)((char *)cloth + 0x14) + offset);
    vA = (float *)(*(unsigned char **)((char *)cloth + 4) + edge->from * 0xC);
    vB = (float *)(*(unsigned char **)((char *)cloth + 4) + edge->to * 0xC);
    delta[0] = vB[0] - vA[0];
    delta[1] = vB[1] - vA[1];
    delta[2] = vB[2] - vA[2];
    distSq = PSVECDotProduct(delta, delta);
    stiffness = edge->restDistSq;
    offset += 8;
    i += 1;
    stiffness = half - stiffness / (stiffness + distSq);
    vA[0] += delta[0] * (half * stiffness);
    vA[1] += delta[1] * (half * stiffness);
    vA[2] += delta[2] * (half * stiffness);
    vB[0] += delta[0] * (negHalf * stiffness);
    vB[1] += delta[1] * (negHalf * stiffness);
    vB[2] += delta[2] * (negHalf * stiffness);
check:
    if (i < *(int *)((char *)cloth + 0x18)) goto loop;
}
#pragma pop

#pragma dont_inline on
/* Copy each pin record's 16-bit vertex index and 3 floats into the cloth vertex buffer at vertexIndex * 0xC. */ void applyClothPins(void *cloth) {
    /* Copy pinned vertex positions from pin records into the cloth's vertex buffer. */
    int recordOffset;
    int pinIndex;
    unsigned short vertexIndex;
    char *pinRecords;
    char *pinRecord;
    char *vertexBuffer;

    pinIndex = 0;
    recordOffset = 0;
    while (pinIndex < *(int *)((char *)cloth + 0x20)) {
        pinRecords = *(char * volatile *)((char *)cloth + 0x1C);
        pinIndex++;
        vertexBuffer = *(char * volatile *)((char *)cloth + 4);
        pinRecord = pinRecords + recordOffset;
        vertexIndex = *(unsigned short *)pinRecord;
        *(float *)(vertexBuffer + vertexIndex * 0xC) = *(float *)(pinRecord + 4);
        *(float *)(vertexBuffer + vertexIndex * 0xC + 4) = *(float *)(pinRecord + 8);
        *(float *)(vertexBuffer + vertexIndex * 0xC + 8) = *(float *)(pinRecord + 0xC);
        recordOffset += 0x10;
    }
}
#pragma dont_inline off

extern void getWindDirection(float *, float *);
extern float randFloatBetween(float, float);
extern float s_zeroWindMagnitude;
#pragma push
#pragma processor 750
/* Fills vertexCount per-vertex cloth wind vectors (outWind, 3 floats each) from the global wind direction scaled by its magnitude and strengthScale, shifted down by verticalOffset and jittered per axis by up to jitterExtents*strength. */ void buildClothWindField(float *outWind, int vertexCount, float *jitterExtents, float verticalOffset, float strengthScale)
{
  float sample[4];
  float dirY;
  float magnitude;
  float a1;
  float a2;
  float a0;
  float dirZ;
  float baseY;
  float baseX;
  float dirX;
  float baseOffsetY;
  float baseZ;
  float jitterX;
  float jitterY;
  float jitterZ;
  float strength;
  int index;
  sample[0] = s_zeroWindMagnitude;
  getWindDirection(&sample[1], &sample[0]);
  a1 = jitterExtents[1];
  dirY = sample[2];
  magnitude = sample[0];
  strength = magnitude * strengthScale;
  dirX = sample[1];
  dirZ = sample[3];
  a0 = jitterExtents[0];
  baseY = dirY * strength;
  a2 = jitterExtents[2];
  baseX = dirX * strength;
  baseZ = dirZ * strength;
  baseOffsetY = baseY - verticalOffset;
  sample[0] = strength;
  jitterX = a0 * strength;
  jitterY = a1 * strength;
  jitterZ = a2 * strength;
  index = 0;
  while (index < vertexCount)
  {
    outWind[0] = baseX + randFloatBetween(-jitterX, jitterX);
    outWind[1] = baseOffsetY + randFloatBetween(-jitterY, jitterY);
    outWind[2] = baseZ + randFloatBetween(-jitterZ, jitterZ);
    index++;
    outWind += 3;
  }

}
#pragma push
#pragma processor 750
void drawClothMesh(void *rawArg) {
    typedef struct {
        float x, y, z;
    } ClothVec_801F6880;
    typedef struct {
        float u, v;
        int color;
    } ClothTex_801F6880;
    typedef struct {
        char pad00[4];
        ClothVec_801F6880 *vertices;
        char pad08[4];
        ClothTex_801F6880 *texcoords;
        char pad10[0x14];
        void *tex;
        float scale;
        int cols;
        int rows;
    } ClothObj_801F6880;
    extern float setFloatStateStub(float);
    extern void DrawList_ResetAndBeginMode2(void *);
    extern int beginDrawListPass(int);
    extern void updateDrawListActiveFlag(int, int, void *, float, float, float, float, float);
    extern void DrawList_endMeshPass(void);
    extern void DrawList_RestoreNormalMode(void);

    ClothObj_801F6880 *arg0 = (ClothObj_801F6880 *)rawArg;
    float scale = arg0->scale;
    float saved;
    int i, j;

    saved = setFloatStateStub(scale);
    DrawList_ResetAndBeginMode2(arg0->tex);
    if (beginDrawListPass((arg0->rows - 1) * (arg0->cols * 2)) != 0) {
        for (i = 1; i < arg0->rows; i++) {
            for (j = 0; j < arg0->cols; j++) {
                int idx1 = j + (i - 1) * arg0->cols;
                float vx1 = arg0->vertices[idx1].x;
                float tu1 = arg0->texcoords[idx1].u;
                float tv1 = arg0->texcoords[idx1].v;
                float vy1 = arg0->vertices[idx1].y;
                float vz1 = arg0->vertices[idx1].z;
                int idx2;
                updateDrawListActiveFlag(
                    arg0->texcoords[idx1].color,
                    j > 0,
                    &arg0->texcoords[idx1],
                    vx1,
                    vy1,
                    vz1,
                    tu1,
                    tv1
                );
                idx2 = j + i * arg0->cols;
                {
                    float tv2 = arg0->texcoords[idx2].v;
                    float tu2 = arg0->texcoords[idx2].u;
                    updateDrawListActiveFlag(
                        arg0->texcoords[idx2].color,
                        j > 0,
                        &arg0->vertices[idx2],
                        arg0->vertices[idx2].x,
                        arg0->vertices[idx2].y,
                        arg0->vertices[idx2].z,
                        tu2,
                        tv2
                    );
                }
            }
        }
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
    setFloatStateStub(saved);
}
#pragma pop

/* Clear the first cloth-system pool: zero its 0x900 bytes of entries and the entry count at +0x900, then return the pool. */ void *initUniformClothGroup(void *pool) {
    /* Clear the first cloth-system pool: 0x900 bytes of entries plus the entry count at +0x900. */
    memset(pool, 0, 0x900);
    *(int *)((char *)pool + 0x900) = 0;
    return pool;
}

#pragma scheduling invalid_target
/* Release every ClothEntry of a cloth group, clear its entry count and optionally free the group itself. */ FN_801F6A08_RETURN destroyClothGroup(void *group, int freeGroup) {
    /* Destroy each 0x48-byte entry (count at +0x900), reset the count, and optionally free the container. */
    void *entry;
    int entryIndex;

    if (group != 0) {
        entry = group;
        entryIndex = 0;
        goto check;
    loop:
        releaseClothEntry(entry);
        entry = (char *)entry + 0x48;
        entryIndex++;
    check:
        if (entryIndex < *(int *)((char *)group + 0x900)) {
            goto loop;
        }
        *(int *)((char *)group + 0x900) = 0;
        if (freeGroup > 0) {
            fn_80128668(group);
        }
    }
    return group;
}

extern float readFrameTime(void);
extern unsigned char MlistIsObjectFlagged(int, int);
#pragma push
#pragma processor 750
void simulateClothGroup(void *group, int visibilityArg) {
    /* One simulation pass over the uniform cloth group (count at +0x900, stride
     * 0x48): when the frame time is significant, build a scaled wind force per
     * ClothEntry and apply it, then relax constraints, re-pin vertices and set
     * each entry's active flag from the visibility test. */
    extern float s_floatEpsilon;
    float windVec[6];
    float windOffset, windScale;
    int windEnabled;
    ClothEntry *cloth;
    int index;
    windEnabled = !((float)__fabs((double)readFrameTime()) <= s_floatEpsilon);
    cloth = (ClothEntry *)group;
    index = 0;
    goto check;
loop:
    if (windEnabled != 0) {
        float dz, dy, dx;
        windScale = cloth->windScale;
        windOffset = cloth->windOffset;
        getWindVector(windVec);
        dx = windVec[0] * windScale;
        dy = windVec[1] * windScale;
        dz = windVec[2] * windScale;
        windVec[3] = dx;
        windVec[4] = dy - windOffset;
        windVec[5] = dz;
        stepClothWithWind(cloth, windVec + 3, cloth->windFactor);
        relaxClothConstraints(cloth);
        applyClothPins(cloth);
    }
    cloth->active = MlistIsObjectFlagged(visibilityArg, cloth->id);
    cloth = (ClothEntry *)((char *)cloth + 0x48);
    index++;
check:
    if (index < *(int *)((char *)group + 0x900)) goto loop;
}
#pragma pop

/* Draws each active cloth entry in a cloth group container. */ void drawClothGroupEntries(void *group) {
    /* Draw each active cloth entry in the container's 0x48-byte entry array. */
    void *cloth;
    int index;
    index = 0;
    cloth = group;
    while (index < *(int *)((char *)group + 0x900)) {
        if (*(unsigned char *)((char *)cloth + 0x38) != 0) {
            drawClothMesh(cloth);
        }
        cloth = (char *)cloth + 0x48;
        index++;
    }
}

#pragma scheduling on
extern void fn_801F602C(void *, int, int, int, int);
extern char lbl_8033ADF8[];
__declspec(section ".sdata") extern char gPropAnchor[];
__declspec(section ".sdata") extern char gPropGravity[];
__declspec(section ".sdata") extern char gPropWind[];
__declspec(section ".sdata") extern char gPropDrag[];
extern float gGravityAccel;
typedef float (*Getter)(void *, const char *);
typedef void (*Setter)(void *, const char *);
#pragma dont_inline on
#pragma cplusplus on
extern "C" void addUniformFabric(void *group, int setup, int textureName, void *source, int id, int unused) {
    /* Fabric/mesh object; only the name getter (vtable slot 0x14) and the
     * float property getter (slot 0x24) are used here. */
    class FabricObj {
    public:
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual const char *getName(const char *);
        virtual void d6();
        virtual void d7();
        virtual void d8();
        virtual float getFloat(const char *);
    };

    int slotCount, valueFlags;
    unsigned char *entry;
    int anchorId;
    FabricObj *fabric;

    /* Append a uniform-fabric entry (max 32) to the group: build the cloth
     * params from the setup buffer and texture name, then store the id,
     * active flag, and the gravity/wind/drag scales from the source
     * object's property getters. */
    slotCount = *(int *)((char *)group + 0x900);
    if (slotCount >= 0x20) Abend_Panic(lbl_8033ADF8);
    slotCount = *(int *)((char *)group + 0x900);
    entry = (unsigned char *)group + slotCount * 0x48;
    fabric = (FabricObj *)source;
    anchorId = getAnchorStyleIndex(fabric->getName(gPropAnchor));
    valueFlags = getPropertyFlags(source);
    fn_801F602C(entry, setup, textureName, anchorId, valueFlags);
    *(int *)(entry + 0x34) = id;
    entry[0x38] = 1;
    *(float *)(entry + 0x3C) = gGravityAccel * fabric->getFloat(gPropGravity);
    *(float *)(entry + 0x40) = fabric->getFloat(gPropWind);
    *(float *)(entry + 0x44) = fabric->getFloat(gPropDrag);
    *(int *)((char *)group + 0x900) = *(int *)((char *)group + 0x900) + 1;
}
#pragma cplusplus reset
#pragma dont_inline off

/* Zero the non-uniform cloth pool (0x2A0 bytes of 0x54-byte entries plus its count at +0x2A0) and return it. */ void *initNonUniformClothGroup(void *pool) {
    /* Zero the 0x2A4-byte cloth pool (0x54-byte entries) and clear its
     * entry count at +0x2A0; returns the pool pointer. */
    int zeroBytes = 0x2A0;
    memset(pool, 0, zeroBytes);
    *(int *)((char *)pool + 0x2A0) = 0;
    return pool;
}

/* Destroy the non-uniform cloth group: release every ClothEntry (0x54 stride, count at +0x2A0), clear the count, and free the group itself when freeSelf is set. */ void *destroyNonUniformClothGroup(void *group, int freeSelf) {
    if (group != 0) {
        void *entry = group;
        int index = 0;
        for (; index < *(int *)((char *)group + 0x2A0); entry = (char *)entry + 0x54, index++) {
            releaseClothEntry(entry);
        }
        *(int *)((char *)group + 0x2A0) = 0;
        if (freeSelf > 0) {
            fn_80128668(group);
        }
    }
    return group;
}

#pragma push
#pragma scheduling invalid_target
// simulateManualClothGroup: 0x2A0-count/0x54-stride variant of simulateClothGroup (0x900/0x48).
// Global enable = !(fabs(readFrameTime()) <= s_floatEpsilon); when enabled,
// build angles via buildClothWindField (5 args, NOT 6 - fixed prototype) + fn_801F64E4,
// always relaxClothConstraints/applyClothPins + MlistIsObjectFlagged. sp[96] gives 0x1a0 frame.
// Thunk simulateNonUniformClothGroup needs empty extern () to keep tail-call match.
void simulateManualClothGroup(void *group, int visibilityArg) {
    /* One simulation pass over the manual (non-uniform fabric) cloth group:
     * entries are 0x54 bytes with the entry count at +0x2A0 (see
     * addNonUniformFabric).  Each entry holds a vertex count at +0x10, id at
     * +0x34, active flag at +0x38, gravity/wind/drag scales at
     * +0x3C/+0x40/+0x44 and a random-wind vector at +0x48.  When the frame time
     * is significant the pass builds a per-vertex wind buffer (buildClothWindField) and
     * applies it with the entry's drag (fn_801F64E4), then relaxes the cloth
     * constraints, re-pins the vertices and sets each entry's active flag from
     * the visibility test. */
    extern float s_floatEpsilon;
    float windBuffer[96];
    int windEnabled;
    void *cloth;
    int index;
    windEnabled = !((float)__fabs((double)readFrameTime()) <= s_floatEpsilon);
    cloth = group;
    index = 0;
    goto check;
loop:
    if (windEnabled != 0) {
        ((void (*)(float *, int, float *, float, float))buildClothWindField)(&windBuffer[0], *(int *)((char *)cloth + 0x10), (float *)((char *)cloth + 0x48), *(float *)((char *)cloth + 0x3C), *(float *)((char *)cloth + 0x40));
        fn_801F64E4(cloth, &windBuffer[0], *(float *)((char *)cloth + 0x44));
        relaxClothConstraints(cloth);
        applyClothPins(cloth);
    }
    *(unsigned char *)((char *)cloth + 0x38) = MlistIsObjectFlagged(visibilityArg, *(int *)((char *)cloth + 0x34));
    cloth = (char *)cloth + 0x54;
    index++;
check:
    if (index < *(int *)((char *)group + 0x2A0)) goto loop;
}
#pragma pop

extern char lbl_8033AE20[], lbl_8033AE48[];
extern int getAnchorStyleIndex(const char *);
extern int getPropertyFlags(void *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Append a non-uniform fabric entry (max 8) to the group: build the cloth from the setup buffer, then store the id, active flag, and the gravity/wind/drag scales plus random_wind vector taken from the source object's property getters. */ extern "C" void addNonUniformFabric(void *group, int setup, int textureName, void *source, int id) {
    class DummyDispatch {
    public:
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual const char *getName(const char *);
        virtual void d6();
        virtual void d7();
        virtual void d8();
        virtual float getFloat(const char *);
        virtual void d10();
        virtual void d11();
        virtual void d12();
        virtual Vec3_801F4F9C getVector(const char *);
    };

    char *entry;
    int anchorId;
    int flags;
    Vec3_801F4F9C windVec;

    /* Append a non-uniform fabric entry (max 8) from source properties: id, params, and transform values. */
    if (*(int *)((char *)group + 0x2A0) >= 8) {
        Abend_Panic(lbl_8033AE20);
    }
    entry = (char *)group + *(int *)((char *)group + 0x2A0) * 0x54;
    anchorId = ((int (*)(const char *))getAnchorStyleIndex)(
        ((DummyDispatch *)source)->getName(gPropAnchor));
    flags = ((int (*)(void *))getPropertyFlags)(source);
    fn_801F602C(entry, setup, textureName, anchorId, flags);
    *(int *)(entry + 0x34) = id;
    entry[0x38] = 1;
    *(float *)(entry + 0x3C) =
        gGravityAccel * ((DummyDispatch *)source)->getFloat(gPropGravity);
    *(float *)(entry + 0x40) = ((DummyDispatch *)source)->getFloat(gPropWind);
    *(float *)(entry + 0x44) = ((DummyDispatch *)source)->getFloat(gPropDrag);
    windVec = ((DummyDispatch *)source)->getVector(lbl_8033AE48);
    *(float *)(entry + 0x48) = windVec.x;
    *(float *)(entry + 0x4C) = windVec.y;
    *(float *)(entry + 0x50) = windVec.z;
    *(int *)((char *)group + 0x2A0) =
        *(int *)((char *)group + 0x2A0) + 1;
}
#pragma cplusplus off
#pragma pop
/* Initialize a freshly allocated fabric group: zero its 0x120 bytes of entries and the entry count at +0x120. */ void *initFabricGroup(void *fabricGroup) {
    /* Clear the third cloth-system pool: 0x120 bytes of entries plus the entry count at +0x120. */
    memset(fabricGroup, 0, 0x120);
    *(int *)((char *)fabricGroup + 0x120) = 0;
    return fabricGroup;
}

extern void releaseClothEntry(void *);
/* fn_80128668 is the game's C++ operator delete for ring-heap objects: it calls
 * MemFreeRing(object, 3). Renaming the symbol would rebuild 265 units, so alias it here. */
#define freeHeapRingObject fn_80128668
/* Destroy the third cloth-system pool: release each of the ClothEntry records stored 0x48 bytes apart (count at +0x120), clear the count, and free the pool itself when freeGroup > 0. */ FN_801F70D0_RETURN releaseFabricGroup(void *group, int freeGroup) {
    void *entry;
    int entryIndex;

    if (group != 0) {
        entry = group;
        entryIndex = 0;
        goto check;
    loop:
        releaseClothEntry(entry);
        entry = (char *)entry + 0x48;
        entryIndex++;
    check:
        if (entryIndex < *(int *)((char *)group + 0x120)) {
            goto loop;
        }
        *(int *)((char *)group + 0x120) = 0;
        if (freeGroup > 0) {
            freeHeapRingObject(group);
        }
    }
    return group;
}

extern void getWindVector(float *);
#pragma push
#pragma processor 750
/* Wind/simulation pass over the fabric table (entry count at +0x120, entries 0x48
 * bytes apart, filled by addManualFabric): apply the current wind to each entry,
 * then step it, relax its distance constraints and re-pin its vertices. Unlike
 * simulateClothGroup / simulateManualClothGroup there is no visibility culling and
 * the wind is always applied. */
void simulateFabricGroup(void *clothGroup) {
    float windVec[6];
    float windOffset, windScale;
    ClothEntry *cloth;
    int index;

    cloth = (ClothEntry *)clothGroup;
    index = 0;
    while (index < *(int *)((char *)clothGroup + 0x120)) {
        float dz, dy, dx;
        windScale = cloth->windScale;
        windOffset = cloth->windOffset;
        getWindVector(windVec);
        dx = windVec[0] * windScale;
        dy = windVec[1] * windScale;
        dz = windVec[2] * windScale;
        windVec[3] = dx;
        windVec[4] = dy - windOffset;
        windVec[5] = dz;
        stepClothWithWind(cloth, windVec + 3, cloth->windFactor);
        relaxClothConstraints(cloth);
        applyClothPins(cloth);
        cloth = (ClothEntry *)((char *)cloth + 0x48);
        index++;
    }
}
#pragma pop

#pragma dont_inline on
/* Draw every cloth mesh in a fabric group: walk the 0x48-byte entries (count at +0x120) and drawClothMesh each. */ void drawClothGroupMeshes(void *group) {
    /* Call drawClothMesh for each 0x48-byte entry in the container (count at +0x120). */
    void *cloth;
    int index;
    index = 0;
    cloth = group;
    while (index < *(int *)((char *)group + 0x120)) {
        drawClothMesh(cloth);
        cloth = (char *)cloth + 0x48;
        index++;
    }
}

__declspec(section ".sdata") extern char gPropAnchor[];
__declspec(section ".sdata") extern char gPropGravity[];
__declspec(section ".sdata") extern char gPropWind[];
__declspec(section ".sdata") extern char gPropDrag[];
__declspec(section ".sdata") extern char gPropTexture[];
#pragma cplusplus on
// Add a manual (non-uniform) mesh/fabric entry into this table: validate slot capacity and
// mesh type, snapshot the cloth setup, fill the slot's id/gravity/wind/drag params from the
// object's virtual getters, then increment the slot count.
extern "C" void addManualFabric(void *table, void *obj, void *context) {
    char setup[0x68];
    int flags;
    char *entry;
    int textureValue;
    int anchorStyle;
    DummyObj_801F7280 *fabric;

    if (*(int *)((char *)table + 0x120) >= 4) {
        Abend_Panic(lbl_8033AE54);
    }
    flags = getPropertyFlags(obj);
    if (flags & 1) {
        Abend_Panic(lbl_8033AE78);
    }
    entry = (char *)table + *(int *)((char *)table + 0x120) * 0x48;
    fabric = (DummyObj_801F7280 *)obj;
    textureValue = (int)fabric->d5(gPropTexture);
    anchorStyle = getAnchorStyleIndex(fabric->d5(gPropAnchor));
    snapshotClothSetup(setup, obj, context);
    fn_801F602C(entry, (int)setup, textureValue, anchorStyle, flags);
    *(int *)(entry + 0x34) = -1;
    entry[0x38] = 1;
    *(float *)(entry + 0x3C) = gGravityAccel * fabric->d9(gPropGravity);
    *(float *)(entry + 0x40) = fabric->d9(gPropWind);
    *(float *)(entry + 0x44) = fabric->d9(gPropDrag);
    *(int *)((char *)table + 0x120) = *(int *)((char *)table + 0x120) + 1;
}
#pragma cplusplus reset
extern void simulateClothGroup();
/* Run one wind/simulation pass (simulateClothGroup) over the global uniform cloth group
 * held in gUniformClothGroup; drawUniformClothGroup is its draw twin. */
/* Simulation step of the uniform cloth group: one simulateClothGroup pass over gUniformClothGroup (draw twin: drawUniformClothGroup). */ void simulateUniformClothGroup(void) {
    simulateClothGroup(gUniformClothGroup);
}

extern void drawClothGroupEntries(void *);
/* Draw the active entries of the global uniform cloth group (gUniformClothGroup)
 * via drawClothGroupEntries; simulateUniformClothGroup is its simulation twin. */
/* Draw the active entries of the uniform cloth group via drawClothGroupEntries(gUniformClothGroup). */ void drawUniformClothGroup(void) { drawClothGroupEntries(gUniformClothGroup); }

extern void simulateManualClothGroup();
/* Run the manual cloth simulation pass (simulateManualClothGroup) over the global
 * 0x54-stride cloth group held in gNonUniformClothGroup; drawManualClothGroup is its draw twin. */
/* Simulation step of the manual (non-uniform) cloth group: runs simulateManualClothGroup over gNonUniformClothGroup; drawManualClothGroup is its draw twin. */ void simulateNonUniformClothGroup(void) { simulateManualClothGroup(gNonUniformClothGroup); }

#pragma dont_inline on
/* Draws every entry of a list of 0x54-byte grid meshes (count at +0x2A0)
 * whose visibility flag at +0x38 is set, with drawClothMesh. The two cursors
 * walk the same entries; the original kept them apart. */
/* Draw every 0x54-byte cloth mesh entry whose visibility flag (+0x38) is set, via drawClothMesh. */ void drawVisibleClothMeshes(void *list) {
    void *flagCursor;
    void *entry;
    int i;
    i = 0;
    flagCursor = list;
    entry = list;
    while (i < *(int *)((char *)list + 0x2A0)) {
        if (*(unsigned char *)((char *)flagCursor + 0x38) != 0) drawClothMesh(entry);
        flagCursor = (char *)flagCursor + 0x54;
        entry = (char *)entry + 0x54;
        i++;
    }
}
#pragma dont_inline reset
/* Draw the manual cloth group: drawVisibleClothMeshes walks the 0x54-byte ClothEntry
 * array in gNonUniformClothGroup (entry count at +0x2A0) and draws each entry whose
 * active flag (+0x38, set by the simulation pass simulateNonUniformClothGroup) is set. */
/* Draw step of the manual (non-uniform) cloth group: draws the active entries of gNonUniformClothGroup via drawVisibleClothMeshes (simulation twin: simulateNonUniformClothGroup). */ void drawManualClothGroup(void) { drawVisibleClothMeshes((ClothEntry *)gNonUniformClothGroup); }

extern char lbl_8033AD7C[], lbl_8033AD88[];
extern float lbl_80562FB8;
typedef struct InputRecord_801F7400 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int value10;
    int value14;
    int value18;
    int value1C;
    float value20;
    float value24;
} InputRecord_801F7400;
typedef struct OutputRecord_801F7400 {
    int c10;
    int c14;
    int c18;
    int c1C;
    float c20;
    float c24;
    int b10;
    int b14;
    int b18;
    int b1C;
    float b20;
    float b24;
    int a10;
    int a14;
    int a18;
    int a1C;
    float a20;
    float a24;
    float deltaX;
    float deltaY;
    float deltaZ;
    int duplicate;
    float sumX;
    float sumY;
    float value60;
    float value64;
} OutputRecord_801F7400;
#pragma scheduling on
void fn_801F7400(void *out, void *base, void *obj)
{
  volatile int *dstI = (volatile int *) out;
  volatile float *dstF = (volatile float *) out;
  char *recordB;
  char *recordA;
  char *recordC;
  int indexA;
  int indexB;
  int indexC;
  int a10;
  int a14;
  int a18;
  int a1C;
  int b10;
  int b14;
  unsigned char b18;
  int b1C;
  int c14;
  int c18;
  int c1C;
  float a24;
  float a20;
  float b20;
  int c10;
  float b24;
  float c24;
  float c20;
  float sumX;
  float sumY;
  float sum0;
  float sum1;
  float sum2;
  float t5;
  float t6;
  float t7;
  float t8;
  int temp;
  indexA = *((volatile int *) (((char *) base) + 0x60));
  indexB = *((volatile int *) (((char *) base) + 0x5C));
  indexC = *((volatile int *) (((char *) base) + 0x58));
  recordC = ((char *) base) + (indexC * 0x18);
  a10 = *((int *) ((recordA = ((char *) base) + (indexA * 0x18)) + 0x10));
  a14 = *((int *) (recordA + 0x14));
  a18 = *((int *) (recordA + 0x18));
  dstI[13] = a14;
  recordB = ((char *) base) + (indexB * 0x18);
  c10 = *((int *) ((((char *) base) + (indexC * 0x18)) + 0x10));
  dstI[14] = a18;
  temp = *((int *) (recordC + 0x14));
  c14 = temp;
  b10 = *((int *) (recordB + 0x10));
  b14 = *((int *) (recordB + 0x14));
  dstI[6] = ((((((b10 & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu;
  b18 = *((int *) (recordB + 0x18));
  dstI[7] = b14;
  b1C = *((int *) (recordB + 0x1C));
  dstI[12] = a10;
  b20 = *((float *) (recordB + 0x20));
  a20 = *((float *) (recordA + 0x20));
  dstI[8] = b18;
  c18 = *((int *) (recordC + 0x18));
  c20 = *((float *) (recordC + 0x20));
  b24 = *((float *) (recordB + 0x24));
  a24 = *((float *) (recordA + 0x24));
  sumX = (b20 + a20) - c20;
  c1C = *((int *) (recordC + 0x1C));
  a1C = *((int *) (recordA + 0x1C));
  c24 = *((float *) (recordC + 0x24));
  ;
  dstI[0] = c10;
  t7 = dstF[13] + dstF[7];
  t6 = dstF[14];
  dstI[1] = c14;
  t5 = t6 + dstF[8];
  sum1 = t7 - dstF[1];
  t8 = dstF[6] + dstF[12];
  sum2 = t5 - dstF[2];
  sum0 = t8 - dstF[0];
  dstI[2] = c18;
  dstI[3] = c1C;
  dstI[9] = b1C;
  dstI[15] = a1C;
  dstF[4] = c20;
  dstF[5] = c24;
  dstF[10] = b20;
  dstF[11] = b24;
  dstF[16] = a20;
  dstF[17] = a24;
  dstF[18] = sum0;
  dstF[19] = sum1;
  dstF[20] = sum2;
  dstF[22] = (b20 + a20) - c20;
  dstF[23] = (b24 + a24) - c24;
  dstI[21] = b1C;
  if (((int (*)(void *, int, void *, int, int, int, void *, int, float, float, float, float, float, float, float, float)) decodeObjectProperty)(obj, (int) lbl_8033AD7C, ((char *) out) + 0x60, 4, c1C, a10, recordA, b1C, sumX, sum2, sum1, sum0, t5, t6, t7, t8) == 0)
  {
    dstF[24] = lbl_80562FB8;
  }
  if (!((int (*)(void *, int, void *, int)) decodeObjectProperty)(obj, (int) lbl_8033AD88, ((char *) out) + 0x64, 4))
  {
    dstF[25] = lbl_80562FB8;
  }
}
#pragma scheduling invalid_target
extern void *ResourceEntry_GetName(void *);
extern void MlistAddDrawEntry(void *, int);
extern char gUniformFabricDrawEntryVtable[];
extern char gNonUniformFabricDrawEntryVtable[];
#pragma scheduling invalid_target
#pragma push
#pragma use_lmw_stmw off
/* Add a fabric entry for a mesh: look up the source object's parameter data, build the
 * cloth setup buffer, register it with the uniform or non-uniform cloth group depending
 * on the fabric's rigid flag, and lazily create a draw entry for the material list. */
void addFabricEntry(void *mesh, void *source, void *mlist, int flags) {
    char *strings = lbl_8033AC68;
    void *paramObj;
    void *name;
    void *setup[0x1A];
    void **drawEntry;

    paramObj = ((void *(*)(void *))findParamObject)(source);
    if (paramObj == 0) {
        Abend_Panic(strings + 0x80, source);
    }
    name = ResourceEntry_GetName(*(void **)((char *)*(void **)((char *)mesh + 8) + 4));
    fn_801F7400(setup, source, paramObj);

    if ((getPropertyFlags(paramObj) & 1) == 0) {
        ((void (*)(void *, void *, void *, void *, int))addUniformFabric)(
            gUniformClothGroup, setup, name, paramObj, flags);
        if (mlist != 0 && gUniformFabricDrawEntry == 0) {
            drawEntry = (void **)operatorNew(4, strings + 0x240);
            if (drawEntry != 0) {
                *drawEntry = gUniformFabricDrawEntryVtable;
            }
            gUniformFabricDrawEntry = drawEntry;
            MlistAddDrawEntry(mlist, (int)drawEntry);
        }
    } else {
        addNonUniformFabric(gNonUniformClothGroup, (int)setup, (int)name, paramObj, flags);
        if (mlist != 0 && gNonUniformFabricDrawEntry == 0) {
            drawEntry = (void **)operatorNew(4, strings + 0x254);
            if (drawEntry != 0) {
                *drawEntry = gNonUniformFabricDrawEntryVtable;
            }
            gNonUniformFabricDrawEntry = drawEntry;
            MlistAddDrawEntry(mlist, (int)drawEntry);
        }
    }
}
#pragma pop

#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
/* Byte-swap 24-byte records: reverse bytes 0/3, 1/2, 4/7, 5/6, ... within
 * each record, advancing 0x18 bytes per record. */
static inline void swapEndian24Records(unsigned char *b, int count) {
    unsigned char t;
    for (int i = 0; i < count; i++) {
        t = b[0]; b[0] = b[3]; b[3] = t;
        t = b[1]; b[1] = b[2]; b[2] = t;
        t = b[4]; b[4] = b[7]; b[7] = t;
        t = b[5]; b[5] = b[6]; b[6] = t;
        t = b[8]; b[8] = b[0xb]; b[0xb] = t;
        t = b[9]; b[9] = b[0xa]; b[0xa] = t;
        t = b[0xc]; b[0xc] = b[0xf]; b[0xf] = t;
        t = b[0xd]; b[0xd] = b[0xe]; b[0xe] = t;
        t = b[0x10]; b[0x10] = b[0x13]; b[0x13] = t;
        t = b[0x11]; b[0x11] = b[0x12]; b[0x12] = t;
        t = b[0x14]; b[0x14] = b[0x17]; b[0x17] = t;
        t = b[0x15]; b[0x15] = b[0x16]; b[0x16] = t;
        b += 0x18;
    }
}
#pragma pop

/* Byte-swap the little-endian archive record fields in the 0x64-byte block at
 * p+0x2c: mirror the 16-byte field at 0x2c, three 24-byte records at 0x3c,
 * then mirror the 12-byte field at 0x84. */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma use_lmw_stmw off
#pragma scheduling on
/* Byte-swap the archive record block at p+0x2c: mirror the 16-byte header, swap 3 x 24-byte records, mirror the 12-byte tail. */ extern "C" void swapArchiveEndian90(void *unused, unsigned char *p)
{
    unsigned char a;
    unsigned char b;
    a = p[0x2c] & 0xFFFFFFFFu;
    p[0x2c] = p[0x3b];
    p[0x3b] = a;
    a = p[0x2d];
    p[0x2d] = p[0x3a];
    p[0x3a] = a;
    a = p[0x2e];
    p[0x2e] = p[0x39];
    p[0x39] = a;
    a = p[0x2f];
    p[0x2f] = p[0x38];
    p[0x38] = a;
    a = p[0x30];
    p[0x30] = p[0x37];
    p[0x37] = a;
    a = p[0x31];
    p[0x31] = p[0x36];
    p[0x36] = a;
    a = p[0x32];
    p[0x32] = p[0x35];
    p[0x35] = a;
    a = p[0x33];
    p[0x33] = p[0x34];
    p[0x34] = a;
    swapEndian24Records(p + 0x3c, 3);
    b = p[0x84] & 0xFFFFFFFFu;
    p[0x84] = p[0x8f];
    p[0x8f] = b;
    for (int i = 1; i < 6; i++) {
        unsigned char t = p[0x84 + i];
        p[0x84 + i] = p[0x8f - i];
        p[0x8f - i] = t;
    }
}
#pragma pop
/* No-op stub. */
/* Unreferenced empty stub (blr only) before addFabricEntryThunk in the cloth unit. */ void noopStub801F78D8(void) {

}

extern void addFabricEntry();
#pragma scheduling invalid_target
/* Thunk: forward (object, object+0x2C, owner) to addFabricEntry; the first argument is unused. */ void addFabricEntryThunk(void *unused, void *mlist, void *mesh) {
    /* Trampoline: forward (object, object+0x2C, owner) to addFabricEntry; the first argument is unused. */
    addFabricEntry(mesh, (char *)mesh + 0x2C, mlist);
}
#pragma scheduling on
extern const char lbl_8033AECC[];
extern const char lbl_8033AED8[];
#pragma scheduling invalid_target
/* Factory for a 4-byte "FabricTMH" render-parameter object: allocate it with operatorNew under its heap tag, install its vtable at +0, return it (null on failure). */ void *createFabricTmh(void) {
    void **tmhParameter = operatorNew(4, (void *)lbl_8033AECC);
    /* Allocate a FabricTMH instance and point it at its vtable. */
    if (tmhParameter != 0) {
        *tmhParameter = (void *)lbl_8033AED8;
    }
    return tmhParameter;
}
#pragma scheduling on

/* CodeWarrior deleting-destructor helper: free the object with MemFree when
 * deleting (flag > 0), then return the object pointer. */
/* Deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object. */ int freeObjectViaMemFreeWhenDeleting(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free `object` when `shouldDelete` is set, then return it. */
/* Deleting-destructor helper: free the fabric object through the ring free helper (allocation source 3) when shouldDelete is set, then return it. */ int freeFabricObjectWhenDeleting(int object, int shouldDelete) {
#define MemFree fn_80128668
    if (object != 0 && shouldDelete > 0) {
        MemFree();
    }
    return object;
#undef MemFree
}

extern int fn_80128668(void);
/* Deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object. */ int deleteObjectAndReturnIfFlagSet(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Constant-3 getter; twin of constantThreeQueryTwin, part of the cloth unit's default virtual-method block (with no-op noopConstantQueryStub). */ int constantThreeQuery(void) {
    return 3;
}

/* Constant-3 getter; twin of constantThreeQuery, part of the cloth unit's default virtual-method block (with no-op noopConstantQueryStub). */ int constantThreeQueryTwin(void) {
    return 3;
}

/* No-op stub. */
/* Empty no-op step called by the constant query helpers. */ void noopConstantQueryStub(void) {

}
extern float constOne;
extern float lbl_80562FD4;
extern float lbl_80562FD8;
