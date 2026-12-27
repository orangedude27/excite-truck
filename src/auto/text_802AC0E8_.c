// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sAnimViewerCount;
extern int sAnimViewerIndex;
extern int sAnimViewerTimerStart;
extern int sAnimViewerTimerFrozen;
extern signed char sAnimViewerPaused;
extern const char HEX_COLOR_FORMAT;
extern const char sAnimTimeKey;
extern float sZeroF;
extern double atof(const char *);
extern int KERNEL_GetTimeMs(void);
extern int sscanf(const char *, const char *, ...);

/* One symbol-table record used by the animation parser: a type tag, a name and the resolved id. */
typedef struct AnimSymbolEntry {
    int type;
    const char *name;
    int value;
} AnimSymbolEntry;

#pragma scheduling invalid_target
/* RealName: Anim_FindSymbolEntry. Walk the animation symbol table (a list of
   12-byte { type, name, value } records ended by a zero type) and return the
   entry whose type tag and name both match, or 0 if none does. */
/* Anim_FindSymbolEntry: walk the {type, name, value} symbol table (terminated by type 0) and return the entry whose type tag and name both match, or 0. */ void *findAnimSymbol(void *symbol, const char *name, int type) {
    if (symbol == 0)
        return 0;
    while (((AnimSymbolEntry *)symbol)->type != 0) {
        if (((AnimSymbolEntry *)symbol)->type == type && strcmp(((AnimSymbolEntry *)symbol)->name, name) == 0)
            return symbol;
        symbol = (char *)symbol + 0xC;
    }
    return 0;
}
/* Parses a "#%x" hex color string into an integer, or -1 on failure. */
/* Parses a "#%x" hex color string into an integer, or -1 on failure. */ int parseHexColorCode(const char *hexString) {
    int value;
    value = 0;
    if (sscanf(hexString, &HEX_COLOR_FORMAT, &value) == 1)
        return value;
    return -1;
}
#pragma scheduling on
extern char *strstr(const char *, const char *);
extern int justifyAlignTable[];
struct AcTable { int w[24]; };
#pragma use_lmw_stmw off
int parseTextJustify(const char *justify, int unused) {
    /* Parse a text "justify" attribute into an alignment bitmask.
       justifyAlignTable is a table of 12-byte { substring, flagBit, horizontal } records:
       left=1, right=2, center=4 (horizontal); top=8, middle=0x10, baseline=0x20,
       bottom=0x40 (vertical). Missing an axis defaults to center (4) / middle (0x10). */
    struct AcTable entries;
    int alignFlags = 0;
    int sawHorizontal = 0;
    int sawVertical = 0;
    entries = *(struct AcTable *)justifyAlignTable;
    {
        struct JustifyEntry { const char *name; int flag; unsigned char horizontal; unsigned char pad[3]; };
        struct JustifyEntry *entry = (struct JustifyEntry *)&entries;
        while (entry->name != 0) {
            if (strstr(justify, entry->name) != 0) {
                int masked = alignFlags & 7;
                unsigned char horizontal = entry->horizontal;
                if (horizontal != 0) masked = alignFlags & ~7;
                alignFlags = masked | entry->flag;
                sawHorizontal = (sawHorizontal != 0 || horizontal != 0);
                sawVertical = (sawVertical != 0 || horizontal == 0);
            }
            entry++;
        }
    }
    if (sawHorizontal == 0) alignFlags |= 4;
    if (sawVertical == 0) alignFlags |= 0x10;
    return alignFlags;
}
#pragma use_lmw_stmw on
#pragma cplusplus on
/* Read the float attribute `keyString` of the attribute set `attrSet`: when the set exists and
 * holds that key, store its value through outFloat and return 1; otherwise leave *outFloat
 * alone and return 0.  fn_802AC4A8 uses this to let an animation override its length with its
 * "__anim_end__" attribute. */
extern "C" int readFloatAttribute(void **attrSet, int keyString, float *outFloat) {
    /* attribute set: vtable+0xC = hasEntry(key), vtable+0x24 = getFloat(key) */
    struct AttributeSet {
        virtual void v0();
        virtual int hasEntry(const char *key);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual float getFloat(const char *key);
    };
    if (attrSet != 0 && ((AttributeSet *)attrSet)->hasEntry((const char *)keyString) != 0) {
        if (outFloat != 0) {
            *outFloat = ((AttributeSet *)attrSet)->getFloat((const char *)keyString);
        }
        return 1;
    }
    return 0;
}

#pragma push
#pragma processor 750
#pragma cplusplus on
/* Read a segment's "t" (time) attribute: resolve its string through the root attribute set's
   float entries (or atof). A leading '+' makes the value relative to baseTime; otherwise the
      attribute is an absolute start time counted from zero. Returns baseTime (or 0) when the
   segment has no "t" attribute. */
/* Read a segment's "t" (time) attribute and return its start time: a leading '+' makes it relative to baseTime, otherwise it is absolute; falls back to baseTime (or 0) when the attribute is missing. */ extern "C" float animGetStartTime(void *segment, void *root, float *baseTime) {
    struct SegmentAttrs {
        virtual void v0();
        virtual int hasKey(const char *);
        virtual void v2();
        virtual char *getKey(const char *);
    };
    struct RootAttrs {
        virtual void v0();
        virtual int hasEntry(const char *);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual float getFloat(const char *);
    };

    float fallbackTime;
    float startTime;
    char *timeValue;

    if (baseTime != 0) {
        fallbackTime = *baseTime;
    } else {
        fallbackTime = sZeroF;
    }

    if (((SegmentAttrs *)segment)->hasKey(&sAnimTimeKey) != 0) {
        timeValue = ((SegmentAttrs *)segment)->getKey(&sAnimTimeKey);
        startTime = sZeroF;
        if (*timeValue == '+') {
            startTime = fallbackTime;
            timeValue++;
        }
        if (root != 0 && ((RootAttrs *)root)->hasEntry(timeValue) != 0) {
            startTime += ((RootAttrs *)root)->getFloat(timeValue);
        } else {
            startTime += (float)atof(timeValue);
        }
        return startTime;
    }
    return fallbackTime;
}
#pragma pop
#pragma cplusplus off

extern float animGetStartTime(void *, void *, float *);
/* Read a segment's "t" (time) attribute as an offset from the previous segment's start.
   Forwards to animGetStartTime (the time-attribute reader), which resolves named times via
   the root attribute set and applies a leading '+' as a relative offset to baseTime. */
/* Reads a segment's "t" (time) attribute as a start time relative to baseTime, forwarding to animGetStartTime. */ float Anim_GetRelativeStartTime(void *segment, void *root, float *baseTime) {
    return animGetStartTime(segment, root, baseTime);
}

/* Initialize the animation state globals (count/index/timestamps and playback flag). */
/* Reset the anim-viewer state: zero the count and slot index, freeze/start the timer, and pause playback (paused = 1). */ void initAnimationState(void) {
    sAnimViewerCount = 0;
    sAnimViewerTimerStart = KERNEL_GetTimeMs();
    sAnimViewerTimerFrozen = 0;
    sAnimViewerIndex = 0;
    sAnimViewerPaused = 1;
}

void clearAnimViewerTable(void) {
    /* Reset the loaded-animation count to zero, emptying the animation table. */
    sAnimViewerCount = 0;
}

__declspec(section ".sdata") extern char lbl_8055CCC0[], lbl_8055CCC8[], lbl_8055CCD0[], lbl_8055CCD8[], lbl_8055CCE0[], lbl_8055CCE8[], lbl_8055CCF0[];
__declspec(section ".sdata") extern char lbl_8055CCF8[], lbl_8055CCFC[], lbl_8055CD04[], lbl_8055CD0C[], lbl_8055CD14[], lbl_8055CD20[], lbl_8055CD28[];
__declspec(section ".sdata") extern char lbl_8055CD30[], lbl_8055CD38[], lbl_8055CD40[], lbl_8055CD48[], lbl_8055CD50[], lbl_8055CD58[], lbl_8055CD60[];
extern float lbl_80564AB4, lbl_80564AB8, lbl_80564ABC, lbl_80564AC0, lbl_80564AC4, lbl_80564AC8;
#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma use_lmw_stmw off
int fn_802AC4A8(const char *name, int table)
{
    typedef struct { float x, y, z; } LVec3;
    typedef struct { float x, y; } __attribute__((aligned(8))) LVec2;
    typedef union { float f; int i; char *s; } LWord;
    typedef struct { int type; int f4; int f8; void *ptr; LWord w[6]; } LRec;
    typedef struct { float start; LVec3 scale; float alpha; LVec3 pos; float rot[4]; int f30; int f34; } LSeg;
    typedef struct { int id; int count; LSeg *segs; } LGroup;
    typedef struct { char name[0x18]; int refs; int numRecs; LRec *recs; int numGroups; LGroup *groups; float length; } LAnim;
    typedef int (*HasFn)(void *, const char *);
    typedef void *(*AtFn)(void *, int);
    typedef char *(*NameFn)(void *);
    typedef char *(*StrFn)(void *, const char *);
    typedef char *(*StrDefFn)(void *, const char *, const char *);
    typedef int (*IntFn)(void *, const char *);
    typedef int (*IntDefFn)(void *, const char *, int);
    typedef float (*FltFn)(void *, const char *);
    typedef float (*FltDefFn)(void *, const char *, float);
    typedef LVec3 (*Vec3Fn)(void *, const char *);
    typedef LVec3 (*Vec3DefFn)(void *, const char *, LVec3);
    typedef LVec2 (*Vec2Fn)(void *, const char *);
    typedef LVec2 (*Vec2DefFn)(void *, const char *, LVec2);
    typedef int (*LookupFn)(void *, const char *, const char *);
    extern void *operatorNew(int, void *, void *);
    extern void *operatorNewArray(int, void *);
    extern void *getValueFile(const char *);
    extern void releaseValueFile(void *);
    extern void *memset(void *, int, int);
    extern int strcmp(const char *, const char *);
    extern int sscanf(const char *, const char *, ...);
    extern int parseHexColorCode(const char *);
    extern int parseTextJustify(const char *, int);
    extern int readFloatAttribute(void **, int, float *);
    extern void *findAnimSymbol(void *, const char *, int);
    extern void *mrModelCreateFromPath(int, int, int);
    extern void *loadFontTexture(const char *);
    extern void Abend_Log(const char *, ...);
    extern void Abend_Panic(const char *, ...);
    extern float animGetStartTime(void *, void *, float *);
    extern float Anim_GetRelativeStartTime(void *, void *, float *);
    extern void *constructNewArray(void *, void *, void *, int, int);
    extern double mslSqrt(double);
    extern float PSVECDotProduct(const LVec3 *, const LVec3 *);
    extern double sin(double);
    extern double cos(double);
    extern void animSegElementNoopInit(void);
    extern void *sAnimViewerAnims[];
    extern void *sAnimViewerCount;
    extern char lbl_80349E38[];
    extern float s_floatEpsilon[];
    extern int sEmptyName;
    char *str = lbl_80349E38;
    LAnim *anim;
    void *set;
    void *root;
    void *e;
    void *records[64];
    void *groupsSrc[64];
    void *segSrc[128];
    int numRecs, numGroups, i, k, n;
    char *dst;
    const char *src;
    char c;

    anim = (LAnim *)((void *(*)(int, void *))operatorNew)(0x30, lbl_8055CCC0);
    memset(anim, 0, 0x30);
    anim->refs = 1;
    src = name;
    dst = anim->name;
    n = 0x18;
    goto copy;
check:
    if (--n > 0)
        goto copy;
    dst[-1] = 0;
    goto copied;
copy:
    c = *src++;
    *dst++ = c;
    if (c != 0)
        goto check;
copied:
    set = getValueFile(name);
    if (((HasFn)(*(void ***)set)[4])(set, str + 0xC))
        root = ((StrFn)(*(void ***)set)[2])(set, str + 0xC);
    else
        root = 0;

    numRecs = 0;
    numGroups = 0;
    for (i = 0; (e = ((AtFn)(*(void ***)set)[3])(set, i)) != 0; i++) {
        if (strcmp(((NameFn)(*(void ***)e)[2])(e), lbl_8055CCC8) == 0) {
            records[numRecs++] = e;
        } else if (strcmp(((NameFn)(*(void ***)e)[2])(e), lbl_8055CCD0) == 0) {
            groupsSrc[numGroups++] = e;
        }
    }
    anim->numRecs = numRecs;
    anim->recs = operatorNewArray(numRecs * 0x28, str + 0x18);
    anim->numGroups = numGroups;
    anim->groups = operatorNewArray(numGroups * 0xC, str + 0x24);

    {
        float scale = lbl_80564AB8;
        float zero = sZeroF;
    for (k = 0; k < numRecs; k++) {
        LRec *rec;
        char *type;
        void *ent;
        e = records[k];
        rec = &anim->recs[k];
        type = ((StrFn)(*(void ***)e)[5])(e, lbl_8055CCD8);
        memset(rec, 0, 0x28);
        if (strcmp(type, lbl_8055CCE0) == 0) {
            LVec3 def3, v3;
            volatile LVec2 def2;
            volatile LVec2 p;
            char *sub;
            int model;
            rec->type = 2;
            model = (int)((StrFn)(*(void ***)e)[5])(e, lbl_8055CCE0);
            ent = findAnimSymbol((void *)table, (char *)model, 4);
            if (ent != 0)
                model = ((int *)ent)[2];
            rec->ptr = mrModelCreateFromPath(model, 0, 0);
            rec->w[0].f = ((FltDefFn)(*(void ***)e)[10])(e, lbl_8055CCE8, lbl_80564AB4);
            def3.x = zero;
            def3.y = zero;
            def3.z = zero;
            v3 = ((Vec3DefFn)(*(void ***)e)[14])(e, lbl_8055CCF0, def3);
            rec->w[1].f = v3.x;
            rec->w[2].f = v3.y;
            rec->w[3].f = v3.z;
            def2.x = zero;
            def2.y = zero;
            p = ((Vec2DefFn)(*(void ***)e)[16])(e, lbl_8055CCF8, def2);
            rec->w[1].f += p.x;
            rec->w[2].f -= p.y;
            rec->w[4].i = ((IntDefFn)(*(void ***)e)[8])(e, lbl_8055CCFC, -1);
            rec->w[5].i = 0;
            sub = ((StrDefFn)(*(void ***)e)[6])(e, str + 0x30, 0);
            if (sub != 0) {
                ent = findAnimSymbol((void *)table, sub, 3);
                if (ent != 0)
                    rec->f4 = ((int *)ent)[2];
                ent = findAnimSymbol((void *)table, sub, 5);
                if (ent != 0)
                    rec->f8 = ((int *)ent)[2];
                ent = findAnimSymbol((void *)table, sub, 2);
                if (ent != 0)
                    rec->w[5].i = ((int *)ent)[2];
                else
                    Abend_Log(str + 0x40, sub);
            }
        } else if (strcmp(type, lbl_8055CD04) == 0) {
            rec->type = 1;
            if (strcmp(str + 0x60, ((StrFn)(*(void ***)e)[5])(e, lbl_8055CD0C)) != 0) {
                rec->ptr = loadFontTexture(((StrFn)(*(void ***)e)[5])(e, lbl_8055CD0C));
                rec->w[2].f = ((FltDefFn)(*(void ***)e)[10])(e, lbl_8055CCE8, lbl_80564AB4);
            } else {
                rec->ptr = loadFontTexture(str + 0x6C);
                rec->w[2].f = scale * ((FltDefFn)(*(void ***)e)[10])(e, lbl_8055CCE8, lbl_80564AB4);
            }
            rec->w[1].i = parseHexColorCode(((StrDefFn)(*(void ***)e)[6])(e, lbl_8055CD14, (const char *)&sEmptyName));
            rec->w[0].i = parseTextJustify(((StrDefFn)(*(void ***)e)[6])(e, lbl_8055CD20, str + 0x78), 0);
            rec->w[3].s = ((StrFn)(*(void ***)e)[5])(e, lbl_8055CD04);
            if (*rec->w[3].s == '#') {
                ent = findAnimSymbol((void *)table, rec->w[3].s + 1, 3);
                if (ent != 0)
                    rec->f4 = ((int *)ent)[2];
                ent = findAnimSymbol((void *)table, rec->w[3].s + 1, 5);
                if (ent != 0)
                    rec->f8 = ((int *)ent)[2];
                ent = findAnimSymbol((void *)table, rec->w[3].s + 1, 1);
                if (ent != 0)
                    rec->w[3].i = ((int *)ent)[2];
                else
                    Abend_Log(str + 0x88, rec->w[3].s + 1);
            }
        } else {
            Abend_Panic(str + 0xA4, type);
        }
    }
    }

    {
        float degToRad = lbl_80564ABC;
        float zero = sZeroF;
        float half = lbl_80564AC0;
        float one = lbl_80564AB4;
        float cx = lbl_80564AC4;
        float cy = lbl_80564AC8;
        const char *layerKey = lbl_8055CD30;
        const char *layerTable = str + 0xDC;
    for (k = 0; k < numGroups; k++) {
        LGroup *grp;
        volatile LVec2 def2;
        volatile LVec2 origin;
        float base;
        int numSegs;
        int j;
        e = groupsSrc[k];
        grp = &anim->groups[k];
        grp->id = ((IntFn)(*(void ***)e)[7])(e, str + 0xC4);
        def2.x = zero;
        def2.y = zero;
        origin = ((Vec2DefFn)(*(void ***)e)[16])(e, lbl_8055CCF8, def2);
        base = animGetStartTime(e, root, 0);
        numSegs = 0;
        {
            void *s;
            for (i = 0; (s = ((AtFn)(*(void ***)e)[24])(e, i)) != 0; i++) {
                if (strcmp(((NameFn)(*(void ***)s)[2])(s), lbl_8055CD28) == 0)
                    segSrc[numSegs++] = s;
            }
        }
        grp->count = numSegs;
        grp->segs = constructNewArray(operatorNewArray(numSegs * 0x38 + 0x10, str + 0xD0), (void *)animSegElementNoopInit, 0, 0x38, numSegs);
        {
            float ox = origin.x;
            float oy = origin.y;
            for (j = 0; j < numSegs; j++) {
            LSeg *seg = &grp->segs[j];
            LSeg *prev = j > 0 ? &grp->segs[j - 1] : 0;
            void *s = segSrc[j];
            seg->start = base + Anim_GetRelativeStartTime(s, root, (float *)prev);
            if (((HasFn)(*(void ***)s)[3])(s, lbl_8055CD38)) {
                LVec3 axis;
                float d;
                float ang = degToRad * ((FltDefFn)(*(void ***)s)[10])(s, lbl_8055CD38, sZeroF);
                axis.x = zero;
                axis.y = zero;
                axis.z = -ang;
                d = PSVECDotProduct(&axis, &axis);
                if (!((float)__fabs(d) <= s_floatEpsilon[0])) {
                    float len = mslSqrt(d);
                    float h = half * len;
                    float sn = sin(h);
                    float cs = cos(h);
                    float sc = sn / len;
                    seg->rot[0] = axis.x * sc;
                    seg->rot[1] = axis.y * sc;
                    seg->rot[2] = axis.z * sc;
                    seg->rot[3] = cs;
                } else {
                    seg->rot[0] = zero;
                    seg->rot[1] = zero;
                    seg->rot[2] = zero;
                    seg->rot[3] = one;
                }
            } else {
                char *q = ((StrDefFn)(*(void ***)s)[6])(s, lbl_8055CD40, lbl_8055CD48);
                if (sscanf(q, str + 0xF8, &seg->rot[0], &seg->rot[1], &seg->rot[2], &seg->rot[3]) != 4)
                    Abend_Panic(str + 0x104, q, name);
            }
            if (((HasFn)(*(void ***)s)[3])(s, lbl_8055CCF8)) {
                volatile LVec2 v;
                v = ((Vec2Fn)(*(void ***)s)[15])(s, lbl_8055CCF8);
                v.x += ox;
                v.y += oy;
                seg->pos.x = v.x - cx;
                seg->pos.y = cy - v.y;
                seg->pos.z = zero;
            } else if (((HasFn)(*(void ***)s)[3])(s, lbl_8055CCF0)) {
                LVec3 p;
                p = ((Vec3Fn)(*(void ***)s)[13])(s, lbl_8055CCF0);
                seg->pos.x = p.x;
                seg->pos.y = p.y;
                seg->pos.z = p.z;
                seg->pos.x += ox - cx;
                seg->pos.y += cy - oy;
            } else {
                LVec3 zv;
                LVec3 *from;
                if (prev != 0) {
                    from = &prev->pos;
                } else {
                    zv.x = zero;
                    zv.y = zero;
                    zv.z = zero;
                    from = &zv;
                }
                seg->pos.x = from->x;
                seg->pos.y = from->y;
                seg->pos.z = from->z;
            }
            if (((HasFn)(*(void ***)s)[3])(s, lbl_8055CD50)) {
                LVec3 p;
                p = ((Vec3Fn)(*(void ***)s)[13])(s, lbl_8055CD50);
                seg->scale.x = p.x;
                seg->scale.y = p.y;
                seg->scale.z = p.z;
            } else if (((HasFn)(*(void ***)s)[3])(s, lbl_8055CCE8)) {
                float f = ((FltFn)(*(void ***)s)[9])(s, lbl_8055CCE8);
                seg->scale.x = f;
                seg->scale.y = f;
                seg->scale.z = f;
            } else if (prev != 0) {
                seg->scale.x = prev->scale.x;
                seg->scale.y = prev->scale.y;
                seg->scale.z = prev->scale.z;
            } else {
                seg->scale.x = one;
                seg->scale.y = one;
                seg->scale.z = one;
            }
            seg->alpha = ((FltDefFn)(*(void ***)s)[10])(s, lbl_8055CD58, prev != 0 ? prev->alpha : lbl_80564AB4);
            {
                int dflt = prev != 0 ? prev->f30 : 0;
                seg->f30 = ((HasFn)(*(void ***)s)[3])(s, layerKey) ? ((LookupFn)(*(void ***)s)[21])(s, layerKey, layerTable) : dflt;
            }
            seg->f34 = ((IntDefFn)(*(void ***)s)[8])(s, lbl_8055CD60, prev != 0 ? prev->f34 : 0);
            }
        }
    }
    }

    if (((HasFn)(*(void ***)set)[4])(set, str + 0x128)) {
        void *g = ((StrFn)(*(void ***)set)[2])(set, str + 0x128);
        LVec3 off;
        float sc, sa;
        if (((HasFn)(*(void ***)g)[3])(g, lbl_8055CCF8)) {
            volatile LVec2 v;
            v = ((Vec2Fn)(*(void ***)g)[15])(g, lbl_8055CCF8);
            off.z = sZeroF;
            off.x = v.x;
            off.y = -v.y;
        } else if (((HasFn)(*(void ***)g)[3])(g, lbl_8055CCF0)) {
            LVec3 p;
            p = ((Vec3Fn)(*(void ***)g)[13])(g, lbl_8055CCF0);
            off.x = p.x;
            off.y = p.y;
            off.z = p.z;
        } else {
            off.x = sZeroF;
            off.y = sZeroF;
            off.z = sZeroF;
        }
        sc = ((FltDefFn)(*(void ***)g)[10])(g, lbl_8055CCE8, lbl_80564AB4);
        sa = ((FltDefFn)(*(void ***)g)[10])(g, lbl_8055CD58, lbl_80564AB4);
        for (k = 0; k < numGroups; k++) {
            LGroup *grp = &anim->groups[k];
            int j;
            for (j = 0; j < grp->count; j++) {
                LSeg *seg = &grp->segs[j];
                seg->pos.x += off.x;
                seg->pos.y += off.y;
                seg->pos.z += off.z;
                seg->scale.x *= sc;
                seg->scale.y *= sc;
                seg->scale.z *= sc;
                seg->alpha *= sa;
            }
        }
    }
    anim->length = sZeroF;
    for (k = 0; k < anim->numGroups; k++) {
        LGroup *grp = &anim->groups[k];
        float last = grp->segs[grp->count - 1].start;
        float len = anim->length;
        anim->length = len > last ? len : last;
    }
    readFloatAttribute(root, (int)(str + 0x13C), &anim->length);
    releaseValueFile(set);
    sAnimViewerAnims[(int)sAnimViewerCount] = anim;
    sAnimViewerCount = (char *)sAnimViewerCount + 1;
    return (int)anim;
}
#pragma pop
extern float lbl_80564ACC;
extern float sCurrentGameTime;
extern int lbl_8055CD70;
extern char lbl_80349FA4[];
extern void evaluateAnimAtTime(void *, int, float);
extern int strcmp(const char *, const char *);
extern float sCurrentGameTime;
extern int lbl_8055CD70;
extern char lbl_80349FB0[];
extern void Abend_Log(const char *, ...);
extern void *operatorNew(int, void *, void *);
extern void *operatorNewArray(int, void *);
extern int fn_802AC4A8(const char *, int);
extern void fn_80128668(void *);
extern void freeNewArrayBlock(void *);
extern void releaseFontBlock(void *);
extern void MRModel_ReleaseModel(void *);
/* No-op element constructor: the array builder constructNewArray calls it once per
 * 0x38-byte LSeg record while building an animation group's segment array. */
/* No-op per-element constructor invoked by constructNewArray for each 0x38-byte animation segment record. */ void animSegElementNoopInit(void) {}

/* Release a resource object: decrement its refcount, and on last reference destroy child records/groups and free owned allocations. */ void releaseAnimViewerResource(void *arg0) {
    struct Record {
        int type;
        int pad4;
        int pad8;
        void *ptr;
        int pad10[6];
    };
    struct Group {
        int pad0;
        int pad4;
        void *ptr;
    };
    int refCount;
    int i;

    /* Release a resource object: decrement its refcount, and on last reference
       destroy child records/groups and free owned allocations. */
    refCount = *(int *)((char *)arg0 + 0x18) - 1;
    *(int *)((char *)arg0 + 0x18) = refCount;
    if (refCount <= 0) {
        sAnimViewerCount = (char *)sAnimViewerCount - 1;
        for (i = 0; i < *(int *)((char *)arg0 + 0x1C); i++) {
            if ((*(struct Record **)((char *)arg0 + 0x20))[i].type == 1) {
                releaseFontBlock((*(struct Record **)((char *)arg0 + 0x20))[i].ptr);
            } else if ((*(struct Record **)((char *)arg0 + 0x20))[i].type == 2) {
                MRModel_ReleaseModel((*(struct Record **)((char *)arg0 + 0x20))[i].ptr);
            }
        }

        for (i = 0; i < *(int *)((char *)arg0 + 0x24); i++) {
            void *ptr = (*(struct Group **)((char *)arg0 + 0x28))[i].ptr;
            if (ptr != 0) {
                freeNewArrayBlock((char *)ptr - 0x10);
            }
        }

        if (*(void **)((char *)arg0 + 0x20) != 0) {
            freeNewArrayBlock(*(void **)((char *)arg0 + 0x20));
        }
        if (*(void **)((char *)arg0 + 0x28) != 0) {
            freeNewArrayBlock(*(void **)((char *)arg0 + 0x28));
        }
        fn_80128668(arg0);
    }
}

#pragma scheduling invalid_target
/* For every group of an animation, find the segment interval [start, nextStart) that contains
   time `farg0` and, if that group's record has an output slot, write the segment's +0x34 value
   through it. */
void fn_802AD414(void *arg0, float farg0)
{
  struct Entry
  {
    volatile float lower;
    char pad[0x30];
    int *out;
  };
  float base = lbl_80564ACC;
  int offset;
  int outer = 0;
  offset = 0;
  while (outer < (*((int *) (((char *) arg0) + 0x24))))
  {
    char *group = (*((char **) (((char *) arg0) + 0x28))) + offset;
    int inner = 0;
    int byteOffset = 0;
    int count = *((int *) (group + 4));
    for (; inner < (count - 1); inner++)
    {
      float a = *((volatile float *) (((char *) (*((struct Entry **) (group + 8)))) + byteOffset));
      struct Entry *next = &(*((struct Entry **) (group + 8)))[inner + 1];
      char *entry = ((char *) (*((struct Entry **) (group + 8)))) + byteOffset;
      if ((farg0 >= a) && (farg0 <= (base + next->lower)))
      {
        int idx = *((int *) group);
        char *records = *((char **) (((char *) arg0) + 0x20));
        char *record = records + (idx * 0x28);
        int *p = *((int **) (record + 4));
        if (p)
        {
          int temp;
          temp = *((int *) (((char *) entry) + 0x34));
          *p = temp;
        }
        break;
      }
      byteOffset += 0x38;
    }

    offset += 0xC;
    outer++;
  }

}

extern float lbl_80564AB4, lbl_80564ACC, lbl_80564AD0, lbl_80564AD4, lbl_80564AD8, lbl_80564AC0;
extern char lbl_8055CD68;
extern int setViewRangeEnabled(int);
extern void slerpQuat(float *, void *, void *, float);
extern void DrawList_setAlpha(void);
extern void DrawList_resetAlpha(void);
extern void MRModel_SetInstanceTransform(int, float *);
extern void MRModel_SubmitInstanceAt(int, float *, int, int);
extern int drawTextf(int, unsigned int, int, float *, char *, int, ...);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Evaluate an animation at time t: for every group, find the segment pair surrounding t,
   ease the local time according to the segment's curve type, interpolate quaternion,
   position, scale and alpha, build a model matrix and submit it to the model renderer
   (or blend a font record's colour). */
void evaluateAnimAtTime(void *arg0, int arg1, float t)
{
  char *obj = (char *) arg0;
  float *off = (float *) arg1;
  float m[12];
  float sp30[4];
  float sp20[3];
  float sp14[3];
  float sp8[3];
  int h;
  
  int boff;
  float one;
  float lo;
  float c1;
  float c2;
  float eps;
  float zero;
  float half;
  float lerp;
  float temp;
  h = setViewRangeEnabled(0);
  eps = lbl_80564ACC;
  one = lbl_80564AB4;
  c1 = lbl_80564AD4;
  lo = lbl_80564AD0;
  c2 = lbl_80564AD8;
  zero = sZeroF;
  boff = 0;
  for (arg1 = 0; arg1 < (*((int *) (obj + 0x24))); boff += 0xC, arg1++)
  {
    char *seg = (*((char **) (obj + 0x28))) + boff;
    int n = (*((int *) (seg + 4))) - 1;
    for (arg1 = 0; arg1 < n; arg1++)
    {
      char *a = (*((char **) (seg + 8))) - (-(arg1 * 56));
      char *b = (*((char **) (seg + 8))) + ((arg1 + 1) * 0x38);
      float f23;
      float u;
      float f4;
      float f6;
      float a0 = *((float *) a);
      if ((t >= a0) && (t <= (eps + (*((float *) b)))))
      {
        char *c;
        float *p2;
        u = (t - a0) / (((0, *((float *) b))) - a0);
        if (one < u)
        {
          u = one;
        }
        u = (u > zero) ? (u) : (zero);
        f23 = zero + (u * one);
        if ((*((int *) (a + 0x30))) == 1)
        {
          if (f23 < lo)
          {
            f23 = lo;
          }
          else
            if (f23 > one)
          {
            f23 = one;
          }
          else
            if (f23 > zero)
          {
            temp = c1 * f23;
            f23 = (f23 * (temp * f23)) + ((c2 * f23) * f23);
          }
          else
          {
            f23 = (f23 * ((c1 * f23) * f23)) - ((c2 * f23) * f23);
          }
        }
        else
          if ((*((int *) (a + 0x30))) == 2)
        {
          f23 = f23 * f23;
        }
        else
          if ((*((int *) (a + 0x30))) == 3)
        {
          f23 = one - ((one - f23) * (one - f23));
        }
        slerpQuat(sp30, a + 0x20, b + 0x20, f23);
        sp20[2] = (*((float *) (a + 0x1C))) + (f23 * ((*((float *) (b + 0x1C))) - (*((float *) (a + 0x1C)))));
        sp20[1] = (*((float *) (a + 0x18))) + (f23 * ((*((float *) (b + 0x18))) - (*((float *) (a + 0x18)))));
        sp20[0] = (*((float *) (a + 0x14))) + (f23 * ((*((float *) (b + 0x14))) - (*((float *) (a + 0x14)))));
        f4 = lbl_80564AB4;
        if (off != 0)
        {
          f4 = off[0];
        }
        if (off)
        {
          sp20[0] += off[1];
          sp20[1] += off[2];
          sp20[2] += off[3];
        }
        f6 = one;
        {
          float y = sp30[1];
          float z = sp30[2];
          float w = sp30[3];
          float y2 = y + y;
          float z2 = z + z;
          float x = sp30[0];
          float x2 = x + x;
          float yy = y * y2;
          float zz = z * z2;
          float xx;
          float wx = w * x2;
          float wz = w * z2;
          float wy = w * y2;
          float yz = y * z2;
          float xz = x * z2;
          float xy = x * y2;
          m[8] = one - ((x * x2) + yy);
          m[7] = yz - (w * x2);
          m[6] = xz + wy;
          m[5] = yz + (w * x2);
          m[4] = one - ((x * x2) + zz);
          m[3] = xy - wz;
          m[2] = xz - wy;
          m[1] = (x * y2) + wz;
          m[9] = sp20[0] * f4;
          m[0] = one - (yy + zz);
          m[10] = sp20[1] * f4;
          m[11] = sp20[2] * f4;
        }
        c = (*((char **) (obj + 0x20))) + ((*((int *) seg)) * 0x28);
        p2 = *((float **) (c + 8));
        lerp = (*((float *) (a + 0x10))) + (f23 * ((*((float *) (b + 0x10))) - (*((float *) (a + 0x10)))));
        sp14[2] = (*((float *) (a + 0xC))) + (f23 * ((*((float *) (b + 0xC))) - (*((float *) (a + 0xC)))));
        sp14[1] = (*((float *) (a + 8))) + (f23 * ((*((float *) (b + 8))) - (*((float *) (a + 8)))));
        sp14[0] = (*((float *) (a + 4))) + (f23 * ((*((float *) (b + 4))) - (*((float *) (a + 4)))));
        if (p2 != ((unsigned char) 0))
        {
          m[9] += p2[1] * f4;
          m[10] += p2[2] * f4;
          m[11] += p2[3] * f4;
          f6 = one * (*((float **) (c + 8)))[0];
        }
        if ((*((int *) c)) == 2)
        {
          if (sp8 == ((float *) (c + 0x14)))
          {
            float c14 = *((float *) (c + 0x14));
            float c18 = *((float *) (c + 0x18));
            float c1c = *((float *) (c + 0x1C));
            sp8[0] = (c1c * m[6]) + ((c14 * m[0]) + (c18 * m[3]));
            sp8[1] = (c1c * m[7]) + ((c14 * m[1]) + (c18 * m[4]));
            sp8[2] = (c1c * m[8]) + ((c14 * m[2]) + (c18 * m[5]));
          }
          else
          {
            sp8[0] = ((*((float *) (c + 0x1C))) * ((0, m[6]))) + (((*((float *) (c + 0x14))) * m[0]) + ((*((float *) (c + 0x18))) * m[3]));
            sp8[1] = ((*((float *) (c + 0x1C))) * m[7]) + (((*((float *) (c + 0x14))) * m[1]) + ((*((float *) (c + 0x18))) * m[4]));
            sp8[2] = ((*((float *) (c + 0x1C))) * m[8]) + (((*((float *) (c + 0x14))) * m[2]) + ((*((float *) (c + 0x18))) * ((float) m[5])));
          }
          m[9] += sp8[0];
          m[10] += sp8[1];
          m[11] += sp8[2];
          {
            float k = f6 * (f4 * (sp14[0] * (*((float *) (c + 0x10)))));
            m[0] *= k; m[1] *= k; m[2] *= k;
            k = f6 * (f4 * (sp14[1] * (*((float *) (c + 0x10)))));
            m[3] *= k; m[4] *= k; m[5] *= k;
            k = f6 * (f4 * (sp14[2] * (*((float *) (c + 0x10)))));
            m[6] *= k; m[7] *= k; m[8] *= k;
          }
          DrawList_setAlpha();
          {
            int r;
            if ((*((int **) (c + 0x24))) != 0)
            {
              r = *(*((int **) (c + 0x24)));
            }
            else
            {
              r = *((int *) (c + 0x20));
            }
            if (r < 0)
            {
              MRModel_SetInstanceTransform(*((int *) (c + 0xC)), m);
            }
            else
            {
              MRModel_SubmitInstanceAt(*((int *) (c + 0xC)), m, -1, 1 << r);
            }
          }
          DrawList_resetAlpha();
        }
        else
          if ((*((int *) c)) == 1)
        {
          unsigned int col = *((unsigned int *) (c + 0x14));
          float v = lerp * ((float) (col >> 24));
          int iv;
          half = lbl_80564AC0;
          if (v < zero)
          {
            v = v - half;
          }
          else
          {
            v = half + v;
          }
          iv = (int) v;
          iv = (iv < 0) ? (0) : (iv);
          if ((iv - 1) >= 0xFF)
          {
            iv = 0xFF;
          }
          drawTextf(*((int *) (c + 0xC)), (col & 0x00FFFFFF) | (((unsigned int) iv) << 24), *((int *) (c + 0x10)), m, &lbl_8055CD68, *((int *) (c + 0x1C)), zero, zero, zero, f6 * (f4 * (sp14[0] * (*((float *) (c + 0x18))))), one);
        }
        break;
      }
    }

  }

  setViewRangeEnabled(h);
}
#pragma pop

#pragma push
#pragma processor 750
extern void beginOverlayTextPass(void);
extern void drawScreenRect(int, int, int, int, int);
extern void drawOverlayText(int, int, int, const char *, ...);
extern void endOverlayTextPass(void);
extern char sAnimViewerIndexFmt[];
extern char sAnimViewerTimeFmt[];
extern int sEmptyName;
extern void *sAnimViewerAnims[];
void drawAnimViewerOverlay(void) {
    /* Animation-viewer debug overlay: while the viewer is paused the clock start is
       shifted by the frozen offset, then a 300x50 dark panel is drawn with the current
       entry ("ANIM: <index> <name>") and the elapsed time, and the selected animation
       is evaluated at that time. */
    int currentTime = KERNEL_GetTimeMs();
    float elapsedSeconds;
    int isValidIndex;

    if ((unsigned char)sAnimViewerPaused != 0) {
        sAnimViewerTimerStart = currentTime - sAnimViewerTimerFrozen;
    }
    elapsedSeconds = (float)(currentTime - sAnimViewerTimerStart) * 0.001f;
    beginOverlayTextPass();
    drawScreenRect(0, 0, 0x12C, 0x32, 0xC0000000); /* 300x50 background, half-transparent black */
    isValidIndex = (sAnimViewerIndex >= 0 && sAnimViewerIndex < (int)sAnimViewerCount);
    drawOverlayText(10, 10, 0xC0FFFFFF, sAnimViewerIndexFmt, sAnimViewerIndex, isValidIndex ? sAnimViewerAnims[sAnimViewerIndex] : &sEmptyName);
    drawOverlayText(10, 30, 0xC0FFFFFF, sAnimViewerTimeFmt, elapsedSeconds);
    endOverlayTextPass();
    if (sAnimViewerIndex >= 0 && sAnimViewerIndex < (int)sAnimViewerCount) {
        evaluateAnimAtTime(sAnimViewerAnims[sAnimViewerIndex], 0, elapsedSeconds); /* pose it at the new time */
    }
}
#pragma pop

#pragma scheduling on
/* Debug-menu key handler: D-pad up/down move the animation index, one key resets the timer, another toggles pause (freezing elapsed time). */ int handleAnimViewerKey(int key) {
    /* Debug menu key handler: D-pad/select/enter-like controls update animation index or timer state. */
    int newIndex;
    int maxIndexMinus1;
    int nextIndex;
    int nowPaused;

    switch (key) {
    case 0x5B: /* move up */
        nextIndex = sAnimViewerIndex - 1;
        sAnimViewerIndex = nextIndex < -1 ? -1 : nextIndex;
        return 1;
    case 0x5D: /* move down */
        maxIndexMinus1 = (int)sAnimViewerCount - 1;
        newIndex = sAnimViewerIndex + 1;
        if (maxIndexMinus1 < newIndex) {
            newIndex = maxIndexMinus1;
        }
        sAnimViewerIndex = newIndex;
        return 1;
    case 0x22: /* reset timer */
        sAnimViewerTimerStart = KERNEL_GetTimeMs();
        sAnimViewerTimerFrozen = 0;
        return 1;
    case 0x27: /* toggle timer */
        nowPaused = ((unsigned char)sAnimViewerPaused == 0);
        sAnimViewerPaused = nowPaused;
        if (nowPaused) {
            sAnimViewerTimerFrozen = KERNEL_GetTimeMs() - sAnimViewerTimerStart;
        }
        return 1;
    default:
        return 0;
    }
}

/* Build an animation list: 0x10-byte header {entries, 0, count, entries} plus a count*0x74 entry buffer ("anim_list"/"dsa_buf"), then write {header, current time} to outList. */ void *createAnimList(void *outList, int count) {
    int *header;
    int entries;
    /* Allocate a 0x10-byte header and a count*0x74 entry buffer (tags "anim_list"/"dsa_buf"),
       store {buffer, 0, count, buffer} in the header, and write {header, 0.0f} to out. */
    header = (int *)((void *(*)(int, void *))operatorNew)(0x10, &lbl_80349FA4);
    if (header) {
        entries = (int)operatorNewArray(count * 0x74, &lbl_8055CD70);
        header[0] = entries;
        header[2] = count;
        header[1] = 0;
        header[3] = entries;
    }
    *(int **)outList = header;
    *(float *)((char *)outList + 4) = sCurrentGameTime;
    return outList;
}

extern void fn_80128668(void *);
extern void freeNewArrayBlock(void *);
extern void releaseAnimViewerResource(void *);
#pragma scheduling invalid_target
/* Destroy an entry-set holder: release each entry's resource, free the set buffer and clear the header, then optionally free the holder itself. */ void *destroyEntrySetHolder(void **entrySetHolder, int freeHolder) {
    int entryCount;
    int byteOffset;
    void *setHeader;
    int zero;
    /* Destroy an entry-set holder: release each entry's resource, free the set
       buffer and clear the header, then optionally free the holder itself. */
    if (entrySetHolder != 0) {
        entryCount = *(int *)((char *)*entrySetHolder + 4);
        byteOffset = entryCount * 0x74;
        goto loop_test;
        do {
            releaseAnimViewerResource(*(void **)(*(char **)*entrySetHolder + byteOffset + 0x64));
loop_test:
            byteOffset -= 0x74;
        } while (entryCount-- > 0);
        *(int *)((char *)*entrySetHolder + 4) = 0;
        setHeader = *entrySetHolder;
        if (setHeader != 0) {
            if (setHeader != 0) {
                freeNewArrayBlock(*(void **)((char *)setHeader + 0xC));
                if (setHeader != 0) {
                    zero = 0;
                    *(int *)((char *)setHeader + 0) = zero;
                    *(int *)((char *)setHeader + 4) = zero;
                    *(int *)((char *)setHeader + 8) = zero;
                }
            }
            fn_80128668(setHeader);
        }
        if (freeHolder > 0) fn_80128668(entrySetHolder);
    }
    return entrySetHolder;
}
/* Loads an animation and appends it to the list, copying its name into the new entry and returning its index. */
/* Load an animation by name and append it to the manager's entry list; returns the new index, or -1 if the load failed. */ int addAnimByName(void **manager, char *name, int symbolTable) {
    int anim;
    char *header;
    int bytesLeft;
    char *cursor;
    char *entry;
    unsigned char character;
    anim = fn_802AC4A8(name, symbolTable);
    if (anim != 0) {
        header = (char *)*manager;
        entry = *(char **)header + (*(int *)(header + 4))++ * 0x74;
        cursor = entry;
        bytesLeft = 0x64;
        goto copy;
check:
        bytesLeft--;
        if (bytesLeft > 0) goto copy;
        cursor[-1] = 0;
        goto copied;
copy:
        character = *name++;
        *cursor++ = character;
        if ((signed char)character != 0) goto check;
copied:
        *(int *)(entry + 0x64) = anim;
        entry[0x68] = 0;
        entry[0x69] = 0;
        header = (char *)*manager;
        return *(int *)(header + 4) - 1;
    }
    return -1;
}
#pragma scheduling on
/* ArtAnimManager::StartAnim: if animation `animIndex` has not started yet,
 * mark it running and unpaused and record the current game time as its start. */
void startArtAnim(int **manager, int animIndex) {
    unsigned char *entry = *(unsigned char **)*manager + animIndex * 0x74;
    if (entry[0x68] == 0) {
        entry[0x68] = 1;
        entry[0x69] = 0;
        *(float *)(entry + 0x6c) = sCurrentGameTime;
    }
}

/* Pause an animation entry by index, recording its pause time; warn and mark it running if it was not already started. */
void pauseArtAnim(void *manager, int animIndex) {
    char **entries;
    char *entryBase;
    unsigned char *animEntry;
    /* Pause animation cue `animIndex` of this ArtAnimManager: warn if the cue was
       never started, then set its paused flag (+0x69) and record the manager's
       cached game time at +0x70 (and +0x6C when it had to force-start it). */
    entries = *(char ***)manager;
    entryBase = *entries;
    animEntry = (unsigned char *)entryBase + animIndex * 0x74;
    if (!animEntry[0x69]) {
        if (!animEntry[0x68]) {
            Abend_Log(lbl_80349FB0, animIndex, animIndex);
            animEntry[0x68] = 1;
            *(float *)(animEntry + 0x6c) = *(float *)((char *)manager + 4);
        }
        animEntry[0x69] = 1;
        *(float *)(animEntry + 0x70) = *(float *)((char *)manager + 4);
    }
}

/* Unpause an animation entry: clear its pause flag (+0x69) if set. */ void resumeArtAnim(int **manager, int animIndex) {
    unsigned char *entry;
    /* Unpause an animation entry: clear its pause flag (+0x69) if it is set. */
    entry = (unsigned char *)**manager + animIndex * 0x74;
    if (entry[0x69]) entry[0x69] = 0;
}

/* Reset every animation entry of the manager to not-started by clearing its running flag at +0x68. */
void resetAnimPlayer(void **manager) {
    int entryOffset;
    int animIndex;
    animIndex = 0;
    entryOffset = 0;
    while (animIndex < *(int *)(*(char **)manager + 4)) {
        *(unsigned char *)(*(char **)*(char **)manager + entryOffset + 0x68) = 0;
        entryOffset += 0x74;
        animIndex++;
    }
}

/* For each active entry in the nested list, stores (arg0->baseValue - entry->ref->valueAt2C)
 * into entry->computedValue at +0x6C when entry->active (+0x68) is set. */
/* For each running entry of the ArtAnimManager, set its accumulated time (+0x6C) to the manager's cached time (+4) minus the float at +0x2C of its anim record. */ void syncArtAnimTimes(void *manager) {
    int offset;
    int index;
    index = 0;
    offset = 0;
    while (index < *(int *)(*(char **)manager + 4)) {
        if (*(unsigned char *)((unsigned char *)*(char **)*(char **)manager + offset + 0x68) != 0) {
            *(float *)((unsigned char *)*(char **)*(char **)manager + offset + 0x6C) =
                *(float *)((char *)manager + 4) -
                *(float *)(*(char **)((unsigned char *)*(char **)*(char **)manager + offset + 0x64) + 0x2C);
        }
        offset += 0x74;
        index++;
    }
}

#pragma push
#pragma use_lmw_stmw off
/* Update each active entry's accumulated and previous time from the current time value. */
/* Advance an animation player's channels to the current game time: refresh each active channel's accumulated/previous time, then eval channels flagged to update. */ void advanceAnimPlayer(void *player) {
    extern float sCurrentGameTime;
    extern void fn_802AD414(void *, float);
    int byteOffset = 0;
    int channel = 0;
    unsigned char *chan;
    *(float *)((char *)player + 4) = sCurrentGameTime;
    while (channel < *(int *)(*(char **)player + 4)) {
        chan = (unsigned char *)*(char **)*(char **)player + byteOffset;
        if (chan[0x69]) {
            *(float *)(chan + 0x6c) = *(float *)(chan + 0x6c) + (*(float *)((char *)player + 4) - *(float *)(chan + 0x70));
            *(float *)(chan + 0x70) = *(float *)((char *)player + 4);
        }
        if (chan[0x68]) fn_802AD414(*(void **)(chan + 0x64), *(float *)((char *)player + 4) - *(float *)(chan + 0x6c));
        byteOffset += 0x74;
        channel++;
    }
}
#pragma pop
/* Pose every active channel of the player's timeline at its current time, forwarding an optional transform override to the animation evaluator. */ void applyEffectTimeline(void *player, int transformOverride) {
    int byteOffset = 0;
    int channel = 0;
    unsigned char *entry;

    while (channel < *(int *)(*(char **)player + 4)) {
        entry = (unsigned char *)*(char **)*(char **)player + byteOffset;
        if (entry[0x68]) {
            evaluateAnimAtTime(*(void **)(entry + 0x64), transformOverride,
                               *(float *)((char *)player + 4) - *(float *)(entry + 0x6c));
        }
        byteOffset += 0x74;
        channel++;
    }
}

