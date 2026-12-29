// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void releaseResource(void);
void freeNewArrayBlock(int);
void fn_80128668(void *);
void *getResourceData(int, unsigned int, unsigned int *, unsigned int *, int, unsigned char *);
void *getLocalizedText(void *);
void Abend_Panic(char *, ...);
extern char lbl_803401F8[];
extern char lbl_80340220[];

// "LAYT" layout resource.  loadLayout loads one through the resource manager
// (getResourceData) and byte-swaps it; buildInlineLayout builds the same records
// in memory for the fallback dialog, and fn_802123B8 turns each entry into a
// message-window node.  The block is big-endian: a 0x68-byte header followed
// by 0x134-byte auto-item entries, the list ended by an entry whose first
// word is 0.  Header +0x64 points at the first entry (which sits right after
// the header in the file).  An entry holds its type (+0x00), a mode/id
// (+0x04), its rectangle (+0x08 x, +0x0c y, +0x14 width, +0x18 height,
// +0x1c scale), a name string (+0x20, 0x20 bytes) and a text string (+0x40,
// 0x40 bytes); +0x80..+0xb3 are the appearance words (colour at +0x9c).  A
// text starting with '|' is a reference to the string-table entry named by
// the rest of it, which loadLayout resolves in place.
#define LAYT_TAG 0x4C415954 // 'LAYT'
#define LAYT_VERSION 5
#define LAYT_ENTRY_SIZE 0x134

// Byte-reverse the big-endian 32-bit word at (p)[off], through the calling
// function's `t` temporary.
#define SWAP_BE32(p, off)          \
    t = (p)[off];                  \
    (p)[off] = (p)[(off) + 3];     \
    (p)[(off) + 3] = t;            \
    t = (p)[(off) + 1];            \
    (p)[(off) + 1] = (p)[(off) + 2]; \
    (p)[(off) + 2] = t;

#pragma scheduling invalid_target
/* Load the "LAYT" layout resource named `name` and get it ready to use.

   The resource manager hands back the block as it is stored on disc, which is
   big-endian, so the header's and every entry's 32-bit fields are byte-reversed
   here - but only when this call is the one that brought the block in
   (`firstLoad`), since one already in memory has been swapped once.  An entry's
   text may be a "|name" reference into the string table; those are resolved in
   place.  Returns the layout, whose +0x64 points at its first entry, or 0 when
   the resource is missing. */
void *loadLayout(const char *name) {
    unsigned int version;
    unsigned int size;
    unsigned char firstLoad;
    char *layout;
    char *currentEntry;
    char *stringSource;
    char character;
    int charsLeft;
    char *stringDst;
    char t;

    layout = getResourceData((int)name, LAYT_TAG, &version, &size, 0, &firstLoad);
    if (layout != 0) {
        if (version != LAYT_VERSION) {
            Abend_Panic(lbl_803401F8, name, version, LAYT_VERSION);
        }
        if (firstLoad != 0) {
            currentEntry = layout + 0x68;
            *(char **)(layout + 0x64) = currentEntry;
            SWAP_BE32(layout, 0x0); // layout id
            for (;;) {
                SWAP_BE32(currentEntry, 0x00); // type
                SWAP_BE32(currentEntry, 0x04); // mode / id
                SWAP_BE32(currentEntry, 0x08); // x
                SWAP_BE32(currentEntry, 0x0c); // y
                SWAP_BE32(currentEntry, 0x10);
                SWAP_BE32(currentEntry, 0x14); // width
                SWAP_BE32(currentEntry, 0x18); // height
                SWAP_BE32(currentEntry, 0x1c); // scale
                // The name at +0x20 and the text at +0x40 are byte strings and
                // are left alone; the appearance words follow at +0x80..+0xb3.
                SWAP_BE32(currentEntry, 0x80);
                SWAP_BE32(currentEntry, 0x84);
                SWAP_BE32(currentEntry, 0x88);
                SWAP_BE32(currentEntry, 0x8c);
                SWAP_BE32(currentEntry, 0x90);
                SWAP_BE32(currentEntry, 0x94);
                SWAP_BE32(currentEntry, 0x98);
                SWAP_BE32(currentEntry, 0x9c); // colour
                SWAP_BE32(currentEntry, 0xa0);
                SWAP_BE32(currentEntry, 0xa4);
                SWAP_BE32(currentEntry, 0xa8);
                SWAP_BE32(currentEntry, 0xac);
                SWAP_BE32(currentEntry, 0xb0);
                if (*(unsigned int *)currentEntry == 0) {
                    break; // a type of 0 ends the entry list
                }
                if (currentEntry[0x40] == '|') {
                    // "|name": replace the reference with the string it names.
                    stringSource = getLocalizedText(currentEntry + 0x41);
                    stringDst = currentEntry + 0x40;
                    charsLeft = 0x40;
                    goto copy_character;
                copy_more:
                    charsLeft--;
                    if (charsLeft > 0) {
                        goto copy_character;
                    }
                    stringDst[-1] = 0; // too long: cut the text short
                    goto copy_done;
                copy_character:
                    character = *stringSource++;
                    *stringDst++ = character;
                    if (character != 0) {
                        goto copy_more;
                    }
                copy_done:
                    ;
                }
                currentEntry += LAYT_ENTRY_SIZE;
            }
        }
    } else {
        Abend_Panic(lbl_80340220, name);
    }
    return layout;
}
#pragma scheduling on
/* Release one reference to a resource handle: forwards the handle unchanged to
   releaseResource, which drops the reference without a release callback. */
void releaseOneResourceRef(void) {
    releaseResource();
}

void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
int strcmp(const char *, const char *);
void *operatorNew(unsigned int, const char *);
void *operatorNewArray(unsigned int, const void *);
#pragma small_data on
extern const char lbl_8055B960;
extern const char lbl_8055B968;
extern const char lbl_8055B96C;
extern const char lbl_8055B974;
extern const char lbl_8055B978;
extern float lbl_805635D8;
extern float lbl_805635DC;
#pragma push
#pragma force_active on
static char sLayoutVersionErr[] = "Wrong layout version in %s: %x != %x";
static char sLayoutGetErr[] = "Can't get layout %s";
static char sLayoutWriteErr[] = "Can't write %s";
static char sLayoutCorruptErr[] = "Corrupt layout %s";
#pragma pop
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_propagation off
#pragma readonly_strings off
#pragma pool_strings off
/* Build a LAYT-format layout block in memory from an inline '$'-tagged
 * description: allocate the 0x68-byte header plus a 100-entry table, fill the
 * fixed background and title entries, then turn each 0x14-byte source record
 * (name + type) into UI items stacked downward from y=0x5A. The caller
 * (fn_802141A0) uses this in place of loadLayout when the layout name is
 * dollar-tagged. */
void *buildInlineLayout(const void *desc) {
    unsigned char *layout;
    int yPos;
    unsigned char *firstEntry;
    unsigned char *srcEntry;
    int lineStep;
    int addDefault;
    int entryIndex;
    int slot;
    unsigned char *newEntry;
    int srcType;

    layout = operatorNew(0x68, "autolyt");
    memset(layout, 0, 0x68);
    *(unsigned char **)(layout + 0x64) =
        operatorNewArray(0x13400, "autoitem");
    memset(*(void **)(layout + 0x64), 0, 0x13400);
    slot = 0;
    firstEntry = *(unsigned char **)(layout + 0x64) + slot * 0x134;
    *(int *)(firstEntry + 0x00) = 0x21;
    *(int *)(firstEntry + 0x04) = 6;
    *(int *)(firstEntry + 0x08) = slot;
    *(int *)(firstEntry + 0x0c) = slot;
    *(int *)(firstEntry + 0x14) = 0x280;
    *(int *)(firstEntry + 0x18) = 0x1e0;
    ++slot;
    strcpy((char *)(firstEntry + 0x40), "savebkg1.img");
    {
        int offset = slot * 0x134;
        unsigned char *entries = *(unsigned char **)(layout + 0x64);
        char *title = *(char **)desc;
        *(int *)(entries + offset) = 0x1c;
        firstEntry = entries + offset;
        entryIndex = 2;
        strcpy((char *)(firstEntry + 0x40), title);
    }
    *(int *)(firstEntry + 0x08) = 0x140;
    *(int *)(firstEntry + 0x0c) = 0x1e;
    *(int *)(firstEntry + 0x14) = 0x20;
    *(int *)(firstEntry + 0x18) = 0x20;
    *(int *)(firstEntry + 0x04) = 0xc;
    *(float *)(firstEntry + 0x1c) = 40.0f;
    strcpy((char *)(firstEntry + 0x20), "uifnt.gtx");
    *(int *)(firstEntry + 0x90) = -1;
    *(int *)(firstEntry + 0x9c) = 0xff000000;
    *(int *)(firstEntry + 0xb0) = 0x1a;
    *(int *)(firstEntry + 0x84) = 2;
    srcEntry = *(unsigned char **)((unsigned char *)desc + 4);
    yPos = 0x5a;
    for (; (srcType = *(int *)(srcEntry + 4)) != 0x7b; srcEntry += 0x14) {
        lineStep = 0x1e;
        addDefault = 1;
        if (srcType == 6) {
            continue;
        }
        if (srcType == 9) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 0x32;
            *(int *)(newEntry + 0x08) = 0x10e;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x8a;
            *(int *)(newEntry + 0x18) = 0xe;
            strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
        } else if (srcType == 3) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 0x1c;
            sprintf((char *)(newEntry + 0x40), "#%s", *(char **)srcEntry);
            *(int *)(newEntry + 0x08) = 0x12c;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x20;
            *(int *)(newEntry + 0x18) = 0x20;
            *(int *)(newEntry + 0x04) = 0xc;
            *(float *)(newEntry + 0x1c) = 20.0f;
            strcpy((char *)(newEntry + 0x20), "uifnt.gtx");
            *(int *)(newEntry + 0x90) = -1;
            *(int *)(newEntry + 0x9c) = 0xff000000;
            *(int *)(newEntry + 0xb0) = 0x1a;
            *(int *)(newEntry + 0x84) = 2;
        } else if (srcType == 0x10 || srcType == 7) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = (srcType == 0x10) ? 0x31 : 0xa;
            *(int *)(newEntry + 0x08) = 0x12c;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x72;
            *(int *)(newEntry + 0x18) = 0x23;
            strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
            strcpy((char *)(newEntry + 0x40), "Multi");
        } else if (srcType == 0) {
            addDefault = 0;
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 2;
            *(int *)(newEntry + 0x04) = 0x19;
            *(int *)(newEntry + 0x08) = 0xc8;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x72;
            *(int *)(newEntry + 0x18) = 0x23;
            strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
            strcpy((char *)(newEntry + 0x40), *(char **)srcEntry);
        } else if (srcType == 2) {
            if (srcEntry == *(unsigned char **)((unsigned char *)desc + 4)
                || *(int *)(srcEntry - 0x10) != 9
                || strcmp(*(char **)srcEntry, *(char **)(srcEntry - 0x14)) != 0) {
                newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
                entryIndex++;
                *(int *)(newEntry + 0x00) = 7;
                *(int *)(newEntry + 0x08) = 0xc8;
                *(int *)(newEntry + 0x0c) = yPos;
                *(int *)(newEntry + 0x14) = 0x72;
                *(int *)(newEntry + 0x18) = 0x23;
                strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
                strcpy((char *)(newEntry + 0x40), "%d");
            } else {
                continue;
            }
        } else if (srcType == 0xc) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 9;
            *(int *)(newEntry + 0x08) = 0xc8;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x72;
            *(int *)(newEntry + 0x18) = 0x23;
            strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
            strcpy((char *)(newEntry + 0x40), "text");
        } else if (srcType == 0xa) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 0x17;
            *(int *)(newEntry + 0x08) = 0xc8;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0xc8;
            *(int *)(newEntry + 0x18) = 0x50;
            strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
            lineStep = *(int *)(newEntry + 0x18) + 5;
        } else if (srcType == 5) {
            if (*(char **)srcEntry != 0) {
                newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
                entryIndex++;
                *(int *)(newEntry + 0x00) = 0x1a;
                *(int *)(newEntry + 0x08) = 0xc8;
                *(int *)(newEntry + 0x0c) = yPos;
                *(int *)(newEntry + 0x14) = 0xc8;
                *(int *)(newEntry + 0x18) = 0x32;
                strcpy((char *)(newEntry + 0x20), *(char **)srcEntry);
                lineStep = 0x32;
            }
        }
        if (addDefault && *(char **)srcEntry != 0) {
            newEntry = *(unsigned char **)(layout + 0x64) + entryIndex * 0x134;
            entryIndex++;
            *(int *)(newEntry + 0x00) = 0x1c;
            strcpy((char *)(newEntry + 0x40), *(char **)srcEntry);
            *(int *)(newEntry + 0x08) = 0x64;
            *(int *)(newEntry + 0x0c) = yPos;
            *(int *)(newEntry + 0x14) = 0x20;
            *(int *)(newEntry + 0x18) = 0x20;
            *(int *)(newEntry + 0x04) = 0xc;
            *(float *)(newEntry + 0x1c) = 20.0f;
            strcpy((char *)(newEntry + 0x20), "uifnt.gtx");
            *(int *)(newEntry + 0x90) = -1;
            *(int *)(newEntry + 0x9c) = 0xff000000;
            *(int *)(newEntry + 0xb0) = 0x1a;
            *(int *)(newEntry + 0x84) = 2;
        }
        yPos += lineStep;
    }
    return layout;
}

/* Destroy a loaded layout: free its entry array (+0x64) and then the layout object itself. */
void unloadLayout(void *layout) {
    freeNewArrayBlock(*(int *)((char *)layout + 0x64));
    fn_80128668(layout);
}

