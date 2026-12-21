// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned char u8;
typedef signed char s8;
typedef long s32;

/* Drop a reference to a loaded resource (forwards to Resource_Release). */
/* Tail-call alias of Resource_Release. */ void releaseAnimDataRef(void) {
    Resource_Release();
}

extern void releaseAnimBuffer(s32);
extern void noopReleaseMrbnResource(s32);
extern void MRModel_ReleaseModel(s32);
extern void fn_80128668(s32);
extern void destroyResourceStream(s32);
extern s32 createResourceStream(s32);
/* The anim streaming-buffer pool: the 8 buffers of 0x4000 bytes initAnimBufferPool asks
 * the allocator for, and the in-use flag of each (0 free, 1 taken).  acquireAnimBuffer
 * hands out the next free one and releaseAnimBuffer gives one back. */
extern s8 sAnimBufferInUse[8];
extern s32 sAnimBufferPool[8];

extern s32 fn_801E5E24(s32, void*, s32, void*);
extern void transformPoint(void*, void*, s32);
extern void mat33Mul(void*, void*, s32);
extern void MRModel_SubmitInstanceAt(s32, void*, s32, s32);
extern void Abend_Panic(const char*, ...);
extern char lbl_80339A20[]; /* "anim: release_buffer: unknown buffer %p" */
#pragma scheduling invalid_target
/* RealName: AnimBufferPool_Acquire — return the next free anim streaming buffer, or 0 if all 8 slots are in use. */
s32 acquireAnimBuffer(void) {
    s32 i;
    s32 buffer;
    u8 *slotFlag;

    for (i = 0, slotFlag = (u8 *)sAnimBufferInUse; i < 8; ++slotFlag, ++i) {
        if (*slotFlag == 0) {
            buffer = sAnimBufferPool[i];
            sAnimBufferInUse[i] = 1;
            return buffer;
        }
    }
    return 0;
}
#pragma scheduling invalid_target
/* Give a streaming buffer back to the anim buffer pool: clears the in-use flag of
 * the slot holding `buffer`, and reports "anim: release_buffer: unknown buffer %p"
 * (lbl_80339A20) when no slot holds it.  acquireAnimBuffer takes the next free slot;
 * freeAnimPlayer releases the one an animation player was streaming into. */
/* Give a streaming buffer back to the anim buffer pool, clearing its in-use flag; panic if no slot holds it. */ void releaseAnimBuffer(s32 buffer) {
    s32* slot = sAnimBufferPool;
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((unsigned int)*slot == (unsigned int)buffer) {
            sAnimBufferInUse[i] = 0;
            return;
        }
        slot++;
    }
    Abend_Panic(&lbl_80339A20[0], buffer);
}
#pragma scheduling reset

extern char lbl_80339A20[0x40];
/* Allocate 8 resource buffers (0x4000 bytes each) into sAnimBufferPool and clear
 * their corresponding in-use flags in sAnimBufferInUse. */
/* Fill the anim buffer pool: 8 resource streams of 0x4000 bytes into sAnimBufferPool, all in-use flags in sAnimBufferInUse cleared. */ void initAnimBufferPool(void) {
    volatile s32 *slot = sAnimBufferPool;
    volatile s8 *inUse = sAnimBufferInUse;
    s32 i = 0;

    do {
        *slot = createResourceStream(0x4000);
        i += 1;
        *inUse = 0;
        slot += 1;
        inUse += 1;
    } while (i < 8);
}

#pragma scheduling invalid_target
void freeAnimBufferPool(void) {
    /* Free every buffer in the anim streaming-buffer pool. */
    s32 *slotPtr = sAnimBufferPool;
    s32 index = 0;
    do {
        destroyResourceStream(*slotPtr);
        index += 1;
        slotPtr += 1;
    } while (index < 8);
}
extern s32 *findMRBNGroup(void);
extern s32 getMRBNRecordCount(void *);
extern s32 mrModelCreateFromPath(s32, s32, s32);
extern void *operatorNew(s32, const char *);
extern void *memset(void *, int, unsigned long);
extern const char lbl_80339A48[];
extern char lbl_8055AEF8;
extern float lbl_80562D78;
extern float lbl_80562D7C;
#pragma scheduling on
/* Create the "mranm" anim player: load the model's MRBN bone set (panic if absent), allocate and zero the 0x73C-byte player, and preset its per-frame transform slots. */ void *createAnimPlayer(s32 modelPath, s32 flag, s32 modelArg) {
    void *result;
    s32 handle;
    s32 *entry;
    float *dst;
    float *src;
    u8 *base;
    s32 i;
    float fOne;
    float fZero;
    float fInit;

    result = (void *)modelPath;
    handle = mrModelCreateFromPath(modelPath, modelArg, 0);
    entry = ((s32 *(*)(s32))findMRBNGroup)(handle);
    if (entry == 0) {
        ((void (*)(const char *, ...))Abend_Panic)(lbl_80339A48, result);
    }
    result = operatorNew(0x73C, (const char *)&lbl_8055AEF8);
    memset(result, 0, 0x73C);
    *(s32 *)((u8 *)result + 8) = getMRBNRecordCount(entry);
    fInit = 0.0f;
    *(s32 **)((u8 *)result + 4) = entry;
    *(s32 *)result = handle;
    *(float *)((u8 *)result + 0x38) = fInit;
    *(s32 *)((u8 *)result + 0x10) = 0;
    *(s32 *)((u8 *)result + 0x18) = 0;
    *(s32 *)((u8 *)result + 0x1C) = -1;
    *((u8 *)result + 0xD) = 0;
    if (flag == 1) {
        *((u8 *)result + 0xD) = 1;
    }
    fZero = 0.0f;
    *(s32 *)((u8 *)result + 0x14) = 0;
    base = (u8 *)result;
    fOne = 1.0f;
    dst = (float *)(base + 0x3C);
    *((u8 *)result + 0xC) = 0;
    src = (float *)(base + 0x53C);
    i = 0;
    while (i < *(s32 *)((u8 *)result + 8) + 1) {
        dst[0] = fZero;
        i++;
        dst[1] = fZero;
        dst[2] = fZero;
        dst[3] = fOne;
        dst[4] = fZero;
        dst[5] = fZero;
        dst[6] = fZero;
        dst[7] = fOne;
        dst[9] = fZero;
        dst[8] = fZero;
        dst += 10;
        src[0] = fZero;
        src[1] = fZero;
        src[2] = fZero;
        src += 4;
        *(float *)(base + 0x548) = fOne;
        base += 0x10;
    }
    return result;
}
/* Free an animation player object (the 0x73C-byte AnimPlayer that createAnimPlayer
 * builds): hand its streaming buffer slot back to the 8-slot pool, release its
 * resource entry and model handle, then return the object's memory to the
 * allocator. */
void freeAnimPlayer(void* playerObj) {
    /* Head of the animation player object; the file's AnimPlayer typedef
       (further down) describes the whole 0x73C bytes. */
    struct AnimPlayerHead {
        s32 handle;     /* 0x00 model handle */
        void* res;      /* 0x04 MRBN resource entry */
        s32 trackCount; /* 0x08 */
        u8 flagC;       /* 0x0C */
        u8 flagD;       /* 0x0D */
        u8 padE[2];
        void* data;     /* 0x10 animation data */
        s32 stream;     /* 0x14 streaming buffer slot */
    };
    struct AnimPlayerHead* player = (struct AnimPlayerHead*)playerObj;
    s32 stream = player->stream;

    if (stream != 0) {
        /* the cast keeps -ipa file from inlining this call */
        ((void (*)(s32))releaseAnimBuffer)(stream);
    }
    noopReleaseMrbnResource((s32)player->res);
    MRModel_ReleaseModel(player->handle);
    fn_80128668((s32)playerObj);
}

extern void *getResourceData(const char *, unsigned int, int *, int *, unsigned char *, unsigned char *);
extern char *strcpy(char *, const char *);
extern char *gameStrrchr(const char *, int);
extern void gameStrcat(char *, const char *);
extern const char STR_ANIM_CANT_GET[];
extern const char STR_ANIM_WRONG_VERSION[];
extern char sAn0Ext;
void *loadAnimResource(char *path) {
    /* Load an animation resource ('Anim' fourcc) by path, validate its version, and derive its base name with ".an0". */
    struct {
        unsigned char swapEndian;
        unsigned char isNew;
        unsigned char pad[2];
        int version;
        int dataSize;
    } loadInfo;
    char *animData;

    loadInfo.dataSize = 0;
    loadInfo.isNew = 0;
    loadInfo.swapEndian = 0;
    animData = (char *)getResourceData(path, 0x416e696d, &loadInfo.version, &loadInfo.dataSize, &loadInfo.isNew, &loadInfo.swapEndian);
    if (animData == 0)
        Abend_Panic(STR_ANIM_CANT_GET, path);
    if ((unsigned int)loadInfo.version != 2)
        Abend_Panic(STR_ANIM_WRONG_VERSION, path, loadInfo.version, 2);
    strcpy(animData + 0x10, path);
    {
        char *dot = gameStrrchr(animData + 0x10, 0x2e);
        if (dot != 0)
            *dot = 0;
    }
    gameStrcat(animData + 0x10, &sAn0Ext);
    return animData;
}

/* Set the byte-sized flag at offset 0xC of an animation-data object (whose name string starts at +0x10). */
void setAnimDataFlag(void *animData, s8 value) {
    ((s8 *)animData)[0xC] = value;
}

typedef unsigned int u32;
extern int startResourceStream();
extern void Abend_Panic(const char *, ...);
typedef unsigned long long u64;
typedef struct AnimTrack {
    float a[4];
    float b[4];
    float t0;
    float t1;
} AnimTrack;
typedef struct AnimKey {
    s32 n;
    float t;
    float v[4];
} AnimKey;
typedef struct AnimData {
    s32 count;
    s32 inlineCount;
    s32 trackCount;
    float endTime;
    char name[16];
    u64 keys[1];
} AnimData;
typedef struct AnimPlayer {
    s32 handle;
    void *res;
    s32 trackCount;
    u8 flagC;
    u8 flagD;
    u8 padE[2];
    AnimData *data;
    s32 stream;
    s32 frame;
    s32 cached;
    AnimKey cache;
    float time;
    AnimTrack tr[32];
    float out[32][4];
} AnimPlayer;

extern float lbl_80562D80;
extern float lbl_80562D84;
extern float lbl_80562D88;
extern float lbl_80562D8C;
extern float lbl_80562D90;
extern float lbl_80562D94;
extern s32 lbl_8055EAD0;
extern char lbl_80339B48[];
extern void runResourceStreamPrefetch(s32);
extern s32 getResourceStreamBoundary(s32);
extern s32 readResourceStream(s32, void *, s32);
extern void Abend_Log(const char *, ...);
extern double mslSqrt(double);

#define NORM(v) (((float)(u32)(v) - lbl_80562D78) / lbl_80562D80)
#define CLAMP(v) \
    t = (lbl_80562D7C < NORM(v)) ? lbl_80562D7C : NORM(v); \
    t = (t > lbl_80562D78) ? t : lbl_80562D78;

#define NORMC(v) (((float)(u32)(v) - cZero) / cDiv)
#define CLAMPC(v) \
    t = (cOne < NORMC(v)) ? cOne : NORMC(v); \
    t = (t > cZero) ? t : cZero;

#pragma dont_inline on
#pragma push
#pragma processor 750
void startAnimPlayer(void *arg0, void *arg1, float farg0)
{
  float *dst;
  float *src;
  s32 i;
  double v[4];
  u32 sp8;
  const char *messages = lbl_80339A20;
  *((void **) (((u8 *) arg0) + 0x10)) = arg1;
  *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1C)) = -1;
  *((float *) (((u8 *) arg0) + 0x38)) = -farg0;
  if ((arg1 != 0) && ((*((s32 *) (((u8 *) arg0) + 8))) < (*((s32 *) (((u8 *) arg1) + 8)))))
  {
    Abend_Panic(messages + 0x80);
  }
  dst = (float *) (((u8 *) arg0) + 0x3C);
  src = (float *) arg0;
  i = 0;
  while (i < ((*((s32 *) (((u8 *) arg0) + 8))) + 1))
  {
    v[0] = src[0x53C / 4];
    i++;
    dst[4] = v[0];
    v[1] = src[0x540 / 4];
    dst[5] = v[1];
    v[2] = src[0x544 / 4];
    dst[6] = v[2];
    v[3] = src[0x548 / 4];
    src += 4;
    dst[7] = v[3];
    {
      float t0 = (float) v[0];
      float t1 = (float) v[1];
      float t2 = (float) v[2];
      float t3 = (float) v[3];
      dst[0] = t0;
      dst[1] = t1;
      dst[2] = t2;
      dst[3] = t3;
    }
    dst[9] = -farg0;
    dst[8] = -farg0;
    dst += 10;
  }

  if ((arg1 != 0) && ((*((s32 *) arg1)) > (*((s32 *) (((u8 *) arg1) + 4)))))
  {
    if ((*(((u8 *) arg0) + 0xD)) == 0)
    {
      Abend_Panic(messages + ((unsigned int) 0xB8));
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x14))) == 0)
    {
      *((s32 *) (((u8 *) arg0) + 0x14)) = acquireAnimBuffer();
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x14))) == 0)
    {
      *((void **) (((u8 *) arg0) + 0x10)) = 0;
      return;
    }
    if (startResourceStream(((u8 *) arg1) + 0x10, 0x416E6D30, &sp8) == 0)
    {
      Abend_Panic(messages + 0x100, ((u8 *) arg1) + ((0x10 & 0xFFFFu) & 0xFFFFu));
    }
    if (sp8 != 2)
    {
      Abend_Panic(messages + 0x58, ((u8 *) arg1) + (0x10 & 0xFFFFFFFF), 2);
    }
  }
  else
    if ((*((s32 *) (((u8 *) arg0) + 0x14))) != 0)
  {
    releaseAnimBuffer(*((s32 *) (((u8 *) arg0) + 0x14)));
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
  }
}
#pragma pop

#pragma push
#pragma processor 750
void fn_801E6E9C(AnimPlayer *obj, float dt)
{
  AnimData *data = obj->data;
  float cZero;
  float cOne;
  float time = obj->time;
  float t;
  AnimKey key;
  u64 raw;
  AnimTrack *e;
  s32 i;
#define NORMF(v) (((float)(u32)(v) - cZero) / 65535.0f)
#define CLAMPF(v) \
    t = (cOne < NORMF(v)) ? cOne : NORMF(v); \
    t = (t > cZero) ? t : cZero;
  if (data != 0)
  {
    if (obj->stream != 0)
    {
      runResourceStreamPrefetch(obj->stream);
    }
    cZero = lbl_80562D78;
    cOne = lbl_80562D7C;
    while (obj->frame < data->count)
    {
      if (obj->cached != obj->frame)
      {
        u32 tag;
        u32 at;
        if (obj->frame < data->inlineCount)
        {
          raw = data->keys[obj->frame];
        }
        else if (readResourceStream(obj->stream, &raw, 8) == 0)
        {
          if (lbl_8055EAD0 == 0)
          {
            Abend_Log(lbl_80339B48, obj->frame, getResourceStreamBoundary(obj->stream));
          }
          lbl_8055EAD0 = lbl_8055EAD0 + 1;
          if (lbl_8055EAD0 > 200)
          {
            lbl_8055EAD0 = 0;
          }
          break;
        }
        at = (((u32)(raw >> 6)) & 0x3ff) << 6;
        tag = (u32)raw & 0x3f;
        key.n = tag - 1;
        CLAMPF(at);
        key.t = cZero + (t * 17.05f);
        if (tag != 0)
        {
          u32 a0 = (((u32)(raw >> 16)) & 0xfff) << 4;
          u32 a1 = (((u32)(raw >> 28)) & 0xfff) << 4;
          u32 a2 = (((u32)(raw >> 40)) & 0xfff) << 4;
          u32 a3 = (((u32)(raw >> 52)) & 0xfff) << 4;
          CLAMPF(a0);
          key.v[0] = -1.0f + (t * 2.0f);
          CLAMPF(a1);
          key.v[1] = -1.0f + (t * 2.0f);
          CLAMPF(a2);
          key.v[2] = -1.0f + (t * 2.0f);
          CLAMPF(a3);
          key.v[3] = -1.0f + (t * 2.0f);
        }
        else
        {
          u32 a0 = ((u32)(raw >> 16)) & 0xffff;
          u32 a1 = ((u32)(raw >> 32)) & 0xffff;
          u32 a2 = (u32)(raw >> 48);
          CLAMPF(a0);
          key.v[0] = 20.0f * (-1.0f + (t * 2.0f));
          CLAMPF(a1);
          key.v[1] = 20.0f * (-1.0f + (t * 2.0f));
          CLAMPF(a2);
          key.v[2] = 20.0f * (-1.0f + (t * 2.0f));
        }
        obj->cache = key;
        obj->cached = obj->frame;
      }
      else
      {
        key = obj->cache;
      }
      e = &obj->tr[key.n + 1];
      if (!(time >= e->t1))
      {
        break;
      }
      e->a[0] = e->b[0];
      e->a[1] = e->b[1];
      e->a[2] = e->b[2];
      e->a[3] = e->b[3];
      e->b[0] = key.v[0];
      e->b[1] = key.v[1];
      e->b[2] = key.v[2];
      e->b[3] = key.v[3];
      {
        float t1 = e->t1;
        e->t0 = t1;
        e->t1 = key.t + ((t1 > cZero) ? t1 : cZero);
      }
      obj->frame++;
    }

    {
      float newTime = time + dt;
      obj->time = newTime;
      if (((obj->flagC != 0) && (obj->frame >= data->count))) {
          if ((newTime >= data->endTime)) {
            startAnimPlayer(obj, data, lbl_80562D78);
          }
      }
    }
  }
  for (i = 0; i < (obj->trackCount + 1); i++)
  {
    AnimTrack *k = &obj->tr[i];
    float t0 = k->t0;
    float t1 = k->t1;
    float lim = t1 - 0.001f;
    float s;
    t0 = (lim < t0) ? lim : t0;
    s = (time - t0) / (t1 - t0);
    if (1.0f < s)
    {
      s = 1.0f;
    }
    s = (s > 0.0f) ? s : 0.0f;
    if (i > 0)
    {
      float r = 1.0f - s;
      float len;
      obj->out[i][0] = (k->a[0] * r) + (k->b[0] * s);
      obj->out[i][1] = (k->a[1] * r) + (k->b[1] * s);
      obj->out[i][2] = (k->a[2] * r) + (k->b[2] * s);
      obj->out[i][3] = (k->a[3] * r) + (k->b[3] * s);
      len = (float) mslSqrt((obj->out[i][0] * obj->out[i][0]) + ((obj->out[i][1] * obj->out[i][1]) + ((obj->out[i][3] * obj->out[i][3]) + (obj->out[i][2] * obj->out[i][2]))));
      len = 1.0f / len;
      obj->out[i][0] *= len;
      obj->out[i][1] *= len;
      obj->out[i][2] *= len;
      obj->out[i][3] *= len;
    }
    else
    {
      float r = 1.0f - s;
      obj->out[i][0] = (k->a[0] * r) + (k->b[0] * s);
      obj->out[i][1] = (k->a[1] * r) + (k->b[1] * s);
      obj->out[i][2] = (k->a[2] * r) + (k->b[2] * s);
      obj->out[i][3] = 0.0f;
    }
  }
}
#pragma pop

/* Draws the model for an animation node by building its world transform and submitting it. */
/* Draw one animation node's model: build its world transform, transform the node position, and submit the instance. */ void drawAnimNodeModel(void* animNode, s32 viewMatrix) {
    u8 scratch[0x5c];
    s32 entryId;

    entryId = fn_801E5E24(*(s32*)((u8*)animNode + 4), (u8*)animNode + 0x53c,
                             *(s32*)((u8*)animNode + 8), scratch + 0x30);
    transformPoint(scratch + 0x24, scratch + 0x54, viewMatrix);
    mat33Mul(scratch, scratch + 0x30, viewMatrix);
    MRModel_SubmitInstanceAt(*(s32*)animNode, scratch, entryId, -1);
}
#pragma scheduling reset
s32 isAnimClipFinished(void *player) {
#define mCurrentEntry ((u8 *)player + 0x10)
#define mIndex ((u8 *)player + 0x18)
#define mTime ((u8 *)player + 0x38)
    /* True when the animation player's current clip has ended: it has data,
     * its frame reached the clip's count and its time the clip's endTime. */
    s32 result;
    s32 *entry;
    entry = *(s32 **)mCurrentEntry;
    if (entry != 0) {
        result = 0;
        if (*(s32 *)mIndex >= entry[0] && *(float *)mTime >= *(float *)((u8 *)entry + 0xC)) {
            result = 1;
        }
        return result;
    }
    return 0;
#undef mCurrentEntry
#undef mIndex
#undef mTime
}

/* Return the cap (8) used to clamp the nearby-object counter activeAnimCount in updateStageDistanceAnims. */
int getMaxTrackedObjects(void) {
    return 8;
}

