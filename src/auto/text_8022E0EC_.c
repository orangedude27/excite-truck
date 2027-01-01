// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void releaseResource(void);
void freeNewArrayBlock(int);
void fn_80128668(void *);
void *getResourceData(int, unsigned int, unsigned int *, unsigned int *, int, unsigned char *);
void *getLocalizedText(void *);
void Abend_Panic(char *, ...);
extern char sLayoutVersionFmt[];
extern char sLayoutGetFmt[];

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
            Abend_Panic(sLayoutVersionFmt, name, version, LAYT_VERSION);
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
        Abend_Panic(sLayoutGetFmt, name);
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
/* One 0x14-byte record of an inline layout description: the label of a UI item
 * and the kind of item to build for it. The list is terminated by type 0x7B. */
typedef struct LayoutSourceRecord {
    char *name;  /* +0x00 item label (or '|' string-table reference) */
    int type;    /* +0x04 record type, see buildInlineLayout */
    int arg8;
    int argC;
    int arg10;
} LayoutSourceRecord;

/* An inline layout description: the screen's title and its first record. */
typedef struct LayoutDesc {
    const char *title;         /* +0x00 title drawn at the top of the screen */
    LayoutSourceRecord *head;  /* +0x04 first source record */
} LayoutDesc;

/* One 0x134-byte LAYT entry, the unit of a layout's item table (buildInlineLayout
 * writes these, loadLayout byte-swaps them on disc, fn_802123B8 turns each into a
 * widget). The list ends at an entry whose type is 0. */
typedef struct LaytEntry {
    int type;            /* +0x00 entry type: which widget to build */
    int mode;            /* +0x04 mode / id, handed to the widget constructor */
    int x;               /* +0x08 position, screen units */
    int y;               /* +0x0c */
    int unused10;        /* +0x10 */
    int width;           /* +0x14 */
    int height;          /* +0x18 */
    float scale;         /* +0x1c */
    char name[0x20];     /* +0x20 resource: "uifnt.gtx" for text, an image for art */
    char text[0x40];     /* +0x40 string to draw ('|name' is a string-table reference) */
    int arg80;           /* +0x80..+0xb0 per-type parameter words (see fn_802123B8) */
    int arg84;
    int arg88;
    int arg8C;
    int arg90;
    int arg94;
    int arg98;
    int arg9C;           /* +0x9c colour for text entries, a tracking id for labels */
    int argA0;
    int argA4;
    int argA8;
    int argAC;
    int argB0;
    unsigned char tail[0x134 - 0xb4]; /* +0xb4..+0x133 */
} LaytEntry;

/* The 0x68-byte LAYT layout block (what the widget code calls a LayoutNode:
 * text_802115AC reads msg/+0x04, hasCam/+0x25, camEntry/+0x28 and items/+0x64).
 * loadLayout keeps the id and camera fields; a '$'-tagged layout built by
 * buildInlineLayout is zeroed, so only the item table is ever filled in. */
typedef struct LayoutNode {
    int id;               /* +0x00 layout id, byte-swapped on load */
    char msg[0x20];       /* +0x04 message text */
    signed char hasTop;   /* +0x24 a top entry (the title) is set */
    signed char hasCam;   /* +0x25 the camera entry below is valid */
    signed char pad26[2];
    char camEntry[0x3C];  /* +0x28 camera setting applied before the items */
    LaytEntry *items;     /* +0x64 first entry of the item table */
} LayoutNode;

/**
 * Build the "autolyt"/"autoitem" LAYT layout for an inline '$'-tagged description,
 * used in place of loadLayout when the layout name is dollar tagged (isDollarTagged).
 *
 * Allocates the 0x68-byte header plus the 100-entry (0x13400-byte) item table, fills
 * the two fixed entries (the full-screen background image "savebkg1.img" and the
 * description's title), then turns each source record into UI items stacked downward
 * from y = 0x5A, most of them followed by a "uifnt.gtx" text helper that carries the
 * record's label, and advances y by the row's height. Both blocks are zeroed first, so
 * the header's msg (+0x04), hasCam (+0x25) and camEntry (+0x28) stay empty for a '$'
 * layout and the table's first untouched entry (type 0) terminates the list.
 *
 * Returns the layout block - what the widget factory sees as a LayoutNode - whose +0x64
 * points at its first entry; unloadLayout frees it.
 */
void *buildInlineLayout(const LayoutDesc *desc) {
    unsigned char *layout;
    int y;
    LaytEntry *entry;
    LayoutSourceRecord *src;
    int lineStep;
    int useDefaultFont;
    int entryCount;
    int slot;
    LaytEntry *item;
    int srcType;

    layout = operatorNew(0x68, "autolyt");
    memset(layout, 0, 0x68);
    *(unsigned char **)(layout + 0x64) =
        operatorNewArray(0x13400, "autoitem");
    memset(*(void **)(layout + 0x64), 0, 0x13400);
    /* Entry 0: the background image, one screen-sized quad at the origin. */
    slot = 0; /* first table slot */
    entry = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + slot;
    entry->type = 0x21;              /* image */
    entry->mode = 6;
    entry->x = slot;               /* slot is 0 here: the background sits at the origin */
    entry->y = slot;
    entry->width = 0x280;
    entry->height = 0x1e0;
    ++slot;
    strcpy(entry->text, "savebkg1.img"); /* the image name */
    /* Entry 1: the '$'-tagged description's title string, drawn with the UI
     * font at the top of the screen. */
    {
        int offset = slot * LAYT_ENTRY_SIZE;
        unsigned char *entries = *(unsigned char **)(layout + 0x64);
        const char *title = desc->title;
        *(int *)(entries + offset) = 0x1c; /* type: text */
        entry = (LaytEntry *)(entries + offset);
        entryCount = 2;
        strcpy(entry->text, title);
    }
    entry->x = 0x140;
    entry->y = 0x1e;
    entry->width = 0x20;
    entry->height = 0x20;
    entry->mode = 0xc;
    entry->scale = 40.0f;
    strcpy(entry->name, "uifnt.gtx"); /* the UI font texture */
    entry->arg90 = -1;
    entry->arg9C = 0xff000000;
    entry->argB0 = 0x1a;
    entry->arg84 = 2;
    /* One item per description record, walked top to bottom until the 0x7B
     * terminator; most rows also get the "uifnt.gtx" text helper below. */
    src = desc->head;
    y = 0x5a;
    for (; (srcType = src->type) != 0x7b; src++) {
        lineStep = 0x1e;
        useDefaultFont = 1;
        if (srcType == 6) {
            continue;
        }
        if (srcType == 9) {
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 0x32;
            item->x = 0x10e;
            item->y = y;
            item->width = 0x8a;
            item->height = 0xe;
            strcpy(item->name, src->name);
        } else if (srcType == 3) {
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 0x1c;
            sprintf(item->text, "#%s", src->name);
            item->x = 0x12c;
            item->y = y;
            item->width = 0x20;
            item->height = 0x20;
            item->mode = 0xc;
            item->scale = 20.0f;
            strcpy(item->name, "uifnt.gtx");
            item->arg90 = -1;
            item->arg9C = 0xff000000;
            item->argB0 = 0x1a;
            item->arg84 = 2;
        } else if (srcType == 0x10 || srcType == 7) {
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = (srcType == 0x10) ? 0x31 : 0xa;
            item->x = 0x12c;
            item->y = y;
            item->width = 0x72;
            item->height = 0x23;
            strcpy(item->name, src->name);
            strcpy(item->text, "Multi");
        } else if (srcType == 0) {
            /* Already a label: it draws its own text, so no font helper follows. */
            useDefaultFont = 0;
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 2;
            item->mode = 0x19;
            item->x = 0xc8;
            item->y = y;
            item->width = 0x72;
            item->height = 0x23;
            strcpy(item->name, src->name);
            strcpy(item->text, src->name);
        } else if (srcType == 2) {
            /* A number field following a text field of the same name is that
             * text's value, so only a number on its own gets an item. */
            if (src == desc->head
                || (src - 1)->type != 9
                || strcmp(src->name, (src - 1)->name) != 0) {
                item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
                entryCount++;
                item->type = 7;
                item->x = 0xc8;
                item->y = y;
                item->width = 0x72;
                item->height = 0x23;
                strcpy(item->name, src->name);
                strcpy(item->text, "%d"); /* the number placeholder */
            } else {
                continue;
            }
        } else if (srcType == 0xc) {
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 9;
            item->x = 0xc8;
            item->y = y;
            item->width = 0x72;
            item->height = 0x23;
            strcpy(item->name, src->name);
            strcpy(item->text, "text");
        } else if (srcType == 0xa) {
            /* A multi-line block: its height, plus a little air, is the step. */
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 0x17;
            item->x = 0xc8;
            item->y = y;
            item->width = 0xc8;
            item->height = 0x50;
            strcpy(item->name, src->name);
            lineStep = item->height + 5;
        } else if (srcType == 5) {
            /* Empty entries are skipped - and since nothing was added, the
             * default font helper is not added either. */
            if (src->name != 0) {
                item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
                entryCount++;
                item->type = 0x1a;
                item->x = 0xc8;
                item->y = y;
                item->width = 0xc8;
                item->height = 0x32;
                strcpy(item->name, src->name);
                lineStep = 0x32;
            }
        }
        /* The text helper that follows most items. */
        if (useDefaultFont && src->name != 0) {
            item = (LaytEntry *)(*(unsigned char **)(layout + 0x64)) + entryCount;
            entryCount++;
            item->type = 0x1c;
            strcpy(item->text, src->name);
            item->x = 0x64;
            item->y = y;
            item->width = 0x20;
            item->height = 0x20;
            item->mode = 0xc;
            item->scale = 20.0f;
            strcpy(item->name, "uifnt.gtx");
            item->arg90 = -1;
            item->arg9C = 0xff000000;
            item->argB0 = 0x1a;
            item->arg84 = 2;
        }
        y += lineStep;
    }
    return layout;
}

/* Destroy a loaded layout: free its entry array (+0x64) and then the layout object itself. */
void unloadLayout(void *layout) {
    freeNewArrayBlock(*(int *)((char *)layout + 0x64));
    fn_80128668(layout);
}

