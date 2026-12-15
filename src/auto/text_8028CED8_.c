// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char sSkidSystemActive;
__declspec(section ".data") extern int sSkidHandlers;
extern int sSkidHandlerCount;
extern int sSkidSlotCount;
extern int sSkidElements, sSkidGroupRecords, sSkidSlotStates;
extern float lbl_8055F710, sSkidClipScale, sSkidWidthScale;
extern float GetPlayerSpeed(int);
extern float fn_802C9A4C(float);
extern void scaleClipPlanes(float);
extern void DrawList_ResetAndBeginMode2(int);
extern int fn_801E5370(int, int, float);
extern void fn_8028D7C0(int);
extern void fn_801E58FC(void);
extern void DrawList_RestoreNormalMode(void);
extern void DrawList_reapplyProjection(void);
extern float s_floatEpsilon[];
extern float readFrameTime(void);
extern void refreshSkidTotals(void);
extern void resetSkidSystem(void);
extern void cleanupSkidMarksBuffers(void);
extern void releaseSkidHandlerTextures(void);
extern int prepareSkidSystemData(void);
extern void initSkidSystemBuffers(void);
extern void fn_8028DDF0(void *, int);
extern void registerCarCallback(void *);
void initSkidSystem(void) {
    /* RealName: SkidSystem_Init (guess). If skid data is ready, allocate/init buffers, register the update callback, and mark active. */
#define SkidSystem_PrepareData prepareSkidSystemData
#define SkidSystem_InitBuffers initSkidSystemBuffers
#define SkidSystem_RegisterUpdate registerCarCallback
#define SkidSystem_UpdateCallback fn_8028DDF0
    if (SkidSystem_PrepareData() != 0) {
        SkidSystem_InitBuffers();
        SkidSystem_RegisterUpdate(SkidSystem_UpdateCallback);
        sSkidSystemActive = 1;
    }
#undef SkidSystem_PrepareData
#undef SkidSystem_InitBuffers
#undef SkidSystem_RegisterUpdate
#undef SkidSystem_UpdateCallback
}

/* RealName: SkidSystem_Shutdown (guess). When active, release the skid system's buffers and entries, then mark it inactive. */
void fn_8028CF18(void) {
#define SkidSystem_ReleaseBuffers cleanupSkidMarksBuffers
#define SkidSystem_ReleaseEntries releaseSkidHandlerTextures
    if (sSkidSystemActive != 0) {
        SkidSystem_ReleaseBuffers();
        SkidSystem_ReleaseEntries();
        sSkidSystemActive = 0;
    }
#undef SkidSystem_ReleaseEntries
#undef SkidSystem_ReleaseBuffers
}

/* Reset the skid system's per-entry items and global records, but only while it is active. */
void fn_8028CF50(void) {
#define SkidSystem_Reset  resetSkidSystem
    if (sSkidSystemActive != 0) {
        SkidSystem_Reset();
    }
#undef SkidSystem_Reset
}

/* Tick this subsystem while active, but only when the frame delta is non-zero. */
/* Tick the skid-mark subsystem while active: refresh the skid totals, but only when the frame delta is meaningfully non-zero. */ void updateSkidSystem(void) {
    if (sSkidSystemActive != 0) {
        float frameDelta = readFrameTime();
        float absFrameDelta = (float)__fabs((double)frameDelta);
        if (!(absFrameDelta <= s_floatEpsilon[0]))
            refreshSkidTotals();
    }
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Draws pending skid marks for each terrain handler (batch scaled by player speed) while the skid system is active. */ void drawSkidMarks(void) {
    /* Saves the texture LOD bias, widens the clip planes by sSkidClipScale, then draws
       each handler's pending skids in a mode-3 batch scaled by the player's speed. */
    int *skidDef;
    int defIndex;
    float widthScale;
    float savedLodBias;
    if (sSkidSystemActive != 0) {
        savedLodBias = fn_802C9A4C(lbl_8055F710);
        scaleClipPlanes(sSkidClipScale);
        skidDef = &sSkidHandlers;
        widthScale = sSkidWidthScale;
        for (defIndex = 0; defIndex < *(volatile int *)&sSkidHandlerCount; defIndex++) {
            if (skidDef[6] > 1) {
                DrawList_ResetAndBeginMode2(skidDef[0]);
                if (fn_801E5370(skidDef[6], 4, widthScale * GetPlayerSpeed(-1)) != 0) {
                    fn_8028D7C0(defIndex);
                    fn_801E58FC();
                }
                DrawList_RestoreNormalMode();
            }
            skidDef = (int *)((char *)skidDef + 0x1C);
        }
        DrawList_reapplyProjection();
        fn_802C9A4C(savedLodBias);
    }
}
#pragma pop
extern int RegisterTextureByName(int, int);
extern int Abend_Panic(char *, ...);
__declspec(section ".data") extern int lbl_80348C50;
struct Tbl8028D084 { char f0[12]; char f1[12]; char f2[12]; char f3[12]; char fmt[0x20]; };
extern char lbl_8055C8C8[];
#pragma cplusplus on
struct Obj8028D084 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int f5(const char *);
    virtual void f4();
    virtual int f7(char *);
    virtual void f6();
    virtual float f9(char *);
    virtual void f8();
    virtual void f3();
};
#pragma push
#pragma scheduling 603
#pragma pool_strings off
#pragma readonly_strings off
/* Fill a 0x1C-byte skid handler from the terrain's "skid" parameter object: texture slot, alpha bias/slope, skid threshold and buffer size (must be 8..36). */ extern "C" void initSkidHandler(void *handler, void *params) {
    extern char lbl_8055C8C8[8];
    int bufferSize;
    *(int *)handler = RegisterTextureByName(((Obj8028D084 *)params)->f5(lbl_8055C8C8), 0);
    *(float *)((char *)handler + 4) = ((Obj8028D084 *)params)->f9((char *)"alpha_bias");
    *(float *)((char *)handler + 8) = ((Obj8028D084 *)params)->f9((char *)"alpha_slope");
    *(float *)((char *)handler + 0xC) = ((Obj8028D084 *)params)->f9((char *)"skid_thresh");
    bufferSize = ((Obj8028D084 *)params)->f7((char *)"buffer_size");
    *(int *)((char *)handler + 0x10) = bufferSize;
    if (bufferSize < 8 || bufferSize > 0x24)
        Abend_Panic((char *)"skid: invalid buffer size %d", bufferSize);
}
#pragma pop
extern char sSkidTerrainSlots[];
extern char lbl_80348CA0[];
extern int lbl_8055C8D0;
extern "C" int boundedSprintf(void *, int, const void *, ...);
extern "C" void *findParamObject(void *);
extern void initSkidHandler(void *, void *);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma cplusplus on
int prepareSkidSystemData(void) {
    /* Initialize the 8 terrain skid-handler slots: for each "terrain_%d", look up
       its object, fetch the "skid" sub-object through virtual get(), build a
       0x1C-byte handler with initSkidHandler and record its index, or store -1 when
       the terrain has no skid data.  Returns nonzero if any handler was built. */
    struct TerrainObject {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20();
        virtual void *get(void *);   /* +0x54: named sub-object lookup */
    };
    register int *terrainSlot;
    int terrainIndex;
    register int noSkid;
    char terrainName[0x20];
    void *obj;
    terrainSlot = (int *)sSkidTerrainSlots;
    sSkidHandlerCount = 0;
    terrainIndex = 0;
    noSkid = -1;
    for (; terrainIndex < 8; terrainIndex++) {
        boundedSprintf(terrainName, 0x20, lbl_80348CA0 /* "terrain_%d" */, terrainIndex);
        obj = findParamObject(terrainName);
        if (obj != 0) {
            obj = ((TerrainObject *)obj)->get(&lbl_8055C8D0 /* "skid" */);
        }
        if (obj != 0) {
            initSkidHandler((char *)&sSkidHandlers + sSkidHandlerCount * 0x1C, obj);
            *terrainSlot = sSkidHandlerCount;
            sSkidHandlerCount++;
        } else {
            *terrainSlot = noSkid;
        }
        terrainSlot++;
    }
    return sSkidHandlerCount > 0;
}
#pragma cplusplus off
#pragma dont_inline reset
#pragma scheduling reset
#pragma use_lmw_stmw reset
extern int sSkidHandlerCount;
extern void releaseTextureRef(int);
/* Releases the texture handle in each registered 0x1C-byte entry
 * at sSkidHandlers (count sSkidHandlerCount). */
/* Release the texture handle stored in each registered skid-handler entry. */ void releaseSkidHandlerTextures(void) {
    int *entry = (int *)(void *)&sSkidHandlers;
    int index = 0;
    while (index < sSkidHandlerCount) {
        releaseTextureRef(*entry);
        entry = (int *)((char *)entry + 0x1C);
        index++;
    }
}

extern void *operatorNewArray(int, void *);
extern int getTrackCount(void);
extern void *constructNewArray(void *, void (*)(void), int, int, int);
extern void fn_8028D49C(void);
#pragma push
#pragma scheduling invalid_target
/* Allocates the skid system's element and record buffers and wires each skid definition to its per-slot element storage. */ void initSkidSystemBuffers(void) {
    typedef struct {
        int unk0;
        int unk4;
        int unk8;
        int unkC;
        int elemCount; /* 0x10 */
        int subRecords; /* 0x14 */
        int unk18;
    } SkidDef;
    register char *allocTags = (char *)&lbl_80348C50;
    register int totalElements = 0;
    int i = 0;
    int slotCount;
    int recordCount;
    void *elementBuffer;
    int *elementPtr;
    int *definition;
    int *recordPtr;
    int defIndex;
    int slotIndex;

    /* Allocate and initialize per-definition skid particle/element buffers. */
    for (; i < sSkidHandlerCount; i++)
        totalElements += ((SkidDef *)&sSkidHandlers)[i].elemCount;

    slotCount = getTrackCount() * 4;
    totalElements *= slotCount;
    sSkidSlotCount = slotCount;
    recordCount = sSkidHandlerCount * slotCount;
    elementBuffer = operatorNewArray(totalElements * 0x28 + 0x10, allocTags + 0x5C);
    sSkidElements = (int)constructNewArray(elementBuffer, fn_8028D49C, 0, 0x28, totalElements);
    sSkidGroupRecords = (int)operatorNewArray(recordCount * 0xC, allocTags + 0x6C);
    sSkidSlotStates = (int)operatorNewArray(*(volatile int *)&sSkidSlotCount * 8, allocTags + 0x80);

    definition = &sSkidHandlers;
    elementPtr = (int *)sSkidElements;
    recordPtr = (int *)sSkidGroupRecords;
    for (defIndex = 0; defIndex < sSkidHandlerCount; defIndex++) {
        *(int **)((char *)definition + 0x14) = recordPtr;
        for (slotIndex = 0; slotIndex < *(volatile int *)&sSkidSlotCount; slotIndex++) {
            *recordPtr = (int)elementPtr;
            recordPtr[2] = definition[4];
            recordPtr += 3;
            elementPtr = (int *)((char *)elementPtr + definition[4] * 0x28);
        }
        definition += 7;
    }
}
#pragma pop

/* RealName: SkidSystem_ElementInit (guess). No-op per-element constructor passed
 * as the init callback to the skid element array allocator in initSkidSystemBuffers; skid
 * elements need no default initialization, so it intentionally does nothing. */
void fn_8028D49C(void) {
}

extern int sSkidElements, sSkidGroupRecords, sSkidSlotStates;
extern int freeNewArrayBlock(int);
/* Frees the skid system's slot-state, group-record and element buffers (skipping the 0x10-byte allocator header of the element block) and clears the three globals. */ void cleanupSkidMarksBuffers(void) {
    /* Release the three buffers allocated by initSkidSystemBuffers (sSkidSlotStates, sSkidGroupRecords, and sSkidElements) and clear their pointers. */
    freeNewArrayBlock(sSkidSlotStates);
    sSkidSlotStates = 0;
    freeNewArrayBlock(sSkidGroupRecords);
    sSkidGroupRecords = 0;
    if (sSkidElements != 0) {
        freeNewArrayBlock(sSkidElements - 0x10);
    }
    sSkidElements = 0;
}

extern int sSkidSlotCount;
extern float f32ZeroConst;
extern void compactSkidElements(void *);
#pragma scheduling invalid_target
/* Reset the skid system: clear the per-slot item state of every group and set every slot state back to key -1 with value 0.0f. */ void resetSkidSystem(void) {
    /* SkidSystem_Reset: clear each group's item state (+4 of every 0xC-byte
     * item) and reset every global record (flag -1, value 0.0f). */
    typedef struct { unsigned char pad[0x14]; int *items; int total; } SkidEntry;
    typedef struct { int flag; float value; } SkidRecord;
    SkidEntry *group = (SkidEntry *)&sSkidHandlers;
    int itemOffset;
    int groupIndex, itemIndex;
    int *slotItem;
    groupIndex = 0;
    while (groupIndex < *(volatile int *)&sSkidHandlerCount) {
        itemIndex = 0;
        itemOffset = 0;
        while (itemIndex < *(volatile int *)&sSkidSlotCount) {
            slotItem = (int *)((char *)group->items + itemOffset);
            *(int *)((char *)slotItem + 4) = 0;
            itemIndex++;
            itemOffset += 0xC;
        }
        group++;
        groupIndex++;
    }
    {
        float zeroValue = f32ZeroConst;
        int recordOffset;
        int recordIndex;
        recordIndex = 0;
        recordOffset = 0;
        while (recordIndex < *(volatile int *)&sSkidSlotCount) {
            SkidRecord *records = (SkidRecord *)*(volatile int *)&sSkidSlotStates;
            SkidRecord *record = (SkidRecord *)((char *)records + recordOffset);
            record->flag = -1;
            record->value = zeroValue;
            recordIndex++;
            recordOffset += 8;
        }
    }
}
#pragma scheduling on
void compactSkidElements(void *arg0)
{
  unsigned int count;
  int startIndex;
  unsigned char *end;
  unsigned char *start;
  unsigned char *current;
  unsigned char *dst;
  int normalized;
  count = *((unsigned int *) (((char *) arg0) + 4));
  startIndex = (((int) count) - (*((int *) (((char *) arg0) + 8)))) + 2;
  startIndex = startIndex > 0 ? startIndex : 0;
  dst = *((unsigned char **) arg0);
  end = dst + (count * 0x28);
  start = dst + (((unsigned int) startIndex) * 0x28);
  for (current = start; current < end; current += 0x28)
  {
    startIndex = 0;
    if (((current > start) && (current[0x26] != 0)) && (((((*((unsigned short *) (current + 0x24))) >= 0x100) || ((*((unsigned short *) (current - 4))) >= 0x100)) || ((current + 0x28) >= end)) || ((current[0x4E] != 0) && ((*((unsigned short *) (current + 0x4C))) >= 0x100))))
    {
      startIndex = 1;
    }
    current[0x26] = (unsigned char) startIndex;
  }

  dst = *((unsigned char * volatile *) arg0);
  for (current = start; current < end; current += 0x28)
  {
    if ((current[0x26] != 0) || (((current + 0x28) < end) && (current[0x4E] != 0)))
    {
      *((float *) (dst + 0x00)) = *((float *) (current + 0x00));
      *((float *) (dst + 0x04)) = *((float *) (current + 0x04));
      *((float *) (dst + 0x08)) = *((float *) (current + 0x08));
      *((float *) (dst + 0x0C)) = *((float *) (current + 0x0C));
      *((float *) (dst + 0x10)) = *((float *) (current + 0x10));
      normalized = 0x14;
      *((float *) (dst + normalized)) = *((float *) (current + 0x14));
      *((float *) (dst + 0x18)) = *((float *) (current + 0x18));
      *((float *) (dst + 0x1C)) = *((float *) (current + 0x1C));
      *((float *) (0x20 + dst)) = *((float *) (current + 0x20));
      normalized = (*((unsigned short *) (current + 0x24))) - 0x80;
      normalized = normalized > 0 ? normalized : 0;
      *((unsigned short *) (dst + 0x24)) = (unsigned short) normalized;
      dst[0x26] = current[0x26];
      dst += 0x28;
    }
  }

  *((int *) (((char *) arg0) + 4)) = dst - (*((unsigned char * volatile *) arg0));
  *((int *) (((char *) arg0) + 4)) = (*((int *) (((char *) arg0) + 4))) / 0x28;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void refreshSkidTotals(void) {
    /* For every skid definition, compact each of its per-slot item runs and
     * sum the live element counts (item +4) into the definition's total. */
    typedef struct { unsigned char pad[0x14]; int *items; int total; } SkidEntry;
    SkidEntry *entry = (SkidEntry *)&sSkidHandlers;
    int groupIndex;
    int slotIndex;
    for (groupIndex = 0; groupIndex < sSkidHandlerCount; groupIndex++) {
        entry[groupIndex].total = 0;
        for (slotIndex = 0; slotIndex < sSkidSlotCount; slotIndex++) {
            int *item = (int *)((char *)entry[groupIndex].items + slotIndex * 0xC);
            compactSkidElements(item);
            entry[groupIndex].total += item[1];
        }
    }
}
#pragma scheduling on
#pragma pop
extern double lbl_805643F8;
extern float lbl_805643F4;
extern void fn_801E53A8(void *, void *, void *, int, float);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma fp_contract on
#pragma use_lmw_stmw off
void fn_8028D7C0(int arg0) {
    register float scale;
    register double bias;
    register int outerOffset;
    register int offset;
    register int *table;
    register int outer;
    register int *group;
    register int inner;
    register int *item;

    bias = lbl_805643F8;
    scale = lbl_805643F4;
    table = (int *)((char *)&sSkidHandlers + arg0 * 0x1C);
    outer = 0;
    outerOffset = 0;
    while (outer < sSkidSlotCount) {
        int *temp;
        temp = (int *)((char *)table[5] + outerOffset);
        group = temp;
        inner = 0;
        offset = 0;
        while (inner < group[1]) {
            item = (int *)((char *)group[0] + offset);
            {
                double raw;
                float value;
                *(unsigned int *)&raw = 0x43300000;
                *((unsigned int *)&raw + 1) =
                    *(unsigned short *)((char *)item + 0x24);
                value = (float)(raw - bias);
                fn_801E53A8(item, (char *)item + 0xC, (char *)item + 0x18,
                            *((unsigned char *)item + 0x26) != 0,
                            scale * value);
            }
            offset += 0x28;
            inner++;
        }
        outerOffset += 0xC;
        outer++;
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern float lbl_80564400;
extern float lbl_80564404;
extern float lbl_80564408;
extern float lbl_8056440C;
extern float lbl_80564410;
extern void PSVECCrossProduct(void *, void *, void *);
void fn_8028D89C(void *arg0, int arg1, float arg2)
{
#pragma fp_contract off
  void *base;
  int idx;
  int kind;
  int flag;
  unsigned char *entry;
  unsigned char *g;
  unsigned char *itemC;
  unsigned char *item;
  unsigned char *next;
  int key;
  int *state;
  unsigned char *group;
  float crossA[3];
  float crossB[3];
  float crossC[3];
  float t;
  float gt;
  float e98;
  float v0;
  float scale;
  int i;
  int clamped;
  unsigned char *temp;
  base = *((void **) arg0);
  temp = (unsigned char *) base;
  entry = temp + (arg1 * 0x3c);
  kind = *((int *) ((temp + (arg1 * 0x3c)) + 0xa8));
  idx = arg1 + ((*((int *) (((unsigned char *) arg0) + 4))) * 4);
  state = (int *) (((unsigned char *) ((unsigned long) (*((volatile int *) (&sSkidSlotStates))))) + (idx * 8));
  if ((*((int *) (entry + 0xa8))) >= 8)
  {
    goto clear1;
  }
  key = ((int *) (&sSkidTerrainSlots))[kind];
  if (key < 0)
  {
    goto clear1;
  }
  group = ((unsigned char *) (&sSkidHandlers)) + (key * 0x1c);
  flag = 0;
  if ((*((unsigned char *) (entry + 0xa0))) != 0)
  {
    if ((*((float *) (entry + 0x98))) > (*((float *) (group + 0xc))))
    {
      flag = 1;
    }
  }
  if (flag == 0)
  {
    goto clear2;
  }
  if (state[0] == key)
  {
    if (arg2 > (lbl_80564400 + (*((float *) (state + 1)))))
    {
      v0 = *((float *) (entry + 0x7c));
      scale = lbl_80564404;
      g = (*((unsigned char **) (group + 0x14))) + (idx * 0xc);
      item = (*((unsigned char **) g)) + ((*((int *) (g + 4))) * 0x28);
      *((float *) (item + 0)) = v0;
      *((float *) (item + 4)) = *((float *) (entry + 0x80));
      *((float *) (item + 8)) = *((float *) (entry + 0x84));
      *((float *) (item + 0xc)) = (*((float *) (((unsigned char *) base) + 0x34))) * scale;
      *((float *) (item + 0x10)) = (*((float *) (((unsigned char *) base) + 0x38))) * scale;
      *((float *) (item + 0x14)) = (*((float *) (((unsigned char *) base) + 0x3c))) * scale;
      PSVECCrossProduct(((unsigned char *) base) + 0x40, entry + 0x88, crossA);
      if (((*((int *) (entry + 0x9c))) & 8) == 0)
      {
        float cx = crossA[0];
        float s = lbl_80564408;
        *((float *) (item + 0x18)) = cx * s;
        *((float *) (item + 0x1c)) = crossA[1] * s;
        *((float *) (item + 0x20)) = crossA[2] * s;
      }
      else
      {
        float cx = crossA[0];
        float s = lbl_8056440C;
        *((float *) (item + 0x18)) = cx * s;
        *((float *) (item + 0x1c)) = crossA[1] * s;
        *((float *) (item + 0x20)) = crossA[2] * s;
      }
      gt = *((float *) (group + 0xc));
      e98 = *((float *) (entry + 0x98));
      t = e98 - ((f32ZeroConst > gt) ? (f32ZeroConst) : (gt));
      i = (int) (lbl_80564410 * ((*((float *) (group + 4))) + ((*((float *) (group + 8))) * t)));
      clamped = i & (((-i) & (~i)) >> 31);
      *((unsigned short *) (item + 0x24)) = (clamped < 0xFFFF) ? clamped : 0xFFFF;
      *((unsigned char *) (item + 0x26)) = 1;
      *((int *) (g + 4)) = (*((int *) (g + 4))) + 1;
      *((int *) (group + 0x18)) = (*((int *) (group + 0x18))) + 1;
      *((float *) (state + 1)) = arg2;
    }
    else
    {
      v0 = *((float *) (entry + 0x7c));
      scale = lbl_80564404;
      g = (*((unsigned char **) (group + 0x14))) + (idx * 0xc);
      item = (*((unsigned char **) g)) + (((*((int *) (g + 4))) - 1) * 0x28);
      *((float *) (item + 0)) = v0;
      *((float *) (item + 4)) = *((float *) (entry + 0x80));
      *((float *) (item + 8)) = *((float *) (entry + 0x84));
      *((float *) (item + 0xc)) = (*((float *) (((unsigned char *) base) + 0x34))) * scale;
      *((float *) (item + 0x10)) = (*((float *) (((unsigned char *) base) + 0x38))) * scale;
      *((float *) (item + 0x14)) = (*((float *) (((unsigned char *) base) + 0x3c))) * scale;
      PSVECCrossProduct(((unsigned char *) base) + 0x40, entry + 0x88, crossB);
      if (((*((int *) (entry + 0x9c))) & 8) == 0)
      {
        float cx = crossB[0];
        float s = lbl_80564408;
        *((float *) (item + 0x18)) = cx * s;
        *((float *) (item + 0x1c)) = crossB[1] * s;
        *((float *) (item + 0x20)) = crossB[2] * s;
      }
      else
      {
        float cx = crossB[0];
        float s = lbl_8056440C;
        *((float *) (item + 0x18)) = cx * s;
        *((float *) (item + 0x1c)) = crossB[1] * s;
        *((float *) (item + 0x20)) = crossB[2] * s;
      }
      gt = *((float *) (group + 0xc));
      e98 = *((float *) (entry + 0x98));
      t = e98 - ((f32ZeroConst > gt) ? (f32ZeroConst) : (gt));
      i = (int) (lbl_80564410 * ((*((float *) (group + 4))) + ((*((float *) (group + 8))) * t)));
      clamped = i & (((-i) & (~i)) >> 31);
      *((unsigned short *) (item + 0x24)) = (clamped < 0xFFFF) ? clamped : 0xFFFF;
    }
  }
  else
  {
    v0 = *((float *) (entry + 0x7c));
    scale = lbl_80564404;
    g = (*((unsigned char **) (group + 0x14))) + (idx * 0xc);
    itemC = (*((unsigned char **) g)) + ((*((int *) (g + 4))) * 0x28);
    next = (*((unsigned char **) g)) + (((*((int *) (g + 4))) + 1) * 0x28);
    *((float *) (itemC + 0)) = v0;
    *((float *) (itemC + 4)) = *((float *) (entry + 0x80));
    *((float *) (itemC + 8)) = *((float *) (entry + 0x84));
    *((float *) (itemC + 0xc)) = (*((float *) (((unsigned char *) base) + 0x34))) * scale;
    *((float *) (itemC + 0x10)) = (*((float *) (((unsigned char *) base) + 0x38))) * scale;
    *((float *) (itemC + 0x14)) = (*((float *) (((unsigned char *) base) + 0x3c))) * scale;
    PSVECCrossProduct(((unsigned char *) base) + 0x40, entry + 0x88, crossC);
    if (((*((int *) (entry + 0x9c))) & 8) == 0)
    {
      float cx = crossC[0];
      float s = lbl_80564408;
      *((float *) (itemC + 0x18)) = cx * s;
      *((float *) (itemC + 0x1c)) = crossC[1] * s;
      *((float *) (itemC + 0x20)) = crossC[2] * s;
    }
    else
    {
      float cx = crossC[0];
      float s = lbl_8056440C;
      *((float *) (itemC + 0x18)) = cx * s;
      *((float *) (itemC + 0x1c)) = crossC[1] * s;
      *((float *) (itemC + 0x20)) = crossC[2] * s;
    }
    gt = *((float *) (group + 0xc));
    e98 = *((float *) (entry + 0x98));
    t = e98 - ((f32ZeroConst > gt) ? (f32ZeroConst) : (gt));
    i = (int) (lbl_80564410 * ((*((float *) (group + 4))) + ((*((float *) (group + 8))) * t)));
    clamped = i & (((-i) & (~i)) >> 31);
    *((unsigned short *) (itemC + 0x24)) = (clamped < 0xFFFF) ? clamped : 0xFFFF;
    *((unsigned char *) (itemC + 0x26)) = 0;
    *((float *) (next + 0)) = *((float *) (itemC + 0));
    *((float *) (next + 4)) = *((float *) (itemC + 4));
    *((float *) (next + 8)) = *((float *) (itemC + 8));
    *((float *) (next + 0x18)) = *((float *) (itemC + 0x18));
    *((float *) (next + 0x1c)) = *((float *) (itemC + 0x1c));
    *((float *) (next + 0x20)) = *((float *) (itemC + 0x20));
    *((float *) (next + 0xc)) = *((float *) (itemC + 0xc));
    *((float *) (next + 0x10)) = *((float *) (itemC + 0x10));
    *((float *) (next + 0x14)) = *((float *) (itemC + 0x14));
    *((unsigned short *) (next + 0x24)) = *((unsigned short *) (itemC + 0x24));
    *((unsigned char *) (next + 0x26)) = 1;
    *((int *) (g + 4)) = (*((int *) (g + 4))) + 2;
    *((int *) (group + 0x18)) = (*((int *) (group + 0x18))) + 2;
  }
  state[0] = key;
  return;
  clear2:
  state[0] = -1;

  return;
  clear1:
  state[0] = -1;

}
#pragma pop

extern int lbl_804B3490[];
typedef struct {
    int *items;
    int index;
    float f8;
    unsigned char c;
} SkidEntry;
extern float lbl_80564414;
extern float getGameTimeSeconds(void);
extern void fn_8028D89C(void *, int, float);
#pragma cplusplus on
void fn_8028DDF0(register void *arg0, register int arg1) {
    typedef struct {
        int *items;
        int index;
        float f8;
        unsigned char c;
    } Entry;
    typedef struct {
        int a, b, c, d, e, f, g, h;
    } Output;
    Entry *entry = (Entry *)arg0;
    register int invalid;
    register int *slot;
    register int i;
    register float threshold;
    register float result;
    float value;
    float abs;

    value = readFrameTime();
    abs = (float)__fabs((double)value);
    if (abs <= s_floatEpsilon[0])
        return;

    threshold = lbl_80564414;
    result = getGameTimeSeconds();
    slot = lbl_804B3490;
    i = 0;
    while (i < arg1) {
        invalid = -1;
        if (entry->f8 < threshold &&
            (void *)(unsigned long)entry->items[0x19] == (void *)slot[entry->index] &&
            entry->c != 0) {
            int j;
            for (j = 0; j < 4; j++)
                fn_8028D89C(entry, j, result);
        } else {
            int offset = entry->index << 5;
            *(int *)((char *)(unsigned long)sSkidSlotStates + offset) = invalid;
            *(int *)((char *)(unsigned long)*(volatile int *)&sSkidSlotStates + offset + 8) = invalid;
            *(int *)((char *)(unsigned long)*(volatile int *)&sSkidSlotStates + offset + 0x10) = invalid;
            *(int *)((char *)(unsigned long)*(volatile int *)&sSkidSlotStates + offset + 0x18) = invalid;
        }
        slot[entry->index] = entry->items[0x19];
        entry++;
        i++;
    }
}
