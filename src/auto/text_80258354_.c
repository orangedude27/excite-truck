// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

float getPictureWidth(int, int);
extern float lbl_80563AD0;
extern float getPictureWidth(int, int);
extern float getPictureHeight(int, int);
extern void drawPictureScaled(int, int, int, float, float, float, float);
extern float lbl_80563ACC;
extern void fn_802354A0(int, int, int, float, float, float, float, float);
extern float fn_80235EF0(int, int);
extern float fn_80235F64(int, int);
extern void releaseArtSet(int);
extern void releaseFontBlock(int);
extern void fn_80128668(void *);
extern int sUIObjectsVtable;
__declspec(section ".data") extern int sUIObjectsVtable;
extern char sUIObjectsImplTag[];
extern void *operatorNew(int, void *);
extern char sTextClassName[];
__declspec(section ".sdata") extern char sTextClassName[];
extern float gDefaultScale;
extern int loadFontTexture(void *); /* gText: font handle for a font name (used by addUITextEntry) */
#pragma scheduling invalid_target
/* UIObjects_Create: allocate the UI object manager and start its three fixed
 * tables.  Each is a {array, count, capacity} header whose array points at the
 * 0x20 entries kept inline right behind it:
 *   +0x010 objects: 0x48-byte UIObjectEntry (addUIObject adds one)
 *   +0x91C texts:   {char name[0x20]; UITextObject *text} (addUITextEntry adds one)
 *   +0xDA8 sounds:  {char name[0x20]; void *sound; char flags; float scale}
 *                   (addUISoundEntry adds one)
 * destroyUIObjects (vtable +8) releases what the tables hold and clears the counts.
 * The block is tagged "UIObjects_impl"; callers keep what it returns. */
/* Allocates the UI object manager ("UIObjects_impl") and initializes its three inline {array, count, capacity} tables for objects, texts and sounds. */ void *createUIObjects(void) {
#define Allocate operatorNew            /* size, tag -> new block named for the tag */
#define sUIObjectsImplName sUIObjectsImplTag /* "UIObjects_impl" */
#define UIObjectsVTable sUIObjectsVtable    /* this class's vtable */
    struct UIObjects {
        void *vtable;                   /* +0x000 */
        void *objects;                  /* +0x004 table of 0x48-byte entries */
        int objectCount;                /* +0x008 */
        int objectCapacity;             /* +0x00C: 0x20 */
        char objectEntries[0x20][0x48]; /* +0x010 */
        void *texts;                    /* +0x910 table of 0x24-byte entries */
        int textCount;                  /* +0x914 */
        int textCapacity;               /* +0x918: 0x20 */
        char textEntries[0x20][0x24];   /* +0x91C */
        void *sounds;                   /* +0xD9C table of 0x2C-byte entries */
        int soundCount;                 /* +0xDA0 */
        int soundCapacity;              /* +0xDA4: 0x20 */
        char soundEntries[0x20][0x2C];  /* +0xDA8 */
    };                                  /* == 0x1328 */
    struct UIObjects *mgr = (struct UIObjects *)Allocate(sizeof(struct UIObjects),
                                                         sUIObjectsImplName);
    if (mgr != 0) {
        mgr->vtable = &UIObjectsVTable;
        mgr->objects = mgr->objectEntries;
        mgr->objectCapacity = 0x20;
        mgr->objectCount = 0;
        mgr->texts = mgr->textEntries;
        mgr->textCapacity = 0x20;
        mgr->textCount = 0;
        mgr->sounds = mgr->soundEntries;
        mgr->soundCapacity = 0x20;
        mgr->soundCount = 0;
    }
    return mgr;
#undef Allocate
#undef sUIObjectsImplName
#undef UIObjectsVTable
}
#pragma scheduling on

#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void *destroyUIObjects(void *mgr, int freeManager, int arg2) {
    /* UIObjects destructor: release the art sets, texts and sounds held by the
     * manager's three fixed tables, clear their counts and table headers, and
     * free the manager itself when freeManager is positive. */
    struct Release {
        virtual void release(int);
    };
    char *base = (char *)mgr;
    int zero;
    int offset;
    int entry;
    int textIndex;
    int soundIndex;
    void *soundObj;

    if (mgr) {
        *(void **)base = &sUIObjectsVtable;
        entry = 0;
        offset = 0;
        goto L_check1;
L_loop1:
        releaseArtSet(*(int *)(*(char **)(base + 4) + offset + 0x40));
        offset += 0x48;
        entry += 1;
L_check1:
        if (entry < *(int *)(base + 8))
            goto L_loop1;
        zero = 0;
        *(int *)(base + 8) = zero;

        textIndex = 0;
        offset = 0;
        goto L_check2;
L_loop2:
        entry = *(int *)(*(char **)(base + 0x910) + offset + 0x20);
        if (entry != 0) {
            releaseFontBlock(*(int *)entry);
            *(int *)entry = zero;
            fn_80128668((void *)entry);
        }
        offset += 0x24;
        textIndex++;
L_check2:
        if (textIndex < *(int *)(base + 0x914))
            goto L_loop2;
        zero = 0;
        *(int *)(base + 0x914) = zero;

        soundIndex = 0;
        offset = 0;
        goto L_check3;
L_loop3:
        soundObj = *(void **)(*(char **)(base + 0xd9c) + offset + 0x20);
        if (soundObj != 0)
            ((Release *)soundObj)->release(1);
        offset += 0x2c;
        soundIndex++;
L_check3:
        if (soundIndex < *(int *)(base + 0xda0))
            goto L_loop3;
        zero = 0;
        *(int *)(base + 0xda0) = zero;
        if ((char *)base + 0xd9c != 0) {
            if ((char *)base + (unsigned)0xd9c != 0) {
                *(int *)(base + 0xd9c) = 0;
                *(int *)(base + 0xda0) = 0;
                *(int *)(base + 0xda4) = 0;
            }
        }
        if ((char *)base + 0x910 != 0) {
            if ((char *)base + 0x910 != 0) {
                *(int *)(base + 0x910) = zero;
                *(int *)(base + 0x914) = zero;
                *(int *)(base + 0x918) = zero;
            }
        }
        if ((char *)base + 4 != 0) {
            if ((char *)base + 4 != 0) {
                *(int *)(base + 4) = zero;
                *(int *)(base + 8) = zero;
                *(int *)(base + 0xc) = zero;
            }
        }
        if (freeManager > 0)
            fn_80128668(mgr);
    }
    return mgr;
}
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma scheduling on
extern int ArtSetGet(void *);

/* One entry of UIObjects_impl's object table (array at +0x04, count at +0x08,
 * 0x20 entries of 0x48 bytes; addUIObject adds them and drawUIObjectPicture,
 * drawUIObjectPictureScaled, getUIObjectPictureWidth, getUIObjectPictureHeight, getUIObjectArtName and getUIObjectItem look them
 * up by name).  The pair at +0x40 says which item of an art set the object
 * shows: getPictureWidth and getPictureHeight read that item's two floats, which the
 * callers use as the x and y offset to draw at. */
typedef struct UIObjectEntry {
    char name[0x20];    /* +0x00 what callers look the object up by */
    char artName[0x20]; /* +0x20 name of the art set it draws from */
    void *art;          /* +0x40 the art set, referenced (see ArtSetGet) */
    int item;           /* +0x44 which item of that art set */
} UIObjectEntry;        /* == 0x48 */

#pragma scheduling invalid_target
/* UIObjects_impl: add a named object to the manager's object table.  The next
 * free entry (+0x04 array, its count at +0x08 incremented here) takes a copy of
 * the name callers look the object up by and of the art set's name -- both at
 * most 0x20 characters, the last one given up to the terminator when the string
 * is longer -- then a reference on that art set and the number of the item
 * within it the object shows. */
/* Add an object to UIObjects_impl's table: copy name and art-set name (max 0x20 chars each), reference the art set, record the shown item. */ void addUIObject(void *objMgr, const char *name, const char *artName, int item) {
    UIObjectEntry *entry;
    int remaining;
    char *dst;
    remaining = 0x20;
    entry = &((UIObjectEntry *)*(unsigned int *)((char *)objMgr + 4))[( *(int *)((char *)objMgr + 8))++];
    dst = entry->name;
    goto copy1;
check1:
    if (--remaining > 0) goto copy1;
    dst[-1] = 0;
    goto copied1;
copy1:
    if ((*dst++ = *name++) != 0) goto check1;
copied1:
    name = artName;
    dst = entry->artName;
    remaining = 0x20;
    goto copy2;
check2:
    if (--remaining > 0) goto copy2;
    dst[-1] = 0;
    goto copied2;
copy2:
    if ((*dst++ = *name++) != 0) goto check2;
copied2:
    entry->art = (void *)ArtSetGet((void *)artName);
    entry->item = item;
}
#pragma scheduling on
/* Append a named text entry to the UI object manager's text table: copy `name`
 * into the next 0x24-byte slot, allocate and initialize a UITextObject (its
 * font handle comes from loadFontTexture(`fontName`)) and store it in that slot. */
/* Append a named text entry to the UI object manager's text table: copy the name into the next 0x24-byte slot and initialize its UITextObject. */ void addUITextEntry(void *mgr, const char *name, void *fontName) {
    char *entry;
    int remaining = 0x20;
    char *slot;
    void *text;
    entry = *(char **)((char *)mgr + 0x910) + (*(int *)((char *)mgr + 0x914))++ * 0x24;
    slot = entry;
    goto copy;
check:
    if (--remaining > 0) {
        goto copy;
    }
    slot[-1] = 0;
    goto copied;
copy:
    if ((*slot++ = *name++) != 0) {
        goto check;
    }
copied:
    text = operatorNew(0x14, sTextClassName);
    if (text != 0) {
        ((int *)text)[0] = 0;
        ((int *)text)[1] = -1;
        ((int *)text)[2] = 9;
        ((float *)text)[3] = 1.0f;
        ((float *)text)[4] = 1.0f;
        ((int *)text)[0] = loadFontTexture(fontName);
    }
    *(void **)(entry + 0x20) = text;
}
#pragma scheduling on
extern void *createSoundObject(int, int);
extern float gDefaultScale;
#pragma scheduling invalid_target
/* Add a named sound entry to the UIObjects manager's sound table: copy the name (up to 32 chars), allocate the sound object for resourceId, then store it with flags and the default scale. */ /* Add a named sound to a container's list: copy the name (up to 32 chars), allocate the sound object for resourceId, then store it with flags and a default float value. */ void addUISoundEntry(void *mgr, void *soundName, int resourceId, int flags) {
    char *containerData = (char *)mgr;
    int charBudget = 0x20;
    char *entry;
    char *dst;
    char *src = (char *)soundName;
    entry = *(char **)(containerData + 0xD9C) + (*(int *)(containerData + 0xDA0))++ * 0x2C;
    dst = entry;
    goto copy;
check:
    if (--charBudget > 0) {
        goto copy;
    }
    dst[-1] = 0;
    goto done;
copy:
    if ((*dst++ = *src++) != 0) {
        goto check;
    }
done:
    *(void **)(entry + 0x20) = createSoundObject(resourceId, 0);
    *(float *)(entry + 0x28) = gDefaultScale;
    *(char *)(entry + 0x24) = (char)flags;
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
/* Find the named entry in the UI object manager's table (0x48-byte UIObjectEntry records, case-insensitive) and draw its art-set picture at natural size; flags 2/4 anchor x right/centre and 0x40/0x10 anchor y below/centre; colorIndex tints the quad. */
void drawUIObjectPicture(void *mgr, const char *name, int flags, int colorIndex, float x, float y)
{
  int index = 0;
  int offset = 0;
  int result;
  float width;
  float height;
  goto check;
  loop:
  result = stricmp((const char *) ((*((unsigned int *) (((char *) mgr) + 4))) + offset), name);
  switch (((unsigned int) __cntlzw(result)) >> 5)
  {
    case 0:
      offset += 0x48;
      index++;
      goto check;
    default:
      goto found;
  }
  check:
  if (index < (*((int *) (((char *) mgr) + 8))))
  {
    goto loop;
  }
  index = -1;
  found:
  if (index < 0)
  {
    return;
  }
  index = (*((int *) (((char *) mgr) + 4))) + (index * 0x48);
  width = getPictureWidth(*((int *) (index + 0x40)), *((int *) (index + 0x44)));
  height = getPictureHeight(*((int *) (index + 0x40)), *((int *) (index + 0x44)));
  if (flags & 2)
  {
    x -= width;
  }
  else if (flags & 4)
  {
    x -= lbl_80563ACC * width;
  }
  if (flags & 0x40)
  {
    y += height;
  }
  else if (flags & 0x10)
  {
    y += lbl_80563ACC * height;
  }
  ((void (*)(int, float, float, float, float, float, int, int)) drawPictureScaled)(*((int *) (index + 0x40)), x, y, lbl_80563AD0, width, height, *((int *) (index + 0x44)), colorIndex);
}
#pragma opt_common_subs off
/* Find the named entry in the UI object manager's table (0x48-byte UIObjectEntry records, case-insensitive) and draw its art-set picture scaled by `scale`; flags 2/4 anchor x right/centre and 0x40/0x10 anchor y below/centre; colorIndex tints the quad. */ void drawUIObjectPictureScaled(void *mgr, const char *name, int flags, int colorIndex, float x, float y, float scale)
{
  int index = 0;
  int offset = 0;
  int result;
  float c;
  float s;
  goto check;
  loop:
  result = stricmp((const char *) ((*((unsigned int *) (((char *) mgr) + 4))) + offset), name);
  switch (((unsigned int) __cntlzw(result)) >> 5)
  {
    case 0:
      offset += 0x48;
      index++;
      goto check;
    default:
      goto found;
  }
  check:
  if (index < (*((int *) (((char *) mgr) + 8))))
  {
    goto loop;
  }
  index = -1;
  found:
  if (index < 0)
  {
    return;
  }
  index = (*((int *) (((char *) mgr) + 4))) + (index * 0x48);
  c = scale * getPictureWidth(*((int *) (index + 0x40)), *((int *) (index + 0x44)));
  s = scale * getPictureHeight(*((int *) (index + 0x40)), *((int *) (index + 0x44)));
  if (flags & 2)
  {
    x -= c;
  }
  else if (flags & 4)
  {
    x -= lbl_80563ACC * c;
  }
  if (flags & 0x40)
  {
    y += s;
  }
  else if (flags & 0x10)
  {
    y += lbl_80563ACC * s;
  }
  ((void (*)(int, float, float, float, float, float, int, int)) drawPictureScaled)(*((int *) (index + 0x40)), x, y, lbl_80563AD0, c, s, *((int *) (index + 0x44)), colorIndex);
}
/* Look up a named UI object in the manager's table (0x48-byte UIObjectEntry
 * records, case-insensitive) and return the width of the picture it shows via
 * getPictureWidth, or 0.0f (lbl_80563AD0) when the name is not found. */
float getUIObjectPictureWidth(void *mgr, const char *name) {
    int index = 0;
    int offset = 0;
    int result;
    goto check;
loop:
    result = stricmp((const char *)(*(unsigned int *)((char *)mgr + 4) + offset), name);
    if (((unsigned int)__cntlzw(result) >> 5)) {
        /* Match: stop scanning (both arms go to `found`; the split keeps the
         * target's beq/b branch pair). */
        if (lbl_80563AD0) goto found;
        else goto found;
    }
    offset += 0x48;
    index++;
check:
    if (index < *(int *)((char *)mgr + 8)) goto loop;
    index = -1;
found:
    if (index >= 0) {
        UIObjectEntry *entry = (UIObjectEntry *)((char *)*(unsigned int *)((char *)mgr + 4) + index * 0x48);
        return getPictureWidth((int)entry->art, entry->item);
    }
    return lbl_80563AD0;
}

/* Look up a named UI object in the manager's table (0x48-byte UIObjectEntry
 * records, case-insensitive) and return the height of the picture it shows via
 * getPictureHeight, or 0.0f when the name is not found. */
float getUIObjectPictureHeight(void *mgr, int name) {
    int index = 0;
    int offset = 0;
    int compareResult;
    goto check;
loop:
    compareResult = stricmp((const char *)(*(unsigned int *)((char *)mgr + 4) + offset), (const char *)name);
    if (((unsigned int)__cntlzw(compareResult) >> 5)) {
        if (lbl_80563AD0) goto found;
        else goto found;
    }
    offset += 0x48;
    index++;
check:
    if (index < *(int *)((char *)mgr + 8)) goto loop;
    index = -1;
found:
    if (index >= 0) {
        UIObjectEntry *entry = (UIObjectEntry *)((char *)*(unsigned int *)((char *)mgr + 4) + index * 0x48);
        return getPictureHeight((int)entry->art, entry->item);
    }
    return lbl_80563AD0;
}

#pragma push
#pragma scheduling on
// Find an entry by name in a table of 0x48-byte records (array at table + 4,
// count at table + 8) and return a pointer to the field at +0x20 in the
// matching record, or 0 if not found.
/* Look `name` up case-insensitively in UIObjects_impl's object table (UIObjectEntry array at +0x04, count at +0x08, 0x48-byte stride) and return the matching entry's artName at +0x20, or 0. */ void *getUIObjectArtName(void *objMgr, const char *name) {
    int index = 0;
    int entryOffset = 0;
    int cmpResult;
    goto check;
loop:
    cmpResult = stricmp((const char *)(*(unsigned int *)((char *)objMgr + 4) + entryOffset), name);
    switch (((unsigned int)__cntlzw(cmpResult) >> 5)) {
    case 0:
        goto increment;
    default:
        goto found;
    }
increment:
    entryOffset += 0x48;
    index++;
check:
    if (index < *(int *)((char *)objMgr + 8))
        goto loop;
    index = -1;
found:
    if (index >= 0) {
        int byteOffset = index;
        byteOffset *= 0x48;
        return (void *)((char *)*(unsigned int *)((char *)objMgr + 4) + byteOffset + 0x20);
    }
    return 0;
}

/* Look `name` up in UIObjects_impl's UIObjectEntry table (array at +4, count at +8, stride 0x48) and return the matching entry's item id (+0x44), or 0 if no entry matches. */ int getUIObjectItem(void *objMgr, const char *name) {
    int index = 0;
    int offset = 0;
    char *entries;
    int entryOffset;
    int compareResult;
    /* Look up name in UIObjectEntry table (+4, count +8, stride 0x48) and return the item id at +0x44, or 0. */
    goto check;
loop:
    compareResult = stricmp((const char *)(*(unsigned int *)((char *)objMgr + 4) + offset), name);
    switch (((unsigned int)__cntlzw(compareResult) >> 5)) {
    case 0:
        goto increment;
    default:
        goto found;
    }
increment:
    offset += 0x48;
    index++;
check:
    if (index < *(int *)((char *)objMgr + 8)) {
        goto loop;
    }
    index = -1;
found:
    if (index >= 0) {
        entryOffset = index * 0x48;
        entries = *(char **)((char *)objMgr + 4);
        return *(int *)(entries + entryOffset + 0x44);
    }
    return 0;
}

/* Look `name` up in UIObjects_impl's text table (array at +0x910, count at +0x914, 0x24-byte UITextEntry stride) and return the matching entry's UITextObject* (+0x20), or 0 if no entry matches. */ int getUITextObject(void *manager, const char *name) {
    int index = 0;
    int offset = 0;
    int compareResult;
    /* Look up name in the text-entry table (+0x910, count +0x914, stride 0x24) and return its +0x20 value, or 0. */
    goto check;
loop:
    compareResult = stricmp((const char *)(*(unsigned int *)((char *)manager + 0x910) + offset), name);
    switch (((unsigned int)__cntlzw(compareResult) >> 5)) {
    case 0:
        goto increment;
    default:
        goto found;
    }
increment:
    offset += 0x24;
    index++;
check:
    if (index < *(int *)((char *)manager + 0x914))
        goto loop;
    index = -1;
found:
    if (index >= 0) {
        int byteOffset = index;
        byteOffset *= 0x24;
        return *(int *)((char *)*(unsigned int *)((char *)manager + 0x910) + byteOffset + 0x20);
    }
    return 0;
}

#pragma pop
extern int stricmp(const char *, const char *);
extern int fontGlyphHeight(int, int, int);
extern double lbl_80563AD8;

/* The per-text object UIObjects_impl keeps (0x14 bytes, alloc name "gText";
 * created by addUITextEntry). */
typedef struct UITextObject {
    void *font;    /* +0x00 font block loaded by gText (loadFontTexture) */
    int value;     /* +0x04 -1 until a caller sets it */
    unsigned int flags; /* +0x08 draw flags, 9 when created */
    float scale;   /* +0x0C pixels per font unit */
    float field10; /* +0x10 0 when created */
} UITextObject;

/* One entry of the manager's text table (array at +0x910, count at +0x914,
 * 0x24 bytes each: a 0x20-byte name and the object drawn for it). */
typedef struct UITextEntry {
    char name[0x20];
    UITextObject *text;
} UITextEntry;

/* UIObjects_impl: set up the named text object.  Looks the name up in the
 * manager's text table (+0x910, count +0x914), copies the low seven bits of
 * `flags` into the object's draw flags, makes its scale `height` pixels over
 * the font's own height (gText keeps that as a byte in the font block) and
 * stores `value`; returns the object, or 0 when the name is unknown. */
void *setupUITextObject(void *manager, const char *name, int flags, int height, int value) {
    char *base = (char *)manager;
    int index = 0;
    int offset = 0;
    int compare;
    UITextObject *text;
    unsigned int old;
    unsigned int temp;
    unsigned int mask;
    goto check;
loop:
    compare = stricmp((*(UITextEntry **)(base + 0x910))->name + offset, name);
    switch ((unsigned int)__cntlzw((unsigned int)compare) >> 5) {
    case 0:
        goto increment;
    default:
        goto found;
    }
increment:
    offset += 0x24;
    index++;
check:
    if (index < *(int *)(base + 0x914))
        goto loop;
    index = -1;
found:
    if (index >= 0) {
        int divisor;
        text = *(UITextObject **)(*(char **)(base + 0x910) + index * 0x24 + 0x20);
        temp = (unsigned int)flags & 7;
        old = text->flags;
        mask = (unsigned int)flags & 0x78;
        temp = __rlwimi(temp, old, 0, 0, 28);
        text->flags = (temp & ~0x58U) | mask;
        divisor = fontGlyphHeight((int)text->font, temp, old);
        text->scale = (float)height / (float)divisor;
        text->value = value;
        return text;
    }
    return 0;
}

extern float getEffectiveMasterVolume(void);
/* Find a named sub-object entry on this object, apply its timed value, and update
 * playback/control flags based on whether the entry requests a restart. */
/* UIObjects: start the sound named name -- set its volume to the sound entry's scale times the effective master volume, then queue it to play on the next Sound3D update (looping when the entry's flag at +0x24 asks, otherwise giving the running voices back once first). */ /* Find the named entry in root's table at +0xD9C (count +0xDA0, stride 0x2C); apply its timed value to the referenced object and set its playback/control flags, requesting a restart when the entry's flag at +0x24 is set. */ void playNamedSound(void *mgr, const char *name) {
    int entryIndex = 0;
    int entryOffset = 0;
    void *sound;
    float volume;

    goto check;
loop:
    switch ((unsigned int)__cntlzw(stricmp((const char *)(*(unsigned int *)((char *)mgr + 0xD9C) + entryOffset), name)) >> 5) {
    case 0:
        entryOffset += 0x2C;
        entryIndex++;
        goto check;
    default:
        goto found;
    }
check:
    if (entryIndex < *(int *)((char *)mgr + 0xDA0))
        goto loop;
    entryIndex = -1;
found:
    if (entryIndex < 0)
        return;
    entryIndex = (int)(*(unsigned int *)((char *)mgr + 0xD9C) + entryIndex * 0x2C);
    if (*(void **)(entryIndex + 0x20) == 0)
        return;
    volume = *(float *)(entryIndex + 0x28) * getEffectiveMasterVolume();
    sound = *(void **)(entryIndex + 0x20);
    if (volume != *(float *)((char *)sound + 8)) {
        *(unsigned char *)((char *)sound + 0x4D) = 1;
        *(float *)((char *)sound + 8) = volume;
    }
    if (*(unsigned char *)(entryIndex + 0x24)) {
        sound = *(void **)(entryIndex + 0x20);
        *(unsigned char *)((char *)sound + 0x4A) = 0;
        *(unsigned char *)((char *)sound + 0x4B) = 1;
        *(unsigned char *)((char *)sound + 0x49) = 1;
        return;
    }
    sound = *(void **)(entryIndex + 0x20);
    if (*(unsigned char *)((char *)sound + 0x19)) {
        *(unsigned char *)((char *)sound + 0x4C) = 1;
        *(unsigned char *)((char *)sound + 0x4A) = 0;
    }
    sound = *(void **)(entryIndex + 0x20);
    *(unsigned char *)((char *)sound + 0x49) = 1;
    *(unsigned char *)((char *)sound + 0x4B) = 0;
    *(unsigned char *)((char *)sound + 0x4A) = 0;
}

/* UIObjects: find the named sound in the manager's sound table (+0xD9C, count +0xDA0,
 * stride 0x2C) and mark its sound object active (+0x4A=1, +0x4C=0). */
/* Find the named sound in the UIObjects manager's sound table (+0xD9C, stride 0x2C) and mark its sound object active (+0x4A=1, +0x4C=0). */ void activateNamedSound(void *mgr, const char *name) {
    int index = 0;
    int offset = 0;
    unsigned int entry;
    void *sound;
    goto check;
loop:
    switch ((unsigned int)__cntlzw(stricmp((const char *)(*(unsigned int *)((char *)mgr + 0xD9C) + offset), name)) >> 5) {
    case 0:
        offset += 0x2C;
        index++;
        goto check;
    default:
        goto found;
    }
check:
    if (index < *(int *)((char *)mgr + 0xDA0)) goto loop;
    index = -1;
found:
    if (index >= 0) {
        entry = *(unsigned int *)((char *)mgr + 0xD9C);
        entry += index * 0x2C;
        sound = *(void **)(entry + 0x20);
        if (sound != 0) {
            *(unsigned char *)((char *)sound + 0x4A) = 1;
            *(unsigned char *)((char *)sound + 0x4C) = 0;
        }
    }
}

#pragma scheduling invalid_target
/* UIObjects: set the volume/scale float (+0x28) of the named sound entry in the
 * manager's sound table (+0xD9C, count +0xDA0, stride 0x2C); playNamedSound
 * later uses that value times the effective master volume. */
void setNamedSoundVolume(void *mgr, const char *name, float value) {
    int index = 0;
    int offset = 0;
    int cmp;
    goto check;
loop:
    cmp = stricmp((const char *)(*(unsigned int *)((char *)mgr + 0xD9C) + offset), name);
    if (((unsigned int)__cntlzw(cmp) >> 5)) {
        if (lbl_80563AD0) goto found;
        else goto found;
    }
    offset += 0x2C;
    index++;
check:
    if (index < *(int *)((char *)mgr + 0xDA0)) goto loop;
    index = -1;
found:
    if (index >= 0) {
        struct Entry { char pad[0x28]; float value; };
        ((struct Entry *)(*(unsigned int *)((char *)mgr + 0xD9C)))[index].value = value;
    }
}
#pragma scheduling on

