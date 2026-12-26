// Code of main that had no source file yet: decomp.wtf gave it this one.
#pragma ppc_psq_save off
extern void drawPictureScaled(int, int, int, float, float, float, float, float);
extern const char sArtPictureNotFoundMsg[];
extern const char STR_ART_WIDTH_MISSING[];
extern float sArtZeroFloat;
extern int isResourceRegistered(const char *);
extern int RegisterTextureByName(const char *, int);
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_80128668(void *);
/* Free a C++ "new" block (MemFreeRing allocation source 3); pairs with freeNewArrayBlock.
   The global rename to freeNewBlock is blocked by the stale function index (phantom
   build target text_800D86F0.o, see the note in text_801AE600_.c), so use this alias. */
#define freeNewBlock fn_80128668
static inline void CopyStr_8023512C(char *dst, const char *src, int n) {
    unsigned char c;
    goto body;
dec:
    if (--n > 0) goto body;
    dst[-1] = 0;
    goto end;
body:
    c = *src++;
    *dst++ = c;
    if ((signed char)c != 0) goto dec;
end:;
}
static inline void CatStr_8023512C(char *dst, const char *src, int n) {
    while (*dst != 0) { n--; dst++; }
    if (n > 0) CopyStr_8023512C(dst, src, n);
}
static inline void CopyStrB_8023512C(const char *src, int n, char *dst) {
    unsigned char c;
    (void)*src;
    goto body;
dec:
    if (--n > 0) goto body;
    dst[-1] = 0;
    goto end;
body:
    c = *src++;
    *dst++ = c;
    if ((signed char)c != 0) goto dec;
end:;
}
/* Same copy with a local destination cursor: sets up the source before the
 * destination (ArtSetGet's second and fourth copies). */
static inline void CopyStrI_8023512C(const char *src, int n, char *dst) {
    char *d = dst;
    unsigned char c;
    goto body;
dec:
    if (--n > 0) goto body;
    d[-1] = 0;
    goto end;
body:
    c = *src++;
    *d++ = c;
    if ((signed char)c != 0) goto dec;
end:;
}
static inline void CopyStrD_8023512C(const char *src, char *dst, int n) {
    unsigned char c;
    goto body;
dec:
    if (--n > 0) goto body;
    dst[-1] = 0;
    goto end;
body:
    c = *src++;
    *dst++ = c;
    if ((signed char)c != 0) goto dec;
end:;
}
static inline void CatStrD_8023512C(const char *src, char *dst, int n) {
    const char *s = src;
    while (*dst != 0) { n--; dst++; }
    if (n > 0) CopyStrD_8023512C(s, dst, n);
}
static inline void CatStrB_8023512C(const char *src, int n, char *dst) {
    while (*dst != 0) { n--; dst++; }
    if (n > 0) CopyStrB_8023512C(src, n, dst);
}
static inline void CatStrC_8023512C(const char *src, int n, char *dst) {
    const char *s = src;
    while (*dst != 0) { n--; dst++; }
    if (n > 0) CopyStrB_8023512C(s, n, dst);
}
extern void *operatorNew(int, const char *);
/* One picture of an art set, 0x1C bytes: the six floats of its row in the
 * "gArt" resource table (ArtSet_loadPictures) -- the texture rectangle
 * (s0,t0)-(s1,t1) and the size to draw it at -- and the next picture. */
typedef struct ArtPicture {
    float s0, t0;                /* 0x00: top-left of the picture in the texture */
    float s1, t1;                /* 0x08: bottom-right */
    float height;                /* 0x10: column 5 of the table row */
    float width;                 /* 0x14: column 4 */
    struct ArtPicture *next;     /* 0x18 */
} ArtPicture;
/* An art set, 0x8C bytes: the art file it was loaded from, how many hold it,
 * the display list that file's textures were made into (RegisterTextureByName) and the
 * pictures, in the file's order (getArtPicture walks them by index). */
typedef struct ArtSet {
    char name[0x80];             /* 0x00 */
    int refCount;                /* 0x80 */
    int drawHandle;              /* 0x84 */
    ArtPicture *pictures;        /* 0x88 */
} ArtSet;
extern void Abend_Panic(const char *, ...);
extern char lbl_80340670[];
extern unsigned char lbl_80340680[];
extern void *sArtList;
/* Scalar-deleting style destructor/cleanup for a small 3-word object: clears
 * its three 32-bit fields to 0 and, if deleteFlags > 0, frees the storage.
 * Returns this. (The redundant inner null check is intentional.) */
/* Clear the object's three header words, then free it when deleteFlag > 0 (deleting-destructor helper); returns the object pointer. */ void *destroyStaticObject(void *obj, int deleteFlag) {
    if (obj != 0) {
        if (obj != 0) {
            *(int *)obj = 0;
            *((int *)obj + 1) = 0;
            *((int *)obj + 2) = 0;
        }
        if (deleteFlag > 0)
            fn_80128668(obj);
    }
    return obj;
}

/* Reset the object's three 32-bit fields to 0, then free it when
 * shouldDelete > 0 (deleting-destructor style helper). */
/* Clears the object's three header words, then frees it when deleteFlag > 0 (deleting-destructor helper); returns the object pointer. */ void *clearAndFreeStaticObject(void *obj, int deleteFlag) {
    if (obj != 0) {
        if (obj != 0) {
            *(int *)obj = 0;
            *((int *)obj + 1) = 0;
            *((int *)obj + 2) = 0;
        }
        if (deleteFlag > 0)
            fn_80128668(obj);
    }
    return obj;
}

#pragma scheduling invalid_target
/* Track an art set: append it to the gArt tracker list (sArtList), allocating an 8-byte node {artSet, next} when the list head or a tail link is empty; ignores 0. */ void trackArt(int artSet) {
    /* Append a value to the singly linked gArt-tracker list, allocating an 8-byte node if needed. */
    int *entry;
    if (artSet != 0) {
        entry = (int *)sArtList;
        if (entry == 0) {
            entry = operatorNew(8, lbl_80340670);
            sArtList = entry;
            *entry = artSet;
            entry = (int *)sArtList;
            entry[1] = 0;
        } else {
            while (entry[1] != 0)
                entry = (int *)entry[1];
            entry[1] = (int)operatorNew(8, lbl_80340670);
            entry = (int *)entry[1];
            entry[0] = artSet;
            entry[1] = 0;
        }
    }
}
#pragma scheduling on

void forgetArt(unsigned int artSet) {
    /* Remove the sArtList tracker node holding artSet and free it; if a NULL
     * node is reached, panic with "Asked to forget art %s that I don't remeber." */
    unsigned int *node;
    unsigned int *prev;
    node = (unsigned int *)sArtList;
    prev = 0;
    while (*node != artSet) {
        if (node == 0)
            Abend_Panic((const char *)lbl_80340680, artSet);
        prev = node;
        node = (unsigned int *)node[1];
    }
    if (prev == 0)
        sArtList = (void *)node[1];
    else
        prev[1] = node[1];
    node[1] = 0;
    node[0] = 0;
    fn_80128668(node);
}

/* Find a linked list node by case-insensitive name and return its stored pointer, or 0 if not found. */
/* Return the tracked art set whose name matches (case-insensitively), or 0 when no entry of the sArtList chain matches. */ void *findArtSetByName(const char *name) {
    void *node = sArtList;
    while (node != 0 && stricmp(name, *(const char **)node) != 0)
        node = *(void **)((char *)node + 4);
    if (node == 0)
        return 0;
    return *(void **)node;
}

extern double atof(const char *);
extern void *loadStabResource(const char *);
extern int releaseStabResource(void *);
extern int getStabRowCount(void);
extern char *stabGetCellString(void *, int, int);
extern char lbl_8055B9E0[5];
extern unsigned char lbl_803406B0[];
extern void startFadeIn(void);
#pragma scheduling invalid_target
/* Load the STAB table named by resourceName into artSet's linked list of ArtPicture rectangles at +0x88 (texture rect columns 0-3, width from column 4, height from column 5); panic with lbl_803406B0 if the resource is not registered. */ void ArtSet_loadPictures(void *artSet, const char *resourceName) {
    if (isResourceRegistered(resourceName)) {
        void *table = loadStabResource(resourceName);
        int rowCount = getStabRowCount();
        void *lastPicture = 0;
        int row;
        for (row = 0; row < rowCount; row++) {
            void *picture = operatorNew(0x1c, lbl_8055B9E0);
            *(float *)picture = (float)atof(stabGetCellString(table, row, 0));
            *(float *)((char *)picture + 4) = (float)atof(stabGetCellString(table, row, 1));
            *(float *)((char *)picture + 8) = (float)atof(stabGetCellString(table, row, 2));
            *(float *)((char *)picture + 0xc) = (float)atof(stabGetCellString(table, row, 3));
            *(float *)((char *)picture + 0x14) = (float)atof(stabGetCellString(table, row, 4));
            *(float *)((char *)picture + 0x10) = (float)atof(stabGetCellString(table, row, 5));
            if (!lastPicture) *(void **)((char *)artSet + 0x88) = picture;
            else *(void **)((char *)lastPicture + 0x18) = picture;
            lastPicture = picture;
        }
        releaseStabResource(table);
        *(void **)((char *)lastPicture + 0x18) = 0;
    } else {
        Abend_Panic((const char *)lbl_803406B0, resourceName);
    }
}
#pragma scheduling on
#pragma dont_inline on
/* Returns the picture at the given index in an art set's linked list (or null past the end). */
/* Returns the picture at the given index in an art set's linked list (or null past the end). */ void *getArtPicture(ArtSet *artSet, int index) {
    ArtPicture *picture;
    int i;

    if (index == 0) {
        return artSet->pictures;
    }
    picture = artSet->pictures;
    i = 0;
    while (picture != 0 && i <= index) {
        if (i == index) {
            return picture;
        }
        picture = picture->next;
        i++;
    }
    return picture;
}
#pragma dont_inline reset

extern const char gArtStartedTwicePanicMsg[];
extern const char artCleanupLogMsg[];
extern const char artRemovingLogMsg[];
extern int stricmp(const char *, const char *);
extern void Abend_Log(const char *, ...);
extern void releaseArtSet(void *);
#pragma scheduling invalid_target
void checkArtListNotStarted(void) {
    /* Abort with the "gArt started twice" panic if the art-resource
     * tracking list is already non-empty, i.e. gArt was initialized twice. */
    if (sArtList != 0)
        Abend_Panic(gArtStartedTwicePanicMsg);
}
#pragma scheduling on
/* Flush the remaining art-resource list, logging each removal and freeing the entries. */ void releaseAllArt(void) {
    /* Flush the remaining art-resource list, logging each removal and freeing the entries. */
    if (sArtList != 0)
        Abend_Log(artCleanupLogMsg);
    while (sArtList != 0) {
        Abend_Log(artRemovingLogMsg, *(unsigned int *)sArtList);
        releaseArtSet(*(void **)sArtList);
    }
}

extern char lbl_8055B9E8[4];
extern char lbl_8055B9F0[4];
extern char *gameStrrchr(char *, int);
/* gArtGet: return the loaded art set for a resource name, bumping its
 * reference count, or create it (texture handle + the ".tab" picture table). */
void *ArtSetGet(const char *resourceName) {
    char *tbl = (char *)lbl_80340670;
    char fullName[0x80];
    char tableName[0x80];
    ArtSet *artSet;
    char *dot;
    CopyStrB_8023512C(resourceName, 0x80, fullName);
    if (isResourceRegistered(resourceName) == 0) {
        /* Resource missing: log it and fall back to the placeholder art. */
        Abend_Log(tbl + 0x120, resourceName);
        CopyStrI_8023512C(tbl + 0x140, 0x80, fullName);
    }
    artSet = ((void *(*)(char *))findArtSetByName)(fullName);
    if (artSet != 0) {
        artSet->refCount += 1;
        return artSet;
    }
    artSet = operatorNew(0x8C, lbl_8055B9E8);
    artSet->drawHandle = RegisterTextureByName(fullName, 0);
    if (artSet->drawHandle == -1)
        Abend_Panic(tbl + 0x14C, fullName);
    artSet->refCount = 1;
    artSet->pictures = 0;
    CopyStrB_8023512C(fullName, 0x80, (char *)artSet);
    CopyStrI_8023512C(fullName, 0x80, tableName);
    /* Strip the extension and load the matching .tab table next to it. */
    dot = gameStrrchr(tableName, 0x2E);
    if (dot != 0)
        *dot = 0;
    else
        Abend_Panic(tbl + 0x168, tableName);
    CatStrC_8023512C(lbl_8055B9F0, 0x80, tableName);
    ArtSet_loadPictures(artSet, tableName);
    trackArt((int)artSet);
    return artSet;
}

/* Releases one reference to an art set: frees its picture list, its texture handle and
 * its entry in the art tracker, then frees the set itself when the refcount reaches zero. */
void releaseArtSet(void *artSet) {
#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
    int refCount;
    ArtPicture *picture;
    ArtPicture *nextPicture;

    refCount = ((ArtSet *)artSet)->refCount - 1;
    ((ArtSet *)artSet)->refCount = refCount;
    if (refCount <= 0) {
        picture = ((ArtSet *)artSet)->pictures;
        while (picture != 0) {
            nextPicture = picture->next;
            freeCppObject(picture);
            picture = nextPicture;
        }
        releaseTextureRef(((ArtSet *)artSet)->drawHandle);
        forgetArt((unsigned int)artSet);
        freeCppObject(artSet);
    }
#undef freeCppObject
}

/* A draw-list vertex: x, y, z, an RGBA colour packed by applyGlobalBrightness and the
 * texture coordinates.  The frame copies move x and y together as one double,
 * which is what the double field stands for. */
typedef struct Vtx_80235CBC { double a; int b, c; float d, e; } Vtx_80235CBC;
/* The frame's four vertices as two triangles: {0, 1, 3, 3, 2, 0}. */
typedef struct Idx_80235CBC { unsigned short i[6]; } Idx_80235CBC;
extern Vtx_80235CBC packVertexXYZColorST(int, float, float, float, float, float);
extern int applyGlobalBrightness(int);
extern void DrawList_beginOrthoProjection(int);
extern unsigned short lbl_802FA008[6];
extern Idx_80235CBC lbl_802FA020;
__declspec(section ".data") extern float s_floatEpsilon;
extern float sArtOneFloat;
extern float sArtHalfFloat;
extern void *getCurrentUIContext(void);
static inline int is_close(float a, float b) {
    if ((float)__fabs(a - b) <= s_floatEpsilon)
        return 1;
    return 0;
}
extern void DrawList_SubmitTriangles(void *, int, unsigned short *, int);
extern void DrawList_RestoreNormalMode(void);
extern void DrawList_beginMode2Draw(int, int);
#pragma push
#pragma processor 750
/* Draws a picture from an art set by index at (x, y, z), or logs if the index is not found. */
void drawPicture(int artSet, int pictureIndex, float x, float y, float z) {
    ArtPicture *picture;
    if (pictureIndex < 0) return;
    picture = getArtPicture((ArtSet *)artSet, pictureIndex);
    if (picture == 0) {
        Abend_Log(sArtPictureNotFoundMsg, pictureIndex, artSet);
        return;
    }
    drawPictureScaled(artSet, pictureIndex, -1, x, y, z, picture->width, picture->height);
}

#pragma push
#pragma processor 750
/* Draw one picture from an art set as a screen-aligned textured quad: look up the picture, apply the current render context's draw list, scale and centre the quad when the context scale differs from one, build the four textured vertices, then queue them and restore the render mode. */ /* Draw one picture from an art set as a screen-aligned textured quad: look up the picture, apply the object's draw list and scale the quad when the object scale differs from one, build the four textured vertices, then queue them and restore the render mode. */ void drawPictureScaled(int artSet, int pictureIndex, int colorIndex, float x, float y, float z, float width, float height)
{
  Idx_80235CBC ids;
  Vtx_80235CBC v3;
  Vtx_80235CBC v2;
  Vtx_80235CBC v1;
  Vtx_80235CBC v0;
  struct Frame
  {
    Vtx_80235CBC v[4];
  } __attribute__((aligned(16))) frame;
  void *picture;
  float spanX;
  float spanY;
  float s0;
  float t0;
  float s1;
  float t1;
  int drawHandle;
  void *drawObj;
  int color;
  float unitScale;
  float objScale;
  float scaleDiff;
  char scaleMatches;
  if (pictureIndex < 0)
  {
    return;
  }
  picture = getArtPicture((void *) artSet, pictureIndex);
  if (picture == 0)
  {
    Abend_Log(sArtPictureNotFoundMsg, pictureIndex, artSet);
    return;
  }
  spanY = height;
  t1 = *(((float *) picture) + 3);
  spanX = width;
  s1 = *(((float *) picture) + 2);
  t0 = *(((float *) picture) + 1);
  s0 = *((float *) picture);
  drawHandle = *((int *) (((char *) artSet) + 0x84));
  drawObj = getCurrentUIContext();
  DrawList_beginMode2Draw(drawHandle, (int) drawObj);
  color = applyGlobalBrightness(colorIndex);
  objScale = *((float *) (((char *) drawObj) + 0x38));
  unitScale = sArtOneFloat;
  scaleDiff = objScale - unitScale;
  if (((float) __fabs(scaleDiff)) <= s_floatEpsilon)
  {
    scaleMatches = 1;
  }
  else
    if (x)
  {
    scaleMatches = 0;
  }
  else
  {
    scaleMatches = 0;
  }
  if (scaleMatches == 0)
  {
    float scale = *((float *) (((char *) drawObj) + 0x38));
    spanX = width * scale;
    spanY = height * scale;
    x += sArtHalfFloat * (width * (sArtOneFloat - scale));
    y -= sArtHalfFloat * (height * (sArtOneFloat - scale));
  }
  v0 = packVertexXYZColorST(color, x, y, z, s0, t0);
  frame.v[0].a = v0.a; frame.v[0].b = v0.b; frame.v[0].c = v0.c; frame.v[0].d = v0.d; frame.v[0].e = v0.e;
  v1 = packVertexXYZColorST(color, x + spanX, y, z, s1, t0);
  frame.v[1].a = v1.a; frame.v[1].b = v1.b; frame.v[1].c = v1.c; frame.v[1].d = v1.d; frame.v[1].e = v1.e;
  v2 = packVertexXYZColorST(color, x, y - spanY, z, s0, t1);
  frame.v[2].a = v2.a; frame.v[2].b = v2.b; frame.v[2].c = v2.c; frame.v[2].d = v2.d; frame.v[2].e = v2.e;
  v3 = packVertexXYZColorST(color, x + spanX, y - spanY, z, s1, t1);
  frame.v[3].a = v3.a; frame.v[3].b = v3.b; frame.v[3].c = v3.c; frame.v[3].d = v3.d; frame.v[3].e = v3.e;
  ids = *((Idx_80235CBC *) lbl_802FA008);
  DrawList_SubmitTriangles(frame.v, 4, ids.i, 6);
  DrawList_RestoreNormalMode();
}

#pragma push
#pragma processor 750
#pragma opt_propagation off
/* Draw one picture of an art set as a screen-aligned textured quad: clamp the UVs to the
   picture's texture rectangle, correct for the UI canvas scale, pack four brightness-tinted
   vertices and submit them as two triangles. */
void gxDrawPictureQuad(int artSet, int pictureIndex, int colorBase, float x, float y, float dx, float dy, float u0, float v0, float u1, float v1) {
    Idx_80235CBC quadIdx;
    Vtx_80235CBC t3, t2, t1, t0;
    struct Frame {
        Vtx_80235CBC v[4];
    } __attribute__((aligned(16))) frame;
    void *picture;
    float sx, sy, n3, n2, n1, n0;
    int drawHandle;
    void *uiCtx;
    int colorIdx;
    char skipDraw;

    if (pictureIndex < 0)
        return;

    picture = getArtPicture((void *)artSet, pictureIndex);
    if (picture == 0) {
        Abend_Log(sArtPictureNotFoundMsg, pictureIndex, artSet);
        return;
    }

    {
        float hi, lo, a3, a2, a1, a0;
        hi = *((float *)picture + 3); lo = *((float *)picture + 1);
        if (sArtOneFloat < v1) a3 = sArtOneFloat; else a3 = v1;
        a3 = (a3 > sArtZeroFloat) ? a3 : sArtZeroFloat;
        n3 = lo + a3 * (hi - lo);
        hi = *((float *)picture + 2); lo = *(float *)picture;
        if (sArtOneFloat < u1) a2 = sArtOneFloat; else a2 = u1;
        a2 = (a2 > sArtZeroFloat) ? a2 : sArtZeroFloat;
        n2 = lo + a2 * (hi - lo);
        hi = *((float *)picture + 3); lo = *((float *)picture + 1);
        if (sArtOneFloat < v0) a1 = sArtOneFloat; else a1 = v0;
        a1 = (a1 > sArtZeroFloat) ? a1 : sArtZeroFloat;
        n1 = lo + a1 * (hi - lo);
        lo = *((float *)picture + 2); hi = *(float *)picture;
        if (sArtOneFloat < u0) a0 = sArtOneFloat; else a0 = u0;
        a0 = (a0 > sArtZeroFloat) ? a0 : sArtZeroFloat;
        n0 = hi + a0 * (lo - hi);
    }
    sy = dy; sx = dx;

    drawHandle = *(int *)((char *)artSet + 0x84);
    uiCtx = getCurrentUIContext();
    DrawList_beginMode2Draw(drawHandle, (int)uiCtx);
    colorIdx = applyGlobalBrightness(colorBase);

    if ((float)__fabs(*(float *)((char *)uiCtx + 0x38) - sArtOneFloat) <= s_floatEpsilon) {
        skipDraw = 1;
    } else if (x) {
        skipDraw = 0;
    } else {
        skipDraw = 0;
    }
    if (skipDraw == 0) {
        float s = *(float *)((char *)uiCtx + 0x38);
        sx = dx * s;
        sy = dy * s;
        x += sArtHalfFloat * (dx * (sArtOneFloat - s));
        y -= sArtHalfFloat * (dy * (sArtOneFloat - s));
    }

    t0 = packVertexXYZColorST(colorIdx, x, y, sArtZeroFloat, n0, n1);
    frame.v[0].a = t0.a; frame.v[0].b = t0.b; frame.v[0].c = t0.c; frame.v[0].d = t0.d; frame.v[0].e = t0.e;
    t1 = packVertexXYZColorST(colorIdx, x + sx, y, sArtZeroFloat, n2, n1);
    frame.v[1].a = t1.a; frame.v[1].b = t1.b; frame.v[1].c = t1.c; frame.v[1].d = t1.d; frame.v[1].e = t1.e;
    t2 = packVertexXYZColorST(colorIdx, x, y - sy, sArtZeroFloat, n0, n3);
    frame.v[2].a = t2.a; frame.v[2].b = t2.b; frame.v[2].c = t2.c; frame.v[2].d = t2.d; frame.v[2].e = t2.e;
    t3 = packVertexXYZColorST(colorIdx, x + sx, y - sy, sArtZeroFloat, n2, n3);
    frame.v[3].a = t3.a; frame.v[3].b = t3.b; frame.v[3].c = t3.c; frame.v[3].d = t3.d; frame.v[3].e = t3.e;

    quadIdx = *(Idx_80235CBC *)lbl_802FA008;

    DrawList_SubmitTriangles(frame.v, 4, quadIdx.i, 6);
    DrawList_RestoreNormalMode();
}
#pragma pop

#pragma pop

extern double cos(float);
extern double sin(float);
extern void fillVertex(void *, int, float, float, float, float, float);
extern void DrawList_beginMode2Draw(int, int);
extern float sArtOneFloat;
extern float sArtHalfFloat;
extern unsigned short lbl_802FA014[];
#pragma paired_single off
/* Draw one art-set picture as a rotated, scaled textured quad using a 3D transform matrix. */ void drawArtPictureRotated(void *arg0, int texNodeIndex, int vertexFlags,
                 float x, float y, float z,
                 float width, float height, float angle) {
    struct Frame {
        unsigned short indices[6];
        unsigned char pad1[4];
        float matrix[12];
        float vertices[4][6];
    } __attribute__((aligned(16))) frame;
    void *node;
    float *matrix;
    unsigned short *p;
    register int render;
    float c;
    float s;
    float zero;
    float halfWidth;
    float halfHeight;

    /* Build a transformed textured quad (2D matrix + 4 vertices) and submit it for rendering. */
    matrix = frame.matrix;
    matrix[9] = x;
    matrix[10] = y;
    matrix[11] = z;
    c = (float)cos(angle);
    s = (float)sin(angle);
    zero = sArtZeroFloat;
    matrix[0] = c;
    matrix[1] = s;
    matrix[2] = zero;
    matrix[3] = -s;
    matrix[4] = c;
    matrix[5] = zero;
    matrix[6] = zero;
    matrix[7] = zero;
    matrix[8] = sArtOneFloat;

    node = ((void *(*)(void *, int))getArtPicture)(arg0, texNodeIndex);
    halfWidth = width * sArtHalfFloat;
    halfHeight = height * sArtHalfFloat;
    fillVertex(frame.vertices[0], vertexFlags, -halfWidth, halfHeight, zero,
                *(float *)node, *((float *)node + 1));
    fillVertex(frame.vertices[1], vertexFlags, halfWidth, halfHeight, zero,
                *((float *)node + 2), *((float *)node + 1));
    fillVertex(frame.vertices[2], vertexFlags, -halfWidth, -halfHeight, zero,
                *(float *)node, *((float *)node + 3));
    fillVertex(frame.vertices[3], vertexFlags, halfWidth, -halfHeight, zero,
                *((float *)node + 2), *((float *)node + 3));

    render = *(volatile int *)((char *)arg0 + 0x84);
    p = lbl_802FA014;
    frame.indices[0] = *p++;
    frame.indices[1] = *p++;
    frame.indices[2] = *p++;
    frame.indices[3] = *p++;
    frame.indices[4] = *p++;
    frame.indices[5] = *p++;
    DrawList_beginMode2Draw(render, (int)matrix);
    DrawList_SubmitTriangles(frame.vertices, 4, frame.indices, 6);
    DrawList_RestoreNormalMode();
}
#pragma push
#pragma paired_single off
/* Draws one picture of an art set as a textured quad width x height at
 * (x, y, z): the picture gives the texture rectangle, rgba gives the colour
 * with its alpha scaled by the current fade.  Logs and draws nothing when the
 * index is not in the set. */
/* Draw one art-set picture as a textured quad at (x,y,z) with the given size and fade-scaled alpha; log and skip when the picture index is absent. */ void drawArtPicture(ArtSet *artSet, int pictureIndex, int rgba, float x, float y, float z, float width, float height) {
    ArtPicture *picture;
    int packedColor;
    float u0, v0, u1, v1;
    Idx_80235CBC ids;
    Vtx_80235CBC t3, t2, t1, t0;
    struct Frame {
        Vtx_80235CBC v[4];
    } __attribute__((aligned(16))) frame;
    if (pictureIndex < 0)
        return;
    picture = getArtPicture(artSet, pictureIndex);
    if (picture == 0) {
        Abend_Log(sArtPictureNotFoundMsg, pictureIndex, artSet);
        return;
    }
    u0 = picture->s0;
    v0 = picture->t0;
    u1 = picture->s1;
    v1 = picture->t1;
    DrawList_beginOrthoProjection(artSet->drawHandle);
    packedColor = applyGlobalBrightness(rgba);
    t3 = packVertexXYZColorST(packedColor, x, y, z, u0, v0);
    frame.v[0].a = t3.a; frame.v[0].b = t3.b; frame.v[0].c = t3.c; frame.v[0].d = t3.d; frame.v[0].e = t3.e;
    t2 = packVertexXYZColorST(packedColor, x + width, y, z, u1, v0);
    frame.v[1].a = t2.a; frame.v[1].b = t2.b; frame.v[1].c = t2.c; frame.v[1].d = t2.d; frame.v[1].e = t2.e;
    t1 = packVertexXYZColorST(packedColor, x, y - height, z, u0, v1);
    frame.v[2].a = t1.a; frame.v[2].b = t1.b; frame.v[2].c = t1.c; frame.v[2].d = t1.d; frame.v[2].e = t1.e;
    t0 = packVertexXYZColorST(packedColor, x + width, y - height, z, u1, v1);
    frame.v[3].a = t0.a; frame.v[3].b = t0.b; frame.v[3].c = t0.c; frame.v[3].d = t0.d; frame.v[3].e = t0.e;
    ids = lbl_802FA020;
    DrawList_SubmitTriangles(frame.v, 4, ids.i, 6);
    DrawList_RestoreNormalMode();
}
#pragma pop
/* Return the width of the picture at index in an art set, or 0.0f when the set or
 * the picture is missing (logged). */
float getPictureWidth(int resourceSet, int index) {
    ArtPicture *picture;

    if (resourceSet == 0)
        return sArtZeroFloat;
    picture = (ArtPicture *)getArtPicture((ArtSet *)(void *)resourceSet, index);
    if (picture == 0) {
        Abend_Log(STR_ART_WIDTH_MISSING, resourceSet, index);
        return sArtZeroFloat;
    }
    return picture->width;
}
#pragma dont_inline reset
extern const char STR_ART_HEIGHT_MISSING[];
#pragma dont_inline on
/* Return the height of the picture at index in an art set, or 0.0f when the set or picture is missing (logged). */ float getPictureHeight(int resourceSet, int index) {
    /* Return the float height at +0x10 for the looked-up art node, or 0.0f if missing. */
    void *picture;

    if (resourceSet == 0)
        return sArtZeroFloat;
    picture = getArtPicture((void *)resourceSet, index);
    if (picture == 0) {
        Abend_Log(STR_ART_HEIGHT_MISSING, resourceSet, index);
        return sArtZeroFloat;
    }
    return *(float *)((char *)picture + 0x10);
}
#pragma dont_inline reset
int countArtSetEntries(ArtSet *artSet) {
    /* Count the pictures in an art set's picture list; a null set has none. */
    ArtPicture *picture;
    int count;

    if (artSet == 0) {
        return 0;
    }
    picture = artSet->pictures;
    count = 0;
    while (picture != 0) {
        picture = picture->next;
        count++;
    }
    return count;
}

/* One dynotex pool entry (0x2C bytes): the texture name (up to 0x20 chars plus
   NUL, appended by addDynoTexEntry), the resolved texture slot id, and a caller value
   used as the draw key by drawPictureByKey. */
typedef struct DynoTexEntry {
    char name[0x21];   /* 0x00 */
    int textureId;     /* 0x24 slot id from RegisterTextureByName, released by releaseTextureRef */
    int userValue;     /* 0x28 */
} DynoTexEntry;

/* Dynamic-texture pool ("dynotex"): a heap array of named texture entries with a
   capacity/count pair. heldTextureId is the texture the pool currently holds;
   -2 means none (the constructor's initial value). Vtable: sDynoTexVtable. */
typedef struct DynoTexPool {
    void **vtable;         /* 0x00 */
    DynoTexEntry *entries; /* 0x04 operatorNewArray(capacity * 0x2C, sDynoTexTag, flag) */
    int capacity;          /* 0x08 entries allocated */
    int count;             /* 0x0C entries in use */
    int heldTextureId;     /* 0x10 */
    unsigned char flag;    /* 0x14 constructor's third argument */
} DynoTexPool;

extern void *operatorNewArray(int, void *, int);
extern char sDynoTexVtable[];
extern int sDynoTexTag;
/* Initialize a DynoTexPool: set the vtable, allocate `capacity` 0x2C-byte entries, and reset count/heldTextureId (-2 = none) and flag. */
void *constructDynoTexPool(DynoTexPool *pool, int capacity, int flag) {
    *(int *)((char *)pool + 8) = capacity;
    *(void **)pool = sDynoTexVtable;
    *(void **)((char *)pool + 4) = operatorNewArray(capacity * 0x2C, &sDynoTexTag, flag);
    *(int *)((char *)pool + 0xC) = 0;
    *(int *)((char *)pool + 0x10) = -2;
    *((char *)pool + 0x14) = flag;
    return (void *)pool;
}

/* Destroy a dynotex pool: release the texture ref held by each entry and the entry
   array itself, clear capacity/count/heldTextureId, and optionally free the pool
   object itself (freeNewBlock, allocation source 3). Returns the pool. */
void *destroyDynoTexPool(DynoTexPool *pool, int freeObject) {
    DynoTexEntry *entry;
    int byteOffset;
    int index;
    int textureId;
    if (pool != 0) {
        pool->vtable = (void **)sDynoTexVtable;
        index = 0;
        byteOffset = 0;
        while (index < pool->count) {
            entry = (DynoTexEntry *)((char *)pool->entries + byteOffset);
            releaseTextureRef(entry->textureId);
            byteOffset += 0x2C;
            index++;
        }
        freeNewArrayBlock(pool->entries);
        textureId = pool->heldTextureId;
        pool->capacity = 0;
        pool->count = 0;
        if (textureId != -2)
            releaseTextureRef(textureId);
        if (freeObject > 0)
            freeNewBlock(pool);
    }
    return pool;
}

#pragma dont_inline reset
extern void drawPictureScaled(int, int, int, float, float, float, float, float);
extern const char sArtPictureNotFoundMsg[];
extern const char STR_ART_WIDTH_MISSING[];
extern float sArtZeroFloat;
extern int isResourceRegistered(const char *);
extern int RegisterTextureByName(const char *, int);
#pragma scheduling invalid_target
/* If the name is valid, append a new 0x2C-byte entry to the pool: copy up to 0x21
 * bytes of the name (null-terminating on truncation), then store the resolved
 * texture slot id at +0x24 and the caller's value at +0x28. */
void addDynoTexEntry(DynoTexPool *namePool, int userValue, const char *name) {
    unsigned char character;
    char *cursor;
    int remaining;
    DynoTexEntry *entry;
    int resourceId;
    if (isResourceRegistered(name) != 0) {
        resourceId = RegisterTextureByName(name, 0);
        entry = (DynoTexEntry *)((char *)namePool->entries + (namePool->count++) * 0x2C);
        cursor = (char *)entry;
        remaining = 0x21;
        goto loop_body;
    count_check:
        remaining -= 1;
        if (remaining > 0)
            goto loop_body;
        cursor[-1] = 0;
        goto finish;
    loop_body:
        character = *name++;
        *cursor = character;
        cursor++;
        if ((signed char)character != 0)
            goto count_check;
    finish:
        entry->userValue = userValue;
        entry->textureId = resourceId;
    }
}

#pragma push
#pragma processor 750
extern float lbl_805636C0;
extern float lbl_805636C8;
extern void* markTextureSlotUsed(int);
extern float setFloatStateStub(float);
#pragma opt_propagation off
/* Look up the picture with this key in the object's picture list (entries at +4, count at +0xC,
 * 0x2C-byte records with handle at +0x24 and key at +0x28), keep its texture resident, and draw it
 * as a screen-aligned textured quad at (x, y) with size (width, height).  When the UI context's
 * scale (+0x38) differs from one, the quad is re-centred and scaled about its middle; the flip
 * flag at +0x14 swaps the horizontal texture coordinates.  Handle -2 means "not found": draw nothing. */
void drawPictureByKey(void *obj, int key, int x, int y, int width, int height) {
#pragma use_lmw_stmw off
    Idx_80235CBC ids;
    Vtx_80235CBC v3, v2, v1, v0;
    struct Frame { Vtx_80235CBC v[4]; } __attribute__((aligned(16))) frame;
    int drawHandle;
    int offset;
    int i;
    void *picture;
    void *drawObj;
    int color;
    float left, top, spanX, spanY, uRight, uLeft;
    float scale;
    int scaleMatches;

    drawHandle = *(int *)((char *)obj + 0x10);
    i = 0;
    offset = 0;
    while (i < *(volatile int *)((char *)obj + 0xC)) {
        picture = (char *)*(void **)((char *)obj + 4) + offset;
        if (*(int *)((char *)picture + 0x28) == key) {
            markTextureSlotUsed(*(int *)((char *)picture + 0x24));
            drawHandle = *(int *)((char *)picture + 0x24);
            break;
        }
        i++;
        offset += 0x2C;
    }
    if (drawHandle == -2) return;
    scale = setFloatStateStub(lbl_805636C8);
    if (*(volatile unsigned char *)((char *)obj + 0x14) != 0) uRight = sArtZeroFloat; else uRight = sArtOneFloat;
    if (*(volatile unsigned char *)((char *)obj + 0x14) != 0) uLeft = sArtOneFloat; else uLeft = sArtZeroFloat;
    spanY = (float)height;
    spanX = (float)width;
    top = (float)y;
    left = (float)x;
    drawObj = getCurrentUIContext();
    DrawList_beginMode2Draw(drawHandle, (int)drawObj);
    color = applyGlobalBrightness(-1);
    if ((float)__fabs(*(float *)((char *)drawObj + 0x38) - sArtOneFloat) <= s_floatEpsilon) {
        scaleMatches = 1;
    } else if (left) {
        scaleMatches = 0;
    } else {
        scaleMatches = 0;
    }
    if (scaleMatches == 0) {
        float one = sArtOneFloat;
        float s = *(float *)((char *)drawObj + 0x38);
        left += sArtHalfFloat * (spanX * (one - s));
        top -= sArtHalfFloat * (spanY * (one - s));
        spanX *= s;
        spanY *= s;
    }
    v0 = packVertexXYZColorST(color, left, top, sArtZeroFloat, uLeft, sArtZeroFloat);
    frame.v[0].a = v0.a; frame.v[0].b = v0.b; frame.v[0].c = v0.c; frame.v[0].d = v0.d; frame.v[0].e = v0.e;
    v1 = packVertexXYZColorST(color, left + spanX, top, sArtZeroFloat, uRight, sArtZeroFloat);
    frame.v[1].a = v1.a; frame.v[1].b = v1.b; frame.v[1].c = v1.c; frame.v[1].d = v1.d; frame.v[1].e = v1.e;
    v2 = packVertexXYZColorST(color, left, top - spanY, sArtZeroFloat, uLeft, sArtOneFloat);
    frame.v[2].a = v2.a; frame.v[2].b = v2.b; frame.v[2].c = v2.c; frame.v[2].d = v2.d; frame.v[2].e = v2.e;
    v3 = packVertexXYZColorST(color, left + spanX, top - spanY, sArtZeroFloat, uRight, sArtOneFloat);
    frame.v[3].a = v3.a; frame.v[3].b = v3.b; frame.v[3].c = v3.c; frame.v[3].d = v3.d; frame.v[3].e = v3.e;
    ids = *(Idx_80235CBC *)lbl_802FA008;
    DrawList_SubmitTriangles(frame.v, 4, ids.i, 6);
    DrawList_RestoreNormalMode();
    setFloatStateStub(scale);
}
#pragma opt_propagation reset

#pragma scheduling on
extern void drawPictureScaled(int, int, int, float, float, float, float, float);
extern const char sArtPictureNotFoundMsg[];
extern const char STR_ART_WIDTH_MISSING[];
extern float sArtZeroFloat;
extern int isResourceRegistered(const char *);
extern int RegisterTextureByName(const char *, int);
