// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sprintf(char *, const char *, ...);
extern int Abend_Log(const char *, ...);
int fn_80128668();
int releaseValueFile();
int freeRingAllocBlock(int);
int pointInPolygon(int, float, float);
extern int lbl_8055E138; /* the resource table getQuietValueFile opened (closeResourceTable closes it) */
extern int lbl_8055E13C; /* the source that table was opened from (getResourceValue's fallback lookup) */
extern __declspec(section ".data") unsigned char lbl_8042F7C0; /* the path it was opened from, as text */
#define gResourceTable  lbl_8055E138
#define gResourceSource lbl_8055E13C
#define gResourcePath   lbl_8042F7C0
#define CloseResourceTable releaseValueFile
extern const char warnArenaBoundMaxPoints[];
extern const char warnTooManyBoundPoints[];
extern const char boundNameFormat[];
extern __declspec(section ".sdata") const char boundNameFormat[];
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma dont_inline on
extern "C" int countBoundEntries(void *boundTable) {
    class BoundTable {
    public:
        virtual char *getName(void);
        virtual int f1(void);
        virtual int f2(void);
        virtual int f3(void);
        virtual int check(char *, int);
    };
    char nameBuffer[0x0C];
    int nextIndex = 0;
    int entryFound;
    BoundTable *table = (BoundTable *)boundTable;

    /* Find the first unused numbered slot name on the bound table by formatting
       names until check() reports no match; warn if very many slots or none found. */
    do {
        sprintf(nameBuffer, boundNameFormat, nextIndex++);
        entryFound = table->check(nameBuffer, 0);
    } while (entryFound != 0 && nextIndex < 0x2710);

    if (nextIndex > 0x400) {
        char *name = table->getName();
        Abend_Log(warnArenaBoundMaxPoints, 0x400, name, nextIndex);
    }
    if (entryFound != 0) {
        char *name = table->getName();
        Abend_Log(warnTooManyBoundPoints, name);
    }
    return nextIndex;
}
#pragma dont_inline reset

extern "C" void *taggedMemAlloc(void *, int);
extern "C" void shrinkRingBlock(void *, int);
extern "C" int sscanf(const char *, const char *, ...);
extern "C" __declspec(section ".data") int lbl_8032C108;
extern "C" const char lbl_8032C064[];
extern "C" const char lbl_8032C090[];
extern "C" __declspec(section ".sdata") const char lbl_80559C48[];
#pragma use_lmw_stmw off
/* Collect an object's numbered string entries into an array of integer pairs:
   each slot name that parses as two numbers is appended as a pair, malformed
   entries are warned about and skipped, and fewer than three pairs resets the
   result. The array is then trimmed to the used length and returned. */
extern "C" void *readNumberedIntPairs(void *namedObject) {
    class Object {
    public:
        virtual char *getName(void);
        virtual int f1(void);
        virtual int f2(void);
        virtual int f3(void);
        virtual char *check(char *, int);
    };
    char nameBuffer[12];
    void *result;
    int *writePair;
    int pairCount;
    char *valueText;
    Object *obj = (Object *)namedObject;
    pairCount = countBoundEntries(namedObject);
    result = taggedMemAlloc(&lbl_8032C108, pairCount * 8 + 8);
    *(int *)((char *)result + 4) = pairCount;
    *(int *)result = pairCount;
    writePair = (int *)((char *)result + 8);
    pairCount = 0;
    do {
        sprintf(nameBuffer, boundNameFormat, pairCount);
        valueText = obj->check(nameBuffer, 0);
        if (valueText != 0) {
            if (sscanf(valueText, lbl_80559C48, writePair, writePair + 1) == 2) {
                writePair += 2;
                pairCount++;
            } else {
                Abend_Log(lbl_8032C064, obj->getName(), valueText);
                break;
            }
        }
    } while (valueText != 0);
    if (pairCount < 3) {
        Abend_Log(lbl_8032C090, obj->getName(), *(int *)result);
        pairCount = 0;
    }
    {
        char *oldEnd = (char *)result + (*(int *)result * 8 + 8);
        char *newEnd = (char *)result + (pairCount * 8 + 8);
        shrinkRingBlock(result, oldEnd - newEnd);
    }
    *(int *)((char *)result + 4) = pairCount;
    *(int *)result = pairCount;
    return result;
}

#pragma cplusplus reset
#pragma scheduling on
/* Test whether the point whose x/y coordinates live at +0x60/+0x68 of point
 * lies inside the polygon (the crossing test itself is pointInPolygon). */
/* Test whether the entity's point at +0x60/+0x68 lies inside the polygon (crossing test itself is pointInPolygon). */ void isPointInsideBound(void *entity, int bound) {
    volatile float *xy = (volatile float *)((char *)entity + 0x60);
    float x = xy[0];
    float y = xy[2];
    pointInPolygon(bound, x, y);
}

extern const float lbl_80561410;
int pointInPolygon(int arg0, float arg1, float arg2)
{
  volatile float *p;
  int count;
  int result;
  int i;
  float th;
  float v0;
  float v2;
  float v1;
  float v3;
  count = *((int *) arg0);
  p = (volatile float *) (arg0 + ((((8 & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu));
  result = 0;
  do
  {
    th = lbl_80561410;
    for (i = 0; i < count; p += 2, i++)
    {
      float y0 = p[1];
      int next = i + 1;
      int index = next % count;
      volatile float *q = (volatile float *) (arg0 + (index * 8));
      float y1 = q[3];
      unsigned int rising = y0 < y1;
      if (rising)
      {
        if ((arg2 < y0) || (arg2 > y1))
        {
          continue;
        }
      }
      else
        if ((arg2 < y1) || (arg2 > y0))
      {
        continue;
      }
      {
        float x0 = p[0];
        float x1 = q[2];
        float v[4];
        float dx = x1 - x0;
        float y0b = p[1];
        float y1b = q[3];
        v[0] = arg1 - x0; v[1] = arg2 - y0b; v[2] = (0, y1b - y0b); v[3] = -dx; v0 = v[0]; v1 = v[1]; v2 = v[2]; v3 = (0, v[3]);
        if (rising == (((v3 * v1) + (v2 * v0)) < th))
        {
          result++;
        }
      }
    }

    return result & 1;
  }
  while (0);
}

extern float lbl_80561414;
#pragma scheduling invalid_target
unsigned long long fn_80139C5C(const void *arg0) {
    register float *point = (float *)((char *)arg0 + 0x10);
    register int count = *(int *)arg0;
    float b[4];
    int i;
    b[0] = *(float *)((char *)arg0 + 8);
    b[1] = *(float *)((char *)arg0 + 12);
    b[2] = b[0];
    b[3] = b[1];
    for (i = 1; i < count; i++) {
        { float bound = b[2]; float px = point[0]; b[2] = (px < bound) ? px : bound; }
        { float bound = b[3]; float py = point[1]; b[3] = (py < bound) ? py : bound; }
        { float bound = b[0]; float px = point[0]; b[0] = (px > bound) ? px : bound; }
        { float bound = b[1]; float py = point[1]; b[1] = (py > bound) ? py : bound; }
        point += 2;
    }
    {
        union { float f;
float __repair_f_1; unsigned int u; } y, x;
        float scale = lbl_80561414;
        float yd = b[1] - b[3];
        float xd = b[0] - b[2];
        y.f = b[3] + scale * yd;
        x.__repair_f_1 = b[2] + scale * xd;
        return ((unsigned long long)x.u << 32) | y.u;
    }
}
#pragma scheduling on
void *getQuietValueFile(void); /* opens a table from a path in r3; the prototype stays arg-less because buildBoundSetList calls it with no argument, so openZoneResourceTable casts at the call */
void *operatorNew(int, const char *);
void *readNumberedIntPairs();
extern const char lbl_8032C0C8[];
#define kBoundSetTag lbl_8032C0C8  // "bound_set", the allocation tag for the list
#pragma scheduling invalid_target
#pragma cplusplus on
// Build the list of bound sets by draining the opened resource table: each entry
// becomes an item in a 0x90-byte collection that starts with room for 32 items.
extern "C" void *buildBoundSetList(void) {
    /* Build a bound-set list from the resource table named by the caller (passed
       through in r3): each table entry becomes a numbered-pair collection appended
       to a 0x90-byte list that starts with room for 32 items. */
    class ResourceTable {
    public:
        virtual void f0();
        virtual int next(int);
    };
    int index;
    void *boundSets;
    void *resourceTable;
    int size;
    void **entries;
    void *boundSet;
    const char *tag;

    boundSets = 0;
    resourceTable = getQuietValueFile();
    if (resourceTable != 0) {
        tag = kBoundSetTag;
        boundSets = operatorNew(0x90, tag);
        if (boundSets != 0) {
            *(void **)((char *)boundSets + 4) = (char *)boundSets + 0x10;
            *(int *)((char *)boundSets + 12) = 0x20;
            *(int *)((char *)boundSets + 8) = 0;
            *(void **)boundSets = resourceTable;
            index = 0;
            /* readNumberedIntPairs() picks the entry pointer up from the next() result in r3 */
            while (((ResourceTable *)resourceTable)->next(index) != 0) {
                boundSet = readNumberedIntPairs();
                size = *(int *)((char *)boundSets + 8);
                index++;
                entries = *(void ***)((char *)boundSets + 4);
                *(int *)((char *)boundSets + 8) = size + 1;
                entries[size] = boundSet;
            }
        }
    }
    return boundSets;
}
#pragma cplusplus reset
#pragma scheduling on
/* Destroy a resource container: free each heap item it stores (items array at
 * +0x04, item count at +0x08, each item freed as a MemAlloc block), release the
 * value-file handle it owns at +0x00, clear the item fields, then free the
 * container itself as a new-object block. */
void destroyResourceContainer(void *container) {
    int index;   /* items processed so far */
    int offset;  /* byte offset of the current item in the items array */
    int handle;  /* value-file handle owned by the container (+0x00) */
    int base;    /* container address as an int, for the field offsets */
    if (container == 0)
        return;
    base = (int)container;
    index = 0;
    offset = 0;
    while (index < *(int *)((char *)base + 8)) {
        freeRingAllocBlock(*(int *)(*(int *)((char *)base + 4) + offset));
        offset += 4;
        index++;
    }
    handle = *(int *)base;
    *(int *)((char *)base + 8) = 0;
    if (handle != 0)
        releaseValueFile();
    *(int *)base = 0;
    if (base + 4 != 0) {
        if (base + 4 != 0) {
            *(int *)((char *)base + 4) = 0;
            *(int *)((char *)base + 8) = 0;
            *(int *)((char *)base + 12) = 0;
        }
    }
    fn_80128668((void *)base);
}
#pragma scheduling on
/* Return 1 if (x,y) is inside any element of the container (count at +8, element pointers at +4), else 0. */
/* Return 1 if (x,y) lies inside any polygon of the container (element pointers at +4, count at +8) via pointInPolygon, else 0. */ int pointInContainer(void *container, float x, float y) {
    int i = 0;
    int elementOffset = 0;
    while (i < *(int *)((char *)container + 8)) {
        if (pointInPolygon(*(int *)(*(int *)((char *)container + 4) + elementOffset), x, y) != 0)
            return 1;
        elementOffset += 4;
        i++;
    }
    return 0;
}

extern int getEventNameById(int); /* zone id -> its name string; kept int here, cast at the call */
extern void *AXGetStudio(void); /* -> the device/directory name buffer used in archive paths */
extern char *gameStrrchr(char *, int); /* strrchr: last occurrence of the character */
extern int sprintf(char *, const char *, ...);
extern char *strchr(const char *, int);
extern char *strncpy(char *, const char *, unsigned int);
extern char *strcpy(char *, const char *);
extern const char lbl_80559C50[]; /* "c_%s" */
extern const char lbl_80559C58[]; /* ".val" */
extern const char lbl_8032C0D4[]; /* "external_table" */
extern const char lbl_8032C0E4[]; /* "*%s/%s.va0" */
extern __declspec(section ".sdata") const char lbl_80559C50[];
extern __declspec(section ".sdata") const char lbl_80559C58[];
#pragma cplusplus on
/* Opens the current zone's resource table.  The loader's zone id (+8) is mapped
   to the zone's name (getEventNameById) and asked for as "c_<zone>" in the external
   table of the source object at +0x20.  A path that already holds a '/' is taken
   as it is; otherwise it is put on the default device as "<device>/c_<zone>.va0".
   getQuietValueFile opens that; when it fails for a device-built path, the same name
   with the ".val" extension is opened instead, without the leading '*'.  The
        table goes to gResourceTable, the text of the path to gResourcePath and the
     source to gResourceSource (getResourceValue's fallback); closeResourceTable closes them. */
/* Opens the current zone's resource table ("c_<zone>" via the loader's source) into gResourceTable, falling back to the .val archive; records the path and source for getResourceValue. */ extern "C" void openZoneResourceTable(void *loader) {
    /* The archive source the loader opens through (+0x20).  Two destructor slots
       precede the declared methods, so getPath sits at vtable + 0x18. */
    class Source {
    public:
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual void unused3();
        virtual char *getPath(const char *table, char *entry);
    };
    char entryName[0x40];
    char path[0x80];
    const char *zoneName = (const char *)getEventNameById(*(int *)((char *)loader + 8));
    void *entryPath;
    unsigned char hasSlash;
    sprintf(entryName, lbl_80559C50, zoneName); /* "c_%s" */
    entryPath = ((Source *)*(void **)((char *)loader + 0x20))->getPath(lbl_8032C0D4, entryName);
    hasSlash = strchr((char *)entryPath, '/') != 0;
    if (hasSlash) {
        strncpy(path, (char *)entryPath, 0x80);
    } else {
        sprintf(path, lbl_8032C0E4, AXGetStudio(), entryPath); /* "*%s/%s.va0" */
    }
    gResourceTable = ((int (*)(char *))getQuietValueFile)(path);
    if (gResourceTable == 0 && !hasSlash) {
        strcpy(gameStrrchr(path, '.'), lbl_80559C58); /* ".val" over the old extension */
        gResourceTable = ((int (*)(char *))getQuietValueFile)(path + 1);
    }
    strcpy((char *)&gResourcePath, path);
    gResourceSource = (int)*(void **)((char *)loader + 0x20);
}
#pragma cplusplus reset
extern __declspec(section ".data") unsigned char lbl_8042F7C0;
/* RealName: CloseResourceTable. Close the open resource table and clear its source and path. */
/* CloseResourceTable: close the open resource table and clear its source and path. */ void closeResourceTable(void) {
    int table = gResourceTable;
    if (table != 0)
        CloseResourceTable(table);
    gResourceSource = 0;
    gResourcePath = 0;
}

extern int Abend_Log(const char *, ...);
extern __declspec(section ".sdata") int lbl_8055E138;
extern __declspec(section ".sdata") int lbl_8055E13C;
extern const char lbl_8032C0F0[];
#pragma scheduling invalid_target
#pragma cplusplus on
/* Resolves a named resource value: looks it up in the zone's resource table when
 * that table is open (logging a miss), otherwise falls back to the default source. */
extern "C" int *getResourceValue(int *outValue, int context, char *name) {
    /* The zone's resource table as a dispatch object: slot 2 reports whether the
     * name exists, slot 0 returns its value, slot 21 reads the default source's. */
    class Dispatch {
    public:
        virtual int getValue(char *);
        virtual int f1(char *);
        virtual int hasEntry(char *);
        virtual int f3(char *);
        virtual int f4(char *);
        virtual int f5(char *);
        virtual int f6(char *);
        virtual int f7(char *);
        virtual int f8(char *);
        virtual int f9(char *);
        virtual int f10(char *);
        virtual int f11(char *);
        virtual int f12(char *);
        virtual int f13(char *);
        virtual int f14(char *);
        virtual int f15(char *);
        virtual int f16(char *);
        virtual int f17(char *);
        virtual int f18(char *);
        virtual int f19(char *);
        virtual int f20(char *);
        virtual int getDefault(char *);
    };

    *outValue = 0;
    if (gResourceTable != 0 && *name != 0) {
        if (((Dispatch *)gResourceTable)->hasEntry(name) != 0) {
            *outValue = ((Dispatch *)gResourceTable)->getValue(name);
        } else {
            Abend_Log(lbl_8032C0F0, context, name, &lbl_8042F7C0);
        }
    }
    if (*outValue == 0)
        *outValue = ((Dispatch *)gResourceSource)->getDefault(name);
    return outValue;
}
#pragma cplusplus reset
#pragma scheduling on
/* Clear the object's first word and free it through the ring heap (fn_80128668) when requested. */ int *clearAndFreeObject(int *object, int freeIt) {
    /* Destructor-like: clear the pointed-to value and free the object if requested (arg1 > 0). */
    if (object != 0) {
        *object = 0;
        if (freeIt > 0)
            fn_80128668();
    }
    return object;
}
typedef struct { int (**vtable)(void *, char *); } Obj;
