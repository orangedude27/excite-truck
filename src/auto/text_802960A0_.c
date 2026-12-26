// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).


extern float kDefaultFrameUnit;
extern float kDefaultFrameDuration;
extern float kDefaultFrameH;
extern float lbl_8056456C;
extern void *gFlipBookList;
int stricmp(const char *, const char *);
extern void *gFlipBookList;
int stricmp(const char *, const char *);
__declspec(section ".sdata") extern char sFrameName[];
__declspec(section ".sdata") extern char lbl_8055C9C0[];
#pragma push
#pragma cplusplus on
extern float lbl_80564548, lbl_8056454C;
extern unsigned short lbl_802FA9C0[6];
extern "C" void *DrawList_getCurrentMatrix(void);
extern "C" void DrawList_ResetAndBeginMode2(int);
extern "C" void DrawList_RestoreNormalMode(void);
extern "C" void DrawList_SubmitTriangles(void *, int, void *, int);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_802960A0(float *pos, unsigned int color, int tex, float s, double u0, double u1, double v0, double v1) {
    struct Vtx { float x, y, z; unsigned int color; float u, v; };
    struct UV { float u, v; };
    float *m = (float *)DrawList_getCurrentMatrix();
    Vtx vtx[4];
    UV uv[4];
    float v[3];
    float ns = -s;
    float t9 = m[0] * ns, t12 = m[1] * ns, t25 = m[2] * ns;
    float f5, f4, f6, px, py, pz, k, f13, f12, f11;
    v[1] = t12; v[0] = t9; v[2] = t25;
    f4 = t25 + m[5] * s;
    f6 = t9 + m[3] * s;
    f5 = t12 + m[4] * s;
    px = pos[0]; py = pos[1]; pz = pos[2];
    vtx[0].x = px + f6; vtx[0].y = py + f5; vtx[0].z = pz + f4;
    vtx[2].x = px + f6 * -1.0f; vtx[2].y = py + f5 * -1.0f; vtx[2].z = pz + f4 * -1.0f;
    uv[0].u = u0; uv[0].v = v0;
    uv[1].u = u1; uv[1].v = v0;
    uv[2].u = u1; uv[2].v = v1;
    uv[3].u = u0; uv[3].v = v1;
    k = 2.0f * s;
    f13 = f6 + m[0] * k; f12 = f5 + m[1] * k; f11 = f4 + m[2] * k;
    vtx[1].x = px + f13; vtx[1].y = py + f12; vtx[1].z = pz + f11;
    vtx[3].x = px + f13 * -1.0f; vtx[3].y = py + f12 * -1.0f; vtx[3].z = pz + f11 * -1.0f;
    v[0] = f13; v[1] = f12; v[2] = f11;
    vtx[0].u = uv[0].u; vtx[0].v = uv[0].v;
    vtx[1].u = uv[1].u; vtx[1].v = uv[1].v;
    vtx[2].u = uv[2].u; vtx[2].v = uv[2].v;
    vtx[3].u = uv[3].u; vtx[3].v = uv[3].v;
    vtx[0].color = color; vtx[1].color = color; vtx[2].color = color; vtx[3].color = color;
    DrawList_ResetAndBeginMode2(tex);
    unsigned short idx[6] = { 0, 1, 2, 2, 0, 3 };
    DrawList_SubmitTriangles(vtx, 4, idx, 6);
    DrawList_RestoreNormalMode();
}
#pragma pop
#define kFrameName sFrameName  // .sdata: "frame", the name of an opening frame entry
// True when a parsed list entry's virtual name is "frame" (case-insensitive).
/* True when a parsed list entry's virtual name is "frame" (case-insensitive). */ extern "C" int isFrameEntry(void *entry) {
    class NameNode {
    public:
        virtual char *getName();
    };
    return stricmp(((NameNode *)entry)->getName(), (const char *)kFrameName) == 0;
}

#define kDefaultName lbl_8055C9C0  // .sdata: "default"
// True when a parsed list entry's virtual name is "default" (case-insensitive).
#pragma push
#pragma cplusplus on
/* True if the object's name equals the default name "default". */ extern "C" int isDefaultName(void *node) {
    class NameNode {
    public:
        virtual char *getName();
    };
    return stricmp(((NameNode *)node)->getName(), (const char *)kDefaultName) == 0;
}

#pragma cplusplus on
extern "C" int sscanf(const char *, const char *, ...);
extern char __current_locale[];
__declspec(section ".sdata") extern char emptyDefault[];
__declspec(section ".sdata") extern char hexFormat[];
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" int parseColorProperty(void *node, void *key, int defaultValue) {
    class Node {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual const char *getString(const char *key, const char *defaultValue);
    };
    int result;
    register int invalid;
    register int c;
    const char *text;
    unsigned char *charMap;
    void *localeData;

    /* Read the string property (the caller passes "color") and parse it as hex when it
     * starts with "0x" -- the second char is normalized through the locale's character
     * map, as in parseColorString -- via sscanf("%x"); otherwise return defaultValue. */
    text = ((Node *)node)->getString((const char *)key, emptyDefault); /* default "" */
    if (text[0] != '0') {
        goto fallback;
    }
    c = (signed char)text[1];
    invalid = 0;
    if (c < 0) {
        goto set_invalid;
    }
    if (c < 0x100) {
        goto check_invalid;
    }
set_invalid:
    invalid = 1;
check_invalid:
    switch (invalid) {
    case 0:
        goto lookup;
    default:
        goto test_char;
    }
lookup:
    localeData = *(void **)(__current_locale + 0x38);
    charMap = *(unsigned char **)((char *)localeData + 0x10);
    c = charMap[c];
test_char:
    if (c != 'x') {
        goto fallback;
    }
    sscanf(text + 2, hexFormat, &result); /* "%x" */
    goto done;
fallback:
    result = defaultValue;
done:
    return result;
}

#pragma cplusplus on
extern int blendChannelTable[];
__declspec(section ".sdata") extern char blendAttributeName[];
extern "C" char *strstr(const char *, const char *);
#pragma cplusplus on
/* Return a node's blend attribute as a channel mask (uv=1, color=2, tex=4, pos=8) matched from its text, or defaultFlags when the attribute is absent. */ /* Return a node's "blend" attribute as a mask of channels (uv=1,color=2,tex=4,pos=8) found in its text, or defaultFlags when the attribute is absent. */ extern "C" int getBlendChannelFlags(void *node, int defaultFlags) {
    class Node {
    public:
        virtual void f0();
        virtual int has(const char *);
        virtual void f2();
        virtual char *getText(const char *);
    };
    int *pairPtr;
    int flags = defaultFlags;
    int tableCopy[8];
    char *attributeText;
    unsigned int index;
    if (((Node *)node)->has((const char *)blendAttributeName) != 0) {
        pairPtr = (int *)blendChannelTable;
        tableCopy[0] = *pairPtr++;
        tableCopy[1] = *pairPtr++;
        tableCopy[2] = *pairPtr++;
        tableCopy[3] = *pairPtr++;
        tableCopy[4] = *pairPtr++;
        tableCopy[5] = *pairPtr++;
        tableCopy[6] = *pairPtr++;
        tableCopy[7] = *pairPtr++;
        attributeText = ((Node *)node)->getText((const char *)blendAttributeName);
        flags = 0;
        pairPtr = tableCopy;
        for (index = 0; index < 4; index++, pairPtr += 2) {
            if (strstr(attributeText, (char *)pairPtr[1]) != 0)
                flags |= pairPtr[0];
        }
    }
    return flags;
}
#pragma cplusplus reset

#pragma cplusplus reset
#pragma scheduling on

extern "C" int parseColorProperty(void *, void *, int);
extern "C" int getBlendChannelFlags(void *, int);
extern "C" int fn_802CAC28(void *, int);
extern "C" int RegisterTextureByName(void *, int);
__declspec(section ".sdata") extern char colorPropName[];
__declspec(section ".sdata") extern char texPropName[];
__declspec(section ".sdata") extern char tPropName[];
__declspec(section ".sdata") extern char u1PropName[];
__declspec(section ".sdata") extern char u2PropName[];
__declspec(section ".sdata") extern char v1PropName[];
__declspec(section ".sdata") extern char v2PropName[];
__declspec(section ".sdata") extern char alphaPropName[];
__declspec(section ".sdata") extern char redPropName[];
__declspec(section ".sdata") extern char greenPropName[];
__declspec(section ".sdata") extern char bluePropName[];
__declspec(section ".sdata") extern char sizePropName[];
__declspec(section ".sdata") extern char offsetPropName[];
extern float s_size_half;
extern float s_size_sqrt2;
#pragma scheduling 603
/* Overwrites one 0x30-byte flipbook frame record with a node's properties (t/u1/u2/v1/v2 floats, "color" hex with optional per-channel alpha/red/green/blue int overrides, "tex" object, "size", "offset" vector, blend flags); absent properties keep the defaults frame's values. Always returns 1. */
extern "C" int applyFlipBookFrameProps(void *frameArg, void *nodeArg, void *__restrict defaultsArg) {
	struct Vec3 { float x, y, z; };
	class Node {
	public:
		virtual void v0();
		virtual int has(const char *);
		virtual void v2();
		virtual void *getObject(const char *);
		virtual void v4();
		virtual int getInt(const char *);
		virtual void v6();
		virtual float getFloat(const char *);
		virtual float getFloatDefault(const char *, float);
		virtual void v9();
		virtual void v10();
		virtual void v11();
		virtual Vec3 getVector(const char *, const Vec3 &);
	};
	void *node = nodeArg;
	float *src = (float *)defaultsArg;  /* the defaults frame the record starts from */
	float *dst = (float *)frameArg;     /* the record being filled */
	int *colorWord = (int *)((char *)frameArg + 0x14); /* ABGR color word at +0x14 */

	dst[0] = ((Node *)node)->getFloatDefault(tPropName, src[0]);
	dst[1] = ((Node *)node)->getFloatDefault(u1PropName, src[1]);
	dst[2] = ((Node *)node)->getFloatDefault(u2PropName, src[2]);
	dst[3] = ((Node *)node)->getFloatDefault(v1PropName, src[3]);
	dst[4] = ((Node *)node)->getFloatDefault(v2PropName, src[4]);
	*colorWord = parseColorProperty(node, colorPropName, *(int *)((char *)defaultsArg + 0x14));

	/* Per-channel ints override one byte of the color word each (alpha top, then red, green, blue). */
	if (((Node *)node)->has(alphaPropName)) {
		*colorWord &= 0x00FFFFFF;
		*colorWord |= ((Node *)node)->getInt(alphaPropName) << 24;
	}
	if (((Node *)node)->has(redPropName)) {
		*colorWord &= 0xFF00FFFF;
		*colorWord |= ((Node *)node)->getInt(redPropName) << 16;
	}
	if (((Node *)node)->has(greenPropName)) {
		*colorWord &= 0xFFFF00FF;
		*colorWord |= ((Node *)node)->getInt(greenPropName) << 8;
	}
	if (((Node *)node)->has(bluePropName)) {
		*colorWord &= 0xFFFFFF00;
		*colorWord |= ((Node *)node)->getInt(bluePropName);
	}
	if (((Node *)node)->has(texPropName))
		*(int *)((char *)frameArg + 0x18) = RegisterTextureByName(((Node *)node)->getObject(texPropName), 0);
	else
		*(int *)((char *)frameArg + 0x18) = *(int *)((char *)defaultsArg + 0x18);

	if (((Node *)node)->has(sizePropName)) {
		float scaled = ((Node *)node)->getFloat(sizePropName);
		scaled *= s_size_half;
		dst[7] = scaled / s_size_sqrt2;
	} else
		dst[7] = src[7];

	const Vec3 &result = ((Node *)node)->getVector(
		offsetPropName, Vec3(*(Vec3 *)((char *)defaultsArg + 0x20)));
	dst[8] = result.x;
	dst[9] = result.y;
	dst[10] = result.z;
	*(int *)((char *)frameArg + 0x2C) = getBlendChannelFlags(node, *(int *)((char *)defaultsArg + 0x2C));
	return 1;
}

 #pragma cplusplus reset
#pragma pop

#pragma cplusplus reset
#pragma pop
extern void releaseTextureRef(int);
extern void freeNewArrayBlock(void *);
extern void fn_80128668(void *);
extern void *operatorNew(int, void *);
extern void *operatorNewArray(int, void *, int);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern int isResourceRegistered(void *);
extern void *constructNewArray(void *, void *, void *, int, int);
extern char *strncpy(char *, const char *, unsigned int);
extern char lbl_80349348[], lbl_80349354[];
extern void flipBookFrameCtor(void);
#pragma use_lmw_stmw off
/* Destroy a FlipBook: release each frame's texture ref (frame +0x18, -1/-2 mean unused), free the 0x30-byte frame array at book+0x24, then free the book. */ void destroyFlipBook(void *book) {
    int frameOffset;
    int frameIndex;
    int frame;
    int texState;
    void *frameArray;

    /* Destroy: release each active entry's resource (state at +0x18, -1/-2 unused) via releaseTextureRef and mark freed, then free the 0x30-sized entry array and the object. */
    if (book == 0) {
        return;
    }
    frameArray = *(void **)((char *)book + 0x24);
    if (frameArray != 0) {
        frameIndex = 0;
        frameOffset = 0;
        while (frameIndex < *(int *)((char *)book + 0x2C)) {
            frameArray = *(void **)((char *)book + 0x24);
            frame = (int)frameArray + frameOffset;
            texState = *(int *)(frame + 0x18);
            if (texState != -1 && texState != -2) {
                releaseTextureRef(texState);
                *(int *)(frame + 0x18) = -2;
            }
            frameOffset += 0x30;
            frameIndex++;
        }
        frameArray = *(void **)((char *)book + 0x24);
        if (frameArray != 0) {
            freeNewArrayBlock((char *)frameArray - 0x10);
        }
        *(void **)((char *)book + 0x24) = 0;
    }
    fn_80128668(book);
}
#pragma use_lmw_stmw on
/* Increment the object's reference count; on the first reference, link it
 * into the global object list via its +0x20 next pointer. */
/* Increment a FlipBook's refcount; on the first reference, link it into the global FlipBook list. */ void FlipBook_ref(void *flipBook) {
    int count = *(int *)((char *)flipBook + 0x28);
    *(int *)((char *)flipBook + 0x28) = count + 1;
    if (count == 0) {
        *(void **)((char *)flipBook + 0x20) = gFlipBookList;
        gFlipBookList = flipBook;
    }
}

#pragma push
#pragma dont_inline on
/* Drop one FlipBook reference; at zero, unlink it from gFlipBookList and destroy it. */ void FlipBook_unref(book)
void *book;
{
    /* Decrement refcount; when it hits zero, unlink from list and destroy. */
    #define gObjectListHead gFlipBookList

    int refCount;
    void **link;

    refCount = *(int *)((char *)book + 0x28) - 1;
    *(int *)((char *)book + 0x28) = refCount;
    if (refCount != 0)
        return;

    link = &gObjectListHead;
    while (*link != 0) {
        if (*link == book) {
            *link = *(void **)((char *)book + 0x20);
            break;
        }
        link = (void **)((char *)*link + 0x20);
    }
    destroyFlipBook(book);

    #undef gObjectListHead
}
#pragma pop

/* Find a node in the gFlipBookList linked list whose name (at offset 0)
 * matches the given string case-insensitively; return NULL if not found. */
/* Find the FlipBook node whose name (offset 0) matches case-insensitively, walking the gFlipBookList next pointers at 0x20; NULL if absent. */ void *FlipBook_findByName(const char *name) {
    void *entry = gFlipBookList;
    while (entry != 0) {
        if (stricmp(name, (const char *)entry) == 0) return entry;
        entry = *(void **)((char *)entry + 0x20);
    }
    return 0;
}

/* Linearly interpolates between unsigned values a and b by factor t, returning the result as int. */
/* Linearly interpolates channel values a toward b by factor t (used per RGBA channel in lerpColorRGBA). */ int lerpScalar(unsigned int a, unsigned int b, float t) {
    return (int)((float)a + t * ((float)b - (float)a));
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma scheduling invalid_target
// Linearly interpolates two packed RGBA colors, byte by byte, by blend factor arg2.
/* Interpolate two packed RGBA colors byte by byte (via lerpScalar) by blend factor t. */ int lerpColorRGBA(unsigned int colorA, unsigned int colorB, float t) {
    int byte0 = lerpScalar(colorA & 0xFF, colorB & 0xFF, t);
    int byte1 = lerpScalar((colorA >> 8) & 0xFF, (colorB >> 8) & 0xFF, t);
    int byte2 = lerpScalar((colorA >> 16) & 0xFF, (colorB >> 16) & 0xFF, t);
    int byte3 = lerpScalar(colorA >> 24, colorB >> 24, t);
    int lo = (byte0 & 0xFF) | ((byte1 & 0xFF) << 8);
    int hi = ((byte3 & 0xFF) << 24) | ((byte2 & 0xFF) << 16);
    return lo | hi;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Fill in a 0x30-byte FlipBook keyframe record with the defaults FlipBook_create
 * starts from: zero the record, then duration 0.1, unit scale 1.0 in a[1]/a[3],
 * "no color"/"no material" -1 ints at +0x14/+0x18, h 0.707214 and flags 10
 * (lerp a[] and h/v[]). */
void FlipBookFrame_initDefaults(void *frame) {
    register float defaultH;
    register float defaultDuration;
    register float defaultUnit;

    memset(frame, 0, 0x30);
    defaultUnit = kDefaultFrameUnit;
    defaultDuration = kDefaultFrameDuration;
    defaultH = kDefaultFrameH;
    *(float *)((char *)frame + 0x10) = defaultUnit;
    *(float *)((char *)frame + 8) = defaultUnit;
    *(float *)((char *)frame + 0) = defaultDuration;
    *(float *)((char *)frame + 0x1C) = defaultH;
    *(int *)((char *)frame + 0x18) = -1;
    *(int *)((char *)frame + 0x2C) = 10;
    *(int *)((char *)frame + 0x14) = -1;
}
#pragma inline_depth(0)
#pragma use_lmw_stmw off
#pragma push
#pragma cplusplus on
/* Return the named FlipBook from the global registry, or parse the matching
 * value file to build one from its "frame" entries and "default" template. */
extern "C" void *FlipBook_create(char *name, void *config) {
    class Iterator {
    public:
        virtual void v0();
        virtual void *get(int);
    };
    int otherCount, frameCount;
    void *book;
    int valid;
    Iterator *iterator;
    void *node;
    int index, dstOffset, skipped;
    char defaultFrame[0x30];

    book = FlipBook_findByName(name);
    if (book == 0) {
        valid = 0;
        if (isResourceRegistered(name) != 0) {
            iterator = (Iterator *)getValueFile(name);
            frameCount = 0;
            FlipBookFrame_initDefaults(defaultFrame);
            otherCount = 0;
            for (;;) {
                node = iterator->get(frameCount + otherCount);
                if (node == 0) break;
                if (isFrameEntry(node) != 0) {
                    frameCount++;
                } else {
                    if (isDefaultName(node) != 0) {
                        applyFlipBookFrameProps(defaultFrame, node, defaultFrame);
                    }
                    otherCount++;
                }
            }
            if (config != 0) {
                applyFlipBookFrameProps(defaultFrame, config, defaultFrame);
            }
            if (frameCount != 0) {
                valid = 1;
                book = operatorNew(0x30, lbl_80349348);
                *(void **)((char *)book + 0x24) = constructNewArray(operatorNewArray(frameCount * 0x30 + 0x10, lbl_80349354, frameCount * 0x30), (void *)flipBookFrameCtor, 0, 0x30, frameCount);
                *(int *)((char *)book + 0x2C) = frameCount;
                *(int *)((char *)book + 0x28) = 0;
                if (config != 0) {
                    *(char *)book = 0;
                } else {
                    strncpy((char *)book, name, 0x20);
                }
                index = 0;
                skipped = 0;
                dstOffset = 0;
                while (valid != 0) {
                    void *frameNode = iterator->get(index);
                    if (frameNode == 0) break;
                    if (isFrameEntry(frameNode) != 0) {
                        if (applyFlipBookFrameProps((char *)*(void **)((char *)book + 0x24) + dstOffset - skipped, frameNode, defaultFrame) == 0) {
                            valid = 0;
                        }
                    } else {
                        skipped += 0x30;
                    }
                    dstOffset += 0x30;
                    index++;
                }
            }
            releaseValueFile(iterator);
        }
        if (valid == 0) {
            destroyFlipBook(book);
            book = 0;
        }
    }
    if (book != 0) {
        FlipBook_ref(book);
    }
    return book;
}
#pragma pop
/* Empty element constructor handed to constructNewArray for the 0x30-byte frame records a
   FlipBook allocates at +0x24; applyFlipBookFrameProps fills each record afterwards, so no setup is needed. */
void flipBookFrameCtor(void) {}

/* FlipBook_release: drop one reference to a FlipBook by tail-calling the
 * refcount-decrement/destroy routine FlipBook_unref with the object still in r3. */
/* FlipBook release thunk: drops one reference by tail-calling FlipBook_unref with the object still in r3. */ void FlipBook_releaseThunk(void) { FlipBook_unref(); }

extern void fn_802960A0(float *, unsigned int, int, float, double, double, double, double);
extern int lerpColorRGBA(unsigned int, unsigned int, float);
extern int lerpScalar(unsigned int, unsigned int, float);
extern float lbl_80564548, kDefaultFrameUnit, lbl_8056456C, lbl_80564570, lbl_80564574;
struct KF { float dur; float a[4]; unsigned int col; int p18; float h; float v[3]; int flags; };
#pragma push
#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
int evalFlipBookAtTime(const void *arg0, const float *arg1, float farg0) {
    struct KFVec3 { float x, y, z; };
    struct KF *kf[2];
    struct KF **kp = kf;
    struct KF *base;
    float dur, total, t, ease, x, y, z, w, h;
    register unsigned long packed;
    int count, i, flags, off;
    struct KFVec3 v;
    float sp[3];
    struct KFVec3 vec;
    const struct KFVec3 *vp;
    struct KF *temp;
    kp[0] = 0; kp[1] = 0;
    temp = *(struct KF **)((char *)arg0 + 0x24);
    base = temp;
    count = *(int *)((char *)arg0 + 0x2C);
    total = lbl_8056456C;
    off = 0;
    for (i = 0; i < count; i++) {
        struct KF *b = *(struct KF **)((char *)arg0 + 0x24);
        struct KF *k = (struct KF *)((char *)b + (unsigned)off);
        dur = k->dur;
        if (farg0 < total + dur) { kp[0] = k; break; }
        total += dur;
        off += 0x30;
    }
    if (kp[0] == 0) goto ret0;
    kp[1] = (kp[0] == *(struct KF **)((char *)arg0 + 0x24) + *(int *)((char *)arg0 + 0x2C) - 1) ? kp[0] : kp[0] + 1;
    t = (total - farg0) / kp[0]->dur;
    flags = kp[1]->flags;
    if (t < -1.0f) ease = -1.0f;
    else if (t > 1.0f) ease = 1.0f;
    else if (t > 0.0f) ease = t * (-2.0f * t * t) + 3.0f * t * t;
    else ease = t * (-2.0f * t * t) - 3.0f * t * t;
    if (flags & 1) x = kp[0]->a[0] + ease * (kp[1]->a[0] - kp[0]->a[0]); else x = kp[0]->a[0];
    if (flags & 1) y = kp[0]->a[1] + ease * (kp[1]->a[1] - kp[0]->a[1]); else y = kp[0]->a[1];
    if (flags & 1) z = kp[0]->a[2] + ease * (kp[1]->a[2] - kp[0]->a[2]); else z = kp[0]->a[2];
    if (flags & 1) w = kp[0]->a[3] + ease * (kp[1]->a[3] - kp[0]->a[3]); else w = kp[0]->a[3];
    if (flags & 2) packed = lerpColorRGBA(kp[0]->col, kp[1]->col, ease); else packed = kp[0]->col;
    if (flags & 8) h = kp[0]->h + ease * (kp[1]->h - kp[0]->h); else h = kp[0]->h;
    if (flags & 8) {
        float k0x, k1x, k0y, k1y, k0z, k1z;
        k1z = kp[1]->v[2];
        k0z = kp[0]->v[2];
        k1y = kp[1]->v[1];
        k0y = kp[0]->v[1];
        k1x = kp[1]->v[0];
        k0x = kp[0]->v[0];
        vec.z = k0z + ease * (k1z - k0z);
        vec.y = k0y + ease * (k1y - k0y);
        vec.x = k0x + ease * (k1x - k0x);
        vp = &vec;
    } else {
        vp = (const struct KFVec3 *)kp[0]->v;
    }
    v = *vp;
    sp[0] = v.x + arg1[0];
    sp[1] = v.y + arg1[1];
    sp[2] = v.z + arg1[2];
    if (flags & 4) {
        unsigned int rgb;
        int a = packed >> 24;
        long a2 = lerpScalar(a, 0, ease) & 0xFF;
        rgb = packed & 0xFFFFFF;
        fn_802960A0(sp, (a2 << 24) | rgb, kp[0]->p18, h, x, y, z, w);
        fn_802960A0(sp, rgb | ((a - a2) << 24), kp[1]->p18, h, x, y, z, w);
    } else {
        fn_802960A0(sp, packed, kp[0]->p18, h, x, y, z, w);
    }
    return 1;
ret0:
    return 0;
}
#pragma pop

/* FlipBook: the named keyframe collection FlipBook_create hands out and
 * FlipBook_release (FlipBook_releaseThunk) refcounts.  Its 0x30-byte keyframe records
 * (struct KF above) start at +0x24; +0x2C counts them. */
typedef struct FlipBook {
    char pad[0x24];    /* +0x00 header, links; the next collection is at +0x20 */
    struct KF *kf;     /* +0x24 keyframe records, count of them */
    int refCount;      /* +0x28 references held */
    int count;         /* +0x2C number of keyframe records */
} FlipBook;

#define kZeroTime lbl_8056456C  /* .sdata2: 0.0f, the running time these sums start from */

#pragma push
#pragma cplusplus on
/* FlipBook::getDuration: total playback length of a FlipBook keyframe collection (0.0 plus every keyframe's duration). */ extern "C" float getFlipBookDuration(void *book) {
    /* RealName: FlipBook::getDuration -- total playback length of a FlipBook
     * keyframe collection: 0.0 plus every keyframe's duration.  Reached through
     * FlipBookElem's vtable slot 0x10 (getFlipBookElemDuration), which passes the element's
     * collection; evalFlipBookAtTime walks the same records to pick the pair to blend. */
    FlipBook *flipBook = (FlipBook *)book;
    float sum = kZeroTime;
    int i;
    for (i = 0; i < flipBook->count; i++) {
        sum += flipBook->kf[i].dur;
    }
    return sum;
}
#pragma pop

#pragma scheduling on
#pragma pop
