// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { double a, b, c, d, e, f, g, h; } Key64;
typedef struct CacheEntry { void *obj; unsigned char name[0x40]; int ref; } CacheEntry;
extern int strcmp(const char *, const char *);
extern void *getQuietValueFile(const char *);
extern void releaseValueFile(void *);
extern void *fn_8013184C(void);
extern void Abend_Log(const char *, ...);
extern const char sLineInfoValFile[];
extern const char sLineInfoUsingTableMsg[];
#pragma cplusplus on
class CacheSrc {
public:
    virtual void *open(const char *);
    virtual void v1();
    virtual int has(const char *);
};
#pragma cplusplus reset
struct CacheVt;
typedef struct CacheObj { struct CacheVt *vt; } CacheObj;
struct CacheVt { void *pad[2]; void *(*m2)(CacheObj *, char *); void *pad3; int (*m4)(CacheObj *, char *); };
extern unsigned char lineInfoCache[];
extern char *strchr(const char *, int);
extern char *gameStrrchr(char *, int);
extern void *operatorNew(int, const char *);
extern void initLineBlocks(void *);
extern void setDefaultLineParamsTail(void *lineParams);
extern const char lbl_8032C414[];

/* The heap tag every LineInfo is allocated under. */
#define LINE_INFO_TAG lbl_8032C414 /* "LineInfo" */

// A LineInfo: the record the resource cache (lineInfoCache) holds a resource
// under its name, as buildLineInfo builds it around a loaded resource and
// buildDefaultLineInfo builds the default one used when it cannot be opened.
typedef struct CacheResource {
    unsigned char name[0x40];   // at 0x00: the name the entry is filed under
    unsigned char blocks[0x20]; // at 0x40: block list head and line parameters;
                                //        initLineBlocks defaults them, destroyNodeList
                                //        frees the list with the resource
    float params[5];            // at 0x60: min_t, max_t, min_dist, curv_t and
                                //        curv_dist; setDefaultLineParamsTail sets the
                                //        defaults, fillLineParams the configured
                                //        values (see the "lineinfo" selector)
    int buffer;                 // at 0x74: buffer released with the resource
} CacheResource;
/* Copy up to arg1 chars from arg2 into arg0 (NUL-terminating on truncation), then return basename without path prefix and with extension stripped. */
/* Copy up to maxChars chars of path into dest (NUL-terminating on truncation), then return the basename: strip any path prefix and any extension. */ char *copyBasename(char *dest, int maxChars, const char *path) {
    char *base = dest;
    char *dst = base;
    const unsigned char *src = (const unsigned char *)path;
    int n = maxChars;
    unsigned char c;
    goto copy;
count_check:
    if (--n > 0)
        goto copy;
    dst[-1] = 0;
    goto copied;
copy:
    c = *src++;
    *dst++ = (char)c;
    if ((signed char)c != 0)
        goto count_check;
copied:
    if (strchr(base, '/') != 0)
        base = strchr(base, '/') + 1;
    {
        char *p = gameStrrchr(base, '.');
        if (p)
            *p = 0;
    }
    return base;
}

extern float lbl_80561480;
extern float lbl_80561484;
extern float lbl_80561488;
extern float lbl_8056148C;
extern float lbl_80561490;
/* Default line parameters written into CacheResource.params by setDefaultLineParams. */
#define DEFAULT_MIN_T    lbl_80561480 /* 0.5  */
#define DEFAULT_MAX_T    lbl_80561484 /* 1.5  */
#define DEFAULT_MIN_DIST lbl_80561488 /* 13.0 */
#define DEFAULT_CURV_T   lbl_80561490 /* 0.0  */
#define DEFAULT_CURV_DIST lbl_8056148C /* 60.0 */
#pragma dont_inline on
/* Fills a resource's line-parameter block (+0x00..+0x10) with the defaults: min_t=0.5, max_t=1.5, min_dist=13, curv_t=0, curv_dist=60. */ void setDefaultLineParams(void *resource) {
    /* Fill a resource's line parameters with the defaults: min_t=0.5, max_t=1.5,
     * min_dist=13, curv_t=0, curv_dist=60. */
    float curvT, curvDist, minDist, maxT, minT;
    float *lineParams = (float *)resource;
    minT = DEFAULT_MIN_T;
    maxT = DEFAULT_MAX_T;
    minDist = DEFAULT_MIN_DIST;
    curvDist = DEFAULT_CURV_DIST;
    curvT = DEFAULT_CURV_T;
    lineParams[0] = minT;
    lineParams[1] = maxT;
    lineParams[2] = minDist;
    lineParams[4] = curvDist;
    lineParams[3] = curvT;
}
#pragma dont_inline reset

extern void setDefaultLineParams(void *);
extern char lbl_8032C3D8[];
__declspec(section ".sdata") extern const char lbl_80559CE0[];
__declspec(section ".sdata") extern const char lbl_80559CE8[];
__declspec(section ".sdata") extern const char lbl_80559CF0[];
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma scheduling 603
#pragma cplusplus on
/* Fill a resource's line-parameter block from a VALT selector's "lookahead"
 * record: defaults first (setDefaultLineParams), then min_t, max_t, min_dist,
 * curv_dist and curv_t override them when the record exists. */
extern "C" void fillLineParams(void *resource, void *selector) {
    class Selector {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void *select(const char *);
    };
    class Getter {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float get(const char *, float);
    };
    float *params = (float *)resource;
    void *lookahead;

    setDefaultLineParams(resource);
    lookahead = ((Selector *)selector)->select("lookahead");
    if (lookahead != 0) {
        params[0] = ((Getter *)lookahead)->get("min_t", params[0]);
        params[1] = ((Getter *)lookahead)->get("max_t", params[1]);
        params[2] = ((Getter *)lookahead)->get("min_dist", params[2]);
        params[4] = ((Getter *)lookahead)->get("curv_dist", params[4]);
        params[3] = ((Getter *)lookahead)->get("curv_t", params[3]);
    }
}
#pragma pop
#pragma scheduling 603
extern void buildAiExceptionList(void *, int);
extern void fillLineParams(void *, void *);
extern const char sExceptionsSection[];
#pragma cplusplus on
/* Allocates and populates a LineInfo record from an opened VALT resource (reader)
   under the given name: initializes default line parameters at +0x40, copies the
   name, loads the "exceptions" section into +0x40 and the "lineinfo" curve
   parameters into +0x60, and clears the buffer pointer at +0x74. */
extern "C" void *buildLineInfo(void *reader, const char *name) {
    class ResourceReader {
      public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual int getSection(const char *);
    };
    CacheResource *info;
    int remaining;
    char *dst;
    unsigned char ch;
    info = (CacheResource *)operatorNew(sizeof(CacheResource), LINE_INFO_TAG);
    if (info != 0)
        initLineBlocks(info->blocks);
    dst = (char *)info;
    remaining = sizeof(info->name);
    goto copy;
count_check:
    if (--remaining > 0)
        goto copy;
    dst[-1] = 0;
    goto copied;
copy:
    ch = *name++;
    *dst++ = ch;
    if ((signed char)ch != 0)
        goto count_check;
copied:
    buildAiExceptionList(info->blocks, ((ResourceReader *)reader)->getSection(sExceptionsSection));
    ((void (*)(void *, void *))fillLineParams)(info->params, reader);
    *(volatile int *)&info->buffer = 0;
    return info;
}
#pragma cplusplus reset

/* Tail-call wrapper: fill the line parameters pointed to by lineParams (line->params) with their defaults, via setDefaultLineParams. */
/* Tail-call wrapper: fills the line-parameter block (line->params) with the defaults via setDefaultLineParams. */ void setDefaultLineParamsTail(void *lineParams) {
    setDefaultLineParams(lineParams);
}

#pragma scheduling invalid_target
/* Builds the default LineInfo the resource cache falls back on when a named
   resource cannot be opened: a fresh record carrying that name, the default
   line parameters at +0x40 and the default curve parameters at +0x60, and no
   buffer yet.  Returns NULL when the record cannot be allocated. */
/* Build the default LineInfo record for a resource name: allocate it, default its line blocks and line parameters, copy the NUL-terminated name in, and leave the buffer NULL. */ void *buildDefaultLineInfo(char *name) {
    CacheResource *line = (CacheResource *)operatorNew(sizeof(CacheResource), LINE_INFO_TAG);
    int count;
    char *dst;
    unsigned char c;
    if (line != 0)
        initLineBlocks(line->blocks);
    dst = (char *)line;
    count = sizeof(line->name);
    goto copy;
count_check:
    if (--count > 0)
        goto copy;
    dst[-1] = 0;
    goto copied;
copy:
    c = (unsigned char)*name++;
    *dst++ = c;
    if ((signed char)c != 0)
        goto count_check;
copied:
    setDefaultLineParamsTail(line->params);
    *(volatile int *)&line->buffer = 0;
    return line;
}
#pragma scheduling on
/* First of the two hooks the cache lookup lookupLineInfo runs on a freshly built
 * CacheResource before filing it in the cache table (lineInfoCache); the shipped
 * game leaves it empty, as it does lineInfoCacheResourceHook. */
/* First of two empty hooks lookupLineInfo runs on a freshly built CacheResource before caching it (its twin is lineInfoResourceInitHook2, lineInfoCacheResourceHook). */ void lineInfoResourceInitHook1(CacheResource *lineInfo) {

}

/* Hook run on a freshly built CacheResource by the cache lookup lookupLineInfo, just
 * after lineInfoResourceInitHook1 and before the resource is filed in the cache table
 * (lineInfoCache); the shipped game leaves it empty. */
/* Hook run on a freshly built CacheResource by lookupLineInfo, just after lineInfoResourceInitHook1 and before the resource is filed in lineInfoCache; empty in the shipped game. */ void lineInfoCacheResourceHook(CacheResource *resource) {

}

extern int strcmp(const char *, const char *);
extern void *getQuietValueFile(const char *);
extern void releaseValueFile(void *);
extern void *fn_8013184C(void);
extern void Abend_Log(const char *, ...);
extern const char sLineInfoValFile[];
extern const char sLineInfoUsingTableMsg[];
typedef struct CacheTableV { CacheEntry entry[8]; int count; } CacheTableV;
#pragma cplusplus on
#pragma scheduling on
#pragma opt_common_subs off
/* Look up the LineInfo cache entry filed under `arg0` and bump its reference
 * count: return the cached CacheResource when the name is already there,
 * otherwise build it (from the "lineinfo" value file when it can be opened,
 * else the default one), run the two hooks on it and file it under its name.
 * Returns NULL when nothing could be opened or built. */
/* Look up the LineInfo cache slot filed under `name`, building and filing it if absent, and return its resource with the reference count bumped (NULL when it cannot be built). */ extern "C" void *lookupLineInfo(char *name)
{
  Key64 keyName;
  char baseNameBuf[0x80];
  unsigned char *cachedEntry;
  int slotIndex;
  int cacheCount;
  unsigned char *cacheCursor;
  CacheSrc *valueFile;
  char *baseName;
  void *resource;
  void *handle;
  int remaining;
  char *nameDst;
  unsigned char ch;
  nameDst = (char *) (&keyName);
  remaining = 0x40;
  goto copy;
  count_check:
  if ((--remaining) > 0)
  {
    goto copy;
  }

  nameDst[-1] = 0;
  goto copied;
  copy:
  ch = (unsigned char) (*(name++));

  *(nameDst++) = ch;
  if (((signed char) ch) != 0)
  {
    goto count_check;
  }
  copied:
  cachedEntry = 0;

  cacheCursor = lineInfoCache;
  cacheCount = *((int *) (lineInfoCache + 0x240));
  slotIndex = 0;
  for (; slotIndex < cacheCount; slotIndex++)
  {
    int eq = strcmp((char *) (&keyName), ((char *) cacheCursor) + 4) == 0;
    if (eq)
    {
      cachedEntry = lineInfoCache + (slotIndex * 0x48);
      break;
    }
    cacheCursor += 0x48;
  }

  if (cachedEntry == 0)
  {
    resource = 0;
    valueFile = (CacheSrc *) getQuietValueFile(sLineInfoValFile);
    if (valueFile != 0)
    {
      baseName = copyBasename(baseNameBuf, 0x80, (char *) (&keyName));
      if (valueFile->has(baseName))
      {
        handle = valueFile->open(baseName);
      }
      else
      {
        handle = 0;
      }
      if (handle != 0)
      {
        Abend_Log(sLineInfoUsingTableMsg, baseName);
      }
      else
      {
        handle = fn_8013184C();
      }
      resource = buildLineInfo(handle, (char *) (&keyName));
      releaseValueFile(valueFile);
    }
    if (resource == 0)
    {
      resource = buildDefaultLineInfo((char *) (&keyName));
    }
    if (resource != 0)
    {
      ((void (*)(void *)) lineInfoResourceInitHook1)(resource);
      ((void (*)(void *)) lineInfoCacheResourceHook)(resource);
    }
    if (resource != 0)
    {
      Key64 tmp;
      unsigned char *s = (unsigned char *) (&tmp);
      unsigned char *t = lineInfoCache;
      int idx;
      tmp.a = keyName.a;
      tmp.b = keyName.b;
      tmp.c = keyName.c;
      tmp.d = keyName.d;
      tmp.e = keyName.e;
      tmp.f = keyName.f;
      tmp.g = keyName.g;
      tmp.h = keyName.h;
      idx = *((int *) (t + 0x240));
      {
        *((int *) (t + 0x240)) = idx + 1;
        cachedEntry = t + idx * 0x48;
        *((void **) cachedEntry) = resource;
      }
      {
        struct Str64 { char c[64]; };
        *(struct Str64 *)(cachedEntry + 4) = *(struct Str64 *)s;
      }
      *((int *) (cachedEntry + 0x44)) = 0;
    }
  }
  if (cachedEntry != 0)
  {
    *((int *) (cachedEntry + 0x44)) = (*((int *) (cachedEntry + 0x44))) + 1;
    return *((void **) cachedEntry);
  }
  return 0;
}
#pragma opt_common_subs on
#pragma cplusplus off
extern void freeRingAllocBlock(int);
extern void fn_80128668(void *);
extern void destroyNodeList(void *, int);
extern unsigned char lineInfoCache[];

// The resource cache: CACHE_ENTRY_MAX entries with the number in use right
// behind them. lookupLineInfo files a resource under its name here and CacheTable_releaseResource
// takes it back out; an entry lives until its reference count reaches zero.
#define CACHE_ENTRY_MAX 8
typedef struct CacheTable {
    CacheEntry entry[CACHE_ENTRY_MAX];
    int count; // at 0x240
} CacheTable;
#define CACHE_ENTRY_SIZE sizeof(CacheEntry)
#define CACHE_COUNT (*(int *)(lineInfoCache + 0x240))

// The game's compiler copies an entry's 64-byte name (bytes 4..0x43 of the
// entry) two bytes at a time, one register per byte and both loads before
// either store. Written out that way so the entry copy comes out byte for byte.
#define CACHE_COPY2(dst, src, n)                                               \
    {                                                                          \
        unsigned char a = (src)[n];                                            \
        unsigned char b = (src)[(n) + 1];                                      \
        (dst)[n] = a;                                                          \
        (dst)[(n) + 1] = b;                                                    \
    }
#define CACHE_COPY_NAME(dst, src)                                              \
    CACHE_COPY2(dst, src, 4) CACHE_COPY2(dst, src, 6)                          \
    CACHE_COPY2(dst, src, 8) CACHE_COPY2(dst, src, 10)                         \
    CACHE_COPY2(dst, src, 12) CACHE_COPY2(dst, src, 14)                        \
    CACHE_COPY2(dst, src, 16) CACHE_COPY2(dst, src, 18)                        \
    CACHE_COPY2(dst, src, 20) CACHE_COPY2(dst, src, 22)                        \
    CACHE_COPY2(dst, src, 24) CACHE_COPY2(dst, src, 26)                        \
    CACHE_COPY2(dst, src, 28) CACHE_COPY2(dst, src, 30)                        \
    CACHE_COPY2(dst, src, 32) CACHE_COPY2(dst, src, 34)                        \
    CACHE_COPY2(dst, src, 36) CACHE_COPY2(dst, src, 38)                        \
    CACHE_COPY2(dst, src, 40) CACHE_COPY2(dst, src, 42)                        \
    CACHE_COPY2(dst, src, 44) CACHE_COPY2(dst, src, 46)                        \
    CACHE_COPY2(dst, src, 48) CACHE_COPY2(dst, src, 50)                        \
    CACHE_COPY2(dst, src, 52) CACHE_COPY2(dst, src, 54)                        \
    CACHE_COPY2(dst, src, 56) CACHE_COPY2(dst, src, 58)                        \
    CACHE_COPY2(dst, src, 60) CACHE_COPY2(dst, src, 62)                        \
    CACHE_COPY2(dst, src, 64) CACHE_COPY2(dst, src, 66)
#pragma scheduling invalid_target
/* Drop one reference to a cached resource: find its entry in the cache table, and at refcount zero free the resource and its blocks then fill the hole with the table's last entry. */ void CacheTable_releaseResource(void *obj) {
    // Hand a cached resource back: find the entry that holds it and drop one
    // reference. The last reference frees the resource and closes the hole its
    // entry left in the table with the table's last entry.
    int i;
    int count;
    unsigned char *scan = lineInfoCache;
    i = 0;
    count = CACHE_COUNT;
    for (; count > 0; --count) {
            if (*(void **)scan == obj) {
                int offset = i * CACHE_ENTRY_SIZE;
                unsigned char *entry = lineInfoCache + offset;
                int ref = *(int *)(entry + 0x44) - 1;
                *(int *)(entry + 0x44) = ref;
                if (ref == 0) {
                    int n;
                    int tail;
                    unsigned char *dst;
                    volatile unsigned char *src;
                    if (((CacheResource *)obj)->buffer != 0) freeRingAllocBlock(((CacheResource *)obj)->buffer);
                    if (obj != 0) {
                        destroyNodeList(&((CacheResource *)obj)->blocks, -1); // free the blocks, but not the list head
                        fn_80128668(obj);                                 // ... nor the resource itself, until now
                    }
                    n = CACHE_COUNT - 1;
                    CACHE_COUNT = n;
                    tail = n * CACHE_ENTRY_SIZE;
                    dst = lineInfoCache + (unsigned int)offset;
                    src = lineInfoCache + tail;
                    *(int *)dst = *(int *)(void *)src;      // the last entry moves up
                    CACHE_COPY_NAME(dst, src);
                    *(int *)(entry + 0x44) = *(int *)(void *)(src + 0x44); // with its reference count
                }
                break;
            }
            scan += CACHE_ENTRY_SIZE;
            i++;
    }
}
