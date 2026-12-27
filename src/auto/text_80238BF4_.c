// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;
typedef int BOOL;
extern void initAnimState();
/* Free a C++ "new" block (MemFreeRing allocation source 3); the global rename to
   freeNewBlock is blocked by the stale function index (phantom build target),
   so this file uses a local alias like text_80234C94_.c. */
extern void fn_80128668(s32 object);
#define freeNewBlock fn_80128668
extern s32 KERNEL_GetTimeMs(void);
extern void fn_80238FCC(u32, u32);
extern void *getCurrentUIContext(void);
extern void fillVertex(void *, s32, f32, f32, f32, f32, f32);
extern void DrawList_beginMode2Draw(s32, s32, u16, u16, u16, u16, u16, u16);
extern void DrawList_SubmitTriangles(void *, s32, u16 *, s32);
extern void DrawList_RestoreNormalMode(void);
extern u16 lbl_802FA030[6];
extern u16 lbl_80563718;
extern u16 lbl_8056371A;
extern u16 lbl_8056371C;
extern f32 lbl_80563720;
extern f32 lbl_80563724;
extern f32 lbl_80563728;
extern f32 lbl_8056372C;
extern void *getResourceData(s32, s32, u32 *, s32 *, u8 *, u8 *);
extern void Abend_Log(const char *, ...);
extern void Abend_Panic(const char *, ...);
extern char lbl_80340AD0[];
extern char lbl_80340B00[];

#define SWF_DATA(obj) (*(u8 **)((u8 *)(obj) + 0x14))

#define SWAP32_FIELD(base, off) do { \
    ptr = (u8 *)(base); \
    temp2 = ptr[(off) + 0]; \
    ptr[(off) + 0] = ptr[(off) + 3]; \
    ptr[(off) + 3] = temp2; \
    temp2 = ptr[(off) + 1]; \
    ptr[(off) + 1] = ptr[(off) + 2]; \
    ptr[(off) + 2] = temp2; \
} while (0)

#define SWAP16_AT(ptr, off) do { \
    u8 _t; \
    u8 *_p = (u8 *)(ptr); \
    _t = _p[(off) + 0]; \
    _p[(off) + 0] = _p[(off) + 1]; \
    _p[(off) + 1] = _t; \
} while (0)

#define SWAP32_AT(ptr, off) do { \
    u8 _t; \
    u8 *_p = (u8 *)(ptr); \
    _t = _p[(off) + 0]; \
    _p[(off) + 0] = _p[(off) + 3]; \
    _p[(off) + 3] = _t; \
    _t = _p[(off) + 1]; \
    _p[(off) + 1] = _p[(off) + 2]; \
    _p[(off) + 2] = _t; \
} while (0)
static inline s32 clampLow_80238BF4(s32 v) {
    if (v > 0) return v;
    return 0;
}
static inline s32 clampHigh_80238BF4(s32 v) {
    if (v < 0xFF) return v;
    return 0xFF;
}
#pragma scheduling 603
void fn_80238BF4(const void *arg0, const u8 *arg1) {
    f32 outputs[24] __attribute__((aligned(16)));
    f32 points[4][3];
    u16 entryIndex = *(u16 *)arg1;
    u16 colorIndex = *(u16 *)(arg1 + 2);
    u8 *record;
    u8 *color;
    u32 srcColor;
    u32 dstColor;
    s32 pointOffset;
    s32 recordOffset;
    s32 count;
    s32 c0, c1, c2, c3;
    s32 state;

    record = *(u8 **)(*(u8 **)((u8 *)arg0 + 0x14) + 0x1C) + (*(u16 *)arg1 * 0x28);
    color = *(u8 **)(*(u8 **)((u8 *)arg0 + 0x14) + 0x20) + (*(u16 *)(arg1 + 2) * 8);
    for (count = 0; count < record[2]; count++) {
        f32 x = *(f32 *)((record + 8) + (count * 8));
        f32 y = *(f32 *)(record + count * 8 + 0xC);
        points[count][0] = *(f32 *)(arg1 + 0x14) + (x * *(f32 *)(arg1 + 4) + y * *(f32 *)(arg1 + 0xC));
        points[count][1] = *(f32 *)(arg1 + 0x18) + (x * *(f32 *)(arg1 + 8) + y * *(f32 *)(arg1 + 0x10));
        points[count][2] = 0.0f;
        points[count][0] = points[count][0] - 320.0f;
        points[count][1] = -(points[count][1] - 240.0f);
    }

    srcColor = *(u32 *)(record + 4);
    {
        u32 a = (srcColor >> 24) & 0xFF;
        u32 r = (srcColor >> 16) & 0xFF;
        u32 g = (srcColor >> 8) & 0xFF;
        u32 b = srcColor & 0xFF;
        c0 = clampHigh_80238BF4(clampLow_80238BF4(((s8)color[7] * 2) + (((s8)color[3] * (s32)(a * 2)) / 255)));
        c1 = clampHigh_80238BF4(clampLow_80238BF4(((s8)color[4] * 2) + (((s8)color[0] * (s32)(r * 2)) / 255)));
        c2 = clampHigh_80238BF4(clampLow_80238BF4(((s8)color[5] * 2) + (((s8)color[1] * (s32)(g * 2)) / 255)));
        c3 = clampHigh_80238BF4(clampLow_80238BF4(((s8)color[6] * 2) + (((s8)color[2] * (s32)(b * 2)) / 255)));
    }

    dstColor = ((u32)c0 << 24) | ((u32)(u8)c1 << 16) | ((u32)(u8)c2 << 8) | (u32)(u8)c3;
    state = (s32)getCurrentUIContext();
    fillVertex(&outputs[0], (s32)dstColor, points[0][0], points[0][1], 0.0f, 0.0f, 0.0f);
    fillVertex(&outputs[6], (s32)dstColor, points[1][0], points[1][1], 0.0f, 1.0f, 0.0f);
    fillVertex(&outputs[12], (s32)dstColor, points[2][0], points[2][1], 0.0f, 0.0f, 1.0f);
    if (record[2] == 4) {
        fillVertex(&outputs[18], (s32)dstColor, points[3][0], points[3][1], 0.0f, 1.0f, 1.0f);
    }
    {
        u16 indices6[6] = { 0, 1, 3, 0, 3, 2 };
        u16 indices3[3] = { 0, 1, 2 };
        ((void (*)(s32, s32))DrawList_beginMode2Draw)(*(s32 *)(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x14) + 0x18) + (*(u16 *)record * 0x14)), state);
        if (record[2] == 4) {
            DrawList_SubmitTriangles(&outputs[0], 4, indices6, 6);
        } else {
            DrawList_SubmitTriangles(&outputs[0], 3, indices3, 3);
        }
    }
    DrawList_RestoreNormalMode();
}
#pragma scheduling invalid_target
void fn_80238FCC(u32 arg0, u32 arg1) {
    u8 *data = *(u8 **)((u8 *)arg0 + 0x14);
    s32 stride = *(s32 *)(data + 4);
    s32 offset = 0;
    u8 *entry = (u8 *)(*(s32 *)(data + 0x24) + (s32)((arg1 % (u32)stride) * 0xC));
    s32 i = 0;
    while (i < *(u16 *)entry) {
        void *temp;
        temp = (void *)arg0;
        fn_80238BF4(temp, *(u8 **)(entry + 8) + offset);
        offset += 0x1C;
        i++;
    }
}

#pragma dont_inline on
/* Initializes an SWF/animation state: clears data/frame fields, enables playback/loop flags, and records the current time. */
/* Initialize an SWF/animation state: clear data/frame fields, enable playback/loop flags, and record the current time. */ void initAnimState(void *animState) {
    *(int *)((char *)animState + 0x14) = 0;
    *(int *)((char *)animState + 8) = 0;
    *(char *)((char *)animState + 4) = 1;
    *(char *)((char *)animState + 5) = 1;
    *(int *)animState = KERNEL_GetTimeMs();
    *(int *)((char *)animState + 0x10) = 0;
    *(int *)((char *)animState + 0xC) = 0;
}
#pragma push
#pragma scheduling on
#pragma peephole on
void loadSwfData(void *arg0, s32 arg1)
{
  typedef struct SwfTexture {
    u32 id;
    u8 pad[0x10];
  } SwfTexture;
  typedef struct SwfVert {
    f32 x;
    f32 y;
  } SwfVert;
  typedef struct SwfShape {
    u16 texIndex;
    u8 numVerts;
    u8 pad;
    u32 color;
    SwfVert verts[4];
  } SwfShape;
  typedef struct SwfPlacement {
    u16 shapeIndex;
    u16 colorIndex;
    f32 m[6];
  } SwfPlacement;
  typedef struct SwfFrame {
    u16 numPlacements;
    u16 pad;
    void *unk04;
    SwfPlacement *placements;
  } SwfFrame;
  typedef struct SwfHeader {
    u32 frameRate;
    u32 numFrames;
    u32 numTextures;
    u32 numShapes;
    u32 numColors;
    u32 unk14;
    SwfTexture *textures;
    SwfShape *shapes;
    void *colors;
    SwfFrame *frames;
  } SwfHeader;
  typedef struct SwfObj {
    u8 pad[0x14];
    SwfHeader *header;
  } SwfObj;

  SwfObj *obj = (SwfObj *) arg0;
  s32 unused;
  u32 version;
  u8 valid;
  u8 swap;
  void *loaded;
  unused = 0;
  valid = 0;
  swap = 0;
  version = 1;
  loaded = getResourceData(arg1, 0x53574632, &version, &unused, &valid, &swap);
  obj->header = (SwfHeader *) loaded;
  if (loaded == 0)
  {
    Abend_Log(lbl_80340AD0, arg1);
    return;
  }
  if (version != 1)
  {
    Abend_Panic(lbl_80340B00, 1, version);
  }
  if (swap != 0)
  {
    u8 *data = (u8 *) obj->header;
    s32 j;
    u32 i;
    SWAP32_AT(&obj->header->frameRate, 0);
    SWAP32_AT(&obj->header->numFrames, 0);
    SWAP32_AT(&obj->header->numTextures, 0);
    SWAP32_AT(&obj->header->numShapes, 0);
    SWAP32_AT(&obj->header->numColors, 0);
    SWAP32_AT(&obj->header->unk14, 0);
    SWAP32_AT(&obj->header->textures, 0);
    SWAP32_AT(&obj->header->shapes, 0);
    SWAP32_AT(&obj->header->colors, 0);
    SWAP32_AT(&obj->header->frames, 0);

    obj->header->textures = (SwfTexture *) (data + (u32) obj->header->textures);
    obj->header->shapes = (SwfShape *) (data + (u32) obj->header->shapes);
    obj->header->colors = (void *) (data + (u32) obj->header->colors);
    obj->header->frames = (SwfFrame *) (data + (u32) obj->header->frames);

    for (i = 0; i < obj->header->numFrames; i++)
    {
      obj->header->frames[i].placements = (SwfPlacement *) (data + (u32) obj->header->frames[i].placements);
      if (obj->header->frames[i].unk04 != 0)
      {
        obj->header->frames[i].unk04 = (void *) (data + (u32) obj->header->frames[i].unk04);
      }
    }

    for (i = 0; i < obj->header->numTextures; i++)
    {
      SWAP32_AT(&obj->header->textures[i].id, 0);
    }

    i = 0;
    if (obj->header->numShapes != 0)
    {
      for (; i < obj->header->numShapes; i++)
      {
        SWAP16_AT(&obj->header->shapes[i].texIndex, 0);
        SWAP32_AT(&obj->header->shapes[i].color, 0);
        for (j = 0; j < 4; j++)
        {
          SWAP32_AT(&obj->header->shapes[i].verts[j].x, 0);
          SWAP32_AT(&obj->header->shapes[i].verts[j].y, 0);
        }
      }
    }

    for (i = 0; i < obj->header->numFrames; i++)
    {
      SwfFrame *frame = &obj->header->frames[i];
      SWAP16_AT(&frame->numPlacements, 0);
      for (j = 0; j < frame->numPlacements; j++)
      {
        SwfPlacement *p = &frame->placements[j];
        SWAP16_AT(&p->shapeIndex, 0);
        SWAP16_AT(&p->colorIndex, 0);
        SWAP32_AT(&p->m[0], 0);
        SWAP32_AT(&p->m[1], 0);
        SWAP32_AT(&p->m[2], 0);
        SWAP32_AT(&p->m[3], 0);
        SWAP32_AT(&p->m[4], 0);
        SWAP32_AT(&p->m[5], 0);
      }
    }
  }
}
#pragma pop
#pragma scheduling on
/* Reset the SWF animator state at animState (initAnimState) and return the same handle. */ s32 resetAnimState(s32 animState) {
    // Reset the timed frame-animator state at `state` and return the same handle.
    initAnimState((void *)animState);
    return animState;
}

/* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */ s32 deleteSw2MovieState(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        freeNewBlock(object);
    }
    return object;
}

/* Advances a frame index on a timed object when its rate timer elapses, clamping or wrapping within min/max bounds. */
/* Advance an animation's current frame when its timer elapses: frame++ gated by 1000/frameRate ms since the last update, clamped to [min,max] or wrapped to min when looping; +4 enables, +5 wraps. */ void advanceAnimationFrame(void *anim) {
    s32 nowMs;
    u32 nextFrame;
    u32 maxFrame;
    u32 minFrame;
    u32 frameRate;

    if (*(u32 **)((u8 *)anim + 0x14) != 0 && *((u8 *)anim + 4) != 0) {
        nowMs = KERNEL_GetTimeMs();
        frameRate = **(u32 **)((u8 *)anim + 0x14);
        if ((u32)(nowMs - *(s32 *)anim) >= 1000U / frameRate) {
            maxFrame = *(u32 *)((u8 *)anim + 0x10);
            nextFrame = *(u32 *)((u8 *)anim + 8) + 1;
            *(u32 *)((u8 *)anim + 8) = nextFrame;
            if (nextFrame > maxFrame) {
                if (*((u8 *)anim + 5) != 0) {
                    *(u32 *)((u8 *)anim + 8) = *(u32 *)((u8 *)anim + 0xC);
                } else {
                    *(u32 *)((u8 *)anim + 8) = maxFrame;
                }
            } else {
                minFrame = *(u32 *)((u8 *)anim + 0xC);
                if (nextFrame < minFrame) {
                    *(u32 *)((u8 *)anim + 8) = minFrame;
                }
            }
            *(s32 *)anim = nowMs;
        }
    }
}

/* Draws the SW2 animation's current frame when its SWF data is loaded (+0x14). */ void drawSw2Animation(u32 anim) {
    /* If an SWF animation is loaded (+0x14), draw its current frame (index at +0x8). */
    if (*(u32 *)(anim + 0x14) != 0) {
        ((void (*)(u32, u32))fn_80238FCC)(anim, *(u32 *)(anim + 8));
    }
}

extern void loadSwfData(void *, s32);
extern s32 RegisterTextureByName(void *, s32);
extern void Abend_Log(const char *, ...);
extern char lbl_80340B2C[];
void loadSw2Animation(void *anim, s32 animName) {
    s32 texOffset;
    s32 texIndex;
    u8 *swfData;
    /* Loads an SW2 animation into anim: initializes the animation state (initAnimState),
       loads the SWF resource by name (loadSwfData — on failure logs "SWF: Error loading
       SW2 animation %s!" from lbl_80340B2C and stops), then walks the SWF's texture-entry
       table (array at swfData+0x18, 0x14 bytes per entry): each entry with a name is
       registered through RegisterTextureByName and its slot stored back in the entry,
       while a nameless entry is marked invalid (-1). anim+0x10 is seeded from the SWF
       header's count field at +4 minus one. */
    ((void (*)())initAnimState)();
    loadSwfData(anim, animName);
    swfData = *(u8 **)((u8 *)anim + 0x14);
    if (swfData == 0) {
        Abend_Log(lbl_80340B2C, animName);
        return;
    }
    *(s32 *)((u8 *)anim + 0xC) = 0;
    texIndex = 0;
    texOffset = 0;
    *(s32 *)((u8 *)anim + 0x10) = *(s32 *)(swfData + 4) - 1;
    while ((u32)texIndex < *(u32 *)(*(u8 **)((u8 *)anim + 0x14) + 8)) {
        u8 *texEntry = *(u8 **)(*(u8 **)((u8 *)anim + 0x14) + 0x18) + texOffset;
        if ((s8)texEntry[4] != 0) {
            void *texture = (void *)RegisterTextureByName(texEntry + 4, 0);
            *(void **)(*(u8 **)(*(u8 **)((u8 *)anim + 0x14) + 0x18) + texOffset) = texture;
        } else {
            *(s32 *)texEntry = -1;
        }
        texOffset += 0x14;
        texIndex++;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Unload a loaded SW2 animation: release each registered texture of the SWF's 0x14-byte texture-entry table (marking the slot freed with -2), then release the SWF resource and clear the animation's pointer at +0x14. */ void unloadSw2Animation(void *anim) {
    /* Release every texture of a loaded SWF animation (each 0x14-byte entry holds
       a texture id in its first word), mark it freed (-2), then free the SWF data
       and clear the pointer at +0x14. */
    s32 texOffset;
    u32 texIndex;
    s32 freedTextureId = -2;
    if (*(void **)((u8 *)anim + 0x14) != 0) {
        texIndex = 0;
        texOffset = 0;
        while (texIndex < *(u32 *)(*(u8 **)((u8 *)anim + 0x14) + 8)) {
            if (*(s32 *)(*(u8 **)(*(u8 **)((u8 *)anim + 0x14) + 0x18) + texOffset) != -2) {
                releaseTextureRef(*(s32 *)(*(u8 **)(*(u8 **)((u8 *)anim + 0x14) + 0x18) + texOffset));
                *(s32 *)(*(u8 **)(*(u8 **)((u8 *)anim + 0x14) + 0x18) + texOffset) = freedTextureId;
            }
            texOffset += 0x14;
            texIndex++;
        }
        releaseResource(*(void **)((u8 *)anim + 0x14));
        *(u32 *)((u8 *)anim + 0x14) = 0;
    }
}
#pragma pop
