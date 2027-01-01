// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

static char s_sfmarker[] = "sfmarker";
static char s_trackmap_val[] = "trackmap.val";
static char s_TrackMap[] = "TrackMap";
static char s_tex_size[] = "tex_size";
static char s_min_speed[] = "min_speed";
static char s_max_speed[] = "max_speed";
static char s_line_wid[] = "line_wid";
static char s_icon_scale[] = "icon_scale";
static char s_mapline_tex[] = "mapline.tex";
static char s_mapline2_tex[] = "mapline2.tex";
static char s_truckdraw[] = "truckdraw";
static char s_mapback_tex[] = "mapback.tex";
static char s_mapfront_tex[] = "mapfront.tex";

#pragma small_data off
extern char lbl_803583C8[];
#pragma small_data on
extern int sTrackMarkerRefs;
extern void *sTrackMarker;
extern void releaseArtSet(int);
extern void fn_80128668(void *);
extern void releaseTextureRef(int);
extern void freeTextureSlot(int);
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_SubmitTriangles(void *, int, unsigned short *, int);
extern void DrawList_RestoreNormalMode(void);
extern float PSVECDotProduct(const void *, const void *);
extern float lbl_80560444, lbl_80560448, lbl_8056044C;
extern float getPictureWidth(void *, int);
extern void drawArtPictureRotated(void *, int, unsigned int, float, float, float, float, float, float);
extern void drawPictureScaled(void *, int, int, float, float, float, float, float);
extern void *getSceneCallbackSingleton(void);
extern float lbl_80560418;
extern float lbl_8056041C;
extern void initDirectionRing(void);
extern void bakeTrackMarkerTexture(void*);
extern double atan2Thunk(float, float);
extern void *memset(void*, int, unsigned long);
extern char lbl_802FD618[];
extern char s_mapsf_art[];
extern char s_mapgems_art[];
extern char sTruckDrawRecords[];
extern char s_width_key[8];
extern char s_origin_key[8];
extern char s_min_wid_key[8];
extern char s_max_wid_key[8];
extern float lbl_80560420, lbl_80560424;
extern float s_speed_min_default, s_speed_max_default, s_min_wid_div, s_max_wid_div, s_line_wid_default;
extern void *operatorNew(int, void*);
extern void* ArtSetGet(void*);
extern void findDecalTrackCrossing(void*, float*);
extern int isResourceRegistered(void*);
extern void* getValueFile(void*);
extern void releaseValueFile(void*);
extern int createRenderTargetTexture(int, int, int, int);
extern void* RegisterTextureByName(void*, int);
extern void DrawList_beginFrame(void);
extern void DrawList_shutdown(void);
typedef struct { int pad[2]; void* (*get)(void*,void*); int pad2[6]; float (*f)(void*,void*); float (*def)(void*,void*,float); int pad3[4]; unsigned long long (*vec)(void*,void*); } VTable;

#pragma small_data off
extern char lbl_803582C0[];
#pragma small_data on
extern double cos(double);
extern double sin(double);
#pragma scheduling invalid_target
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Fill the direction ring at lbl_803582C0 with 20 unit-circle samples (cos, sin, 0) spaced pi/10 apart, then zero the 21st slot. */
void initDirectionRing(void) {
    register float angleStep = 0.314159f;
    register float zeroZ;
    register float angle = 0.0f;
    float *out = (float *)lbl_803582C0;
    int i = 0;
    zeroZ = angle;
    do {
        *out++ = (float)cos(angle);
        *out++ = (float)sin(angle);
        *out++ = zeroZ;
        angle += angleStep;
        i++;
    } while (i < 20);
    ((float *)lbl_803582C0)[60] = 0.0f;
    ((float *)lbl_803582C0)[61] = 0.0f;
    ((float *)lbl_803582C0)[62] = 0.0f;
}
#pragma dont_inline reset

#pragma cplusplus on
inline void *operator new(unsigned long size, char *name) { return operatorNew(size, name); }
struct HeapName { char name[12]; };
inline void *operator new(unsigned long size, HeapName &tag) { return operatorNew(size, tag.name); }

struct TrackMarker {
    int type;
    int unk4;
    float dir[2];
    float unk10;
    float angle;
    TrackMarker() {
        float v[2];
        type = (int)ArtSetGet(s_mapsf_art);
        findDecalTrackCrossing(dir, v);
        { float x = v[0]; v[0] = v[1]; v[1] = -x; }
        unk4 = 0;
        unk10 = 0.0f;
        { float a = v[0]; angle = (float)atan2Thunk(v[1], a); }
    }
};

struct TruckDraw {
    int type;
    char data[0x40];
    int unk44;
    int unk48;
    TruckDraw() {
        type = (int)ArtSetGet(s_mapgems_art);
        memset(data, 0, 0x40);
        unk44 = 0;
        unk48 = -1;
    }
};

/* Builds one 0x48-byte truck-draw record: creates the shared TrackMarker on first use, fills the record from trackmap.val, registers its map textures, bakes the marker texture, then allocates the record's TruckDraw. */
extern "C" void *TruckDraw_createRecord(int recordIndex) {
	/* Trackmap value-file node: fetch a child by name, read a float, read a float with a default, read a 2-float vector. */
	struct ValueNode {
		virtual void *getChild(void *);
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual float getFloat(void *);
		virtual float getFloatOrDefault(void *, float);
		virtual void v9();
		virtual void v10();
		virtual void v11();
		virtual void v12();
		virtual unsigned long long getVec2(void *);
	};
	char *block;  /* the TrackMarker (first use) or the TruckDraw being allocated */
	char *record; /* this record inside sTruckDrawRecords */
	void *valueFile, *trackMapNode;
	union { unsigned long long bits; float f[2]; } origin;
	float crossing[2];

	initDirectionRing();
	if (sTrackMarkerRefs == 0) {
		block = (char *)operatorNew(0x18, s_sfmarker);
		if (block) {
			*(int *)block = (int)ArtSetGet(s_mapsf_art);
			findDecalTrackCrossing(block + 8, crossing);
			{ float x = crossing[0]; crossing[0] = crossing[1]; crossing[1] = -x; }
			*(int *)(block + 4) = 0;
			*(float *)(block + 16) = 0.0f;
			{ float a = crossing[0]; *(float *)(block + 20) = (float)atan2Thunk(crossing[1], a); }
		}
		sTrackMarker = block;
		++sTrackMarkerRefs;
	} else {
		++sTrackMarkerRefs;
	}
	block = s_trackmap_val;
	if (isResourceRegistered(block)) {
		record = sTruckDrawRecords + recordIndex * 0x48;
		/* Every texture id starts at -2 ("none"); the ones registered below get real ids. */
		*(int *)record = -2; *(int *)(record + 4) = -2; *(int *)(record + 8) = -2; *(int *)(record + 12) = -2; *(int *)(record + 20) = -2; *(int *)(record + 24) = -2;
		valueFile = getValueFile(block);
		trackMapNode = ((ValueNode *)valueFile)->getChild(s_TrackMap);
		if (trackMapNode) {
			*(float *)(record + 40) = ((ValueNode *)trackMapNode)->getFloat(s_width_key);
			*(float *)(record + 28) = ((ValueNode *)trackMapNode)->getFloat(s_tex_size);
			origin.bits = ((ValueNode *)trackMapNode)->getVec2(s_origin_key);
			{ float y = origin.f[1]; float x = origin.f[0];
				/* Pull the origin in by half a texel on each axis (0.5f = lbl_80560420). */
				*(float *)(record + 32) = x;
				*(float *)(record + 32) = x - *(float *)(record + 28) * lbl_80560420;
				*(float *)(record + 36) = y - *(float *)(record + 28) * lbl_80560420;
			}
			*(float *)(record + 44) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_min_speed, s_speed_min_default);
			*(float *)(record + 48) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_max_speed, s_speed_max_default);
			*(float *)(record + 52) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_min_wid_key, *(float *)(record + 40) / s_min_wid_div);
			*(float *)(record + 56) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_max_wid_key, *(float *)(record + 40) / s_max_wid_div);
			*(float *)(record + 60) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_line_wid, s_line_wid_default);
			*(float *)(record + 64) = ((ValueNode *)trackMapNode)->getFloatOrDefault(s_icon_scale, lbl_80560424);
		}
		releaseValueFile(valueFile);
		*(int *)(record + 4) = createRenderTargetTexture((int)*(float *)(record + 28), (int)*(float *)(record + 28), 0, 0x21);
		*(int *)(record + 12) = (int)RegisterTextureByName(s_mapline_tex, 0);
		*(int *)(record + 8) = (int)RegisterTextureByName(s_mapline2_tex, 0);
		DrawList_beginFrame(); bakeTrackMarkerTexture(record); DrawList_shutdown();
		block = (char *)operatorNew(0x4c, s_truckdraw);
		if (block) {
			*(int *)block = (int)ArtSetGet(s_mapgems_art);
			memset(block + 4, 0, 0x40);
			*(int *)(block + 68) = 0; *(int *)(block + 72) = -1;
		}
		*(char **)(record + 16) = block;
		*(int *)(record + 20) = (int)RegisterTextureByName(s_mapback_tex, 0);
		*(int *)(record + 24) = (int)RegisterTextureByName(s_mapfront_tex, 0);
		*(int *)(record + 68) = recordIndex;
		return record;
	}
	return 0;
}
extern "C" float queryFloatOrDefault(void *obj, int index, float fallback) {
    /* Query a virtual object for a float value by index, or return the fallback if it reports not ready. */
    struct ValueQuery {
        virtual int f0();
        virtual int isReady();
        virtual int f2();
        virtual int f3();
        virtual int f4();
        virtual int f5();
        virtual int f6();
        virtual float getFloat(int);
    };
    if (((ValueQuery *)obj)->isReady() != 0) {
        return ((ValueQuery *)obj)->getFloat(index);
    }
    return fallback;
}

#pragma opt_unroll_loops off
/* Tears down one truck-draw record (one of the 0x48-byte entries built by
 * TruckDraw_createRecord): drops the shared TrackMarker, resets every ring-challenge map
 * marker, then releases the record's own textures and TruckDraw.  Each texture
 * id is left at -2 so a second call cannot release it again. */
extern "C" void TruckDraw_destroyRecord(int *record) {
#define gTrackMarker      sTrackMarker /* the TrackMarker every truck-draw record shares */
#define gTrackMarkerRefs  sTrackMarkerRefs /* how many records are alive and using it */
#define gMapMarkerRecords lbl_803583C8 /* the 16 ring-challenge map markers, 0x14 bytes each */
#define releaseTexture    releaseTextureRef  /* drop one reference to a texture-table entry */
#define releaseTarget     freeTextureSlot  /* free a render-target texture slot */
#define kNoTexture        -2           /* an id field of a record that holds no texture */
    char *field;
    char *marker;
    int index;
    int texId;

    gTrackMarkerRefs--;
    if (gTrackMarkerRefs == 0) {
        int *lastMarker = (int *)gTrackMarker;
        if (lastMarker != 0) {
            releaseArtSet(lastMarker[0]); /* the ArtSet the marker was built from */
            fn_80128668(lastMarker);
        }
        gTrackMarker = 0;
    }
    marker = (char *)&gMapMarkerRecords;
    index = 0;
    while (index < 16) {
        *(char *)(marker + 0x10) = 0;  /* marker in use */
        *(int *)(marker + 0) = 0;
        *(int *)(marker + 4) = -1;
        marker += 0x14;
        index++;
    }
    if (record != 0) {
        field = (char *)record;
        texId = *(int *)(field + 0x18);
        if (texId != kNoTexture) { releaseTexture(texId); *(int *)(field + 0x18) = kNoTexture; }
        texId = *(int *)(field + 0x14);
        if (texId != kNoTexture) { releaseTexture(texId); *(int *)(field + 0x14) = kNoTexture; }
        texId = *(int *)(field + 0);
        if (texId != kNoTexture) { releaseTexture(texId); *(int *)(field + 0) = kNoTexture; }
        texId = *(int *)(field + 8);
        if (texId != kNoTexture) { releaseTexture(texId); *(int *)(field + 8) = kNoTexture; }
        texId = *(int *)(field + 12);
        if (texId != kNoTexture) { releaseTexture(texId); *(int *)(field + 12) = kNoTexture; }
        texId = *(int *)(field + 4);
        if (texId != kNoTexture) { releaseTarget(texId); *(int *)(field + 4) = kNoTexture; }
        field = *(char **)(field + 0x10);
        if (field != 0) {
            if (field != 0) {
                releaseArtSet(*(int *)field); /* the TruckDraw's own ArtSet */
                fn_80128668(field);
            }
            *(char **)((char *)record + 0x10) = 0;
        }
    }
#undef gTrackMarker
#undef gTrackMarkerRefs
#undef gMapMarkerRecords
#undef releaseTexture
#undef releaseTarget
#undef kNoTexture
}

#pragma opt_unroll_loops reset
#pragma cplusplus reset
/* Empty reserved per-frame hook: called from updateGameFrame's step update, does nothing in this build. */ void noopFrameStepHook(void) {
    /* No-op: reserved per-frame hook, empty in this build (called from the step update). */
}

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
static inline void transformBasis(f32 *dst, const f32 *src,
                                  const f32 *xaxis, const f32 *yaxis, const f32 *zaxis) {
    if (dst == src) {
        f32 x = src[0];
        f32 y = src[1];
        f32 z = src[2];
        dst[0] = x * xaxis[0] + y * yaxis[0] + z * zaxis[0];
        dst[1] = x * xaxis[1] + y * yaxis[1] + z * zaxis[1];
        dst[2] = x * xaxis[2] + y * yaxis[2] + z * zaxis[2];
    } else {
        dst[0] = src[0] * xaxis[0] + src[1] * yaxis[0] + src[2] * zaxis[0];
        dst[1] = src[0] * xaxis[1] + src[1] * yaxis[1] + src[2] * zaxis[1];
        dst[2] = src[0] * xaxis[2] + src[1] * yaxis[2] + src[2] * zaxis[2];
    }
}
extern s32 GetPlayerCarIndex(s32);
extern void *getPlayerDrawListSlot(s32);
extern double atan2Thunk(f32, f32);
extern void *getCarRecord(s32);
extern s32 getRealCarRecordCount(void);
extern void *memset(void *, int, unsigned long);
extern void *sTrackMarker;
extern s32 findCarDefById(s32);
extern f32 lbl_80560420;
extern f32 lbl_80560424;
extern f32 lbl_80560418;
extern f32 lbl_8056043C;
extern f32 lbl_80560440;
extern void *getSessionOwner(void);
extern void samplePathAtDistance(void *, void *, f32);
extern void *getRegisteredObject(s32);
extern void *getCameraByIndex(s32);
extern f32 lbl_80560418, lbl_80560420, lbl_80560424, lbl_8056043C, lbl_80560440;
extern void *getSceneState(void);
extern s32 applyGlobalBrightness(s32);
extern void PSVECNormalize(f32 *, f32 *);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern void fillVertex(void *, s32, f32, f32, f32, f32, f32);
#pragma scheduling invalid_target
void drawTrackMapFrame(void *obj, f32 x, f32 y, f32 width, f32 height) {
    struct Frame {
        u8 prefix[0x78];
        f32 vectors[4];
        u32 matrix2[12];
        u32 matrix[12];
        f32 output[3];
        f32 normal[3];
        f32 axis[3];
        u8 gap0[0x0C];
        unsigned short indices[0x5A];
        u8 gap1[0xB4];
        u8 vertices[0x1F8];
        u8 tail[0x1A8];
    } __attribute__((aligned(16))) frame;
    struct {
        s32 *data;
        s32 resource;
        void *obj;
        void *global;
        s32 objKey;
    } s;
    s32 index;
    s32 offset;
    volatile u32 *destination;
    volatile u32 *destination2;
    volatile u32 *source;
    void *record;
    void *part;
    f32 angle;
    f32 result;
    f32 f21;
    f32 f25;
    u32 a, b;
    u32 l, k, j, i, h, g, f, e, d, c;
    f32 ratio;
    f32 v;
    void *desc;
    void *state;
    void *actor;
    f32 actorX;
    f32 actorY;
    s32 flag;
    s32 color;
    u32 *ring;
    f32 u, w, z, sx, sy, sz, px, py, pz;

    if (obj == 0) return;
    s.objKey = *(s32 *)((u8 *)obj + 0x44);
    s.resource = GetPlayerCarIndex(s.objKey);
    s.global = sTrackMarker;
    source = (u32 *)getPlayerDrawListSlot(s.objKey);
    destination = frame.matrix;
    b = source[6]; a = source[8]; destination[6] = b;
    c = source[0]; destination[8] = a;
    d = source[1]; e = source[2]; f = source[3]; g = source[4];
    h = source[5]; i = source[7]; j = source[9]; k = source[10]; l = source[11];
    angle = *(volatile f32 *)&destination[6];
    result = *(volatile f32 *)&destination[8];
    destination[0] = c; destination[1] = d; destination[2] = e; destination[3] = f;
    destination[4] = g; destination[5] = h; destination[7] = i; destination[9] = j;
    destination[10] = k; destination[11] = l;
    result = (f32)atan2Thunk(angle, result);
    *(f32 *)((u8 *)s.global + 0x10) = result;
    record = getCarRecord(s.resource);
    *(u32 *)((u8 *)s.global + 4) = *(u32 *)((u8 *)record + 0x1C);
    s.data = *(s32 **)((u8 *)obj + 0x10);
    s.obj = obj;
    memset((u8 *)s.data + 4, 0, 0x40);
    *(s32 *)((u8 *)s.data + 0x44) = getRealCarRecordCount();
    index = 0;
    offset = 0;
    goto recordCheck;
recordLoop:
    record = getCarRecord(index);
    part = (void *)findCarDefById(*(s32 *)((u8 *)record + 0xAC));
    *(u32 *)((u8 *)s.data + offset + 4) = *(u32 *)((u8 *)part + 0x50);
    part = *(void **)((u8 *)record + 8);
    if (part != 0) {
        angle = (f32)atan2Thunk(*(f32 *)((u8 *)part + 0x20), *(f32 *)((u8 *)part + 0x18));
        *(f32 *)((u8 *)s.data + offset + 8) = -angle;
    }
    index++;
    offset += 8;
recordCheck:
    if (index < *(s32 *)((u8 *)s.data + 0x44)) goto recordLoop;

    source = (u32 *)getPlayerDrawListSlot(s.objKey);
    destination2 = frame.matrix2;
    b = source[6]; a = source[8]; destination2[6] = b;
    c = source[0]; destination2[8] = a;
    d = source[1]; e = source[2]; f = source[3]; g = source[4];
    h = source[5]; i = source[7]; j = source[9]; k = source[10]; l = source[11];
    angle = *(volatile f32 *)&destination2[6];
    result = *(volatile f32 *)&destination2[8];
    destination2[0] = c; destination2[1] = d; destination2[2] = e; destination2[3] = f;
    destination2[4] = g; destination2[5] = h; destination2[7] = i; destination2[9] = j;
    destination2[10] = k; destination2[11] = l;
    result = (f32)atan2Thunk(angle, result);
    angle = -result;
    index = 0;
    offset = 0;
    goto subtractCheck;
subtractLoop:
    *(f32 *)((u8 *)s.data + offset + 8) -= angle;
    index++;
    offset += 8;
subtractCheck:
    if (index < *(s32 *)((u8 *)s.data + 0x44)) goto subtractLoop;
    *(s32 *)((u8 *)s.data + 0x48) = s.resource;
    record = getCarRecord(s.resource);
    desc = *(void **)((u8 *)record + 8);
    f21 = *(f32 *)((u8 *)desc + 0x2C8);
    f25 = lbl_80560424 / (*(f32 *)((u8 *)obj + 0x28) * lbl_80560420);
    record = getCarRecord(s.resource);
    part = *(void **)((u8 *)record + 8);
    ratio = ((*(f32 *)((u8 *)part + 0x4C) / lbl_8056043C) - *(f32 *)((u8 *)obj + 0x2C)) /
            (*(f32 *)((u8 *)obj + 0x30) - *(f32 *)((u8 *)obj + 0x2C));
    if (lbl_80560424 < ratio) f25 = ratio;
    else f25 = lbl_80560424;
    if (f25 > lbl_80560418) f25 = lbl_80560418;
    state = getSessionOwner();
    samplePathAtDistance(frame.vectors, state, f21);
    actor = getRegisteredObject(s.resource);
    state = getCameraByIndex(s.objKey);
    desc = *(void **)((u8 *)state + 0x140);
    v = *(f32 *)((u8 *)state + 0x70);
    ratio = *(f32 *)((u8 *)state + 0x78);
    flag = *(u8 *)((u8 *)desc + 0x260C);
    if (flag != 0) {
        v *= lbl_80560440;
        ratio *= lbl_80560440;
    }
    actorX = *(f32 *)((u8 *)actor + 0x60);
    actorY = *(f32 *)((u8 *)actor + 0x68);
    frame.output[0] = lbl_80560424;
    frame.output[1] = lbl_80560418;
    frame.output[2] = lbl_80560418;
    frame.normal[0] = v;
    frame.normal[1] = ratio;
    frame.normal[2] = lbl_80560418;
    frame.axis[0] = actorX;
    frame.axis[1] = actorY;
    frame.axis[2] = lbl_80560418;
    PSVECNormalize(frame.normal, frame.normal);
    PSVECCrossProduct(frame.normal, frame.axis, frame.output);
    state = getSceneState();
    if ((*(s32 *)((u8 *)state + 0x10) & 2) != 0) {
        frame.output[0] *= lbl_80560440;
        frame.output[1] *= lbl_80560440;
        frame.output[2] *= lbl_80560440;
        color = applyGlobalBrightness(-1);
    }
    ring = (u32 *)&lbl_803582C0;
    flag = 0;
    color = -1;
    offset = 0;
    for (index = 0; index < 21; index++) {
        a = *(u32 *)((u8 *)ring + offset);
        b = *(u32 *)((u8 *)ring + offset + 4);
        c = *(u32 *)((u8 *)ring + offset + 8);
        *(volatile u32 *)((u8 *)&frame + 0x6C) = a;
        *(volatile u32 *)((u8 *)&frame + 0x70) = b;
        *(volatile u32 *)((u8 *)&frame + 0x74) = c;
        u = *(volatile f32 *)((u8 *)&frame + 0x6C);
        w = *(volatile f32 *)((u8 *)&frame + 0x70);
        z = *(volatile f32 *)((u8 *)&frame + 0x74);
        sx = u * f25;
        sy = w * f25;
        sz = z * f25;
        *(f32 *)((u8 *)&frame + 0x60) = sx;
        *(f32 *)((u8 *)&frame + 0x64) = sy;
        *(f32 *)((u8 *)&frame + 0x68) = sz;
        transformBasis((f32 *)((u8 *)&frame + 0x60),
                       (f32 *)((u8 *)&frame + 0x60),
                       frame.output, frame.normal, frame.axis);
        px = *(f32 *)((u8 *)&frame + 0x60);
        py = *(f32 *)((u8 *)&frame + 0x64);
        pz = *(f32 *)((u8 *)&frame + 0x68);
        fillVertex((u8 *)&frame + 0x280 + flag, color,
                    x + px + *(f32 *)((u8 *)&frame + 0x10C),
                    y + py + *(f32 *)((u8 *)&frame + 0x110),
                    pz + *(f32 *)((u8 *)&frame + 0x114),
                    lbl_80560420 + lbl_80560420 *
                        (px + *(f32 *)((u8 *)&frame + 0x10C)) +
                        *(f32 *)((u8 *)record + 0x20) / *(f32 *)((u8 *)record + 0x1C),
                    lbl_80560424 - (lbl_80560420 + lbl_80560420 *
                        (py + *(f32 *)((u8 *)&frame + 0x110))) +
                        *(f32 *)((u8 *)record + 0x24) / *(f32 *)((u8 *)record + 0x1C));
        if (index < 20) {
            sx = u * f21;
            sy = w * f21;
            sz = z * f21;
            *(f32 *)((u8 *)&frame + 0x60) = sx;
            *(f32 *)((u8 *)&frame + 0x64) = sy;
            *(f32 *)((u8 *)&frame + 0x68) = sz;
            transformBasis((f32 *)((u8 *)&frame + 0x60),
                           (f32 *)((u8 *)&frame + 0x60),
                           frame.output, frame.normal, frame.axis);
            px = *(f32 *)((u8 *)&frame + 0x60);
            py = *(f32 *)((u8 *)&frame + 0x64);
            pz = *(f32 *)((u8 *)&frame + 0x68);
            fillVertex((u8 *)&frame + 0x280 + (index + 21) * 0x18, color & 0x00FFFFFF,
                        x + px + *(f32 *)((u8 *)&frame + 0x10C),
                        y + py + *(f32 *)((u8 *)&frame + 0x110),
                        pz + *(f32 *)((u8 *)&frame + 0x114),
                        lbl_80560420 + lbl_80560420 *
                            (px + *(f32 *)((u8 *)&frame + 0x10C)) +
                            *(f32 *)((u8 *)record + 0x20) / *(f32 *)((u8 *)record + 0x1C),
                        lbl_80560424 - (lbl_80560420 + lbl_80560420 *
                            (py + *(f32 *)((u8 *)&frame + 0x110))) +
                            *(f32 *)((u8 *)record + 0x24) / *(f32 *)((u8 *)record + 0x1C));
        }
        offset += 12;
        flag += 0x18;
    }
    index = 0; offset = 0;
    do {
        flag = (index + 1) % 20;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = 20; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)index; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)flag; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)index; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)flag; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)(index + 21); offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)flag; offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)(index + 21); offset += 2;
        *(unsigned short *)((u8 *)&frame + 0x118 + offset) = (unsigned short)(flag + 21); offset += 2;
    } while (++index < 20);
    if (*(s32 *)((u8 *)obj + 4) != -2)
        DrawList_ResetAndBeginMode2(*(s32 *)((u8 *)obj + 4));
    else
        DrawList_ResetAndBeginMode2(*(s32 *)obj);
    DrawList_SubmitTriangles((u8 *)&frame + 0x280, 0x29, (unsigned short *)((u8 *)&frame + 0x118), 0xB4);
    DrawList_RestoreNormalMode();
    record = getCarRecord(s.resource);
    index = 0;
    do {
        if (index == GetPlayerCarIndex(s.objKey)) break;
        record = getCarRecord(index);
        actor = getRegisteredObject(index);
        px = *(f32 *)((u8 *)actor + 0x60) - *(f32 *)((u8 *)s.global + 8);
        py = *(f32 *)((u8 *)actor + 0x64) - *(f32 *)((u8 *)s.global + 0xC);
        pz = *(f32 *)((u8 *)actor + 0x68) - *(f32 *)((u8 *)s.global + 0x10);
        *(f32 *)((u8 *)&frame + 0x54) = px;
        *(f32 *)((u8 *)&frame + 0x58) = py;
        *(f32 *)((u8 *)&frame + 0x5C) = pz;
        transformBasis((f32 *)((u8 *)&frame + 0x54),
                       (f32 *)((u8 *)&frame + 0x54),
                       frame.output, frame.normal, frame.axis);
        ratio = width * lbl_80560420 / f21;
        *(f32 *)((u8 *)&frame + 0x54) *= ratio;
        *(f32 *)((u8 *)&frame + 0x58) *= ratio;
        *(f32 *)((u8 *)&frame + 0x5C) *= ratio;
        result = PSVECDotProduct((u8 *)&frame + 0x54, (u8 *)&frame + 0x54);
        if (result < (width * lbl_80560420) * (width * lbl_80560420)) {
            color = index == *(s32 *)((u8 *)s.data + 0x48) ? 1 : 3;
            angle = (f32)getPictureWidth(*(void **)s.data, color);
            ratio = 1.0f - result / ((width * lbl_80560420) * (width * lbl_80560420));
            if (ratio >= lbl_80560440) {
                if (ratio > lbl_80560424) ratio = lbl_80560424;
                if (ratio > lbl_80560418)
                    v = lbl_80560444 * ratio * ratio * ratio + lbl_80560448 * ratio * ratio;
                else
                    v = lbl_80560444 * ratio * ratio * ratio - lbl_80560448 * ratio * ratio;
            }
            v *= lbl_8056044C;
            if (v < lbl_80560418) v -= lbl_80560420;
            else v += lbl_80560420;
            drawArtPictureRotated(*(void **)s.data, color, 0xFFFFFFFF,
                        x + *(f32 *)((u8 *)&frame + 0x54), y + *(f32 *)((u8 *)&frame + 0x58), 0.0f,
                        v * width * lbl_80560420, angle,
                        *(f32 *)((u8 *)record + 8));
        }
        index++;
    } while (index < getRealCarRecordCount());
    index = 0;
    offset = 0;
    while (index < 16) {
        record = (void *)((u8 *)lbl_803583C8 + offset);
        if (*(u8 *)((u8 *)record + 0x10) != 0) {
            px = *(f32 *)((u8 *)record + 8) - *(f32 *)((u8 *)&frame + 0x10C);
            py = *(f32 *)((u8 *)record + 0xC) - *(f32 *)((u8 *)&frame + 0x110);
            pz = lbl_80560418 - *(f32 *)((u8 *)&frame + 0x114);
            *(f32 *)((u8 *)&frame + 0x3C) = px;
            *(f32 *)((u8 *)&frame + 0x40) = py;
            *(f32 *)((u8 *)&frame + 0x44) = pz;
            transformBasis((f32 *)((u8 *)&frame + 0x3C),
                           (f32 *)((u8 *)&frame + 0x3C),
                           frame.output, frame.normal, frame.axis);
            ratio = width * lbl_80560420;
            result = PSVECDotProduct((u8 *)&frame + 0x3C, (u8 *)&frame + 0x3C);
            if (result > ratio * ratio) {
                PSVECNormalize((f32 *)((u8 *)&frame + 0x3C), (f32 *)((u8 *)&frame + 0x3C));
                *(f32 *)((u8 *)&frame + 0x3C) *= ratio;
                *(f32 *)((u8 *)&frame + 0x40) *= ratio;
                *(f32 *)((u8 *)&frame + 0x44) *= ratio;
                angle = (f32)getPictureWidth(record, 0);
                result = angle * lbl_80560420;
                drawPictureScaled(record, *(s32 *)((u8 *)record + 4), -1,
                            x + width * lbl_80560420 + *(f32 *)((u8 *)&frame + 0x3C) - result,
                            result + y - height * lbl_80560420 + *(f32 *)((u8 *)&frame + 0x40),
                            lbl_80560418, angle, angle);
            }
        }
        index++;
        offset += 0x14;
    }
    s.data = *(s32 **)((u8 *)obj + 0x10);
    color = s.resource == *(s32 *)((u8 *)s.data + 0x48) ? 1 : 3;
    angle = (f32)getPictureWidth(*(void **)s.data, color);
    result = angle * lbl_80560424;
    drawArtPictureRotated(*(void **)s.data, color, 0xFFFFFFFF,
                x + width * lbl_80560420, y - height * lbl_80560420,
                lbl_80560418, result, result,
                *(f32 *)((u8 *)s.data + s.resource * 8 + 8));
    actor = getRegisteredObject(GetPlayerCarIndex(s.objKey));
    px = *(f32 *)((u8 *)s.global + 8) - *(f32 *)((u8 *)&frame + 0x10C);
    py = *(f32 *)((u8 *)s.global + 0xC) - *(f32 *)((u8 *)&frame + 0x110);
    pz = lbl_80560418 - *(f32 *)((u8 *)&frame + 0x114);
    *(f32 *)((u8 *)&frame + 0x30) = px;
    *(f32 *)((u8 *)&frame + 0x34) = py;
    *(f32 *)((u8 *)&frame + 0x38) = pz;
    transformBasis((f32 *)((u8 *)&frame + 0x30),
                   (f32 *)((u8 *)&frame + 0x30),
                   frame.output, frame.normal, frame.axis);
    ratio = width * lbl_80560420 / f21;
    *(f32 *)((u8 *)&frame + 0x30) *= ratio;
    *(f32 *)((u8 *)&frame + 0x34) *= ratio;
    *(f32 *)((u8 *)&frame + 0x38) *= ratio;
    result = PSVECDotProduct((u8 *)&frame + 0x30, (u8 *)&frame + 0x30);
    if (result < (width * lbl_80560420) * (width * lbl_80560420)) {
        angle = (f32)getPictureWidth(*(void **)s.data, 0);
        ratio = 1.0f - PSVECDotProduct((u8 *)&frame + 0x30, (u8 *)&frame + 0x30) /
                ((width * lbl_80560420) * (width * lbl_80560420));
        if (ratio >= lbl_80560440) {
            if (ratio > lbl_80560424) ratio = lbl_80560424;
            if (ratio > lbl_80560418)
                v = lbl_80560444 * ratio * ratio * ratio + lbl_80560448 * ratio * ratio;
            else
                v = lbl_80560444 * ratio * ratio * ratio - lbl_80560448 * ratio * ratio;
        }
        v *= lbl_8056044C;
        if (v < lbl_80560418) v -= lbl_80560420;
        else v += lbl_80560420;
        color = ((s32)v << 24) | 0x00FFFFFF;
        drawArtPictureRotated(*(void **)s.data, 0, (u32)color,
                    x + *(f32 *)((u8 *)&frame + 0x30), y + *(f32 *)((u8 *)&frame + 0x34), lbl_80560418,
                    angle, angle, *(f32 *)((u8 *)actor + 0x68));
    }
}
#pragma scheduling on
/* One ring-challenge map-marker record (0x14 bytes; 16 entries in gMapMarkerRecords). */
struct MapMarkerRecord {
    int artId;             /* +0x00: map-art id (0 when free) */
    int type;              /* +0x04: marker type (-1 when free) */
    float mapX;            /* +0x08 */
    float mapY;            /* +0x0C */
    unsigned char active;  /* +0x10: slot in use */
};
#pragma processor gekko
/* Reserve a free slot in the 16-entry ring-challenge map-marker table, storing artId, type and map position; returns the index or -1 when full. */ int reserveMapMarkerSlot(const float *pos, int artId, int type) {
    /* Reserve a free slot in the 16-entry map-marker record table (gMapMarkerRecords),
     * store the marker's art id, type and map position, and return its index; -1 when full. */
    struct MapMarkerRecord *record = (struct MapMarkerRecord *)lbl_803583C8;
    int i;

    for (i = 0; i < 16; i++) {
        int found;
        if (!record->active) {
            record->artId = artId;
            record->type = type;
            record->mapX = pos[0];
            record->mapY = pos[1];
            record->active = 1;
            found = 1;
        } else {
            found = 0;
        }
        if (found) {
            return i;
        }
        record++;
    }
    return -1;
}
#define gMapMarkerRecords lbl_803583C8 /* the 16-entry array of 0x14-byte ring-challenge map markers */
/* Release a map-marker record: clear its active flag (+0x10) and reset its id fields (+0, +4) to the free state. */
/* Release a map-marker slot: clear its active flag (+0x10) and reset its ids to the free state (0, -1). */ void releaseMapMarkerSlot(int index) {
    *(gMapMarkerRecords + index * 0x14 + 0x10) = 0;
    *(int *)&gMapMarkerRecords[index * 0x14] = 0;
    *(int *)&gMapMarkerRecords[index * 0x14 + 4] = -1;
}

extern void constructPathFollower(void *);
extern int setPathFollowerResource(void *, int);
extern void destroySubobject(void *, int);
extern void beginDrawListPass(int);
extern void updateDrawListActiveFlag(int, int, float, float, float, float, float);
extern void DrawList_endMeshPass(void);
extern double mslSqrt(double);
extern float lbl_80560418, lbl_80560420, lbl_80560424, lbl_80560440;
#pragma processor 750
#pragma use_lmw_stmw off
#pragma push
/* Draw one registered track marker path: build a path follower over the resource
 * `markerId` (ids come from drawTrackMarkers' scene-callback walk), then walk its
 * control-point ring emitting a ribbon of width `markerWidth` -- every 4th node
 * pair is offset perpendicular by +/- markerWidth * lbl_80560420 and pushed as two
 * updateDrawListActiveFlag vertices with a wrapping texture ratio. */
void drawTrackMarkerPath(int markerId, float markerWidth) {
    unsigned char sp20[0x38];
    int n, result, i;
    float y, x, t, step, texscale2, angle, ratio, inv, ratio2;
    float d2, d3;
    float p[2];
    float a[4];
    void *shape;
    void *node;
    void *head;
    constructPathFollower(sp20);
    if (setPathFollowerResource(sp20, markerId) == 0) {
        destroySubobject(sp20, -1);
        return;
    }
    shape = *(void **)(sp20 + 0x2c);
    step = *(float *)((char *)shape + 8);
    ratio2 = step / markerWidth;
    n = (int)ratio2;
    if (ratio2 - n > lbl_80560420) n++;
    texscale2 = (float)n / step;
    head = *(void **)((char *)shape + 0x1c);
    node = *(void **)((char *)head + 0x14);
    n = 1;
    while (node != head) {
        node = *(void **)((char *)node + 0x14);
        n++;
    }
    if ((n % 4) > 0) n += 4 - (n % 4);
    beginDrawListPass((n / 4) * 2 + 2);
    n++;
    angle = lbl_80560440;
    t = lbl_80560418;
    result = 0;
    x = lbl_80560424;
    y = lbl_80560420;
    for (i = 0; i < n; i++, head = *(void **)((char *)head + 0x14)) {
        if ((i % 4) == 0) {
            float *s = (float *)head;
            float *e = *(float **)((char *)head + 0x14);
            float s2 = s[2];
            float e2 = e[2];
            float e3 = e[3];
            d2 = e2 - s2;
            d3 = e3 - s[3];
            a[0] = s2 + t * d2;
            a[1] = s[3] + t * d3;
            a[2] = s[0] + t * (e[0] - s[0]);
            a[3] = s[1] + t * (e[1] - s[1]);
            ratio2 = a[0] * a[0] + a[1] * a[1];
            inv = x / (float)mslSqrt(ratio2);
            ratio2 = a[0] * inv;
            a[0] = a[1] * inv;
            a[1] = -ratio2;
            if (s[7] < angle)
                ratio = texscale2 * (s[7] + step);
            else ratio = s[7] * texscale2;
            angle = s[7];
            p[0] = a[2] + a[0] * (-markerWidth * y);
            p[1] = a[3] + a[1] * (-markerWidth * y);
            updateDrawListActiveFlag(-1, result, p[0], lbl_80560418, p[1], lbl_80560418, ratio);
            p[0] = a[2] + a[0] * (markerWidth * y);
            p[1] = a[3] + a[1] * (markerWidth * y);
            updateDrawListActiveFlag(-1, result, p[0], lbl_80560418, p[1], lbl_80560424, ratio);
            result = 1;
        }
    }
    DrawList_endMeshPass();
    destroySubobject(sp20, -1);
}
#pragma pop
#pragma push
#pragma cplusplus on
#pragma dont_inline on
/* Draw every registered track marker: walk the scene callback's marker list with invoke(i) until it returns 0, drawing each path with drawTrackMarkerPath(id, markerWidth). */ extern "C" int drawTrackMarkers(float markerWidth) {
    class Callback {
    public:
        virtual void f0();
        virtual int invoke(int);
    };
    int i = 0;
    int result;
    while ((result = ((Callback *)getSceneCallbackSingleton())->invoke(i)) != 0) {
        drawTrackMarkerPath(result, markerWidth);
        i++;
    }
    return result;
}
#pragma cplusplus reset
#pragma pop

/* Tail-call thunk setting the GX alpha-update enable bit via gxSetAlphaUpdateEnable. */ void enableAlphaUpdate(int enable) {
    /* Tail-call thunk: forwards the alpha-update enable flag to the render-state setter. */
    gxSetAlphaUpdateEnable(enable);
}
extern char lbl_802FD618[];
extern char s_mapsf_art[];
extern char s_mapgems_art[];
extern char s_width_key[8];
extern char s_origin_key[8];
extern char s_min_wid_key[8];
extern char s_max_wid_key[8];
extern float s_speed_min_default;
extern float s_speed_max_default;
extern float s_min_wid_div;
extern float s_max_wid_div;
extern float s_line_wid_default;
extern void* operatorNew(int, void*);
extern void* ArtSetGet(void*);
extern void findDecalTrackCrossing(void*, float*);
extern int isResourceRegistered(void*);
extern void* getValueFile(void*);
extern void releaseValueFile(void*);
extern int createRenderTargetTexture(int, int, int, int);
extern void* RegisterTextureByName(void*, int);
extern void DrawList_beginFrame(void);
extern void DrawList_shutdown(void);

extern void Texture_BindRenderTarget(int);
extern void selectViewTexture(int, int);
extern double __ieee754_tan(float);
extern void DrawList_saveProjection(float *, float, float, float, float);
extern void DrawList_saveViewport(int *, int, int, int, int);
extern void enableFadeWithColor(int);
extern int setViewRangeEnabled(int);
extern void DrawList_loadMatrix(float *, float, float);
extern void DrawList_ResetAndBeginMode2(int);
extern int drawTrackMarkers(float);
extern void DrawList_RestoreNormalMode(void);
extern void DrawList_restoreViewport(int *, int);
extern void DrawList_restoreProjection(float *, int);
extern float lbl_80560418, lbl_80560420, lbl_80560424, lbl_80560440, lbl_80560458;
#pragma scheduling invalid_target
/* Bakes a TrackMarker into its render-target texture: bind the target, set up a
 * square viewport and projection from the marker's parameters, then draw the
 * marker's shape twice with its two registered textures in a saved GX state. */
void bakeTrackMarkerTexture(void *obj) {
    #define MARKER_ZERO     lbl_80560418   /* 0.0f */
    #define MARKER_HALF     lbl_80560420   /* 0.5f */
    #define MARKER_ONE      lbl_80560424   /* 1.0f */
    #define MARKER_NEG_ONE  lbl_80560440   /* -1.0f */
    #define MARKER_FOV      lbl_80560458   /* marker field of view (radians) */

    struct {
        int viewport[2];
        unsigned char pad[8];
        float projParams[4];
        float modelMtx[12];
    } frame;
    double angleRad;
    float aspectRatio;
    float tanHalf;
    int savedState;
    Texture_BindRenderTarget(*(int *)((char *)obj + 4));
    selectViewTexture(*(int *)((char *)obj + 4), 0);
    angleRad = MARKER_FOV;
    tanHalf = (float)__ieee754_tan((float)angleRad * MARKER_HALF);
    aspectRatio = (MARKER_HALF * *(float *)((char *)obj + 0x28)) / tanHalf;
    DrawList_saveProjection(frame.projParams, aspectRatio - MARKER_ONE, MARKER_ONE + aspectRatio, (float)angleRad, tanHalf);
    tanHalf = *(float *)((char *)obj + 0x1C);
    DrawList_saveViewport(frame.viewport, 0, 0, (int)tanHalf, (int)tanHalf);
    enableFadeWithColor(0xFFFFFF);
    savedState = setViewRangeEnabled(0);
    frame.modelMtx[9] = MARKER_ZERO; frame.modelMtx[10] = aspectRatio; frame.modelMtx[11] = MARKER_ZERO;
    frame.modelMtx[0] = MARKER_ONE; frame.modelMtx[1] = MARKER_ZERO; frame.modelMtx[2] = MARKER_ZERO;
    frame.modelMtx[3] = MARKER_ZERO; frame.modelMtx[4] = MARKER_ZERO; frame.modelMtx[5] = MARKER_ONE;
    frame.modelMtx[6] = MARKER_ZERO; frame.modelMtx[7] = MARKER_NEG_ONE; frame.modelMtx[8] = MARKER_ZERO;
    DrawList_loadMatrix(frame.modelMtx, MARKER_ONE, MARKER_ZERO);
    DrawList_ResetAndBeginMode2(*(int *)((char *)obj + 0xC));
    drawTrackMarkers(*(float *)((char *)obj + 0x3C)); DrawList_RestoreNormalMode();
    ((void (*)(int))enableAlphaUpdate)(0);
    DrawList_ResetAndBeginMode2(*(int *)((char *)obj + 8));
    drawTrackMarkers(*(float *)((char *)obj + 0x3C)); DrawList_RestoreNormalMode();
    ((void (*)(int))enableAlphaUpdate)(1);
    setViewRangeEnabled(savedState); selectViewTexture(-2, 0);
    DrawList_restoreViewport(frame.viewport, -1); DrawList_restoreProjection(frame.projParams, -1);

    #undef MARKER_ZERO
    #undef MARKER_HALF
    #undef MARKER_ONE
    #undef MARKER_NEG_ONE
    #undef MARKER_FOV
}
#pragma scheduling on

#pragma small_data on
extern float lbl_80560418;
extern float lbl_8056041C;
extern void *getSceneCallbackSingleton(void);
extern double cos(double);
extern double sin(double);
