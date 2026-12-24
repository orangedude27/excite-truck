// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

/* --- Named overlay quads -------------------------------------------
 * A list of 0xB4-byte textured quads hangs off lbl_8055F014: createOverlayQuad
 * creates one from a texture name, findOverlayQuadByName finds it by name,
 * addBackgroundQuad/removeBackgroundQuad add and remove list nodes, and drawOverlayQuad draws
 * one.  gCurrentQuad holds the "current" settings a quad is copied in and
 * out of (setCurrentOverlayQuad / copyCurrentOverlayQuad).
 */

/* Affine transform in the row-vector convention: three basis rows followed by
 * a translation row, so a point moves as out = in * basis + translation.
 * mat33Mul multiplies two basis parts and transformPoint transforms a
 * translation row by a whole transform. */
typedef struct QuadMtx {
    f32 m[4][3];
} QuadMtx;

typedef struct { f32 x, y, z; } Vec3;
typedef Vec3 Vec3_8022FF10;

typedef struct OverlayQuad {
    QuadMtx mtx;      /* 0x00: transform, composed with the current one on draw */
    s32 texIndex;     /* 0x30: texture table entry (RegisterTextureByName), -1 if unknown */
    u32 color;        /* 0x34: RGBA color; initOverlayQuad starts it at white */
    s32 colorIndex;   /* 0x38: palette entry applyGlobalBrightness turns into a color */
    char name[0x40];  /* 0x3C: texture name, compared case-insensitively */
    f32 z;            /* 0x7C: depth the corners are drawn at */
    s32 texScale;     /* 0x80: S/T of the far corner; the near one is (0, 0) */
    s32 width;        /* 0x84: corners span -width..width (0x2D0 = 720 on NTSC) */
    s32 height;       /* 0x88: corners span -height..height (0x1E0 = 480) */
    /* 0x8C..0xB0: scroll/drift state, walked every frame by updateOverlayQuadWander and
     * applied by applyOverlayQuadScrollDrift; the defaults come from .sdata2 in createOverlayQuad. */
    f32 scrollOffset; /* 0x8C: random-walk offset, kept inside +-scrollLimit;
                       * applyOverlayQuadScrollDrift turns the quad about Z by scrollOffset * dt */
    f32 unused90;     /* 0x90: only ever copied from and to the current quad */
    f32 driftVelX;    /* 0x94: drift velocity x, kept inside +-driftLimit */
    f32 driftVelY;    /* 0x98: drift velocity y, kept inside +-driftLimit */
    u8 scrollOn;      /* 0x9C: scroll this quad (createOverlayQuad's arg1) */
    u8 driftOn;       /* 0x9D: drift this quad (createOverlayQuad's arg2) */
    f32 driftRange;   /* 0xA0: how far the quad may move before its drift is
                       * pushed back (0x805635E8 = 30.0f) */
    f32 scrollStep;   /* 0xA4: biggest scroll step one frame takes (0.0015f) */
    f32 scrollLimit;  /* 0xA8: scroll clamp (0x805635F8 = 0.035f) */
    f32 driftStep;    /* 0xAC: biggest drift step one frame takes (0.18f) */
    f32 driftLimit;   /* 0xB0: drift clamp (0x805635F0 = 4.5f) */
} OverlayQuad;

/* One node of the background-quad list whose head is lbl_8055F014; the allocator
 * tag lbl_803403CC names these "gBack tracker".  addBackgroundQuad links a node in at
 * the end, removeBackgroundQuad unlinks one by payload and frees it. */
typedef struct QuadNode {
    void *payload;         /* 0x00: the OverlayQuad this node tracks */
    s32 refCount;          /* 0x04: 1 while the node is on the list */
    struct QuadNode *next; /* 0x08: next node, 0 at the end of the list */
} QuadNode;

/* The 24-byte GX FIFO vertex drawFifoTriangles pushes: position, RGBA8 color and one
 * S/T pair.  The game copies these word by word - x and y travel as a single
 * double, z as a raw word - so the fields are declared the way they travel. */
typedef struct QuadVtx {
    f64 xy;           /* 0x00: f32 x, then f32 y */
    u32 z;            /* 0x08: f32 z, copied as a word */
    u32 color;        /* 0x0C: RGBA8 */
    f32 s, t;         /* 0x10, 0x14: texture coordinates */
} QuadVtx;

#define QUAD_INDEXES lbl_802F9FB0 /* {0, 1, 3, 0, 3, 2}: the quad's two triangles */
#define FLOAT_ZERO lbl_805635FC   /* 0.0f, this unit's float zero in .sdata2 */
#define RAND_SCALE lbl_80563608   /* 1.0e7f: fixed-point scale of the random
                                    * steps updateOverlayQuadWander adds to a quad */
#define gBackQuadList lbl_8055F014 /* head of the OverlayQuad list (QuadNode) */
#define gBackLeakMsg lbl_80340394  /* "gBack: Some backgrounds still set, deallocating now:" */
#define gBackNotFoundMsg lbl_80340408 /* "Asked to forget background %s that I don't remeber." */


extern char lbl_80340394[];
extern char lbl_803403CC[];
extern char lbl_80340408[];
int countBackgroundQuads(void);
void releaseBackgroundQuad(void *);
void Abend_Log(void *);
extern void *lbl_8055F014;
extern float lbl_805635FC;
extern float lbl_8056360C;
void updateOverlayQuadWander();
float getFrameDeltaTime(void);
void mat33SetRotationY(void *, float);
void mat33SetRotationX(void *, float);
void mat33Mul(void *, void *, void *);
void mat33SetRotationZ(void *, float);
char *stricmp(const char *, const char *);
void Abend_Panic();
extern char gBackDoubleStartMsg[];
extern char gCurrentQuad[];
extern char emptyNameString;
#pragma scheduling invalid_target
/* gBack init: warn if started twice, then reset the current quad's name to empty. */
/* gBack init: panic if the quad list is non-empty (started twice), then reset the current quad's texture name to empty. */ void initBackgroundQuad(void) {
    if (gBackQuadList != 0) {
        ((void (*)(const char *, ...))Abend_Panic)(gBackDoubleStartMsg);
    }
    strcpy(gCurrentQuad + 0x3c, &emptyNameString);
}
/* Background-quad (gBack) shutdown cleanup: if the list still holds quads when
 * the overlay system is torn down, report the leak and deallocate them -
 * releaseBackgroundQuad copies the quad in as the current one, releases its texture,
 * unlinks its node and frees the quad.  The list head is read once before the
 * loop and the loop's test variable is cleared in the body, so only the first
 * node is deallocated and the head is left on the node after it.
 * (Proposed name: DeallocateRemainingBackgrounds) */
/* Shutdown check: if the background-quad list still holds nodes, log the leak and free the first one (a quirk of the original loop). */ void deallocateRemainingBackgrounds(void) {
    QuadNode *remaining;
    QuadNode *node;
    if (countBackgroundQuads() != 0) {
        ((void (*)(const char *, ...))Abend_Log)(gBackLeakMsg);
        remaining = gBackQuadList;
        node = remaining;
        while (remaining != 0) {
            releaseBackgroundQuad(node->payload);
            node = node->next;
            remaining = 0;
            gBackQuadList = node;
        }
    }
}

#pragma scheduling on

/* Find and return the overlay-quad list node whose quad's texture name matches
   the given name (case-insensitive), or NULL if none is found.
   (Proposed name: FindOverlayQuadByName) */
/* Find the overlay-quad list node whose quad texture name matches (case-insensitive), or NULL if none. */ void *findOverlayQuadByName(char *name) {
    void *node = lbl_8055F014;
    while (node != 0) {
        if (stricmp((char *)*(void **)node + 0x3c, name) == 0) return node;
        node = *(void **)((char *)node + 8);
    }
    return 0;
}

extern char lbl_80340394[];
extern char lbl_803403CC[];
extern char lbl_80340408[];
int countBackgroundQuads(void);
void releaseBackgroundQuad(void *);
void Abend_Log(void *);

void *operatorNew(int, const char *);
void fn_80128668(void *);
int getCurrentUIContext(void);
void transformPoint(void *, void *, int);
/* Append one background overlay quad to the tracker list gBackQuadList: allocate
 * a 0xC-byte "gBack tracker" node (lbl_803403CC), link it at the end of the list
 * and initialize it as {payload = quad, refCount = 1, next = 0}.  A NULL quad is
 * ignored; createOverlayQuad calls this for every new quad and removeBackgroundQuad
 * unlinks the node again when the quad goes away. */
void addBackgroundQuad(OverlayQuad *quad) {
    QuadNode *node;
    if (quad == 0) return;
    node = gBackQuadList;
    if (node == 0) {
        node = operatorNew(0xc, lbl_803403CC);
        gBackQuadList = node;
        *(void **)node = quad;
        *(int *)((char *)gBackQuadList + 4) = 1;
        *(void **)((char *)gBackQuadList + 8) = 0;
    } else {
        while (node->next != 0) node = node->next;
        node->next = operatorNew(0xc, lbl_803403CC);
        node = node->next;
        node->payload = quad;
        node->refCount = 1;
        node->next = 0;
    }
}

/* Copies an overlay quad into the current-quad buffer (gCurrentQuad) that createOverlayQuad clones and getCurrentOverlayQuad reads back; the texture index is reset to -1 because the caller is releasing the quad. */ void setCurrentOverlayQuad(quad)
void *quad;
{
    /* Copies a 0xB4-byte configuration/state record from arg0 into the global buffer at gCurrentQuad, including fixed fields, a string at +0x3C, and trailing float/byte values. */
    struct Pair { unsigned int a; unsigned int b; };
    struct Pair *srcPairs = (struct Pair *)quad;
    struct Pair *dstPairs = (struct Pair *)gCurrentQuad;
    unsigned int *srcWords = (unsigned int *)quad;
    float field;
    unsigned char flagByte;

    dstPairs[0] = srcPairs[0];
    dstPairs[1] = srcPairs[1];
    dstPairs[2] = srcPairs[2];
    dstPairs[3] = srcPairs[3];
    dstPairs[4].a = srcWords[8];
    *(struct Pair *)((char *)dstPairs + 0x24) = *(struct Pair *)((char *)srcPairs + 0x24);
    dstPairs[5].b = srcWords[11];
    dstPairs[6].a = (unsigned int)-1;
    dstPairs[6].b = srcWords[13];
    dstPairs[7].a = srcWords[14];
    strcpy((char *)gCurrentQuad + 0x3c, (char *)quad + 0x3c);
    field = *(float *)((char *)quad + 0x7c);
    *(float *)((char *)gCurrentQuad + 0x7c) = field;
    *(unsigned int *)((char *)gCurrentQuad + 0x80) = *(unsigned int *)((char *)quad + 0x80);
    *(unsigned int *)((char *)gCurrentQuad + 0x84) = *(unsigned int *)((char *)quad + 0x84);
    *(unsigned int *)((char *)gCurrentQuad + 0x88) = *(unsigned int *)((char *)quad + 0x88);
    field = *(float *)((char *)quad + 0x8c);
    *(float *)((char *)gCurrentQuad + 0x8c) = field;
    field = *(float *)((char *)quad + 0x90);
    *(float *)((char *)gCurrentQuad + 0x90) = field;
    field = *(float *)((char *)quad + 0x94);
    *(float *)((char *)gCurrentQuad + 0x94) = field;
    field = *(float *)((char *)quad + 0x98);
    *(float *)((char *)gCurrentQuad + 0x98) = field;
    flagByte = *((unsigned char *)quad + 0x9c);
    *((unsigned char *)gCurrentQuad + 0x9c) = flagByte;
    flagByte = *((unsigned char *)quad + 0x9d);
    *((unsigned char *)gCurrentQuad + 0x9d) = flagByte;
    field = *(float *)((char *)quad + 0xa0);
    *(float *)((char *)gCurrentQuad + 0xa0) = field;
    field = *(float *)((char *)quad + 0xa4);
    *(float *)((char *)gCurrentQuad + 0xa4) = field;
    field = *(float *)((char *)quad + 0xa8);
    *(float *)((char *)gCurrentQuad + 0xa8) = field;
    field = *(float *)((char *)quad + 0xac);
    *(float *)((char *)gCurrentQuad + 0xac) = field;
    field = *(float *)((char *)quad + 0xb0);
    *(float *)((char *)gCurrentQuad + 0xb0) = field;
}

/*
 * Copies a configuration/state record from the global gCurrentQuad buffer into dst.
 * Mirrors setCurrentOverlayQuad's field layout but reads from the global buffer (omits string copy and 0x30 write).
 */
/* Reads the current overlay quad (gCurrentQuad) back out into dst - transform, color and layout fields, but not the texture index or name. */ void copyCurrentOverlayQuad(void *dst) {
    struct Pair { unsigned int a; unsigned int b; };
    unsigned int *srcWords = (unsigned int *)gCurrentQuad;
    struct Pair *dstPairs = (struct Pair *)dst;
    struct Pair *srcPairs = (struct Pair *)srcWords;
    float field;
    unsigned char flagByte;

    dstPairs[0] = srcPairs[0];
    dstPairs[1] = srcPairs[1];
    dstPairs[2] = srcPairs[2];
    dstPairs[3] = srcPairs[3];
    *(unsigned int *)((char *)dst + 0x20) = srcWords[8];
    *(struct Pair *)((char *)dst + 0x24) = *(struct Pair *)((char *)srcWords + 0x24);
    *(unsigned int *)((char *)dst + 0x2C) = srcWords[11];
    *(unsigned int *)((char *)dst + 0x34) = srcWords[13];
    *(unsigned int *)((char *)dst + 0x38) = srcWords[14];
    field = *(float *)((char *)srcWords + 0x7C);
    *(float *)((char *)dst + 0x7C) = field;
    *(unsigned int *)((char *)dst + 0x80) = *(unsigned int *)((char *)srcWords + 0x80);
    *(unsigned int *)((char *)dst + 0x84) = *(unsigned int *)((char *)srcWords + 0x84);
    *(unsigned int *)((char *)dst + 0x88) = *(unsigned int *)((char *)srcWords + 0x88);
    field = *(float *)((char *)srcWords + 0x8C);
    *(float *)((char *)dst + 0x8C) = field;
    field = *(float *)((char *)srcWords + 0x90);
    *(float *)((char *)dst + 0x90) = field;
    field = *(float *)((char *)srcWords + 0x94);
    *(float *)((char *)dst + 0x94) = field;
    field = *(float *)((char *)srcWords + 0x98);
    *(float *)((char *)dst + 0x98) = field;
    flagByte = *((unsigned char *)srcWords + 0x9C);
    *((unsigned char *)dst + 0x9C) = flagByte;
    flagByte = *((unsigned char *)srcWords + 0x9D);
    *((unsigned char *)dst + 0x9D) = flagByte;
    field = *(float *)((char *)srcWords + 0xA0);
    *(float *)((char *)dst + 0xA0) = field;
    field = *(float *)((char *)srcWords + 0xA4);
    *(float *)((char *)dst + 0xA4) = field;
    field = *(float *)((char *)srcWords + 0xA8);
    *(float *)((char *)dst + 0xA8) = field;
    field = *(float *)((char *)srcWords + 0xAC);
    *(float *)((char *)dst + 0xAC) = field;
    field = *(float *)((char *)srcWords + 0xB0);
    *(float *)((char *)dst + 0xB0) = field;
}

extern char lbl_803403DC[]; /* "gBack: Texture %s not found for background." */
extern char lbl_8055B98C;
extern float lbl_805635E8, lbl_805635EC, lbl_805635F0, lbl_805635F4, lbl_805635F8; /* 30, 0.18, 4.5, 0.0015, 0.035: default overlay layout */
extern int isResourceRegistered(void *);
extern int RegisterTextureByName(void *, int);
void initOverlayQuad(void *);
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma use_lmw_stmw off
#pragma dont_inline findOverlayQuadByName
/* Create a named 0xB4-byte background-overlay quad: resolve the texture, record the
 * name, then either fill in a fresh 720x480 quad with the default layout or copy the
 * shared default record when the name matches it; finally register it in the gBack
 * tracker list. */
void *createOverlayQuad(char *textureName, unsigned char scrollOn, unsigned char driftOn, int texScale, float z) {
    void *quad;
    int width, height;
    float scrollLimit, scrollStep, driftLimit, driftStep, driftRange;

    if (textureName == 0) return 0;
    ((void *(*)(void))findOverlayQuadByName)();
    quad = operatorNew(0xb4, &lbl_8055B98C);
    if (isResourceRegistered(textureName) != 0) {
        *(int *)((char *)quad + 0x30) = RegisterTextureByName(textureName, 0);
        *(int *)((char *)quad + 0x80) = texScale;
    } else {
        *(int *)((char *)quad + 0x30) = -1;
        ((void (*)(const char *, ...))Abend_Log)(lbl_803403DC, textureName);
        *(int *)((char *)quad + 0x80) = 0;
    }
    strcpy((char *)quad + 0x3c, textureName);
    if (strcmp(textureName, gCurrentQuad + 0x3c) != 0) {
        initOverlayQuad(quad);
        *((unsigned char *)quad + 0x9d) = driftOn;
        width = 0x2d0;
        driftRange = 30.0f;
        height = 0x1e0;
        *((unsigned char *)quad + 0x9c) = scrollOn;
        driftStep = lbl_805635EC;
        *(float *)((char *)quad + 0xa0) = driftRange;
        driftLimit = lbl_805635F0;
        *(float *)((char *)quad + 0x7c) = z;
        scrollStep = lbl_805635F4;
        *(float *)((char *)quad + 0xac) = driftStep;
        scrollLimit = lbl_805635F8;
        *(float *)((char *)quad + 0xb0) = driftLimit;
        *(float *)((char *)quad + 0xa4) = scrollStep;
        *(float *)((char *)quad + 0xa8) = scrollLimit;
        *(int *)((char *)quad + 0x84) = width;
        *(int *)((char *)quad + 0x88) = height;
    } else {
        copyCurrentOverlayQuad(quad);
    }
    addBackgroundQuad(quad);
    return quad;
}
#pragma use_lmw_stmw reset
#pragma scheduling on
#pragma pop
/* Forget one background overlay quad: unlink its "gBack tracker" node from the
 * global list (gBackQuadList), panicking with the quad's name if it was never
 * tracked, then clear the node and free it. */
void removeBackgroundQuad(OverlayQuad *quad) {
    QuadNode *prev = 0;
    QuadNode *node = (QuadNode *)gBackQuadList;
    while (node->payload != quad) {
        if (node == 0) ((void (*)(const char *, ...))Abend_Panic)(gBackNotFoundMsg, quad->name);
        prev = node;
        node = node->next;
    }
    if (prev == 0) gBackQuadList = node->next;
    else prev->next = node->next;
    node->refCount = 0;
    node->next = 0;
    node->payload = 0;
    fn_80128668(node);
}

void releaseBackgroundQuad(void *quad) {
    /* Release one background overlay quad: copy it into the current-quad buffer
     * (setCurrentOverlayQuad's K&R definition gives it no prototype, so it still
     * receives the quad in r3), release the quad's texture, unlink its tracker
     * node from the background list and free the quad. */
    setCurrentOverlayQuad();
    releaseTextureRef(((OverlayQuad *)quad)->texIndex);
    removeBackgroundQuad(quad);
    fn_80128668(quad);
}

/* Copy/configure the transform/related block at +0x24 from src to dst using the
 * current context from getCurrentUIContext, then run the follow-up step mat33Mul. */
/* Compose a quad's local transform with the current UI context's: transform the translation row (+0x24) and multiply the basis parts (mat33Mul) into dst. */ void composeQuadTransform(void *dst, void *src) {
    int context = getCurrentUIContext();
    transformPoint((char *)dst + 0x24, (char *)src + 0x24, context);
    mat33Mul(dst, src, (void *)context);
}

#pragma push
#pragma processor 750
#pragma dont_inline on
/* Draws one overlay quad.  Builds its four corners at the quad's z, half-width
 * and half-height, all with the color applyGlobalBrightness reads from the quad's palette
 * entry and texture coordinates running from (0, 0) to (texScale, texScale),
 * points the texture matrix at the quad's transform composed with the current
 * one, then pushes the quad as two triangles through the GX FIFO. */
/* Draw one overlay quad: build its four textured, colored corners at the given depth and size, compose its transform with the current one, and push it to the GX FIFO as two triangles. */ void drawOverlayQuad(OverlayQuad *quad) {
    extern void packVertexXYZColorST(QuadVtx *, int, f32, f32, f32, f32, f32);
    extern int applyGlobalBrightness(int);
    extern void composeQuadTransform(void *, void *);
    extern void DrawList_beginMode2Draw(int, QuadMtx *);
    extern void DrawList_SubmitTriangles(QuadVtx *, int, u16 *, int);
    extern void DrawList_RestoreNormalMode(void);
    extern unsigned short lbl_802F9FB0[6];
    QuadVtx __declspec(align(16)) vtx[4];
    QuadMtx world, local;
    QuadVtx v0, v1, v2, v3;
    u16 idx[6];
    f32 texScale, z, x, y;
    int color;

    texScale = quad->texScale;
    z = quad->z;
    color = applyGlobalBrightness(quad->colorIndex);
    x = quad->width;
    y = quad->height;

    packVertexXYZColorST(&v0, color, -x, y, z, FLOAT_ZERO, FLOAT_ZERO);
    vtx[0].xy = v0.xy;
    vtx[0].z = v0.z;
    vtx[0].color = v0.color;
    vtx[0].s = v0.s;
    vtx[0].t = v0.t;
    packVertexXYZColorST(&v1, color, x, y, z, texScale, FLOAT_ZERO);
    vtx[1].xy = v1.xy;
    vtx[1].z = v1.z;
    vtx[1].color = v1.color;
    vtx[1].s = v1.s;
    vtx[1].t = v1.t;
    packVertexXYZColorST(&v2, color, -x, -y, z, FLOAT_ZERO, texScale);
    vtx[2].xy = v2.xy;
    vtx[2].z = v2.z;
    vtx[2].color = v2.color;
    vtx[2].s = v2.s;
    vtx[2].t = v2.t;
    packVertexXYZColorST(&v3, color, x, -y, z, texScale, texScale);
    vtx[3].xy = v3.xy;
    vtx[3].z = v3.z;
    vtx[3].color = v3.color;
    vtx[3].s = v3.s;
    vtx[3].t = v3.t;
    { QuadMtx *src = &local; QuadMtx *dst = &world;
    { u16 *p = QUAD_INDEXES - 1;
      idx[0] = *++p; idx[1] = *++p; idx[2] = *++p;
      idx[3] = *++p; idx[4] = *++p; idx[5] = *++p; }
    local = quad->mtx;
    composeQuadTransform(dst, src); }
    DrawList_beginMode2Draw(quad->texIndex, &world);
    DrawList_SubmitTriangles(vtx, 4, idx, 6);
    DrawList_RestoreNormalMode();
}
#pragma pop
extern float lbl_80563608;
int randomIntInRange(int, int, int);
#pragma push
#pragma processor 750
/* One frame of a quad's scroll/drift wander, run by updateOverlayQuadFrame right before
 * the values are applied.  randomIntInRange(2, min, max) draws a random int from
 * min..max-1 out of random source 2, so dividing it by the 1.0e7f RAND_SCALE
 * gives a float step inside +-(the field it was scaled from).
 * With scrollOn, the scroll offset takes a random step of +-scrollStep and is
 * clamped to +-scrollLimit.  With driftOn, each drift velocity is first pushed
 * back by one driftStep once the quad's translation has left +-driftRange,
 * then takes a random step of +-driftStep and is clamped to +-driftLimit. */
/* Advance an overlay quad's random-walk scroll offset and drift velocities one frame, clamping each inside its configured limit. */ void updateOverlayQuadWander(OverlayQuad *quad) {
    float scale, value;
    int randRange;

    if (quad->scrollOn != 0) {
        scale = RAND_SCALE;
        randRange = (int)(quad->scrollStep * scale);
        value = quad->scrollOffset + (float)randomIntInRange(2, -randRange, randRange + 1) / scale;
        quad->scrollOffset = value;
        if (value > quad->scrollLimit) {
            quad->scrollOffset = quad->scrollLimit;
        } else if (value < -quad->scrollLimit) {
            quad->scrollOffset = -quad->scrollLimit;
        }
    }
    if (quad->driftOn != 0) {
        if (quad->mtx.m[3][0] > quad->driftRange) {
            quad->driftVelX = quad->driftVelX - quad->driftStep;
        } else if (quad->mtx.m[3][0] < -quad->driftRange) {
            quad->driftVelX = quad->driftVelX + quad->driftStep;
        }
        if (quad->mtx.m[3][1] > quad->driftRange) {
            quad->driftVelY = quad->driftVelY - quad->driftStep;
        } else if (quad->mtx.m[3][1] < -quad->driftRange) {
            quad->driftVelY = quad->driftVelY + quad->driftStep;
        }
        randRange = (int)(quad->driftStep * RAND_SCALE);
        scale = RAND_SCALE;
        value = quad->driftVelX + (float)randomIntInRange(2, -randRange, randRange + 1) / scale;
        quad->driftVelX = value;
        if (value > quad->driftLimit) {
            quad->driftVelX = quad->driftLimit;
        } else if (value < -quad->driftLimit) {
            quad->driftVelX = -quad->driftLimit;
        }
        randRange = (int)(quad->driftStep * RAND_SCALE);
        scale = RAND_SCALE;
        value = quad->driftVelY + (float)randomIntInRange(2, -randRange, randRange + 1) / scale;
        quad->driftVelY = value;
        if (value > quad->driftLimit) {
            quad->driftVelY = quad->driftLimit;
        } else if (value < -quad->driftLimit) {
            quad->driftVelY = -quad->driftLimit;
        }
    }
}

extern void PSVECCrossProduct(float *, float *, float *);
extern void PSVECNormalize(float *, float *);
extern void setRotationFromEuler();
extern void mat33Mul(void *, void *, void *);
/* One frame of a quad's scroll and drift, run by updateOverlayQuadFrame right after
 * updateOverlayQuadWander has wandered the two values: the scroll offset becomes a turn
 * about Z of scrollOffset * dt composed into the quad's transform, and the
 * drift velocity moves the transform's translation row by driftVel * dt.
 * Multiplying basis rows around like that lets them drift out of true, so the
 * last step re-orthonormalises them (y comes from x and z, z again from x
 * and y) and writes the three back. */
/* Apply a frame of scroll rotation and drift to an overlay quad's transform and re-orthonormalise its basis rows. */ void applyOverlayQuadScrollDrift(OverlayQuad *quad, float dt) {
    float rot[9];      /* the scroll rotation setRotationFromEuler builds */
    float eulers[3];   /* x, y, z turn; only the z scroll is set here */
    float step[3];     /* this frame's drift, added to the translation row */
    float zAxis[3];
    float yAxis[3];
    float xAxis[3];
    float xx, xy, xz, zx, zy, zz;

    eulers[0] = 0.0f;
    eulers[1] = 0.0f;
    eulers[2] = quad->scrollOffset * dt;
    if (quad->scrollOn) {
        setRotationFromEuler(rot, eulers);
        mat33Mul(quad, quad, rot);
    }
    step[0] = quad->driftVelX * dt;
    step[1] = quad->driftVelY * dt;
    step[2] = 0.0f;
    if (quad->driftOn) {
        quad->mtx.m[3][0] += step[0];
        quad->mtx.m[3][1] += step[1];
        quad->mtx.m[3][2] += step[2];
    }
    xz = quad->mtx.m[0][2];
    xy = quad->mtx.m[0][1];
    xx = quad->mtx.m[0][0];
    xAxis[0] = xx;
    xAxis[1] = xy;
    xAxis[2] = xz;
    zz = quad->mtx.m[2][2];
    zy = quad->mtx.m[2][1];
    zx = quad->mtx.m[2][0];
    zAxis[0] = zx;
    zAxis[1] = zy;
    zAxis[2] = zz;
    PSVECCrossProduct(zAxis, xAxis, yAxis);
    PSVECNormalize(xAxis, xAxis);
    PSVECNormalize(yAxis, yAxis);
    PSVECCrossProduct(xAxis, yAxis, zAxis);
    quad->mtx.m[0][0] = xAxis[0];
    quad->mtx.m[0][1] = xAxis[1];
    quad->mtx.m[0][2] = xAxis[2];
    quad->mtx.m[1][0] = yAxis[0];
    quad->mtx.m[1][1] = yAxis[1];
    quad->mtx.m[1][2] = yAxis[2];
    quad->mtx.m[2][0] = zAxis[0];
    quad->mtx.m[2][1] = zAxis[1];
    quad->mtx.m[2][2] = zAxis[2];
}

#pragma push
#pragma use_lmw_stmw off
#pragma optimize_for_size off
#pragma scheduling on
/* Compose the yaw/pitch/roll Euler angles into a 3x3 rotation matrix:
 * R = Ry(yaw) * Rx(pitch) * Rz(roll). */
void setRotationFromEuler(void *matrix, const Vec3 *angles) {
    f32 stepMatrix[9];
    f32 yaw = angles->y;
    f32 pitch = angles->x;
    f32 roll = angles->z;
    mat33SetRotationY(matrix, yaw);
    mat33SetRotationX(stepMatrix, pitch);
    mat33Mul(matrix, matrix, stepMatrix);
    mat33SetRotationZ(stepMatrix, roll);
    mat33Mul(matrix, matrix, stepMatrix);
}
#pragma pop
/* Resets an overlay quad to identity-like defaults: identity basis matrix, white/opaque color, and zeroed scroll state. */ void initOverlayQuad(void *quad) {
    float zero = lbl_805635FC;
    float one = lbl_8056360C;
    /* Initializes an overlay quad to identity-like defaults (matrix, white/opaque colors, and zeroed scroll state). */
    *(float *)((char *)quad + 4) = zero;
    *(float *)((char *)quad + 0) = one;
    *(float *)((char *)quad + 8) = zero;
    *(float *)((char *)quad + 0xC) = zero;
    *(float *)((char *)quad + 0x10) = one;
    *(float *)((char *)quad + 0x14) = zero;
    *(float *)((char *)quad + 0x18) = zero;
    *(float *)((char *)quad + 0x1C) = zero;
    *(float *)((char *)quad + 0x20) = one;
    *(float *)((char *)quad + 0x24) = zero;
    *(float *)((char *)quad + 0x28) = zero;
    *(float *)((char *)quad + 0x2C) = zero;
    *(unsigned int *)((char *)quad + 0x34) = 0xFF000000;
    *(int *)((char *)quad + 0x38) = -1;
    *(float *)((char *)quad + 0x8C) = zero;
    *(float *)((char *)quad + 0x94) = zero;
    *(float *)((char *)quad + 0x98) = zero;
}

/* One frame of an overlay quad's scroll/drift update: wander the random-walk values, then apply them with the global frame scale and re-orthonormalize the basis. */ void updateOverlayQuadFrame(OverlayQuad *quad) {
    float scale;
    updateOverlayQuadWander(quad);
    scale = getFrameDeltaTime();
    applyOverlayQuadScrollDrift(quad, scale);
}

/* Returns the number of nodes on the background-quad list. */
/* Return the number of nodes on the background-quad list */ int countBackgroundQuads(void) {
    int count = 0;
    QuadNode *node = gBackQuadList;
    while (node != 0) {
        node = node->next;
        count++;
    }
    return count;
}
