// mlist — material/model list ("mlist: unhandled priority %d").
// Recovered TU window 0x802CCBC0..0x802CE308+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802CE308 (+ .ctors slot 0x802ED5B0) remains in
// auto/text_802CE308_.c pending a promotion pass.
extern void *gCurrentMlistContext;
extern int getTextureSlotFilter(int);
extern char lbl_8034BBE0[];
extern float lbl_80564F58;
extern float lbl_80564F5C;
extern int fn_802D0514(int);
extern unsigned char *lbl_8055DFC4;
// Shared draw context: per-object type/visibility flags at +0x00, draw-entry handles at +0x64.
#define gDrawContext lbl_8055DFC4
extern char lbl_804C1480[];
extern void fn_801293C8(void *);
extern void fn_801293DC(void *);
extern void __AXDSPInitCallback_801293D0(void);
extern void *DrawList_getCurrentMatrix(int);
extern int isPointInViewVolume(void *, void *, void *, float, float, float, float, float, float);
extern void DrawList_getViewParams(void *, void *, void *, void *, float, float, float);
extern void fn_802CCBC0();
extern float lbl_8055D0A0;
extern float lbl_8055D0A4;
extern float lbl_8055FCD4;
extern signed char lbl_8055FCDC;
extern float lbl_8055FCE0;
extern float lbl_80564F60;
extern int TextureSlot_getWrapMode(int);
extern int stricmp(const char *, const char *);
#pragma cplusplus on
struct Dummy {
    virtual void method0(int);
    virtual void method1();
    virtual void method2(int);
};
#pragma cplusplus reset
/* Intentionally empty no-op; placeholder diagnostic hook in the mlist draw path (invoked through a 12-argument function-pointer cast). */
void fn_802CCBC0(void) {}

extern void *memcpy(void *, const void *, unsigned int);
extern float PSVECDotProduct(float *, float *);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Test one 0x20-byte mlist entry against the viewer's cull radius: the radius grows
 * as radiusScale * (baseRadius + |entry.centre - view|^2), and each box extent that
 * sticks out past +-radius sets a bit of outsideMask. Returns the per-axis mask of
 * the +x/+y/+z extents that stay inside the radius (~outsideMask & 0x15). */
int MlistTestEntryCullRadius(void *__restrict entry, float *view, float baseRadius, float radiusScale) {
    struct {
        double copies[2];    /* the four box floats reinterpreted as pairs of doubles */
        unsigned int words[4];
        float delta[3];      /* entry centre minus the viewer point */
        unsigned int pad;
        float box[4];        /* entry's bounding extents (entry +0x00) */
    } scratch;
    register float dx;
    register float dy;
    register float dz;
    float distSq;
    float cullRadius;
    int outsideMask;
    scratch.words[0] = *(unsigned int *)((char *)entry + 0);
    scratch.words[1] = *(unsigned int *)((char *)entry + 4);
    scratch.words[2] = *(unsigned int *)((char *)entry + 8);
    scratch.words[3] = *(unsigned int *)((char *)entry + 12);
    memcpy(scratch.box, scratch.words, 0x10);
    dx = view[0] - *(float *)((char *)entry + 0x10);
    dy = view[1] - *(float *)((char *)entry + 0x14);
    dz = view[2] - *(float *)((char *)entry + 0x18);
    scratch.delta[0] = dx;
    scratch.delta[1] = dy;
    scratch.delta[2] = dz;
    distSq = PSVECDotProduct(scratch.delta, scratch.delta);
    cullRadius = baseRadius + distSq;
    scratch.copies[0] = *(double *)scratch.box;
    scratch.copies[1] = *((double *)scratch.box + 1);
    cullRadius = radiusScale * cullRadius;
    outsideMask = 0;
    if (((float *)scratch.copies)[0] > cullRadius) outsideMask |= 1;
    if (((float *)scratch.copies)[0] < -cullRadius) outsideMask |= 2;
    if (((float *)scratch.copies)[1] > cullRadius) outsideMask |= 4;
    if (((float *)scratch.copies)[1] < -cullRadius) outsideMask |= 8;
    if (((float *)scratch.copies)[2] > cullRadius) outsideMask |= 0x10;
    if (((float *)scratch.copies)[2] < -cullRadius) outsideMask |= 0x20;
    return ~outsideMask & 0x15;
}
#pragma pop
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* qsort comparator for the 0x1C-byte material records: order by texture-slot filter, then wrap mode; untextured records (slot -1) last; then by name string. */ int MlistCompareMaterialRecords(const void *recordA, const void *recordB) {
    register char *nameA = (char *)recordA;
    char *nameB = (char *)recordB;
    int keyA = getTextureSlotFilter(*(int *)(nameA + 0x10));
    int keyB = getTextureSlotFilter(*(int *)(nameB + 0x10));
    if (keyA != keyB) {
        return keyA - keyB;
    }
    keyA = TextureSlot_getWrapMode(*(int *)(nameA + 0x10));
    keyB = TextureSlot_getWrapMode(*(int *)(nameB + 0x10));
    if (keyA != keyB) {
        return keyA - keyB;
    }
    if (*(int *)(nameA + 0x10) == -1) {
        return 1;
    }
    if (*(int *)(nameB + 0x10) == -1) {
        return -1;
    }
    return stricmp(nameA, nameB);
}
#pragma pop

#pragma cplusplus on
// One element of the draw-entry pointer array at mlist+0x90. The virtual method
// at vtable+0x10 returns the entry's sort key.
struct MListEntry {
    virtual void method0();
    virtual void method1();
    virtual int getSortKey();
};

// qsort comparator for the 4-byte entry pointers in the array at mlist+0x90
// (installed by fn_802CCE24): orders the entries by their virtual sort key.
/* qsort comparator: order the MList draw entries by their virtual sort key. */ extern "C" int fn_802CCDC4(void *** __restrict itemA, void *** __restrict itemB) {
    /* qsort comparator: order the MList draw entries by their virtual sort key. */
    MListEntry *entryA = (MListEntry *)*itemA;
    MListEntry *entryB = (MListEntry *)*itemB;
    return entryA->getSortKey() - entryB->getSortKey();
}
#pragma cplusplus reset
extern int RegisterTextureByName(void *, int);
extern void Abend_Panic(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern char lbl_8034BBC0[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_802CCE24(void *arg0) {
    union SwapTemp { unsigned int word[3]; unsigned short half[6]; };
    union SwapTemp saved;
    {
        int var_r27;
        unsigned char *record;
        int var_r28;
        var_r28 = 0;
        var_r27 = 0;
        goto loop_2_test;
loop_2_body:
        record = *(unsigned char **)((char *)arg0 + 0x34) + var_r27;
        *(int *)(record + 0x10) = RegisterTextureByName(record, 0);
        var_r27 += 0x1C;
        var_r28 += 1;
loop_2_test:
        if (var_r28 < *(int *)((char *)arg0 + 0x30)) goto loop_2_body;
    }
    {
        int (*compare)(const void *, const void *) = (int (*)(const void *, const void *))MlistCompareMaterialRecords;
        qsort(*(void **)((char *)arg0 + 0x34), *(int *)((char *)arg0 + 0x30), 0x1C, compare);
    }
    {
        int var_r3 = 0;
        int var_r11 = 0;
        goto loop_11_test;
loop_11_body:
        {
            unsigned char *dst;
            unsigned char *temp_r5 = *(unsigned char **)((char *)arg0 + 0x34) + var_r11;
            int temp_r7 = *(int *)(temp_r5 + 0x14);
            unsigned char *other;
            int temp_len;
            unsigned char *base;
            int half;
            int var_r4;
            temp_len = *(int *)(temp_r5 + 0x18) - temp_r7;
            base = *(unsigned char **)((char *)arg0 + 0x2C) + temp_r7 * 0xC;
            half = temp_len / 2;
            dst = base;
            for (var_r4 = 0; var_r4 < half; var_r4++) {
                other = base + (temp_len - var_r4) * 0xC;
                saved.word[0] = *(unsigned int *)dst;
                saved.word[1] = *(unsigned int *)(dst + 4);
                saved.word[2] = *(unsigned int *)(dst + 8);
                *(unsigned short *)dst = *(unsigned short *)(other - 0xC);
                *(unsigned short *)(dst + 2) = *(unsigned short *)(other - 0xA);
                *(unsigned short *)(dst + 4) = *(unsigned short *)(other - 8);
                *(unsigned short *)(dst + 6) = *(unsigned short *)(other - 6);
                *(unsigned int *)(dst + 8) = *(unsigned int *)(other - 4);
                *(unsigned short *)(other - 0xC) = saved.half[0];
                *(unsigned short *)(other - 0xA) = saved.half[1];
                *(unsigned short *)(other - 8) = saved.half[2];
                *(unsigned short *)(other - 6) = saved.half[3];
                *(unsigned int *)(other - 4) = saved.word[2];
                dst += 0xC;
            }
            var_r11 += 0x1C;
            var_r3++;
        }
loop_11_test:
        if (var_r3 < *(int *)((char *)arg0 + 0x30)) goto loop_11_body;
    }
    qsort(*(void **)((char *)arg0 + 0x90), *(unsigned int *)((char *)arg0 + 0x88), 4,
          (int (*)(const void *, const void *))fn_802CCDC4);
    memset((char *)arg0 + 0x38, 0, 0x50);
    {
        int var_r26 = 0;
        int var_r25 = 0;
        int var_r27 = 0;
        char *var_r28 = (char *)arg0;
        int var_r25_2;
        int value;
        void *object;
        do {
            var_r25 = 0;
            var_r27 = 0;
            *(int *)(var_r28 + 0x38) = *(int *)((char *)arg0 + 0x30);
            *(int *)(var_r28 + 0x3C) = -1;
            *(int *)(var_r28 + 0x40) = 0;
            *(int *)(var_r28 + 0x44) = 0;
            goto loop_21_test;
loop_21_body:
            object = *(void **)((char *)*(void ***)((char *)arg0 + 0x90) + var_r27);
            value = ((int (*)(void *))((int (**)(void *))*(void **)object)[4])(object);
            if (var_r26 == value) {
                *(int *)(var_r28 + 0x40) = var_r25;
                var_r25_2 = var_r25 + 1;
                var_r27 = var_r25_2 * 4;
                *(int *)(var_r28 + 0x44) = var_r25_2;
                goto loop_23_test;
            }
            goto loop_21_inc;
loop_23_body:
            object = *(void **)((char *)*(void ***)((char *)arg0 + 0x90) + var_r27);
            value = ((int (*)(void *))((int (**)(void *))*(void **)object)[4])(object);
            if (var_r26 != value) goto loop_21_inc;
            var_r27 += 4;
            var_r25_2++;
            *(int *)(var_r28 + 0x44) += 1;
loop_23_test:
            if (var_r25_2 < *(int *)((char *)arg0 + 0x88)) goto loop_23_body;
            goto loop_21_inc;
loop_21_inc:
            var_r27 += 4;
            var_r25++;
loop_21_test:
            if (var_r25 < *(int *)((char *)arg0 + 0x88)) goto loop_21_body;
            var_r26++;
            var_r28 += 0x10;
        } while (var_r26 < 5);
    }
    {
        int index = 0;
        int recordOffset = 0;
        char *group;
        unsigned char *record;
        int type;
        int category;
        goto loop_41_test;
loop_41_body:
        record = *(unsigned char **)((char *)arg0 + 0x34) + recordOffset;
        type = getTextureSlotFilter(*(int *)(record + 0x10));
        category = 0;
        if (type == 1) category = 0;
        else if ((unsigned int)(type - 2) <= 1U) category = 1;
        else if (type == 4) category = 2;
        else if (type >= 5 && type <= 8) category = 3;
        else if (type == 9) category = 4;
        else Abend_Panic(lbl_8034BBC0, type);
        group = (char *)arg0 + category * 0x10 + 0x38;
        if (index < *(int *)group) *(int *)group = index;
        if (index + 1 > *(int *)(group + 4)) *(int *)(group + 4) = index + 1;
        recordOffset += 0x1C;
        index++;
loop_41_test:
        if (index < *(int *)((char *)arg0 + 0x30)) goto loop_41_body;
    }
    *(unsigned int *)((char *)arg0 + 8) |= 2;
}
#pragma pop
extern void releaseTextureRef(int);
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Clear a material list: release its material handles, detach and null its draw-entry objects, zero the entry count and clear the built flag. */ extern "C" void MlistClear(void *list) {
    int index;
    int byteOffset;
    int reset;
    char *materialEntry;
    /* Clear a material list: release each material handle in the 0x1C-byte entries at +0x34 (marking it invalid, -2), detach each draw-entry object in the pointer array at +0x90 via its virtual method0(1) and null the slots, then zero the object count at +0x88 and clear the built flag at +8. */
    index = 0;
    byteOffset = 0;
    reset = -2;
    while (index < *(int *)((char *)list + 0x30)) {
        materialEntry = *(char **)((char *)list + 0x34) + byteOffset;
        releaseTextureRef(*(int *)(materialEntry + 0x10));
        *(int *)(materialEntry + 0x10) = reset;
        byteOffset += 0x1C;
        index++;
    }
    byteOffset = 0;
    index = 0;
    reset = 0;
    while (byteOffset < *(int *)((char *)list + 0x88)) {
        void **drawEntries = *(void ***)((char *)list + 0x90);
        void *drawEntry = *(void **)((char *)drawEntries + index);
        if (drawEntry != 0)
            ((Dummy *)drawEntry)->method0(1);
        drawEntries = *(void ***)((char *)list + 0x90);
        byteOffset++;
        *(void **)((char *)drawEntries + index) = (void *)reset;
        index += 4;
    }
    *(int *)((char *)list + 0x88) = 0;
    *(int *)((char *)list + 8) &= ~2;
}
#pragma cplusplus reset

#pragma push
#pragma scheduling invalid_target
/* Append a draw-entry object to the material list's handle array at +0x90 and bump its count at +0x88. */ void MlistAddDrawEntry(void *materialList, int drawEntry) {
    /* Append a draw-entry object to the material list's handle array at +0x90, bumping the count at +0x88. */
    int *count = (int *)((char *)materialList + 0x88);
    int **entries = (int **)((char *)materialList + 0x90);
    (*entries)[(*count)++] = drawEntry;
}
#pragma pop
/* MlistSetEntryFlag: set bit 0x40 in a material-list entry's u16 flags at +0x12; a nonzero clearFlag clears it instead. Entries are 32 bytes in the table at +0x24. */ void fn_802CD33C(void *list, int entryIndex, int clearFlag) {
    /* RealName: MlistSetEntryFlag. Sets bit 0x40 in the u16 flags at +0x12 of
     * material-list entry entryIndex (32-byte entries in the table at +0x24);
     * a nonzero clearFlag clears the bit instead. */
    if (clearFlag != 0) {
        unsigned short *flags = (unsigned short *)(*(char **)((char *)list + 0x24) + (entryIndex << 5) + 0x12);
        *flags &= ~0x40;
    } else {
        unsigned short *flags = (unsigned short *)(*(char **)((char *)list + 0x24) + (entryIndex << 5) + 0x12);
        *flags |= 0x40;
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802CD37C(void *arg0, void *arg1, float *arg2, int arg3, float farg0, float farg1) {
    typedef struct { float x, y, z; } Vec3;
    typedef struct { float x, y, z, w; } Vec4;
    typedef struct { float m[9]; } Mtx33;
    typedef struct { Mtx33 r; Vec3 t; } Xform;
    typedef struct { unsigned char flags[0x64]; int handles[0x100]; } DrawCtx;

    float spC;
    unsigned char sp9;
    unsigned char sp8;
    int v;
    int i;
    int j;
    int idx;
    int n;
    int cnt1;
    void *entries;
    float id[12];
    Xform src;
    Xform inv;
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    Vec4 pair;
    float *p;
    DrawCtx *drawCtx;
    char *base;
    unsigned char *out;
    float t8;
    float t42;
    float t52;

    fn_801293C8(lbl_8034BBE0);
    gCurrentMlistContext = arg0;
    drawCtx = (DrawCtx *)gDrawContext;
    base = lbl_804C1480;
    id[0] = lbl_80564F58; id[1] = lbl_80564F5C; id[2] = lbl_80564F5C; id[3] = lbl_80564F5C;
    id[4] = lbl_80564F58; id[5] = lbl_80564F5C; id[6] = lbl_80564F5C; id[7] = lbl_80564F5C;
    id[8] = lbl_80564F58; id[9] = lbl_80564F5C; id[10] = lbl_80564F5C; id[11] = lbl_80564F5C;
    v = ((int (*)(void *))fn_802D0514)(id);
    drawCtx->handles[0] = v;

    p = arg2;
    {
        DrawCtx *q = drawCtx;
        for (i = 0; i < arg3; i++) {
            q->handles[1] = ((int (*)(void *))fn_802D0514)(p);
            p += 12;
            q = (DrawCtx *)((char *)q + 4);
        }
    }
    for (i = arg3; i < 0x100; i++) {
        drawCtx->handles[i] = v;
    }

    cnt1 = *(int *)((char *)arg0 + 0x10);
    entries = *(void **)((char *)arg0 + 0x14);
    src = *(Xform *)((void *(*)(void))DrawList_getCurrentMatrix)();
    *(Xform *)(base + 0x4190) = src;
    inv.r = src.r;
    {
        float t;
        t = inv.r.m[1]; inv.r.m[1] = inv.r.m[3]; inv.r.m[3] = t;
        t = inv.r.m[2]; inv.r.m[2] = inv.r.m[6]; inv.r.m[6] = t;
        t = inv.r.m[5]; inv.r.m[5] = inv.r.m[7]; inv.r.m[7] = t;
    }
    if (&inv.t == &src.t) {
        float x = src.t.z * src.r.m[2] + (src.t.x * src.r.m[0] + src.t.y * src.r.m[1]);
        float y = src.t.z * src.r.m[5] + (src.t.x * src.r.m[3] + src.t.y * src.r.m[4]);
        float z = src.t.z * src.r.m[8] + (src.t.x * src.r.m[6] + src.t.y * src.r.m[7]);
        inv.t.x = x;
        inv.t.y = y;
        inv.t.z = z;
    } else {
        float x = src.t.z * src.r.m[2] + (src.t.x * src.r.m[0] + src.t.y * src.r.m[1]);
        float y = src.t.z * src.r.m[5] + (src.t.x * src.r.m[3] + src.t.y * src.r.m[4]);
        float z = src.t.z * src.r.m[8] + (src.t.x * src.r.m[6] + src.t.y * src.r.m[7]);
        inv.t.x = x;
        inv.t.y = y;
        inv.t.z = z;
    }
    inv.t.x *= lbl_80564F60;
    inv.t.y *= lbl_80564F60;
    inv.t.z *= lbl_80564F60;

    ((void (*)(void *, void *, void *, void *))DrawList_getViewParams)(&lbl_8055FCD4, &lbl_8055D0A0, &lbl_8055D0A4, &spC);
    t8 = (lbl_8055D0A4 + lbl_8055D0A0) / (lbl_8055D0A4 - lbl_8055D0A0);
    t42 = lbl_80564F58 / lbl_8055FCD4;
    t52 = lbl_8055D0A4 * (lbl_80564F58 - t8);
    v2.x = lbl_80564F5C; v2.y = lbl_80564F5C; v2.z = lbl_80564F58 / spC;
    v1.x = lbl_80564F5C; v1.y = lbl_80564F5C; v1.z = t52;
    v0.x = t42; v0.y = t42; v0.z = t8;
    ((void (*)(void *, Vec4, Vec4, Vec4))fn_802CCBC0)(&inv.r, v0, v1, v2);

    drawCtx->flags[0] = 0x81;
    out = drawCtx->flags + 1;
    idx = 1;
    {
        Vec4 *e = (Vec4 *)entries;
        for (n = 0; n < cnt1; n++) {
            Vec4 cur = *e;
            Vec3 pos;
            unsigned char res;
            pos.x = cur.x;
            pos.y = cur.y;
            pos.z = cur.z;
            if (((int (*)(void *, void *, void *, float))isPointInViewVolume)(&pos, &sp9, &lbl_8055FCE0, cur.w) != 0) {
                res = sp9 ? 0x81 : 1;
                lbl_8055FCDC = res;
            } else {
                res = 0;
                lbl_8055FCDC = 0;
            }
            *out++ = res;
            e++;
            idx++;
        }
    }

    out = (idx + drawCtx->flags);
    {
        void *e2 = *(void **)((char *)arg0 + 0x1C);
        int cnt2 = *(int *)((char *)arg0 + 0x18);
        pair.x = src.t.x;
        pair.y = src.t.y;
        pair.z = src.t.z;
        pair.w = lbl_80564F5C;
        for (n = 0; n < cnt2; n++) {
            unsigned char res;
            if (drawCtx->flags[*(unsigned short *)((char *)e2 + 0xC)] != 0) {
                Vec4 pairCopy = pair;
                res = MlistTestEntryCullRadius(e2, (float *)&pairCopy, farg0, farg1);
            } else {
                res = 0;
            }
            *out++ = res;
            e2 = (char *)e2 + 0x20;
            idx++;
        }
    }

    {
        void *e3 = *(void **)((char *)arg0 + 0x24);
        int cnt3 = *(int *)((char *)arg0 + 0x20);
        int off = idx * 4;
        float *distOut = (float *)(base + 0x4000);
        out = drawCtx->flags + idx;
        for (i = 0; i < cnt3; i++) {
            if (*(unsigned short *)((char *)e3 + 0x12) == (drawCtx->flags[*(unsigned short *)((char *)e3 + 0x10)] & 0x7F)) {
                Vec4 cur = *(Vec4 *)e3;
                Vec3 pos;
                unsigned char res;
                pos.x = cur.x;
                pos.y = cur.y;
                pos.z = cur.z;
                if (((int (*)(void *, void *, void *, float))isPointInViewVolume)(&pos, &sp8, &lbl_8055FCE0, cur.w) != 0) {
                    res = sp8 ? 0x81 : 1;
                    lbl_8055FCDC = res;
                } else {
                    res = 0;
                    lbl_8055FCDC = 0;
                }
                *(float *)((char *)distOut + off) = lbl_8055FCE0;
                *out = res;
            } else {
                *out = 0;
            }
            off += 4;
            out++;
            e3 = (char *)e3 + 0x20;
        }
    }

    for (j = 0; j < *(int *)((char *)arg0 + 0x88); j++) {
        void *cb = (*(void ***)((char *)arg0 + 0x90))[j];
        ((void (*)(void *, void *))(*(void ***)cb)[3])(cb, arg0);
    }

    fn_801293DC(base);
    __AXDSPInitCallback_801293D0();
}
#pragma pop
/* Clear the current mlist context pointer once the scene's draw list has been submitted. */ void MlistClearCurrentContext(void) {
    /* Clear the current mlist context pointer once the scene's draw list has been submitted. */
    #define s_currentMlist gCurrentMlistContext
    s_currentMlist = 0;
    #undef s_currentMlist
}

/* Submit one object's 12-float model transform (3x3 rotation, position and
 * scale) to the shared draw-entry table and store the returned handle in
 * this object's slot of the draw context. objectList is unused. */
void MlistSetObjectDraw(void *objectList, int objectIndex, float *transform) {
    struct DrawContext {
        unsigned char objectFlags[0x64]; /* +0x00: per-object type/visibility flags */
        int drawHandles[0x100];          /* +0x64: draw-entry handle per object */
    };
    struct DrawContext *context = (struct DrawContext *)gDrawContext;
    context->drawHandles[objectIndex] = ((int (*)(float *))fn_802D0514)(transform);
}

extern unsigned char *lbl_8055DFC4;
extern int fn_802D0514(int);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Clear this object's per-object flag byte in the shared draw context (the same byte MlistIsObjectFlagged tests): drawContext's +0x10/+0x18 fields are bases into gDrawContext's flag array. */ void MlistClearObjectFlag(void *drawContext, int objectIndex) {
    /* Clear this object's per-object flag byte in the shared draw context, the
     * same byte MlistIsObjectFlagged tests. */
    int flagBase18 = *(int *)((char *)drawContext + 0x18);
    unsigned flagBase10 = *(int *)((char *)drawContext + 0x10);
    gDrawContext[objectIndex + flagBase18 + flagBase10 + 1] = 0;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Test whether the per-object flag byte for
 * `objectIndex` in the shared draw context is set (MlistClearObjectFlag clears that same
 * byte); object fields +0x10 and +0x18 are bases into the flag array. */
int MlistIsObjectFlagged(void *object, int objectIndex) {
    int offset18;
    int offset10;
    int flagIndex;
    unsigned char *flags;

    if (objectIndex < 0) {
        return 0;
    }
    offset18 = *(int *)((char *)object + 0x18);
    offset10 = *(int *)((char *)object + 0x10);
    flagIndex = objectIndex + offset18;
    flags = gDrawContext;
    flagIndex = flagIndex + offset10;
    return flags[flagIndex + 1] != 0;
}
#pragma pop

extern char lbl_8034BBEC[];
extern char lbl_804C1480[];
extern void fn_801293C8(void *);
extern void fn_801293E8(void *);
extern void fn_802D0610(int);
extern void DrawList_setupMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern int fn_802DB2A8(int);
extern void fn_802DB2B0(int);
extern void fn_802DB2A0(void);
extern void __AXDSPInitCallback_801293D0(void);
extern void fn_802D6B08(void *);
extern void fn_802CC550(int, float, float);
extern float lbl_80564F58;
extern float lbl_80564F5C;
extern float lbl_804C5480[];
#pragma cplusplus on
/* Dispatch slot 0x14 of an mlist object's vtable (a real C++ virtual call, so
 * the vtable pointer goes through r12). */
static inline void MlistCallV3(void *object, void *context) {
    class MlistObj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3(void *context);
    };
    ((MlistObj *)object)->v3(context);
}
#pragma cplusplus off
#pragma opt_propagation off
void fn_802CDB5C(int arg0) {
    #pragma opt_propagation off
    struct Item {
        unsigned short id;
        unsigned short type;
        unsigned short state;
        unsigned short pad;
        void *object;
    };
    struct {
        int context30;
        int context34;
        int context28;
        int context2C;
        struct Item cur;
        int pad;
        int config38;
        int config3C;
        int config40;
        int config44;
        float matrix[12];
    } work;
    char *record;
    char *itemBase;
    int outerEnd;
    int itemCount2;
    void *object;
    char *context;
    unsigned char *table;
    int outerIndex;
    unsigned int lastEntry;
    int recordId;
    int started;
    int itemCount;
    struct Item *item;
    int cursor;
    int callbackCount;
    int i;
    float *fxTable;
    char *config;
    int handle;
    int a, b, c, d, e, f, g, h;

    fn_801293C8(&lbl_8034BBEC);
    fn_801293E8(&lbl_804C1480);
    context = (char *)gCurrentMlistContext;
    config = context + arg0 * 0x10;
    a = *(int *)(context + 0x28);
    b = *(int *)(context + 0x2C);
    c = *(int *)(config + 0x38);
    d = *(int *)(config + 0x3C);
    e = *(int *)(config + 0x40);
    f = *(int *)(config + 0x44);
    g = *(int *)(context + 0x30);
    h = *(int *)(context + 0x34);
    table = lbl_8055DFC4;
    work.context28 = a;
    work.context2C = b;
    work.config38 = c;
    work.config3C = d;
    work.config40 = e;
    work.config44 = f;
    work.context30 = g;
    work.context34 = h;
    work.matrix[0] = lbl_80564F58;
    work.matrix[1] = lbl_80564F5C;
    work.matrix[2] = lbl_80564F5C;
    work.matrix[3] = lbl_80564F5C;
    work.matrix[4] = lbl_80564F58;
    work.matrix[5] = lbl_80564F5C;
    work.matrix[6] = lbl_80564F5C;
    work.matrix[7] = lbl_80564F5C;
    work.matrix[8] = lbl_80564F58;
    work.matrix[9] = lbl_80564F5C;
    work.matrix[10] = lbl_80564F5C;
    work.matrix[11] = lbl_80564F5C;

    handle = ((int (*)(float *, int, int, int, int, int, int, int, float))fn_802D0514)(
        work.matrix, work.context30, work.config44, work.config40,
        work.config3C, work.config38, work.context2C, work.context28,
        lbl_80564F58);
    fn_802D0610(handle);
    outerIndex = work.config38;
    fxTable = lbl_804C5480;
    record = (char *)work.context34 + outerIndex * 0x1C;
    *(int *)(table + 0x64) = handle;
    itemBase = (char *)work.context2C;
    outerEnd = work.config3C;
    lastEntry = 0;
    for (; outerIndex < outerEnd; record += 0x1C, outerIndex++) {
        int itemStart = *(int *)(record + 0x14);
        itemCount = *(int *)(record + 0x18) - itemStart;
        recordId = *(int *)(record + 0x10);
        item = (struct Item *)(itemBase + itemStart * 12);
        itemCount2 = itemCount * 2;
        started = 0;
        cursor = 0;
        callbackCount = 0;
        for (i = 0; i < itemCount; i++) {
            work.cur = *item++;
            if ((table[work.cur.id] & 0x7F) != work.cur.type)
                continue;
            if (started == 0) {
                started = 1;
                DrawList_setupMode2(recordId);
                cursor = fn_802DB2A8(itemCount2);
                if (cursor == 0) {
                    DrawList_RestoreNormalMode();
                    started = 0;
                    break;
                }
            }
            handle = *(int *)(table + work.cur.state * 4 + 0x64);
            if (lastEntry != (unsigned int)handle) {
                lastEntry = (unsigned int)handle;
                fn_802D0610(handle);
                cursor += 0x10;
                callbackCount++;
            }
            object = work.cur.object;
            fn_802D6B08(object);
            fn_802CC550(recordId, fxTable[work.cur.id],
                        *(float *)((char *)object + 8));
            cursor += 0x10;
            callbackCount++;
        }
        if (started != 0) {
            fn_802DB2B0(callbackCount);
            DrawList_RestoreNormalMode();
        }
    }
    fn_802DB2A0();
    __AXDSPInitCallback_801293D0();
    i = work.config40;
    callbackCount = work.config44;
    for (; i < callbackCount; i++) {
        object = (*(void ***)(context + 0x90))[i];
        MlistCallV3(object, context);
    }
}
#pragma opt_propagation reset
void mlistRelocatePointer(int *, int);
void mlistRelocatePointer1C(int *, int);
void fn_802CE290(int *, int);
void fn_802CE2A8(int *, int);
void fn_802CE2C0(int *, int);
void fn_802CE2D8(int *, int);
void fn_802CE2F0(int *, int);
#pragma scheduling on
void fn_802CDDC8(void *arg0, int arg1)
{
  volatile unsigned char *base = (unsigned char *) arg0;
  volatile unsigned char *rec;
  unsigned char t_1;
  unsigned char t_2;
  unsigned char t_3;
  unsigned char t_4;
  unsigned char t_5;
  unsigned char t_6;
  unsigned char t_7;
  unsigned char t_8;
  unsigned char t_9;
  unsigned char t_10;
  unsigned char t_11;
  unsigned char t_12;
  unsigned char t_13;
  unsigned char t_14;
  unsigned char t_15;
  unsigned char t_16;
  unsigned char t_17;
  unsigned char t_18;
  unsigned char t_19;
  unsigned char t_20;
  unsigned char t_21;
  unsigned char t_22;
  unsigned char t_23;
  unsigned char t_24;
  unsigned char t_25;
  unsigned char t_26;
  unsigned char t_27;
  unsigned char t_28;
  unsigned char t_29;
  unsigned char t_30;
  int i;
  int index;
  int offset;
    int __repair_offset_1;
  {
    long long a0 = base[0];
    unsigned char a1 = base[3];
    unsigned char a2 = base[1];
    unsigned char a3 = base[2];
    unsigned char a4 = base[4];
    unsigned char a5 = base[7];
    unsigned char a6 = base[5];
    unsigned char a7 = base[6];
    unsigned char a8 = base[8];
    unsigned char a9 = base[0xB];
    unsigned char a10 = base[9];
    unsigned char a11 = base[0xA];
    base[0] = a1; base[3] = a0; base[1] = a3; base[2] = a2;
    base[4] = a5; base[7] = a4; base[8] = a9; base[6] = a6;
    base[5] = a7; base[0xB] = a8; base[9] = a11; base[0xA] = a10;
  }
  t_1 = base[0x10];
  base[0x10] = base[0x13];
  base[0x13] = t_1;
  t_2 = base[0x11];
  base[0x11] = base[0x12];
  base[0x12] = t_2;
  t_3 = base[0x14];
  base[0x14] = base[0x17];
  base[0x17] = t_3;
  t_4 = base[0x15];
  base[0x15] = base[0x16];
  base[0x16] = t_4;
  t_5 = base[0x18];
  base[0x18] = base[0x1b];
  base[0x1b] = t_5;
  t_6 = base[0x19];
  base[0x19] = base[0x1a];
  base[0x1a] = t_6;
  t_7 = base[0x1c];
  base[0x1c] = base[0x1f];
  base[0x1f] = t_7;
  t_8 = base[0x1d];
  base[0x1d] = base[0x1e];
  base[0x1e] = t_8;
  t_9 = base[0x20];
  base[0x20] = base[0x23];
  base[0x23] = t_9;
  t_10 = base[0x21];
  base[0x21] = base[0x22];
  base[0x22] = t_10;
  t_11 = base[0x24];
  base[0x24] = base[0x27];
  base[0x27] = t_11;
  t_12 = base[0x25];
  base[0x25] = base[0x26];
  base[0x26] = t_12;
  t_13 = base[0x28];
  base[0x28] = base[0x2b];
  base[0x2b] = t_13;
  t_14 = base[0x29];
  base[0x29] = base[0x2a];
  base[0x2a] = t_14;
  t_15 = base[0x2c];
  base[0x2c] = base[0x2f];
  base[0x2f] = t_15;
  t_16 = base[0x2d];
  base[0x2d] = base[0x2e];
  base[0x2e] = t_16;
  t_17 = base[0x30];
  base[0x30] = base[0x33];
  base[0x33] = t_17;
  t_18 = base[0x31];
  base[0x31] = base[0x32];
  base[0x32] = t_18;
  t_19 = base[0x34];
  base[0x34] = base[0x37];
  base[0x37] = t_19;
  t_20 = base[0x35];
  base[0x35] = base[0x36];
  base[0x36] = t_20;
  rec = base + 0x38;
  for (i = 4; i != 0; --i)
  {
    t_21 = rec[0x0];
    rec[0x0] = rec[0x3];
    rec[0x3] = t_21;
    t_20 = rec[0x1];
    rec[0x1] = rec[0x2];
    rec[0x2] = t_20;
    t_20 = rec[0x4];
    rec[0x4] = rec[0x7];
    rec[0x7] = t_20;
    t_20 = rec[0x5];
    rec[0x5] = rec[0x6];
    rec[0x6] = t_20;
    t_20 = rec[0x8];
    rec[0x8] = rec[0xb];
    rec[0xb] = t_20;
    t_20 = rec[0x9];
    rec[0x9] = rec[0xa];
    rec[0xa] = t_20;
    t_20 = rec[0xc];
    rec[0xc] = rec[0xf];
    rec[0xf] = t_20;
    t_20 = rec[0xd];
    rec[0xd] = rec[0xe];
    rec[0xe] = t_20;
    t_20 = rec[0x10];
    rec[0x10] = rec[0x13];
    rec[0x13] = t_20;
    t_20 = rec[0x11];
    rec[0x11] = rec[0x12];
    rec[0x12] = t_20;
    rec += 0x14;
  }

  t_22 = base[0x88]; base[0x88] = base[0x8b]; base[0x8b] = t_22;
  t_23 = base[0x89]; base[0x89] = base[0x8a]; base[0x8a] = t_23;
  t_24 = base[0x8c]; base[0x8c] = base[0x8f]; base[0x8f] = t_24;
  t_25 = base[0x8d]; base[0x8d] = base[0x8e]; base[0x8e] = t_25;
  t_26 = base[0x90]; base[0x90] = base[0x93]; base[0x93] = t_26;
  t_27 = base[0x91]; base[0x91] = base[0x92]; base[0x92] = t_27;
  mlistRelocatePointer((int *) (base + 0x14), arg1);
  mlistRelocatePointer1C((int *) (base + 0x1C), arg1);
  fn_802CE290((int *) (base + 0x24), arg1);
  fn_802CE2A8((int *) (base + 0x2C), arg1);
  offset = 0;
  index = 0;
  while (index < (*((int *) (base + 0x28))))
  {
    rec = (*((unsigned char **) (base + 0x2C))) + offset;
    t_28 = rec[0x0];
    rec[0x0] = rec[0x1];
    rec[0x1] = t_28;
    t_27 = rec[0x2];
    rec[0x2] = rec[0x3];
    rec[0x3] = t_27;
    t_27 = rec[0x4];
    rec[0x4] = rec[0x5];
    rec[0x5] = t_27;
    t_27 = rec[0x6];
    rec[0x6] = rec[0x7];
    rec[0x7] = t_27;
    t_27 = rec[0x8];
    rec[0x8] = rec[0xb];
    rec[0xb] = t_27;
    t_27 = rec[0x9];
    rec[0x9] = rec[0xa];
    rec[0xa] = t_27;
    fn_802CE2C0((int *) (rec + 8), arg1);
    offset += 0xC;
    index++;
  }

  fn_802CE2D8((int *) (base + 0x34), arg1);
  index = 0;
  __repair_offset_1 = 0;
  while (index < (*((int *) (base + 0x30))))
  {
    rec = (*((unsigned char **) (base + 0x34))) + __repair_offset_1;
    t_29 = rec[0x14];
    rec[0x14] = rec[0x17];
    rec[0x17] = t_29;
    t_27 = rec[0x15];
    rec[0x15] = rec[0x16];
    rec[0x16] = t_27;
    t_27 = rec[0x18];
    rec[0x18] = rec[0x1b];
    rec[0x1b] = t_27;
    t_27 = rec[0x19];
    rec[0x19] = rec[0x1a];
    rec[0x1a] = t_27;
    *((int *) (rec + 0x10)) = -2;
    __repair_offset_1 += 0x1C;
    index++;
  }

  fn_802CE2F0((int *) (base + 0x90), arg1);
  index = 0;
  offset = 0;
  while (index < (*((int *) (base + 0x88))))
  {
    rec = (*((unsigned char **) (base + 0x90))) + offset;
    t_30 = ((unsigned char *) rec)[0x0];
    rec[0x0] = ((unsigned char *) rec)[0x3];
    rec[0x3] = t_30;
    t_27 = ((unsigned char *) rec)[0x1];
    rec[0x1] = ((unsigned char *) rec)[0x2];
    rec[0x2] = t_27;
    offset += 4;
    index++;
  }

  *((int *) (base + 8)) |= 1;
}
#pragma scheduling invalid_target
/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */
void mlistRelocatePointer(int *value, int delta) {
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

void mlistRelocatePointer1C(int *value, int delta) {
    /* Relocate the non-null pointer field at model-list header offset 0x1C by adding delta; a zero/null field is left unchanged. */
    int cur = *value;
    if (cur != 0) {
        *value = cur + delta;
    }
}

/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */ void fn_802CE290(int *value, int delta) {
    /* Add delta to *value (rebasing a stored pointer/handle), leaving a zero (null) sentinel unchanged. */
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */ void fn_802CE2A8(int *value, int delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */ void fn_802CE2C0(int *value, int delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */ void fn_802CE2D8(int *value, int delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* Relocate an embedded mlist pointer while its data is byte-swapped/converted: add delta, but leave a zero (null) field untouched. */ void fn_802CE2F0(int *value, int delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    int ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

