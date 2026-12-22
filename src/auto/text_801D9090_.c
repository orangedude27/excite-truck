// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef int s32;
extern float lbl_80562B2C;
extern float lbl_80562B28;
extern float lbl_80562B30;
extern int lbl_8055E960;
extern void DrawModelInstance(int);
extern void DrawList_setAlpha(float);
extern void DrawList_resetAlpha(void);
extern unsigned int lbl_8055AD90;
extern const char lbl_803391EC[];
extern int strcmp(const char *, const char *);
extern void *operatorNew(int, const char *);
extern int buildMorphRegions(void *, void *, const char *, int);

#define dtbNameKey lbl_8055AD90     /* "name": a DTB item's own name field */
#define morphRegionKey lbl_803391EC /* "morph_region": the sub-table buildMorphRegions reads */
#define dtbZeroWeight lbl_80562B2C   /* 0.0f: the weight every morph group starts at */
#define morphUnitWeight lbl_80562B28 /* 1.0f: the weight fn_801D9120 splits over the groups */
#define morphMinAlpha lbl_80562B30   /* 1/255: the smallest alpha a drawn variant gets */

// State of the terrain morph / "wl model" system. initTerrainMorphData builds all of it
// at startup and teardownWlModelSystem releases it again.
#define morphGroupList lbl_8055E96C    /* MorphGroup * list, one node per "morph_group" item */
#define omlList lbl_8055E964           /* buildModelListFromDtb's list of "oml" model sets */
#define wlMapModel lbl_8055E960        /* model handle of "wlmap.mod" (mrmodel) */
#define morphUpdateFrozen lbl_8055E968 /* non-zero: applyMorphGroupWeight skips weight changes */

// The DTB/model names initTerrainMorphData reads are one run of strings in .data
// (lbl_80339108, whose first bytes are the "mgroups are ..." debug strings);
// the code walks them as offsets from its start.
#define wlDataNames lbl_80339108
#define nameRegionVal 0x44   /* "mregion.val": the morph region table */
#define nameMorphVal 0x50    /* "mmorph.val": the morph group table */
#define nameMorphGroups 0x5C /* "morph_groups": its group sub-table */
#define nameMorphGroup 0x6C  /* "morph_group": the item type to collect */
#define nameModelsVal 0x78   /* "wlmodels.val": the wl model table */
#define nameOmlLists 0x88    /* "oml_lists": its model-set sub-table */
#define nameWlMapMod 0x94    /* "wlmap.mod": the model to load */

#pragma cplusplus on
// One "morph_group" item of the mmorph.val DTB, built by buildMorphGroupList and linked
// into the list at lbl_8055E96C; drawMorphMapScene walks the same nodes.
struct MorphGroup {
    char name[0x20];         // 0x00 the item's "name", copied in when the node is built
    float weight;            // 0x20 blend weight; applyMorphGroupWeight applies it to the morph regions
    void *morphRegions;      // 0x24 head of the "morph_region" list buildMorphRegions builds
    void **children;         // 0x28 the oml_list nodes using this group; points at childrenInline
    int childCount;          // 0x2C
    int childLimit;          // 0x30 room in the inline array
    void *childrenInline[8]; // 0x34 the first 8 children, stored inside the node
    struct MorphGroup *next; // 0x54
};
// One "oml" item of the oml_lists sub-table of wlmodels.val, built by
// buildModelListFromDtb and linked into the list at lbl_8055E964; fn_801D91D8 fills in
// groups from the morph groups that name it. Its models are the 2^groupCount
// variants of the set, one per combination of its groups being active.
struct OmlModelSet {
    MorphGroup **groups;      // 0x00 the morph groups blended into this set; points at groupsInline
    int groupCount;           // 0x04
    int groupLimit;           // 0x08 room in the inline array
    void *groupsInline[2];    // 0x0C the first 2 groups, stored inside the node
    int *models;              // 0x14 mrmodel handles of the variants; points at modelsInline
    int modelCount;           // 0x18
    int modelLimit;           // 0x1C room in the inline array
    void *modelsInline[4];    // 0x20 the first 4 models, stored inside the node
    unsigned char active;     // 0x30 set when a group of this set has to be drawn again
    char pad31[3];
    struct OmlModelSet *next; // 0x34
};
struct DtbManager801D9394 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void *getAt(int);
};
struct DtbItem801D9394 {
    virtual const char *getName();
    virtual void f1();
    virtual void f2();
    virtual const char *getString(const char *);
};
// A DTB value table as opened by getQuietValueFile: get() returns the named
// sub-table inside it (buildMorphGroupList walks the same objects item by item).
struct DtbTable {
    virtual void *get(const char *);
};

#pragma cplusplus reset
extern unsigned char lbl_8055E968;
extern void *lbl_8055E96C;
extern float lbl_80562B2C;
extern void setMorphAudioWeight(int, float);
extern void applyMorphGroupWeight(void *, float);
extern void fireActionSequenceGroup(s32);
extern void emptyActionGroupOp(s32);
extern void removeEventItem(s32);
extern void addCollectableToEvent(s32);

extern void fn_80128668(void*);
/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Global-object destructor: clear the three state fields and, when shouldFree > 0, free the object. */ void *destroyGlobalObject(void *object, s32 shouldFree) {
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(object);
    }
    return object;
}

/* Callback wrapper: forward to fireActionSequenceGroup with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: back the group pointer up by 4 and fire the action-sequence group. */ void fireActionSequenceGroupCallback(s32 callbackData) {
    fireActionSequenceGroup(callbackData - 4);
}

/* Callback wrapper of the action-group operations (like fireActionSequenceGroupCallback next door):
 * the callback is handed the group's +0x4 field, so back the pointer up to the
 * group's start before calling.  emptyActionGroupOp is the operation of this family
 * that the game left empty (its body is a single blr). */
/* Callback wrapper: back the group pointer up by 4 and call the empty group operation emptyActionGroupOp. */ void emptyActionGroupOpCallback(s32 callbackData) {
    emptyActionGroupOp(callbackData - 4);
}

/* Callback wrapper: forward to removeEventItem with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: back the item pointer up to its event structure and remove the item from it. */ void removeEventItemCallback(s32 callbackData) {
    removeEventItem(callbackData - 4);
}

/* Callback wrapper of the action-group operations (like fireActionSequenceGroupCallback next door):
 * the callback is handed the group's +0x4 field, so back the pointer up to the
 * group's start before calling addCollectableToEvent. */
/* Callback wrapper: back the pointer up to the event structure and add the collectable to its item list. */ void addCollectableToEventCallback(s32 callbackData) {
    addCollectableToEvent(callbackData - 4);
}

/* Callback wrapper of the action-group operations (like fireActionSequenceGroupCallback): back the
 * handed +0x4 pointer up to the group's start before calling.  noopActionGroupOp is
 * one of the operations the game left empty (its body is a single blr). */
/* Callback wrapper: back the group pointer up by 4 and call the empty group operation noopActionGroupOp. */ void noopActionGroupOpCallback(s32 callbackData) { noopActionGroupOp(callbackData - 4); }

/* Callback wrapper of the action-group operations (like fireActionSequenceGroupCallback): back the
 * handed +0x4 pointer up to the group's start before calling removeSurfaceChangeAseTarget,
 * which removes the 12-byte entry with this id from the group's list. */
/* Callback wrapper: back the pointer up to the SurfaceChange_ASE action and remove the target entry with this id. */ void removeSurfaceChangeAseTargetCallback(s32 callbackData) { removeSurfaceChangeAseTarget(callbackData - 4); }

/* Callback wrapper of the action-group operations (like fireActionSequenceGroupCallback): the
 * callback is handed the group's +0x4 field, so back the pointer up to the
 * group's start before calling addSurfaceChangeAseTarget, which appends a record to the
 * group's list. */
/* Callback wrapper: back the pointer up to the SurfaceChange_ASE action and append a target request to its list. */ void addSurfaceChangeAseTargetCallback(s32 callbackData) { addSurfaceChangeAseTarget(callbackData - 4); }

#pragma scheduling invalid_target
#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_801D9120(float *out, float *values, int count, float weight)
{
  volatile short pad;
  float *last = (values + count) - 1;
  float value = *((values + count) - 1);
  unsigned int temp;
  temp = count & 0xFFu;
  if (temp == (1 & 0xFFu))
  {
    float inv = lbl_80562B28 - value;
    if (lbl_80562B28 || count)
    {
      out[1] = weight * value;
      out[0] = weight * inv;
    }
    else
    {
      out[1] = weight * value;
      out[0] = weight * inv;
    }
  }
  else
  {
    fn_801D9120(out, values, (count & 0xFF) - 1, weight * (lbl_80562B28 - value));
    fn_801D9120(out + ((0, 1 << (count - 1))), values, count - 1, weight * value);
  }
}
#pragma pop
#pragma dont_inline off
#pragma scheduling default
static inline int findOmlGroup(void *item, void *node)
{
  int count = *((int *) (((char *) item) + 4));
  int i;
  int off = 0;
  for (i = 0; i < count; i++)
  {
    if ((*((void **) (((char *) (*((void **) item))) + off))) == node)
      return i;
    off += 4;
  }
  return -1;
}

void fn_801D91D8(void)
{
  extern void *lbl_8055E96C;
  extern void *lbl_8055E964;
  int count;
  int i;
  int off;
  void *node;
  void *item;
  for (node = lbl_8055E96C; node != 0; node = *((void **) (((char *) node) + 0x54)))
  {
    for (item = lbl_8055E964; item != 0; item = *((void **) (((char *) item) + 0x34)))
    {
      count = *((int *) (((char *) item) + 4));
      i = 0;
      off = 0;
      for (; i < count; i++)
      {
        if ((*((void **) (((char *) (*((void **) item))) + off))) == node)
        {
          node = *((void **) (((char *) node) + 0x54));
          goto have_it;
        }
        off += 4;
      }

      i = -1;
      have_it:
      if (i != (-1))
      {
        int used = *((int *) (((char *) node) + 0x2C));
        int base = *((int *) (((char *) node) + 0x28));
        *((int *) (((char *) node) + 0x2C)) = used + 1;
        *((void **) (((char *) base) + (used * 4))) = item;
      }

    }

  }

}

extern void *lbl_8055E96C;
extern void *lbl_8055E964;
extern int lbl_8055E960;
extern float lbl_80562B28;
extern int MRModel_ReleaseModel(int);
extern int freeMorphGroupList(int *);
extern int freeOmlModelSetList(int *);
extern void fn_801D9120(float *, float *, int, float);
#pragma dont_inline on
/* Walk `steps` links down the morph-group list; stop early at the end. */
struct MorphGroup *getMorphGroupByIndex(int steps) {
    struct MorphGroup *group = (struct MorphGroup *)morphGroupList;
    while (group != 0 && --steps >= 0)
        group = group->next;
    return group;
}

#pragma cplusplus on
// Start up the terrain morph / "wl model" system: build the morph group list
// from mmorph.val's "morph_group" items (their regions resolved against
// mregion.val), the "oml" model-set list from wlmodels.val, link the two
// together (fn_801D91D8), and load the wlmap.mod model they drive.
extern "C" void initTerrainMorphData(void) {
    extern char lbl_80339108[];        // wlDataNames: the table/model names below
    extern void *lbl_8055AD60;         // the string "oml"; only its address is passed on
    extern void *getQuietValueFile(void *);  // open a DTB value table by name
    extern void releaseValueFile(void *);   // release a DTB value table again
    extern void buildMorphGroupList(void **head, void *table, const char *name, void *regionTable);
    extern void buildModelListFromDtb(void *head, void *table, void *name, int);
    extern int mrModelCreateFromPath(void *name, int, int); // mrmodel: load a model
    register char *base = wlDataNames;
    void *morphRegionTable; // "mregion.val": the morph region table
    void *morphGroupTable;  // "mmorph.val": the morph group table
    void *wlModelTable;     // "wlmodels.val": the wl model table
    void *subTable;         // the "morph_groups" / "oml_lists" sub-table of each

    morphGroupList = 0;
    morphRegionTable = getQuietValueFile(base + nameRegionVal);
    if (morphRegionTable != 0) {
        morphGroupTable = getQuietValueFile(base + nameMorphVal);
        if (morphGroupTable != 0) {
            subTable = ((struct DtbTable *)morphGroupTable)->get(base + nameMorphGroups);
            buildMorphGroupList((void **)&morphGroupList, subTable, base + nameMorphGroup, morphRegionTable);
            wlModelTable = getQuietValueFile(base + nameModelsVal);
            if (wlModelTable != 0) {
                subTable = ((struct DtbTable *)wlModelTable)->get(base + nameOmlLists);
                buildModelListFromDtb(&omlList, subTable, &lbl_8055AD60, 0);
                fn_801D91D8();
                releaseValueFile(wlModelTable);
            }
            releaseValueFile(morphGroupTable);
        }
        releaseValueFile(morphRegionTable);
    }
    wlMapModel = mrModelCreateFromPath(base + nameWlMapMod, 0, 0);
    morphUpdateFrozen = 0;
}
#pragma cplusplus reset

#pragma dont_inline off

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Build the morph group linked list: allocate a MorphGroup for every DTB item of type `name`, copy its name in, attach its morph_region list, and push it onto *head. */ extern "C" void buildMorphGroupList(void **head, DtbManager801D9394 *table, const char *name, int regionTable) {
    // Build the morph group list: for every item of the DTB `table` whose type is
    // `name` ("morph_group" of mmorph.val), allocate a MorphGroup, copy the item's
    // own "name" into it, hang its "morph_region" sub-list off it and push it on
    // the list headed by *head (the morph group list, lbl_8055E96C).
    float zeroWeight = dtbZeroWeight;
    MorphGroup *group;
    DtbItem801D9394 *item;
    int index = 0;
    const char *source;
    int remaining;
    char *dest;
    while ((item = (DtbItem801D9394 *)table->getAt(index)) != 0) {
        if (strcmp(item->getName(), name) == 0) {
            group = (MorphGroup *)operatorNew(sizeof(MorphGroup), name);
            if (group != 0) {
                group->children = group->childrenInline;
                group->childLimit = 8;
                group->childCount = 0;
                source = item->getString((const char *)&dtbNameKey);
                dest = (char *)group;
                remaining = 0x20;
                goto copy_check;
copy_loop:
                if (--remaining > 0)
                    goto copy_check;
                dest[-1] = 0;
                goto copy_done;
copy_check:
                {
                    unsigned char ch = *source++;
                    *dest++ = ch;
                    if ((signed char)ch != 0)
                        goto copy_loop;
                }
copy_done:
                group->morphRegions = 0;
                buildMorphRegions(&group->morphRegions, item, morphRegionKey, regionTable);
                group->next = 0;
                group->weight = zeroWeight;
            }
            group->next = (MorphGroup *)*head;
            *head = group;
        }
        ++index;
    }
}
#pragma pop
extern const char lbl_803391A8[];
extern const char lbl_803391B4[];
extern float lbl_8055AD68;
extern float lbl_8055AD70;
extern int lbl_8055AD78;
extern void Abend_Panic(const char*, const char*, ...);

#pragma cplusplus on
struct DtbItem801D94DC {
    virtual const char *getName();
    virtual void f1();
    virtual void f2();
    virtual void *find(const char *);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual float getFloat(const float *);
};

struct DtbObj2_801D94DC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int getInt(const int *);
};

struct DtbObject801D94DC {
    virtual DtbObj2_801D94DC *get(void *);
    virtual void f1();
    virtual int check(void *);
};

struct Node1D94DC {
    float field0;
    float field4;
    int field8;
    Node1D94DC *next;
};
#pragma use_lmw_stmw off
/* Build the linked list of morph entries matching `name` from the DTB sub-table, resolving each terr_region against the region database. */ extern "C" int buildMorphRegions(void *head, void *subTable, const char *name, int regionTable) {
    /* Build a linked list of morph entries matching name from the DTB list, resolving each terr_region against the region database. */
    Node1D94DC *node;
    DtbItem801D94DC *item;
    int index = 0;
    const char *regionName;
    while ((item = (DtbItem801D94DC *)((DtbManager801D9394 *)subTable)->getAt(index)) != 0) {
        if (strcmp(item->getName(), name) == 0) {
            node = (Node1D94DC *)operatorNew(0x10, name);
            if (node != 0) {
                node->field0 = item->getFloat(&lbl_8055AD68);
                node->field4 = item->getFloat(&lbl_8055AD70);
                regionName = (const char *)item->find(lbl_803391A8);
                if (((DtbObject801D94DC *)regionTable)->check((void *)regionName) == 0) {
                    Abend_Panic(lbl_803391B4, regionName);
                }
                node->field8 = ((DtbObject801D94DC *)regionTable)->get((void *)regionName)->getInt(&lbl_8055AD78);
                node->next = 0;
            }
            node->next = *(Node1D94DC **)head;
            *(Node1D94DC **)head = node;
        }
        index++;
    }
}

#pragma cplusplus on
extern "C" void boundedSprintf(char *, int, const char *, ...);
extern "C" int mrModelCreateFromPath(int, int, int);
extern "C" void buildModelListFromDtb(void **head, DtbManager801D9394 *manager, const char *name) {
    /* For every DTB item named `name` in the sub-table `manager` (initTerrainMorphData
     * passes "oml" from wlmodels.val), build a 0x38-byte node holding the parsed
     * "gidx%d" morph-group child links and the created "model%d" model instances, and
     * push it onto the `head` list. */
    struct DtbItem {
        virtual const char *getName();
        virtual void f1();
        virtual void f2();
        virtual const char *getString(const char *);
        virtual void f4();
        virtual void f5();
        virtual int parse(const char *, int);
    };
    /* 0x38-byte list node; child slots live inline at node+0x0C, model slots at node+0x20. */
    struct ListNode {
        void **children;       /* 0x00 points at the inline child slots */
        int childCount;        /* 0x04 */
        int childLimit;        /* 0x08 always 2 */
        char pad0C[8];         /* 0x0C inline child slot storage */
        void **values;         /* 0x14 points at the inline model slots */
        int valueCount;        /* 0x18 */
        int valueCapacity;     /* 0x1C always 4 */
        char pad20[0x10];      /* 0x20 inline model slot storage */
        unsigned char active;  /* 0x30 cleared for new nodes */
        char pad31[3];
        void *next;            /* 0x34 */
    };
    ListNode *node;
    int i = 0;
    int slot;
    int result;
    int capacity;
    int limit;
    DtbItem *item;
    int index = 0;
    void *value;
    void **array;
    char modelName[0x20];
    char childName[0x20];
    extern const char lbl_8055AD80;   /* "gidx%d" */
    extern const char lbl_8055AD88;   /* "model%d" */
    while ((item = (DtbItem *)manager->getAt(index)) != 0) {
        if (strcmp(item->getName(), name) == 0) {
            node = (ListNode *)operatorNew(0x38, name);
            if (node != 0) {
                node->children = (void **)((char *)node + 0xC);
                node->childLimit = 2;
                node->childCount = 0;
                node->values = (void **)((char *)node + 0x20);
                node->valueCapacity = 4;
                node->valueCount = 0;
                /* Children: parse "gidx0"/"gidx1" and resolve each index down the morph-group list. */
                i = 0;
                while (i < node->childLimit) {
                    boundedSprintf(childName, 0x20, &lbl_8055AD80, i);
                    result = item->parse(childName, -1);
                    if (result < 0)
                        break;
                    value = getMorphGroupByIndex(result);
                    slot = node->childCount;
                    array = node->children;
                    ++i;
                    node->childCount = slot + 1;
                    array[slot] = value;
                }
                /* Models: create one instance per "model%d" path, up to the child count. */
                capacity = 1 << node->childCount;
                limit = node->valueCapacity;
                if (capacity < limit)
                    limit = capacity;
                i = 0;
                while (i < limit) {
                    boundedSprintf(modelName, 0x20, &lbl_8055AD88, i);
                    result = (int)item->getString(modelName);
                    value = (void *)mrModelCreateFromPath(result, 0, 0);
                    slot = node->valueCount;
                    ++i;
                    array = node->values;
                    node->valueCount = slot + 1;
                    array[slot] = value;
                }
                node->active = 0;
            }
            node->next = *head;
            *head = node;
        }
        ++index;
    }
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus reset

/* Tears down the terrain morph ("wl model") system: releases the wlmap model,
 * then frees the morph-group list and the oml model-set list. */
/* Release the wlmap model, then free the morph-group list and the oml model-set list. */ void teardownWlModelSystem(void) {
    MRModel_ReleaseModel(wlMapModel);
    freeMorphGroupList((int *)&morphGroupList);
    freeOmlModelSetList((int *)&omlList);
}

extern void freeLinkedList(void **);
int freeMorphGroupList(int *listHead) {
    register s32 zero = 0;
    register void *group = *(void **)listHead;
    register void *nextGroup;
    /* Free the morph-group list: for each group free its morph-region sub-list
     * (+0x24), clear its child bookkeeping ints (+0x28/+0x2c/+0x30), free the
     * node, then clear the list head. The redundant null checks and register
     * hints are load-bearing for the byte match. */
    while (group != 0) {
        nextGroup = *(void **)((char *)group + 0x54);
        if (group != 0) {
            freeLinkedList((void **)((char *)group + 0x24));
            if ((char *)group + 0x28 != 0) {
                if ((char *)group + 0x28 != 0) {
                    ((s32 *)group)[10] = zero;
                    ((s32 *)group)[11] = zero;
                    ((s32 *)group)[12] = zero;
                }
            }
            fn_80128668(group);
        }
        group = nextGroup;
    }
    *listHead = 0;
}

/* Frees every node in a singly-linked list (next pointer at offset 0xC) and clears the list head. */
/* Free every node of a singly-linked list (next pointer at +0xC) and clear the list head. */ void freeLinkedList(void **listHead) {
    void *node = *listHead;
    while (node != 0) {
        void *next = *(void **)((char *)node + 0xC);
        fn_80128668(node);
        node = next;
    }
    *listHead = 0;
}

#pragma use_lmw_stmw off
/* Frees every oml model set node: releases its variant mrmodel handles, zeroes its group/model bookkeeping, frees the node, then empties the list. (The redundant null checks are load-bearing for the match.) */ int freeOmlModelSetList(int *listHead) {
    register int *head = listHead;
    register int index;
    register int byteOffset;
    register struct OmlModelSet *modelSet = (struct OmlModelSet *)*head;
    register int zero = 0;
    /* For each oml model set: release every variant's mrmodel handle (MRModel_ReleaseModel),
       zero the set's group/model bookkeeping, free the node (fn_80128668), then empty the list. */
    while (modelSet != 0) {
        register struct OmlModelSet *nextSet = modelSet->next;
        if (modelSet != 0) {
            index = 0;
            byteOffset = 0;
            while (index < modelSet->modelCount) {
                MRModel_ReleaseModel(*(int *)((char *)modelSet->models + byteOffset));
                byteOffset += 4;
                index += 1;
            }
            if ((char *)modelSet + 0x14 != 0) {
                if ((char *)modelSet + 0x14 != 0) {
                    modelSet->models = (int *)zero;
                    modelSet->modelCount = zero;
                    modelSet->modelLimit = zero;
                }
            }
            if (modelSet != 0) {
                if (modelSet != 0) {
                    modelSet->groups = (struct MorphGroup **)zero;
                    modelSet->groupCount = zero;
                    modelSet->groupLimit = zero;
                }
            }
            fn_80128668(modelSet);
        }
        modelSet = nextSet;
    }
    *head = 0;
}
#pragma use_lmw_stmw on
// Reset every morph-group blend weight to the default (zero) value,
// then clear the frozen-update flag so morph weights can be updated again.
/* Reset every morph group's blend weight to zero, then unfreeze morph updates. */ void resetMorphGroups(void) {
    void *group = morphGroupList;
    while (group != 0) {
        applyMorphGroupWeight(group, dtbZeroWeight);
        group = *(void **)((char *)group + 0x54);
    }
    morphUpdateFrozen = 0;
}

/* Finds the morph-group node in the morphGroupList whose name matches name. */
/* Finds the morph-group node in the morphGroupList whose name matches name; returns NULL when no node matches. */ void *findMorphGroupByName(const char *name) {
    void *node = morphGroupList;
    while (node != 0) {
        if (strcmp(name, (const char *)node) == 0)
            return node;
        node = *(void **)((char *)node + 0x54);
    }
    return 0;
}

#pragma push
#pragma processor 750
/* Applies the given blend weight to each morph region in the group, unless morph updates are frozen. */
/* Blends the group's stored weight (+0x20) into each morph region node and updates its audio weight, unless morph updates are frozen. */ void applyMorphGroupWeight(void *group, float weight) {
    void *region;
    float start;
    float end;
    if (lbl_8055E968 != 0)
        return;
    *(float *)((char *)group + 0x20) = weight;
    region = *(void **)((char *)group + 0x24);
    while (region != 0) {
        end = *(float *)((char *)region + 4);
        start = *(float *)region;
        setMorphAudioWeight(*(int *)((char *)region + 8), start + weight * (end - start));
        region = *(void **)((char *)region + 0xC);
    }
}
#pragma pop
extern unsigned char lbl_8055E968;
extern float lbl_80562B2C;
extern int strcmp(const char *, const char *);
extern void setMorphAudioWeight(int, float);
extern void applyMorphGroupWeight(void *, float);
/* Return 1 if the morph group's "morph_region" list (head at +0x24) holds a node
 * whose region id (+8) equals regionId, else 0. */
int morphGroupHasRegion(struct MorphGroup *group, int regionId) {
    void *node = group->morphRegions;
    while (node != 0) {
        if (*(int *)((char *)node + 8) == regionId)
            return 1;
        node = *(void **)((char *)node + 0xC);
    }
    return 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draw the terrain morph map ("wlmap.mod") and the model sets blended over it.
   A morph group whose weight is above zero switches on every model set that
   uses it; each set that is switched on then draws its 2^groupCount variants,
   giving each one the product of its groups' weights and 1-weight (fn_801D9120)
   as its alpha, never quite invisible thanks to morphMinAlpha. A set is drawn
   once and switched off again, so this only costs work while a morph group is
   actually fading in or out. */
void drawMorphMapScene(void) {
    float blend[4];
    int childOffset;
    struct MorphGroup *group;
    float zeroWeight;
    float minAlpha;
    int count;
    void *child;
    float *variantWeight;
    int variantOffset;
    struct OmlModelSet *omlSet;
    int variantIdx;

    DrawModelInstance(wlMapModel);
    group = morphGroupList;
    zeroWeight = dtbZeroWeight;
    while (group != 0) {
        float weight = group->weight;
        if (weight > zeroWeight) {
            int childIndex = 0;
            childOffset = 0;
            while (childIndex < group->childCount) {
                ++childIndex;
                child = *(void **)((char *)group->children + childOffset);
                ((struct OmlModelSet *)child)->active = 1;
                childOffset += 4;
            }
        }
        group = group->next;
    }

    omlSet = omlList;
    minAlpha = morphMinAlpha;
    while (omlSet != 0) {
        if (omlSet->active != 0) {
            int groupOffset;
            float *weightDest;
            int groupIndex;
            weightDest = blend;
            groupIndex = 0;
            groupOffset = 0;
            while (groupIndex < (count = omlSet->groupCount)) {
                ++groupIndex;
                child = *(void **)((char *)omlSet->groups + groupOffset);
                groupOffset += 4;
                *weightDest++ = ((struct MorphGroup *)child)->weight;
            }

            fn_801D9120(blend + 2, blend, count, morphUnitWeight);
            {
                float firstAlpha = blend[2];
                if (minAlpha > firstAlpha)
                    firstAlpha = minAlpha;
                DrawList_setAlpha(firstAlpha);
            }
            DrawModelInstance(*omlSet->models);
            variantWeight = blend + 3;
            variantIdx = 1;
            variantOffset = 4;
            while (variantIdx < (count = omlSet->modelCount)) {
                DrawList_setAlpha(*variantWeight);
                DrawModelInstance(*(int *)((char *)omlSet->models + variantOffset));
                ++variantWeight;
                variantOffset += 4;
                ++variantIdx;
            }
            omlSet->active = 0;
        }
        omlSet = omlSet->next;
    }
    DrawList_resetAlpha();
}
#pragma pop
