#include <types.h>
#include <stdarg.h>
extern "C" void *operatorNew(u32, void *);
extern "C" void *getQuietValueFile(s32);
extern "C" void copyStringBounded(u8 *, const s8 *, s32);
extern "C" void initAdapterSubobject(void *, s32);
extern "C" void constructOverlayLayoutBase(void **);
extern "C" void fn_80146824(void *);
extern "C" void *collectNamedItems(void *, const char *, s32);
extern "C" void *collectNamedTextEntries(void *, const char *, s32);
extern "C" void *collectNamedTextSizeEntries(void *, const char *, s32);
extern "C" void *buildGartSetTable(void *, const char *, s32);
extern "C" u8 legacyTextCoords;

extern "C" void *operatorNew(u32, void *);
extern "C" void *getQuietValueFile(s32);
extern "C" void copyStringBounded(u8 *, const s8 *, s32);
extern "C" void initAdapterSubobject(void *, s32);
extern "C" void constructOverlayLayoutBase(void **);
extern "C" void fn_80146824(void *);
extern "C" void *collectNamedItems(void *, const char *, s32);
extern "C" void *collectNamedTextEntries(void *, const char *, s32);
extern "C" void *collectNamedTextSizeEntries(void *, const char *, s32);
extern "C" void *buildGartSetTable(void *, const char *, s32);
extern "C" void clearGartSetEntry(void *);
extern "C" void *__dt__24J3DUMtxAnmCacheTableBaseFv_8014641C(void *, s32);
extern "C" {
__declspec(section ".sdata") extern char dsaBufHeapName[];
}
extern "C" void *releaseObjectIfNoConfig(void *);
extern "C" void OVEditPushLayout(void *);

extern "C" f32 lbl_805615D0;
extern "C" s32 lerpColorChannel(u32, u32, f32);
extern "C" void interpolateDrawStyle(void *, s32, s32, f32);
extern "C" void drawArtPanel(void *, s32, s32);
extern "C" s32 lerpPackedColor(u32, u32, f32);

extern "C" void sAdapterVtable(void);
extern "C" {
__declspec(section ".data") extern void *sOverlayLayoutVtable;
}
extern "C" void *findElementByName(const char *, void *);
extern "C" char sOverlayLayoutName[];
extern "C" char sGartSetSectionName[];
extern "C" {
__declspec(section ".sdata") extern char sInfoSectionName[];
__declspec(section ".sdata") extern char sVersionPropName[];
__declspec(section ".sdata") extern char sArtSectionName[];
__declspec(section ".sdata") extern char sTextSectionName[];
__declspec(section ".sdata") extern char sGartSectionName[];
}
extern "C" f32 sScreenOriginX;
extern "C" f32 sScreenOriginY;
extern "C" f32 sLegacyTextScreenXOffset;
extern "C" f32 sTextJustifyRightLimit;
extern "C" f32 sTextJustifyLeftLimit;
extern "C" f32 sTextJustifySlide;
extern "C" s32 isWidescreenMode(void);
extern "C" s32 isLetterboxMode(void);
extern "C" int stricmp(const char *, const char *);
extern "C" void *lbl_8032D1D8;
extern "C" f32 gameXToScreenX(s32, f32);
extern "C" f32 gameYToScreenY(f32);
extern "C" void drawBigTextf(s32, s32, s32, f32, f32, f32);
extern "C" void drawUiFrameAlt(s32, f32, f32, f32, f32);
extern "C" f32 sZeroDepth;
extern "C" void drawScreenQuad(s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void releaseBoxCmdTable(void *);
  extern "C" void releaseItemList1(void *);
  extern "C" void releaseItemList0(void *);
  extern "C" void releaseArtSet();
  extern "C" void fn_80128668(void *);
  extern "C" void deleteThreads__6SystemFv(void *);

class ThreadObject80144F40 {
public:
    virtual void destroy(s32);
};

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" {
/* Overlay-editor layout queue: a fixed-capacity array of layout pointers. */
struct OverlayLayoutQueue {
    void **data;
    s32 count;
    s32 capacity;
};
extern OverlayLayoutQueue sOverlayLayoutQueue;
extern char sOveditStringBlob[];
__declspec(section ".sdata") extern char sEndMarker[6];
void Abend_Log(const char *);
extern char sOVEditLayoutsFullMsg[];
void drawScaledText(s32, s32, s32, f32, f32, f32);
extern char sPropResourceName[];
extern __declspec(section ".sdata") char sPropName[];
extern __declspec(section ".sdata") char sXPropName[];
extern __declspec(section ".sdata") char sYPropName[];
s32 ArtSetGet(void);
void File_writef(s32, const char *, ...);
}

/* Table of the collection items whose name matched, as built by
   collectNamedItems()/collectNamedTextEntries()/collectNamedTextSizeEntries()/buildGartSetTable(): the items live in a
   block that constructNewArray() lays out 0x10 bytes behind data (its header), so
   releasing a table frees data - 0x10 and then the table itself. */
struct NamedItemTable80145FEC {
    void *data;
    s32 count;
    s32 size;
    void *end; /* == data as built; what releases the item block */
};

extern "C" f32 sScreenMirrorY;
extern "C" f32 sDisplayAspectScale;
extern "C" s32 matchStringFlags(const char *text, void *table) {
    /* Return the bitwise OR of the flags of every entry in `table` (a
       StringFlagEntry array terminated by a null pattern) whose pattern string
       appears anywhere in text. */
    extern char *strstr(const char *, const char *);
    struct StringFlagEntry {
        const char *pattern;   /* substring to look for in the text */
        s32 flags;             /* bits contributed when it matches */
    };
    StringFlagEntry *entry = (StringFlagEntry *)table;
    s32 matchedFlags = 0;

    while (entry->pattern != 0) {
        if (strstr(text, entry->pattern) != 0) {
            matchedFlags |= entry->flags;
        }
        entry++;
    }
    return matchedFlags;
}

extern "C" u8 flagNameSeparator;
#pragma scheduling invalid_target
extern "C" s32 formatFlagNames(void *buffer, s32 capacity, s32 flags, const char *defs) {
    /* Append to buffer, up to capacity bytes, an underscore-separated list of the
     * names whose masks are fully set in flags, following defs' name/mask table. */
    struct FlagDef { const char *name; u32 mask; };
    FlagDef *def = (FlagDef *)defs;
    char *out = (char *)buffer;
    s32 zero = 0;
    const char *separator = (const char *)&flagNameSeparator;
    *out = zero;
    while (def->name != 0) {
        if ((def->mask & (u32)flags) == def->mask) {
            if ((s8)*out != 0) {
                const char *src;
                s32 remaining = capacity;
                char *cursor = out;
                while ((s8)*cursor != 0) {
                    --remaining;
                    ++cursor;
                }
                if (remaining > 0) {
                    src = separator;
                    while ((s8)(*cursor++ = *src++) != 0) {
                        if (--remaining <= 0) {
                            cursor[-1] = zero;
                            break;
                        }
                    }
                }
            }
            {
                const char *src = def->name;
                s32 remaining = capacity;
                char *cursor = out;
                while ((s8)*cursor != 0) {
                    --remaining;
                    ++cursor;
                }
                if (remaining > 0) {
                    while ((s8)(*cursor++ = *src++) != 0) {
                        if (--remaining <= 0) {
                            cursor[-1] = zero;
                            break;
                        }
                    }
                }
            }
        }
        ++def;
    }
    return (s32)out;
}
#pragma scheduling on
/* Interpolate two byte values by weight, bias by +/-0.5 to round to the nearest
   integer, then clamp that integer to [0,255] and return it as a byte.  Used to
   blend the channels of two packed colors (twin of lerpByteClamped). */
extern "C" s32 lerpColorChannel(u32 from, u32 to, f32 weight) {
#define sZero sZeroDepth  /* 0.0f */
#define sHalf lbl_805615D0  /* 0.5f */
    s32 masked;
    s32 rounded;
    f32 adjusted;
    f32 value = (f32)from + weight * ((f32)to - (f32)from);
    if (value < sZero) {
        adjusted = value - sHalf;
    } else {
        adjusted = sHalf + value;
    }
    rounded = (s32)adjusted;
    masked = rounded & ((-rounded & ~rounded) >> 31);
    return (u8)((masked < 0xFF) ? masked : 0xFF);
#undef sZero
#undef sHalf
}

extern "C" s32 countNamedItems(void *container, const char *name) {
    // Count items in a virtual container whose virtual name string matches `name` (case-insensitive).
    struct NamedItemCollection {
        virtual void *v0(s32);
        virtual void *get(s32);   /* slot 1: item at index, or 0 past the end */
    };
    struct NamedItem {
        virtual const char *name();
    };
    s32 count = 0;
    s32 index = 0;
    NamedItem *item;

loop:
    item = (NamedItem *)((NamedItemCollection *)container)->get(index);
    if (item == 0)
        goto done;
    if (stricmp(item->name(), name) == 0)
        count++;
    index++;
    goto loop;

done:
    return count;
}

#pragma push
#pragma processor 750
/* Convert a game-space X to screen space for text drawing: center it about the
 * 320-unit screen width, and in widescreen/letterbox modes classify an
 * auto-justified (mode 0) entry by position (beyond ±180 => right/left, else
 * center) and slide right/left-justified entries by ±106; finally add the
 * current screen origin X. */
extern "C" f32 gameXToScreenX(s32 justification, f32 x) {
    f32 adjustedX = x - 320.0f;
    s32 mode = justification;
    if ((isWidescreenMode() != 0) || (isLetterboxMode() != 0)) {
        if (mode == 0) {
            if (adjustedX < sTextJustifyLeftLimit) {
                mode = 2;
            } else if (adjustedX > sTextJustifyRightLimit) {
                mode = 1;
            } else {
                mode = 3;
            }
        }
        switch (mode & 0xFFFFFFDF) {
        case 2:
            adjustedX -= sTextJustifySlide;
            break;
        case 1:
            adjustedX += sTextJustifySlide;
            break;
        case 3:
            break;
        default:
            break;
        }
    }
    adjustedX += sScreenOriginX;
    return adjustedX;
}
#pragma pop

#pragma dont_inline on
/* Undo the widescreen horizontal squeeze: when artFlags bit 0x20 is set, divide `width` by the display aspect scale (sDisplayAspectScale: 1.0 fullscreen, 0.75 widescreen) so artwork keeps its aspect. */ extern "C" f32 aspectCorrectWidth(s32 artFlags, f32 width) {
    /* Undo the widescreen horizontal squeeze: when flags bit 0x20 is set,
       divide by the display aspect scale (sDisplayAspectScale: 1.0 fullscreen,
       0.75 widescreen) so artwork keeps its aspect. */
    if (artFlags & 0x20)
        width /= sDisplayAspectScale;
    return width;
}
#pragma dont_inline reset

#pragma dont_inline on
/* Convert a game-space Y to screen space: mirror about 240.0 (sScreenMirrorY), then add the Y translation offset (sScreenOriginY). */ extern "C" f32 gameYToScreenY(f32 inputY) {
    // Convert a game-space Y to screen space: mirror about 240.0 (sScreenMirrorY), then add the current Y translation offset (sScreenOriginY).
    f32 screenY = sScreenMirrorY - inputY;
    screenY = screenY + sScreenOriginY;
    return screenY;
}
#pragma dont_inline reset

/* Converts a layout X coordinate to screen space for legacy-version text entries by
   adding the 320-unit screen width sLegacyTextScreenXOffset; paired with legacyTextScreenY for Y. */
extern "C" f32 legacyTextScreenX(f32 x) {
    extern f32 sLegacyTextScreenXOffset;
    return sLegacyTextScreenXOffset + x;
}

/* Mirrors a legacy-version text entry's layout Y about the 240-unit screen height (sScreenMirrorY); the Y half of the legacyTextScreenX/Y coordinate pair. */ extern "C" f32 legacyTextScreenY(f32 y) {
    /* Mirrors a layout Y coordinate about the 240-unit screen height, paired with legacyTextScreenX (X + 320), for legacy-version text entries. */
    return sScreenMirrorY - y;
}

#pragma push
#pragma processor 750
#pragma dont_inline on
/* Reads a named property string and parses it as a float, dividing numerator by denominator when the text contains '/'. */ extern "C" float getPropertyFloat(void *propertySource, const char *propertyName) {
    /* Get a property string and parse it as a float, or as a numerator/denominator fraction if it contains '/'. */
    extern char *strchr(const char *, int);
    extern double atof(const char *);
    class V { public: virtual void a(); virtual void b(); virtual void c(); virtual const char *get(const char *); };
    double divisor;
    const char *valueText = ((V *)propertySource)->get(propertyName);
    if (strchr(valueText, '/') != 0) {
        divisor = atof(strchr(valueText, '/') + 1);
        return (float)(atof(valueText) / divisor);
    }
    return (float)atof(valueText);
}
#pragma dont_inline reset
#pragma pop
#pragma push
#pragma dont_inline on
/* Initialize a basic on-screen text entry from property keys: id from "name", x/y from "x"/"y" (converted by legacyTextScreenX/Y when legacyTextCoords is set), justification from "elem_just". */ extern "C" void initBasicTextEntry(void *outEntry, void *propertySource) {
    /* Initializes a basic on-screen text entry (id, x, y, justification) from property keys. */
    class Obj {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual s32 f3(const char *);
        virtual void f4();
        virtual void f5();
        virtual s32 f6(const char *, s32);
        virtual f32 f7(const char *);
    };
    extern char sElemJustPropName[];
    extern u8 legacyTextCoords;
    extern f32 legacyTextScreenX(f32);
    extern f32 legacyTextScreenY(f32);
    Obj *obj = (Obj *)propertySource;
    *(s32 *)outEntry = obj->f3(sPropName);
    *(f32 *)((u8 *)outEntry + 4) = obj->f7(sXPropName);
    *(f32 *)((u8 *)outEntry + 8) = obj->f7(sYPropName);
    if (legacyTextCoords) {
        *(f32 *)((u8 *)outEntry + 4) = legacyTextScreenX(*(f32 *)((u8 *)outEntry + 4));
        *(f32 *)((u8 *)outEntry + 8) = legacyTextScreenY(*(f32 *)((u8 *)outEntry + 8));
    }
    *(s32 *)((u8 *)outEntry + 0xC) = obj->f6(sElemJustPropName, 0);
}
#pragma dont_inline reset
#pragma pop

extern "C" f32 sLegacyTextScreenXOffset;
extern "C" s32 keyWid;
extern "C" s32 keyHit;
extern "C" s32 keyU0;
extern "C" s32 keyU1;
extern "C" s32 keyV0;
extern "C" s32 keyV1;
extern "C" __declspec(section ".sdata") char keyColor[];
extern "C" __declspec(section ".sdata") char keyJust[];
extern "C" __declspec(section ".sdata") char keyScale[];
extern "C" char sOveditStringBlob[];
/* One 0x28-byte "art" entry: collectNamedItems() gathers the level's "art" section
   items and fillArtEntry() fills each from the element's property keys. */
struct ArtEntry {
    s32 id;            /* +0x00 "name" */
    f32 x;             /* +0x04 "x" */
    f32 y;             /* +0x08 "y" */
    s32 justification; /* +0x0C "elem_just" */
    f32 width;         /* +0x10 "wid" */
    f32 height;        /* +0x14 "hit" */
    f32 u0;            /* +0x18 "u0": texture UV min u */
    f32 v0;            /* +0x1C "v0": texture UV min v */
    f32 u1;            /* +0x20 "u1": texture UV max u */
    f32 v1;            /* +0x24 "v1": texture UV max v */
};
/* Initializes a textured/text entry from property keys: base fields via initBasicTextEntry, width/height via virtual getter (slot 0x24), and UV bounds via getPropertyFloat. */
extern "C" void fillArtEntry(void *outEntry, void *propertySource) {
    /* Fills one 0x28-byte "art" entry from a level element's property set: the common
       id/x/y/justification via initBasicTextEntry, then the "wid"/"hit" pixel size
       through the vtable slot 0x24 float getter, and the u0/v0/u1/v1 texture UV
       bounds that getPropertyFloat parses (floats, or "num/den" fractions). */
    class PropertySet {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual f32 getFloat(const char *); /* vtable slot 0x24: float property */
    };
    ArtEntry *entry = (ArtEntry *)outEntry;
    PropertySet *props = (PropertySet *)propertySource;
    initBasicTextEntry(outEntry, propertySource);
    entry->width = props->getFloat((const char *)&keyWid);
    entry->height = props->getFloat((const char *)&keyHit);
    entry->u0 = getPropertyFloat(propertySource, (const char *)&keyU0);
    entry->u1 = getPropertyFloat(propertySource, (const char *)&keyU1);
    entry->v0 = getPropertyFloat(propertySource, (const char *)&keyV0);
    entry->v1 = getPropertyFloat(propertySource, (const char *)&keyV1);
}

#pragma push
#pragma dont_inline on
extern "C" s32 parseColorProp(void *propertySource, const char *propertyName) {
    /* Read a "#rrggbb" color property as a string and parse its hex digits; a
     * missing or non-hex property yields -1. */
    class PropertySource {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual const char *getString(const char *name); /* vtable slot 0x14 */
    };
    extern int colorHexFormat; /* "#%x" */
    extern int sscanf(const char *, const char *, ...);
    s32 value;
    const char *text = ((PropertySource *)propertySource)->getString(propertyName);
    if (sscanf(text, (const char *)&colorHexFormat, &value) != 1)
        value = -1;
    return value;
}
#pragma dont_inline reset
#pragma pop

// One line of on-screen text given an explicit pixel size instead of a scale:
// the 0x1C-byte entries collectNamedTextSizeEntries collects and initTextSizeEntry fills from the
// level's "name", "x", "y", "elem_just", "wid", "hit" and "color" keys.
struct TextSizeEntry80145538 {
    s32 id;            /* +0x00 "name" */
    f32 x;             /* +0x04 "x" */
    f32 y;             /* +0x08 "y" */
    s32 justification; /* +0x0C "elem_just": 0 auto, 1 right, 2 left, 3 centre; |0x20 = scale by aspect */
    f32 width;         /* +0x10 "wid" */
    f32 height;        /* +0x14 "hit" */
    s32 color;         /* +0x18 "color", "#rrggbb" parsed by parseColorProp */
};

/* Fills one on-screen text entry from a level's property set: the common
   id/x/y/justification fields by initBasicTextEntry, then the "wid"/"hit" pixel size
   and the "#rrggbb" "color" that parseColorProp parses as an integer. */
extern "C" void initTextSizeEntry(TextSizeEntry80145538 *entry, void *propertySource) {
    class PropertySet {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual f32 getFloat(const char *); /* vtable slot 0x24: float property */
    };
    PropertySet *props = (PropertySet *)propertySource;
    initBasicTextEntry(entry, propertySource);
    entry->width = props->getFloat((const char *)&keyWid);  /* "wid" */
    entry->height = props->getFloat((const char *)&keyHit); /* "hit" */
    entry->color = parseColorProp(propertySource, keyColor);     /* "color" */
}

#pragma use_lmw_stmw off
#pragma dont_inline on
/* Fills one 0x20-byte extended on-screen text entry from a level element's property set: base id/x/y/justification, then style flags from "just", a "scale" float, a "#rrggbb" color, and a comparison flag. */
extern "C" void fillExtendedTextEntry(void *outEntry, void *propertySource) {
    /* One 0x20-byte entry of the level's "text" table; dumpExtendedTextEntries writes them out. */
    struct TextEntry {
        s32 id;            /* +0x00 element id ("name") */
        f32 x;             /* +0x04 screen x */
        f32 y;             /* +0x08 screen y */
        s32 justification; /* +0x0C "elem_just" */
        f32 scale;         /* +0x10 "scale" property */
        s32 styleFlags;    /* +0x14 style flags matched in the "just" string */
        s32 color;         /* +0x18 "#rrggbb" color */
        s32 nameRef;       /* +0x1C localeUnXlator handle for the entry's name */
    };
    class PropertySet {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual const char *getString(const char *); /* vtable slot 0x14: string property */
        virtual s32 compareStrings(const char *, const char *); /* vtable slot 0x18 */
        virtual void f5();
        virtual void f6();
        virtual f32 getFloat(const char *); /* vtable slot 0x24: float property */
    };
    /* Fills one extended on-screen text entry from a level element's properties: base
       id/x/y/justification via initBasicTextEntry, style flags matched in the "just" string,
       the "scale" float, the "#rrggbb" "color", and a name reference from "default_text"
       vs the "XXX BADTEXT XXX" marker. */
    char *const strings = sOveditStringBlob; /* string blob; +0x10 is the style-flag name table */
    TextEntry *entry = (TextEntry *)outEntry;
    PropertySet *props = (PropertySet *)propertySource;
    initBasicTextEntry(outEntry, propertySource);
    entry->styleFlags = matchStringFlags(props->getString(keyJust), (void *)(strings + 0x10)); /* "just" */
    entry->scale = props->getFloat(keyScale); /* "scale" */
    entry->color = parseColorProp(propertySource, keyColor); /* "color" */
    entry->nameRef = props->compareStrings(strings + 0x5C, strings + 0x70); /* "default_text" vs "XXX BADTEXT XXX" */
}
#pragma dont_inline reset
#pragma scheduling on
#pragma use_lmw_stmw reset
/* Fill one 0xC-byte entry of a level's "gart_set" table (buildGartSetTable collects the
   items named "gart_set", dumpGartSetTable dumps each as "\t%s %s"): the entry's "name" and
   "resource_name" strings from the level element's properties, then the gArt resource
   ArtSetGet loads for that name - the name is still in r3 from the call above. */
extern "C" void fillGartSetEntry(void *outEntry, void *propertySource) {
    struct GArtSetEntry {
        const char *name;         /* +0x00 "name" */
        const char *resourceName; /* +0x04 "resource_name" */
        void *resource;           /* +0x08 gArt resource, refcounted by ArtSetGet */
    };
    class PropertySet {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual const char *getString(const char *); /* vtable slot 0x14: string property */
    };
    GArtSetEntry *entry = (GArtSetEntry *)outEntry;
    PropertySet *props = (PropertySet *)propertySource;
    entry->name = props->getString(sPropName);
    entry->resourceName = props->getString(sPropResourceName);
    entry->resource = (void *)ArtSetGet();
}

extern "C" s32 localeUnXlator(void *, s32);
extern "C" s32 formatFlagNames(void *, s32, s32, const char *);
#pragma scheduling invalid_target
/* Dumps the level's "text" table (the extended on-screen text entries collectNamedTextEntries
 * builds) to an output handle: two header lines, one formatted line per entry with its
 * position, justification, color, style-flag names, scale and id, then "end\r\n". */
extern "C" void dumpExtendedTextEntries(void *table, s32 output) {
    /* One 0x20-byte entry, filled by fillExtendedTextEntry from a level element's properties. */
    struct TextEntry {
        s32 id;            /* +0x00 element id */
        f32 x;             /* +0x04 screen x */
        f32 y;             /* +0x08 screen y */
        s32 justification; /* +0x0C */
        f32 scale;         /* +0x10 "scale" property */
        s32 styleFlags;    /* +0x14 style flags from "just" */
        s32 color;         /* +0x18 "#rrggbb" color */
        s32 nameRef;       /* +0x1C name the dump resolves below */
    };
    struct List {
        TextEntry *entries;
        s32 count;
    };
    char *base = sOveditStringBlob; /* format strings; +0x10 holds the style-flag name table */
    List *list = (List *)table;
    char flagBuffer[0x40];
    char nameBuffer[0x138];
    File_writef(output, base + 0x90);
    File_writef(output, base + 0xA0);
    s32 nameValue;
    TextEntry *entry;
    s32 offset;
    s32 i;
    i = 0;
    offset = 0;
    while (i < list->count) {
        entry = (TextEntry *)((u8 *)list->entries + offset);
        nameValue = localeUnXlator(nameBuffer, entry->nameRef);
        s32 flags = formatFlagNames(flagBuffer, 0x40, entry->styleFlags, base + 0x10);
        File_writef(output, base + 0xD4, entry->x, entry->y, entry->justification, entry->color, flags, entry->scale, entry->id, nameValue);
        offset += 0x20;
        i++;
    }
    File_writef(output, sEndMarker); /* "end\r\n" */
}
#pragma scheduling on
/* Dump the "tabular art" table: write the section header and column names, then each
 * 0x28-byte entry's x, y, wid, hit, u0, v0, u1, v1, elem_just and name using the
 * format strings in sOveditStringBlob, and finish with "end". */
extern "C" void dumpArtTable(void *table, s32 outputHandle) {
    struct ArtEntry {
        char *name;    /* +0x00 name string */
        f32 x;         /* +0x04 screen x */
        f32 y;         /* +0x08 screen y */
        s32 elemJust;  /* +0x0C element justification */
        f32 width;     /* +0x10 "wid" */
        f32 hit;       /* +0x14 "hit" */
        f32 u0;        /* +0x18 texture coord u0 */
        f32 v0;        /* +0x1C texture coord v0 */
        f32 u1;        /* +0x20 texture coord u1 */
        f32 v1;        /* +0x24 texture coord v1 */
    };
    struct List {
        ArtEntry *entries;
        s32 count;
    };
    char *base = sOveditStringBlob; /* format strings; "tabular art" block */
    List *list = (List *)table;
    s32 offset;
    s32 i;
    File_writef(outputHandle, base + 0x104);
    File_writef(outputHandle, base + 0x114);
    i = 0;
    offset = 0;
    while (i < list->count) {
        ArtEntry *entry = (ArtEntry *)((u8 *)list->entries + offset);
        File_writef(outputHandle, base + 0x140,
            entry->x, entry->y,
            entry->width, entry->hit,
            entry->u0, entry->v0,
            entry->u1, entry->v1,
            entry->elemJust, entry->name);
        offset += 0x28;
        i++;
    }
    File_writef(outputHandle, sEndMarker); /* "end\r\n" */
}
#pragma scheduling on
extern "C" void dumpTextSizeTable(void *table, s32 outputHandle) {
    /* Dump the level's "gart" table (TextSizeEntry entries collected by collectNamedTextSizeEntries)
     * to the output handle: two header lines, one formatted line per entry with x, y, width, height,
     * color, justification and id, then "end\r\n". */
    struct TextSizeEntry {
        s32 id;            /* +0x00 "name" */
        f32 x;             /* +0x04 screen x */
        f32 y;             /* +0x08 screen y */
        s32 justification; /* +0x0C "elem_just" */
        f32 width;         /* +0x10 "wid" pixel size */
        f32 height;        /* +0x14 "hit" pixel size */
        s32 color;         /* +0x18 "#rrggbb" color */
    };
    struct List {
        TextSizeEntry *entries;
        s32 count;
    };
    char *base = sOveditStringBlob; /* format strings; "gart" block */
    List *list = (List *)table;
    s32 offset;
    s32 index;

    File_writef(outputHandle, base + 0x170);
    File_writef(outputHandle, base + 0x180);
    index = 0;
    offset = 0;
    while (index < list->count) {
        TextSizeEntry *entry = (TextSizeEntry *)((u8 *)list->entries + offset);
        File_writef(outputHandle, base + 0x1A8,
            entry->x, entry->y,
            entry->width, entry->height,
            entry->color, entry->justification, entry->id);
        offset += 0x1C;
        index++;
    }
    File_writef(outputHandle, sEndMarker); /* "end\r\n" */
}
#pragma use_lmw_stmw off
/* Prints table/list debug info via formatted output (File_writef): header lines, each entry's (field+4, field+0) values, then "end". */
extern "C" void dumpGartSetTable(void *table, const char *outputHandle) {
    /* One 0xC-byte entry of the level's "gart_set" table, filled by fillGartSetEntry. */
    struct GArtSetEntry {
        const char *name;         /* +0x00 "name" */
        const char *resourceName; /* +0x04 "resource_name" */
        void *resource;           /* +0x08 gArt resource */
    };
    struct List {
        GArtSetEntry *entries;
        s32 count;
    };
    /* DumpGArtSetTable: write the two header lines, one "\t<name> <resource_name>" line
       per entry using the format strings in sOveditStringBlob, and finish with "end\r\n". */
    char *base = sOveditStringBlob; /* format strings; "gart set" block */
    List *list = (List *)table;
    s32 offset;
    s32 i;
    File_writef((s32)outputHandle, base + 0x1D0);
    File_writef((s32)outputHandle, base + 0x1E4);
    i = 0;
    offset = 0;
    while (i < list->count) {
        GArtSetEntry *entry = (GArtSetEntry *)((u8 *)list->entries + offset);
        File_writef((s32)outputHandle, base + 0x1FC,
            *(s32 *)((u8 *)entry + 4), *(s32 *)entry);
        offset += 0xC;
        i++;
    }
    File_writef((s32)outputHandle, sEndMarker); /* "end\r\n" */
}
#pragma dont_inline on
/* Interpolate: value at x on the line through (x0,y0) and (x1,y1). */ extern "C" f32 lerpOnLineAtX(f32 x0, f32 x1, f32 y0, f32 y1, f32 x) {
    /* Linearly interpolate: value at x on the line through (x0,y0) and (x1,y1). */
    f32 num = x - x0;
    return y0 + ((num / (x1 - x0)) * (y1 - y0));
}
#pragma dont_inline reset

extern "C" s32 getViewportHeight(void);
extern "C" s32 getViewportWidth(void);
extern "C" f32 lerpOnLineAtX(f32, f32, f32, f32, f32);
struct FloatPair80145A24 { f32 first; f32 second; };
extern "C" f32 sScreenWidth640; /* 640.0f, screen width */
extern "C" f32 lbl_805615F8; /* 0.75f */
extern "C" f32 sScreenHeight480; /* 480.0f, screen height */
extern "C" f64 sIntToFloatBias; /* int-to-float conversion bias */
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* pointerSampleToScreen: map a raw pointer-event sample (x at +4, y at +8) to
 * 640x480 screen coordinates.  x is interpolated over [0, viewport width] onto
 * [0, 640]; y is interpolated over a window of 0.75 * viewport width that starts
 * at half the viewport height minus 0.5 of that window, onto [0, 480]. */
extern "C" FloatPair80145A24 pointerSampleToScreen(void *sample) {
    struct FWrap { f32 v; } correction;
    f32 screenX = lerpOnLineAtX(sZeroDepth, (f32)(s32)getViewportWidth(),
                              sZeroDepth, sScreenWidth640,
                              (f32)*(s32 *)((u8 *)sample + 4));
    f32 span = lbl_805615F8 * (f32)(s32)getViewportWidth();
    correction.v = span * lbl_805615D0;
    s32 rawMid = (s32)getViewportHeight();
    s32 signBit = ((u32)rawMid >> 31);
    s32 mid = (s32)(signBit + rawMid) >> 1;
    f32 rangeStart = (f32)mid - correction.v;
    f32 screenY = lerpOnLineAtX(rangeStart,
                              rangeStart + lbl_805615F8 * (f32)(s32)getViewportWidth(),
                              sZeroDepth, sScreenHeight480,
                              (f32)*(s32 *)((u8 *)sample + 8));
    FloatPair80145A24 coords;
    coords.first = screenX;
    coords.second = screenY;
    return coords;
}
#pragma scheduling on
#pragma pop
#pragma dont_inline reset
#pragma processor reset

// One line of the game's on-screen text, as read from the level's text data
// (see initBasicTextEntry / fillExtendedTextEntry, which fill it from the "name", "x", "y",
// "elem_just", ... keys) and drawn by the initFieldRecord..drawArtEntry printers.
struct TextEntry80145C08 {
    s32 id;            /* +0x00 "name" */
    f32 x;             /* +0x04 "x" */
    f32 y;             /* +0x08 "y" */
    s32 justification; /* +0x0C "elem_just": 0 auto, 1 right, 2 left, 3 centre; |0x20 = scale by aspect */
    f32 scale;         /* +0x10 */
    s32 fontId;        /* +0x14 font the drawer picks */
    s32 color;         /* +0x18 colour, parsed from "#rrggbb" by parseColorProp */
};

// An artwork ("gart") entry of the same layout: the first fields are shared with
// TextEntry80145C08, but for art entries +0x10/+0x14 hold the picture size and
// +0x18 the colour index handed to drawPictureScaled.
struct ArtEntry80145CF4 {
    s32 id;            /* +0x00 "name" */
    f32 x;             /* +0x04 "x" */
    f32 y;             /* +0x08 "y" */
    s32 justification; /* +0x0C "elem_just"; |0x20 = scale width by aspect */
    f32 width;         /* +0x10 */
    f32 height;        /* +0x14 */
    s32 color;         /* +0x18 */
};

extern "C" f32 lbl_80561608;
extern "C" void drawDashHelperText(s32, s32, void *, u32, f32, f32, f32);
extern "C" f32 aspectCorrectWidth(s32, f32);
extern "C" void drawPictureScaled(s32, s32, s32, f32, f32, f32, f32, f32);
extern "C" s32 sPercentSStr;
/* Fill a HUD field record: +0x00 = 10.0f * slot (channel index), +0x04 = 0.0f, +0x08 and +0x0C = 10.0f. */ extern "C" void initFieldRecord(void *record, s32 slot)
{
  f32 *fields = (f32 *)record;
  f32 slotIndex = (f32)slot;
  f32 defaultValue = 10.0f;
  fields[1] = 0.0f;
  fields[3] = defaultValue;
  fields[2] = defaultValue;
  fields[0] = defaultValue * slotIndex;
}

#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Renders formatted text for a UI/text entry: computes screen-space Y via
 * gameYToScreenY and screen-space X via gameXToScreenX from the entry fields, then
 * passes stored color, font, format arg, alpha, screen X, and screen Y to
 * drawScaledText to format and draw the text. */
extern "C" void drawTextEntry(void * __restrict entry, u32 formatArg) {
    f32 screenY = gameYToScreenY(*(f32 *)((u8 *)entry + 8));
    f32 logicalX = *(f32 *)((u8 *)entry + 4);
    s32 justification = *(s32 *)((u8 *)entry + 0xC);
    f32 screenX = ((f32 (*)(s32, f32))gameXToScreenX)(justification, logicalX);
    f32 alpha = *(f32 *)((u8 *)entry + 0x10);
    s32 fontId = *(s32 *)((u8 *)entry + 0x14);
    s32 color = *(s32 *)((u8 *)entry + 0x18);
    ((void (*)(s32, s32, s32, ...))drawScaledText)(color, fontId, (s32)formatArg, alpha, screenX, screenY);
}
#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling on
extern "C" void drawBigTextEntry(void * __restrict entryData, const char *text) {
    /* Draw one formatted line of big text from a level text entry: convert its
     * game-space position to screen space (y flipped, x slid per justification)
     * and hand the colour, font, scale and position to drawBigTextf. */
    TextEntry80145C08 *entry = (TextEntry80145C08 *)entryData;
    f32 y = gameYToScreenY(entry->y);
    f32 x = entry->x;
    s32 justification = entry->justification;
    f32 screenX = ((f32 (*)(s32, f32))gameXToScreenX)(justification, x);
    f32 scale = entry->scale;
    s32 fontId = entry->fontId;
    s32 color = entry->color;
    ((void (*)(s32, s32, s32, ...))drawBigTextf)(color, fontId, (s32)text, scale, screenX, y);
}
#pragma scheduling on
#pragma pop
#pragma dont_inline reset

#pragma scheduling on
#pragma pop
#pragma dont_inline reset

#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Draw a formatted text entry: convert its game-space Y/X to screen space, then call drawDashHelperText with "%s" and the text pointer as the vararg. */ extern "C" void drawTextEntryRaw(void * __restrict entry, u32 text) {
    f32 screenY = gameYToScreenY(*(f32 *)((u8 *)entry + 8));
    f32 gameX = *(f32 *)((u8 *)entry + 4);
    s32 justification = *(s32 *)((u8 *)entry + 0xC);
    f32 screenX = ((f32 (*)(s32, f32))gameXToScreenX)(justification, gameX);
    f32 y = *(f32 *)((u8 *)entry + 0x10);
    s32 fontId = *(s32 *)((u8 *)entry + 0x14);
    s32 color = *(s32 *)((u8 *)entry + 0x18);
    ((void (*)(s32, s32, s32, ...))drawDashHelperText)(color, fontId, (s32)&sPercentSStr, text, y, screenX, screenY);
}
#pragma scheduling on
#pragma pop
#pragma dont_inline reset

#pragma processor 750
#pragma dont_inline on
#pragma scheduling invalid_target
/* Draw the artwork of one UI entry: aspect-correct its width
   (aspectCorrectWidth), flip its game-space y into screen space
   (gameYToScreenY) and resolve its x by justification (gameXToScreenX), then
   hand the art set, picture, colour and size to drawPictureScaled. */
extern "C" void drawArtEntry(void *__restrict arg0, void *artSet, u32 pictureIndex) {
    ArtEntry80145CF4 *entry = (ArtEntry80145CF4 *)arg0;
    f32 screenY;
    f32 scaledWidth;
    f32 width;
    f32 x;
    s32 justification;
    f32 screenX;
    width = entry->width;
    justification = entry->justification;
    scaledWidth = aspectCorrectWidth(justification, width);
    screenY = gameYToScreenY(entry->y);
    x = entry->x;
    justification = entry->justification;
    screenX = ((f32 (*)(s32, f32))gameXToScreenX)(justification, x);
    ((void (*)(s32, s32, f32, f32, f32, f32, f32, s32))drawPictureScaled)(
        (s32)artSet, pictureIndex, screenX, screenY, sZeroDepth,
        scaledWidth, entry->height, entry->color);
}
#pragma scheduling on
#pragma dont_inline reset
#pragma processor reset
/* Append a layout pointer to sOverlayLayoutQueue, or log sOVEditLayoutsFullMsg when the queue is full. */ extern "C" void OVEditPushLayout(void *layout) {
    /* OVEdit_PushLayout: append a layout pointer to sOVEditLayoutQueue
       (sOverlayLayoutQueue), or log sOVEditTooManyLayoutsMsg when full. */
    volatile OverlayLayoutQueue *queue = &sOverlayLayoutQueue;
    s32 count = queue->count;
    if (count + 1 <= queue->capacity) {
        register s32 slotIndex = queue->count;
        void **items = sOverlayLayoutQueue.data;
        queue->count = slotIndex + 1;
        items[slotIndex] = layout;
        return;
    }
    ((void (*)(const char *, ...))Abend_Log)(sOVEditLayoutsFullMsg);
}

/* Index of `obj` in the overlay layout queue, or -1 when it is not queued. */
static inline s32 findLayoutIndex(void *obj) {
    OverlayLayoutQueue *q = &sOverlayLayoutQueue;
    void **p = q->data;
    s32 n = *(volatile s32 *)&q->count;
    s32 i = 0;
    for (; i < n; i++) {
        if (*p == obj) return i;
        p++;
    }
    return -1;
}

extern "C" void OVEditRemoveLayout(void *layoutPtr) {
    /* OVEdit_RemoveLayout: remove a layout pointer from sOverlayLayoutQueue
       by swapping the last entry into its slot, then shrinking the queue. */
    s32 slotIndex = findLayoutIndex(layoutPtr);
    if ((slotIndex >= 0) && (slotIndex >= 0) && (slotIndex < sOverlayLayoutQueue.count)) {
        s32 lastIndex = sOverlayLayoutQueue.count - 1;
        if (slotIndex != lastIndex) {
            void **items = sOverlayLayoutQueue.data;
            items[slotIndex] = items[lastIndex];
        }
        sOverlayLayoutQueue.count = sOverlayLayoutQueue.count - 1;
    }
}

#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma small_data off
/* Create an OverlayLayout object for the ".val" file `valName`: copy the name, load the value file, collect its art/text/gart-set entries and push the layout onto the overlay queue. */ extern "C" void createSaveObject(s32 valName) {
    struct Config {
        virtual void *getObject(const char *);
        virtual void a1();
        virtual s32 has(const char *);
    };
    struct Properties {
        virtual void a0();
        virtual void a1();
        virtual void a2();
        virtual void a3();
        virtual void a4();
        virtual void a5();
        virtual s32 set(const char *, s32);
    };
    u8 *object;
    object = (u8 *)operatorNew(0x50, &sOverlayLayoutName);
    if (object != 0) {
        constructOverlayLayoutBase((void **)object);
        *(void **)object = &sOverlayLayoutVtable;
        initAdapterSubobject(object + 0x40, (s32)object);
        *(s32 *)(object + 0x2C) = 0;
        {
            u8 *dst = object + 5;
            const s8 *src = (const s8 *)valName;
            *(s32 *)(object + 0x30) = 0;
            *(s32 *)(object + 0x34) = 0;
            *(s32 *)(object + 0x3C) = 0;
            *(s32 *)(object + 0x48) = 0;
            *(s32 *)(object + 0x4C) = 0;
            object[4] = 0;
            ((void (*)(u8 *, const s8 *, s32, s32))copyStringBounded)(dst, src, 0x20, 0);
        }
        *(void **)(object + 0x28) = getQuietValueFile(valName);
        if (*(void **)(object + 0x28) != 0) {
            legacyTextCoords = 1;
            if (((Config *)*(void **)(object + 0x28))->has(sInfoSectionName) != 0) {
                void *properties = ((Config *)*(void **)(object + 0x28))->getObject(sInfoSectionName);
                legacyTextCoords = ((Properties *)properties)->set(sVersionPropName, 1) < 1;
            }
            *(s32 *)(object + 0x2C) = (s32)((void *(*)(void *, const char *))collectNamedItems)(*(void **)(object + 0x28), sArtSectionName);
            *(s32 *)(object + 0x30) = (s32)((void *(*)(void *, const char *))collectNamedTextEntries)(*(void **)(object + 0x28), sTextSectionName);
            *(s32 *)(object + 0x34) = (s32)((void *(*)(void *, const char *))collectNamedTextSizeEntries)(*(void **)(object + 0x28), sGartSectionName);
            *(s32 *)(object + 0x3C) = (s32)((void *(*)(void *, const char *))buildGartSetTable)(*(void **)(object + 0x28), sGartSetSectionName);
            fn_80146824(object);
        }
        OVEditPushLayout(object);
    }
    releaseObjectIfNoConfig(object);
}
#pragma small_data on
#pragma scheduling on
#pragma pop
#pragma dont_inline reset
extern "C" void *operatorNew(u32, void *);
extern "C" void *operatorNewArray(u32, void *);
extern "C" void *constructNewArray(void *, s32, s32, s32);
extern "C" s32 countNamedItems(void *, const char *);
extern "C" void fillArtEntry(void *, void *);
extern "C" void namedItemNoDestructor(void);
extern "C" char overlayDsaHeapName[];
extern "C" char dsaBufHeapName[];
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Collects every item in a virtual collection whose name matches wantedName
 * (case-insensitive) and copies each match (0x28-byte entries) into a freshly
 * allocated result array, returning the result object. */
extern "C" void *collectNamedItems(void *collection, const char *wantedName, s32 unused) {
    extern void namedItemNoDestructor(void);
    struct Result { void *data; s32 count; s32 capacity; void *end; };
    class Collection { public: virtual void a(); virtual void *get(s32); };
    class Item { public: virtual const char *name(); };
    Result *result;
    s32 matchCount = countNamedItems(collection, wantedName);
    result = (Result *)operatorNew(0x10, overlayDsaHeapName);
    if (result != 0) {
        s32 blockSize = matchCount * 0x28 + 0x10;
        s32 entryBuffer = (s32)operatorNewArray(blockSize, &dsaBufHeapName);
        result->data = ((void *(*)(s32, void *, s32, s32, s32))constructNewArray)(entryBuffer, (void *)namedItemNoDestructor, 0, 0x28, matchCount);
        result->capacity = matchCount;
        result->count = 0;
        result->end = result->data;
    }
    s32 i = 0;
    while (1) {
        void *item = ((Collection *)collection)->get(i);
        if (item == 0) break;
        const char *itemName = ((Item *)item)->name();
        if (stricmp(itemName, wantedName) == 0) {
            s32 count = result->count;
            void *data = result->data;
            s32 offset = count * 0x28;
            result->count = count + 1;
            fillArtEntry((char *)data + offset, item);
        }
        i++;
    }
    return result;
}
#pragma dont_inline reset
#pragma pop
/* Empty per-element destructor callback passed to the array allocator constructNewArray
 * by collectNamedItems for its 0x28-byte result entries; they need no cleanup, so this
 * does nothing (a bare 'blr'). */
/* Empty per-element destructor passed to constructNewArray by collectNamedItems; named items need no cleanup. */ extern "C" void namedItemNoDestructor(void) {
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Collects every item in a virtual collection whose name matches wantedName
 * (case-insensitive) and copies each match into a freshly allocated table of
 * 0x20-byte extended text entries, returning the result object. */
extern "C" void *collectNamedTextEntries(void *collection, const char *wantedName, s32 unused) {
    extern void noopTextEntryDtor(void);
    struct Result { void *data; s32 count; s32 capacity; void *end; };
    class Collection { public: virtual void a(); virtual void *get(s32); };
    class Item { public: virtual const char *name(); };
    Result *result;
    s32 matchCount = countNamedItems(collection, wantedName);
    result = (Result *)operatorNew(0x10, overlayDsaHeapName);
    if (result != 0) {
        s32 blockSize = (matchCount << 5) + 0x10;
        s32 entryBuffer = (s32)operatorNewArray(blockSize, &dsaBufHeapName);
        result->data = ((void *(*)(s32, void *, s32, s32, s32))constructNewArray)(entryBuffer, (void *)noopTextEntryDtor, 0, 0x20, matchCount);
        result->capacity = matchCount;
        result->count = 0;
        result->end = result->data;
    }
    s32 i = 0;
    while (1) {
        void *item = ((Collection *)collection)->get(i);
        if (item == 0) break;
        const char *itemName = ((Item *)item)->name();
        if (stricmp(itemName, wantedName) == 0) {
            s32 count = result->count;
            void *data = result->data;
            s32 offset = count * 0x20;
            result->count = count + 1;
            fillExtendedTextEntry((char *)data + offset, item);
        }
        i++;
    }
    return result;
}
#pragma dont_inline reset
#pragma pop

/* Empty destructor callback passed to the array allocator constructNewArray by collectNamedTextEntries for its 0x20-byte result-table entries; the elements need no cleanup, so this does nothing (compiles to a bare 'blr'). */
/* Empty per-element destructor passed to constructNewArray by collectNamedItems; named items need no cleanup. */ extern "C" void noopTextEntryDtor(void) {

}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Collects every item in a virtual collection whose name matches wantedName
 * (case-insensitive) and copies each match into a freshly allocated table of
 * 0x1C-byte text entries with explicit pixel sizes, returning the result object. */
extern "C" void *collectNamedTextSizeEntries(void *collection, const char *wantedName, s32 unused) {
    extern void constructTextSizeEntry(void);
    struct Result { void *data; s32 count; s32 capacity; void *end; };
    class Collection { public: virtual void a(); virtual void *get(s32); };
    class Item { public: virtual const char *name(); };
    Result *result;
    s32 matchCount = countNamedItems(collection, wantedName);
    result = (Result *)operatorNew(0x10, overlayDsaHeapName);
    if (result != 0) {
        s32 blockSize = matchCount * 0x1C + 0x10;
        s32 entryBuffer = (s32)operatorNewArray(blockSize, &dsaBufHeapName);
        result->data = ((void *(*)(s32, void *, s32, s32, s32))constructNewArray)(entryBuffer, (void *)constructTextSizeEntry, 0, 0x1C, matchCount);
        result->capacity = matchCount;
        result->count = 0;
        result->end = result->data;
    }
    s32 i = 0;
    while (1) {
        void *item = ((Collection *)collection)->get(i);
        if (item == 0) break;
        const char *itemName = ((Item *)item)->name();
        if (stricmp(itemName, wantedName) == 0) {
            s32 count = result->count;
            void *data = result->data;
            s32 offset = count * 0x1C;
            result->count = count + 1;
            initTextSizeEntry((TextSizeEntry80145538 *)((char *)data + offset), item);
        }
        i++;
    }
    return result;
}
#pragma dont_inline reset
#pragma pop

/* Per-element constructor for the 0x1C-byte on-screen text entries
 * (TextSizeEntry80145538) whose array collectNamedTextSizeEntries() builds: it is handed to the
 * runtime's array constructor constructNewArray(), which calls it as ctor(entry, 1)
 * for every element.  Empty because the entry is plain data -- initTextSizeEntry()
 * fills each one in from the level's properties afterwards. */
/* Empty per-element destructor passed to constructNewArray by collectNamedItems; named items need no cleanup. */ extern "C" void constructTextSizeEntry(void) {
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void *buildGartSetTable(void *collection, const char *wantedName, s32 unused) {
    /* Builds the level's "gart_set" table: counts the collection items whose name
       matches wantedName (case-insensitively), allocates a 0x10-byte header plus a
       block of 0xC-byte entries (cleared by clearGartSetEntry, destroyed through the
       art-set destructor), then fills one entry per matching item with
       fillGartSetEntry. Returns the header. */
    struct Result {
        void *data;
        s32 count;
        s32 size;
        void *end;
    };
    class Collection {
    public:
        virtual void a();
        virtual void *get(s32);
    };
    class Item {
    public:
        virtual const char *name();
    };

    Result *table;
    s32 matchCount = countNamedItems(collection, wantedName);
    table = (Result *)operatorNew(0x10, overlayDsaHeapName);
    if (table != 0) {
        void *entryBlock = operatorNewArray(matchCount * 0xC + 0x10, dsaBufHeapName);
        table->data = ((void *(*)(void *, void *, void *, s32, s32))constructNewArray)(
            entryBlock, (void *)clearGartSetEntry,
            (void *)__dt__24J3DUMtxAnmCacheTableBaseFv_8014641C, 0xC, matchCount);
        table->size = matchCount;
        table->count = 0;
        table->end = table->data;
    }

    s32 index = 0;
    while (1) {
        void *item = ((Collection *)collection)->get(index);
        if (item == 0)
            break;
        const char *name = ((Item *)item)->name();
        if (stricmp(name, wantedName) == 0) {
            s32 count = table->count;
            void *data = table->data;
            s32 offset = count * 0xC;
            table->count = count + 1;
            fillGartSetEntry((char *)data + offset, item);
        }
        index++;
    }
    return table;
}
#pragma dont_inline reset
#pragma pop

extern "C" void *__dt__24J3DUMtxAnmCacheTableBaseFv_8014641C(void *cacheTable, s32 shouldDelete) {
    /* Destroy J3DUMtxAnmCacheTableBase: release its cached matrix-animation data at +8 and optionally delete the object. */
    if (cacheTable != NULL) {
        void *mtxAnmCache = *(void **)((u8 *)cacheTable + 8);
        if (mtxAnmCache != NULL) {
            ((void (*)(void *))releaseArtSet)(mtxAnmCache);
        }
        if (shouldDelete > 0) {
            fn_80128668(cacheTable);
        }
    }
    return cacheTable;
}

extern "C" void clearGartSetEntry(void *);
/* Zero one 0xC-byte "gart_set" table entry (name, resource_name, resource) before it is filled. */ extern "C" void clearGartSetEntry(void *entry) {
    /* Zero one 0xC-byte "gart_set" table entry (name, resource_name, resource) before it is filled. */
    struct GArtSetEntry {
        void *name;
        void *resourceName;
        void *resource;
    };
    GArtSetEntry *e = (GArtSetEntry *)entry;
    e->name = 0;
    e->resourceName = 0;
    e->resource = 0;
}

extern "C" void fn_80128668(void *);
extern "C" void freeNewArrayBlock(s32);
extern "C" void releaseValueFile(void * = 0);
extern "C" void OVEditRemoveLayout(void *);
extern "C" void releaseOwnedBuffer(void *);
extern "C" void destroyOverlayCacheEntry(void *);
extern "C" void releaseNamedItemTable(void *);
extern "C" void releaseOverlayLayoutNamedItemTable(void *);
extern "C" void releaseGartItemTable(void *);
extern "C" void destroyOverlayCacheTable(void *);
extern "C" void freeArrayWithCallback(s32, void *);

/* Returns obj unless its +0x28 config pointer is zero, in which case it calls the destructor-like virtual v0(1) and returns NULL. */ extern "C" void *releaseObjectIfNoConfig(void *obj) {
    /* Returns obj if valid (flag at +0x28 nonzero); if the flag is zero,
       calls virtual destructor-like v0(1) and returns NULL. */
    struct Obj {
        virtual void *v0(s32);
    };
    if (obj != NULL) {
        if (((s32 *)obj)[10] == 0) {
            if (obj) {
                ((Obj *)obj)->v0(1);
            }
            return NULL;
        }
    }
    return obj;
}

#pragma dont_inline on
/* OverlayLayout deleting destructor: restore the vtable, unregister from the OVEdit layout queue, release the value file (+0x28) and the owned tables/buffers (+0x2C..+0x4C), then free the object itself when shouldDelete is set. */ extern "C" void *destroyOverlayLayout(void *obj, s32 shouldDelete) {
    /* Destructor-like cleanup for object with vtable sOverlayLayoutVtable: unregister, release member at 0x28, destroy subobjects, optionally delete self. */
    if (obj != NULL) {
        void *valueFile;
        *(void **)obj = &sOverlayLayoutVtable;
        OVEditRemoveLayout(obj);
        valueFile = *(void **)((u8 *)obj + 0x28);
        if (valueFile != NULL) {
            releaseValueFile(valueFile);
            *(void **)((u8 *)obj + 0x28) = NULL;
        }
        releaseOwnedBuffer((u8 *)obj + 0x4C);
        destroyOverlayCacheEntry((u8 *)obj + 0x48);
        releaseNamedItemTable((u8 *)obj + 0x2C);
        releaseOverlayLayoutNamedItemTable((u8 *)obj + 0x30);
        releaseGartItemTable((u8 *)obj + 0x34);
        destroyOverlayCacheTable((u8 *)obj + 0x3C);
        if (shouldDelete > 0) {
            fn_80128668(obj);
        }
    }
    return obj;
}

/* Free the owned buffer at offset 0 of the object and clear the pointer. */ extern "C" void releaseOwnedBuffer(void *object) {
    /* Free the owned buffer at offset 0 and clear the pointer. */
    void *buffer = *(void **)object;

    if (buffer != NULL) {
        fn_80128668(buffer);
        *(void **)object = NULL;
    }
}
/* Free the OverlayLayout cache entry in *entrySlot: release its owned block (+0xC), clear fields 0..2, delete the C++ object, NULL the slot. */ extern "C" void destroyOverlayCacheEntry(void *entrySlot) {
    /* Free and clear the heap object stored in *slot (frees its field at +0xC, resets fields, frees it). */
    void *obj = *(void **)entrySlot;
    if (obj != NULL) {
        if (obj != NULL) {
            freeNewArrayBlock(((s32 *)obj)[3]);
            if (obj != NULL) {
                ((s32 *)obj)[0] = 0;
                ((s32 *)obj)[1] = 0;
                ((s32 *)obj)[2] = 0;
            }
            fn_80128668(obj);
        }
        *(void **)entrySlot = NULL;
    }
}

/* Releases the name-matched item table an object holds in the slot it passes
   (its member at +0x2C): frees the item block the table's data points into
   (the block starts 0x10 bytes behind it), clears the table's header, frees
   the table itself and leaves the slot empty. */
/* Release the name-matched item table an object holds in the slot passed in (its member at +0x2C): free the item block behind table->data, clear the table, free it, and leave the slot empty. */ extern "C" void releaseNamedItemTable(void *tableSlot) {
    NamedItemTable80145FEC *table = *(NamedItemTable80145FEC **)tableSlot;
    if (table != NULL) {
        if (table != NULL) {
            s32 itemBlock = (s32)table->end;
            if (itemBlock != 0) {
                freeNewArrayBlock(itemBlock - 0x10);
            }
            if (table != NULL) {
                table->data = NULL;
                table->count = 0;
                table->size = 0;
            }
            fn_80128668(table);
        }
        *(void **)tableSlot = NULL;
    }
}

/* Releases the "text" item table an OverlayLayout object holds in the slot it is
   given (its member at +0x30): frees the block of 0x20-byte entries the table's
   data points into (the block starts 0x10 bytes behind it), clears the table's
   header, frees the table itself and leaves the slot empty. */
/* Release the name-matched item table an object holds in the slot passed in (its member at +0x2C): free the item block behind table->data, clear the table, free it, and leave the slot empty. */ extern "C" void releaseOverlayLayoutNamedItemTable(void *tableSlot) {
    NamedItemTable80145FEC *table = *(NamedItemTable80145FEC **)tableSlot;
    if (table != NULL) {
        if (table != NULL) {
            s32 itemBlock = (s32)table->end;
            if (itemBlock != 0) {
                freeNewArrayBlock(itemBlock - 0x10);
            }
            if (table != NULL) {
                table->data = NULL;
                table->count = 0;
                table->size = 0;
            }
            fn_80128668(table);
        }
        *(void **)tableSlot = NULL;
    }
}

/* Releases the name-matched item table an object holds in the slot it passes
   (its member at +0x34): frees the item block the table's data points into
   (the block starts 0x10 bytes behind it), clears the table's header, frees
   the table itself and leaves the slot empty. */
/* Release the "gart" text-size item table an OverlayLayout object holds at +0x34: free the entry block 0x10 bytes behind table->data, clear the table header, free the table, and empty the slot. */ extern "C" void releaseGartItemTable(void *tableSlot) {
    NamedItemTable80145FEC *table = *(NamedItemTable80145FEC **)tableSlot;
    if (table != NULL) {
        if (table != NULL) {
            s32 itemBlock = (s32)table->end;
            if (itemBlock != 0) {
                freeNewArrayBlock(itemBlock - 0x10);
            }
            if (table != NULL) {
                table->data = NULL;
                table->count = 0;
                table->size = 0;
            }
            fn_80128668(table);
        }
        *(void **)tableSlot = NULL;
    }
}

/* Releases an array-holding object stored in *slot: destroys its array at +0xC
   with __dt__24J3DUMtxAnmCacheTableBaseFv_8014641C via freeArrayWithCallback, clears the
   object's fields, frees the object, and leaves the slot empty. */
/* Release the cache-table holder in *slot: free its +0xC array via the J3DUMtxAnmCacheTableBase destructor callback, clear the holder's fields, free it, and empty the slot. */ extern "C" void destroyOverlayCacheTable(void *slot) {
    void *object = *(void **)slot;
    if (object != 0) {
        if (object != 0) {
            freeArrayWithCallback(((s32 *)object)[3], (void *)__dt__24J3DUMtxAnmCacheTableBaseFv_8014641C);
            if (object != 0) {
                ((s32 *)object)[0] = 0;
                ((s32 *)object)[1] = 0;
                ((s32 *)object)[2] = 0;
            }
            fn_80128668(object);
        }
        *(void **)slot = 0;
    }
}

extern "C" char sEditOprectsName[];
extern "C" char sEditingContextName[];
extern "C" char sFieldMove[];
extern "C" char sFieldResize[];
extern "C" char sFieldScale[];
extern "C" char sFieldColorB[];
extern "C" char sFieldColorA[];
extern "C" f32 lbl_8056160C;
extern "C" f32 lbl_80561610;
extern "C" char sEditOprectsName[];
extern "C" char sEditingContextName[];
extern "C" __declspec(section ".sdata") char dsaBufHeapName[];
extern "C" __declspec(section ".sdata") char sFieldMove[];
extern "C" __declspec(section ".sdata") char sFieldResize[];
extern "C" __declspec(section ".sdata") char sFieldScale[];
extern "C" __declspec(section ".sdata") char sFieldColorB[];
extern "C" __declspec(section ".sdata") char sFieldColorA[];
extern "C" __declspec(section ".sdata") f32 lbl_8056160C;
extern "C" __declspec(section ".sdata") f32 lbl_80561610;
extern "C" __declspec(section ".sdata") f32 sZeroDepth;
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void fn_80146824(void *arg0) {
    struct Block { s32 base; s32 count; };
    struct Record { f32 f0, f4, f8, fC; s32 value; char *label; };
    struct Data { Record *records; s32 count; volatile s32 capacity; Record *recordsAgain; };
    struct Proxy { s32 a, b; u8 pad8[4]; Data *data; };
    struct Owner {
        u8 pad[0x2C];
        Block *block2C;
        Block *block30;
        Block *block34;
        u8 pad38[0x10];
        Data *data;
        Proxy *proxy;
    };
    typedef void *(*AllocFn)(s32, const char *, s32, s32, s32, s32);
    Owner *owner = (Owner *)arg0;
    register Block *b2C = owner->block2C;
    register Block *b30 = owner->block30;
    register Block *b34 = owner->block34;
    register s32 n2C = b2C->count;
    register s32 n30 = b30->count;
    register s32 n34 = b34->count;
    register s32 size2C = n2C * 2;
    register unsigned size30 = n30 * 4 - n30;
    register s32 size34 = n34 * 4 - n34;
    Data *data = (Data *)((AllocFn)operatorNew)(0x10, sEditOprectsName,
        n34, n30 * 4, n30, n2C);
    if (data != 0) {
        s32 total = size34 + size2C + size30 + 1;
        data->records = (Record *)operatorNewArray(total * 0x18, dsaBufHeapName);
        data->capacity = total;
        data->count = 0;
        data->recordsAgain = data->records;
    }
    owner->data = data;
    Proxy *proxy = (Proxy *)operatorNew(0x18, sEditingContextName);
    if (proxy != 0) {
        Data *parent = owner->data;
        proxy->b = 0;
        proxy->a = 0;
        proxy->data = parent;
    }
    owner->proxy = proxy;
    s32 i;
    Record *r1;
    for (i = 0; i < owner->block2C->count; i++) {
        r1 = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r1, 0);
        r1->value = owner->block2C->base + i * 0x28;
        r1->label = sFieldMove;
        r1 = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r1, 1);
        r1->value = owner->block2C->base + i * 0x28;
        r1->label = sFieldResize;
    }
    for (s32 i = 0; i < owner->block30->count; i++) {
        Record *r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 0);
        r->value = owner->block30->base + i * 0x20;
        r->label = sFieldMove;
        r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 1);
        r->value = owner->block30->base + i * 0x20;
        r->label = sFieldScale;
        r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 2);
        r->value = owner->block30->base + i * 0x20;
        r->label = sFieldColorB;
    }
    for (s32 i = 0; i < owner->block34->count; i++) {
        Record *r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 0);
        r->value = owner->block34->base + i * 0x1C;
        r->label = sFieldMove;
        r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 1);
        r->value = owner->block34->base + i * 0x1C;
        r->label = sFieldResize;
        r = (Record *)((Data *)owner->proxy->data)->records +
            ((Data *)owner->proxy->data)->count++;
        initFieldRecord(r, 2);
        r->value = owner->block34->base + i * 0x1C;
        r->label = sFieldColorA;
    }
    register f32 third;
    register f32 second;
    register f32 first;
    char *label = (char *)arg0 + 0x40;
    s32 zero = 0;
    first = 0.0f;
    Record *records;
    Data *queue = owner->proxy->data;
    records = queue->records;
    second = 40.0f;
    s32 count = queue->count;
    s32 byteOffset = count * 0x18;
    third = 15.0f;
    queue->count = count + 1;
    Record *last = (Record *)((u8 *)records + byteOffset);
    last->label = label;
    last->value = zero;
    last->f0 = first;
    last->f4 = first;
    last->f8 = second;
    last->fC = third;
}
extern "C" f32 scaledTextWidth(const char *, f32);
extern "C" void releaseArtSet();
extern "C" void drawTextEntry(void *, u32);
/* Bounded string copy: copies bytes from src to dst until NUL, or NUL-terminates at maxLen on truncation. */ extern "C" void copyStringBounded(u8 *dst, const s8 *src, s32 maxLen) {
    /* Bounded string copy: copy bytes from src to dst until NUL, or NUL-terminate at maxLen on truncation. */
    goto copy;
    for (;;) {
        if (--maxLen <= 0) {
            dst[-1] = 0;
            return;
        }
    copy:
        u8 c = (u8)*src;
        src++;
        *dst = c;
        dst++;
        if ((s8)c == 0) return;
    }
}

/* Initialize the embedded adapter sub-object: keep the owner pointer at +0x4 and install its vtable (sAdapterVtable) at +0x0. */ extern "C" void initAdapterSubobject(void *subobject, s32 owner) {
    /* Initialise this sub-object: store the owner pointer at +0x4 and install its vtable (sAdapterVtable) at +0x0. */
    *(s32 *)((u8 *)subobject + 4) = owner;
    *(void **)subobject = (void *)&sAdapterVtable;
}

extern void sOverlayLayoutBaseVtable(void);
/* Install the base-class vtable at the start of an OverlayLayout object (base constructor step). */ extern "C" void constructOverlayLayoutBase(void **object) {
    *object = (void *)&sOverlayLayoutBaseVtable;
}

extern "C" char sOveditStringBlob[];
extern "C" char sArtSectionName[];
extern "C" char sTextSectionName[];
extern "C" __declspec(section ".sdata") char sElemPropName[];
extern "C" __declspec(section ".sdata") char sIdxPropName[];
extern "C" __declspec(section ".sdata") char sBoxCmdPropName[];
extern "C" __declspec(section ".data") void *lbl_8032D1D8;
extern "C" __declspec(section ".sdata") char keyColor[];
#pragma opt_deadstores on
#pragma opt_common_subs on
extern "C" void *fn_80146C2C(s32 arg0, void *arg1, s32 arg2) {
    class Collection {
    public:
        virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
        virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
        virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11();
        virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15();
        virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19();
        virtual void c20(); virtual void c21();
        virtual void *get(s32);
    };
    class Item {
    public:
        virtual const char *name();
        virtual void i3(); virtual void i4(); virtual void *get(const char *, s32, void *);
        virtual void i6(); virtual void *get2(const char *);
    };
    class ItemShort {
    public:
        virtual const char *name();
        virtual void i3(); virtual void i4(); virtual void *get(const char *);
        virtual void i6(); virtual void i7();
    };
    struct Object {
        void *vtable;
        u8 flag;
        u8 pad5[3];
        s32 value;
        void *list0;
        void *list1;
        void *list2;
    };
    struct Result {
        void *data;
        s32 count;
        s32 size;
        void *end;
    };
    extern s32 parseColorProp(void *, const char *);
    s32 count;
    s32 i;
    void *item;
    Object *object = (Object *)operatorNew(0x18, (char *)sOveditStringBlob + 0x26C);
    if (object != 0) {
        char *base = sOveditStringBlob;
        char *search0 = base + 0x280;
        object->vtable = (void *)&lbl_8032D1D8;
        object->flag = 0;
        object->value = arg0;
        object->list0 = 0;
        object->list1 = 0;
        object->list2 = 0;

        {
            count = 0;
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, search0) == 0)
                    count++;
                i++;
            }

            Result *result0 = (Result *)operatorNew(0x10, base + 0x28C);
            if (result0 != 0) {
                void *data = operatorNewArray(count * 8, dsaBufHeapName);
                result0->data = data;
                result0->size = count;
                result0->count = 0;
                result0->end = data;
            }
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, search0) == 0) {
                    s32 index = result0->count;
                    void **data = (void **)result0->data;
                    void **record = (void **)((u8 *)data + index * 8);
                    result0->count = index + 1;
                    record[0] = ((Item *)item)->get(sElemPropName, index, data);
                    record[1] = ((ItemShort *)item)->get(sTextSectionName);
                }
                i++;
            }
            object->list0 = result0;
        }

        {
            char *name1 = base + 0x29C;
            count = 0;
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, name1) == 0)
                    count++;
                i++;
            }

            Result *result1 = (Result *)operatorNew(0x10, base + 0x28C);
            if (result1 != 0) {
                void *data = operatorNewArray(count * 12, dsaBufHeapName);
                result1->data = data;
                result1->size = count;
                result1->count = 0;
                result1->end = data;
            }
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, name1) == 0) {
                    s32 index = result1->count;
                    void **data = (void **)result1->data;
                    void **record = (void **)((u8 *)data + index * 12);
                    result1->count = index + 1;
                    record[0] = ((Item *)item)->get(sElemPropName, index, data);
                    record[1] = ((ItemShort *)item)->get(sArtSectionName);
                    record[2] = ((Item *)item)->get2(sIdxPropName);
                }
                i++;
            }
            object->list1 = result1;
        }

        {
            const char *name2 = sBoxCmdPropName;
            count = 0;
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, name2) == 0)
                    count++;
                i++;
            }

            Result *result2 = (Result *)operatorNew(0x10, base + 0x28C);
            if (result2 != 0) {
                void *data = operatorNewArray(count * 12, dsaBufHeapName);
                result2->data = data;
                result2->size = count;
                result2->count = 0;
                result2->end = data;
            }
            i = 0;
            while (1) {
                item = ((Collection *)arg1)->get(i);
                if (item == 0)
                    break;
                const char *name = ((Item *)item)->name();
                if (stricmp(name, name2) == 0) {
                    s32 index = result2->count;
                    void **data = (void **)result2->data;
                    void **record = (void **)((u8 *)data + index * 12);
                    result2->count = index + 1;
                    record[0] = ((Item *)item)->get(sElemPropName, index, data);
                    record[1] = ((ItemShort *)item)->get(sArtSectionName);
                    record[2] = (void *)parseColorProp(item, keyColor);
                }
                i++;
            }
            object->list2 = result2;
        }
    }
    return object;
}
extern "C" void freeArrayWithCallback(s32, void *);
extern "C" void *__dt__24J3DUMtxAnmCacheTableBaseFv_8014641C(void *, s32);
#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ extern "C" s32 deleteTrivialObjectIfDeleting3(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object through the
     * deallocator when deleteFlag is positive, then return the object pointer. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject((void *)object);
    }
    return object;
}
#undef freeCppObject

extern "C" void DrawList_ResetAndBeginMode2(s32);
extern "C" s32 beginDrawListPass(s32);
extern "C" void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern "C" void DrawList_endMeshPass(void);
extern "C" void DrawList_RestoreNormalMode(void);
#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Draw an axis-aligned screen-space quad: select texture slot texSlot, begin a 4-vertex draw-list pass, convert each corner with gameXToScreenX (x, by mode) and gameYToScreenY (y), emit the four vertices with the given UVs, then end the mesh pass. */ extern "C" void drawScreenQuad(s32 drawState, s32 texSlot, s32 mode, f32 x, f32 y, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1) {
    f32 screenY;

    /* Draw an axis-aligned quad as four vertices (two triangles/strip) when the draw state is ready. */
    DrawList_ResetAndBeginMode2(texSlot);
    if (beginDrawListPass(4) != 0) {
        screenY = gameYToScreenY(y);
        updateDrawListActiveFlag(drawState, 0, ((f32 (*)(s32, f32))gameXToScreenX)(mode, x), screenY, sZeroDepth, u0, v0);
        screenY = gameYToScreenY(y);
        updateDrawListActiveFlag(drawState, 0, ((f32 (*)(s32, f32))gameXToScreenX)(mode, x + width), screenY, sZeroDepth, u1, v0);
        screenY = gameYToScreenY(y + height);
        updateDrawListActiveFlag(drawState, 1, ((f32 (*)(s32, f32))gameXToScreenX)(mode, x), screenY, sZeroDepth, u0, v1);
        screenY = gameYToScreenY(y + height);
        updateDrawListActiveFlag(drawState, 1, ((f32 (*)(s32, f32))gameXToScreenX)(mode, x + width), screenY, sZeroDepth, u1, v1);
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}
#pragma scheduling on
#pragma pop
#pragma dont_inline reset
/* Measure the UI-font width of `text` (dropping a leading 0x01 tag byte) and scale it by the style's size field at value+0x10; returns sZeroDepth when value is null. */ extern "C" f32 measureStyledTextWidth(void *value, const char *text) {
    /* Parse a number from text (skipping a leading 0x01 tag byte), scaled by the
       value object's +0x10 field; return 0.0f when there is no value object. */
    if (value != 0) {
        if ((u8)*text == 1)
            text++;
        return scaledTextWidth(text, *(f32 *)((u8 *)value + 0x10));
    }
    return sZeroDepth;
}

extern "C" int vsprintf(char *, const char *, va_list);
extern "C" unsigned int strlen(const char *);
extern "C" void Abend_Panic(const char *, ...);
  extern "C" char sOversizeTextPanicMsg[];
#pragma scheduling invalid_target
// Formats a string into a fixed buffer and applies it to the target if non-null, warning if the result is too large.
/* Formats a string into a fixed 512-byte buffer and applies it to the HUD entry if non-null, panicking if the result overflows. */ extern "C" void hudSetEntryText(void *entry, const char *format, ...) {
    char buffer[0x200];
    if (entry != 0) {
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        if (strlen(buffer) >= 0x200)
            Abend_Panic(sOversizeTextPanicMsg, strlen(buffer), format);
        drawTextEntry(entry, (u32)buffer);
    }
}
#pragma scheduling on
extern "C" void drawBigTextEntry(void *arg0, const char *arg1);
/* Formats varargs text into a 512-byte stack buffer and draws it via the text-entry renderer; panics if the result reaches the buffer size. */ extern "C" void hudDrawEntryText(void *entry, const char *format, ...) {
    /* Format varargs text into a stack buffer and pass it to the text renderer.
       If the formatted result would be >= 0x200 bytes (including terminator), log
       an oversized-text error via Abend_Panic with the length and format string,
       but still pass the buffer to drawBigTextEntry. No-op if arg0 is NULL. */
    char buffer[0x200];
    if (entry != 0) {
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        if (strlen(buffer) >= 0x200) {
            s32 length = strlen(buffer);
            Abend_Panic(sOversizeTextPanicMsg, length, format);
        }
        drawBigTextEntry(entry, buffer);
    }
}

extern int vsprintf(char *, const char *, va_list);
extern unsigned int strlen(const char *);
extern char sOversizeTextPanicMsg[];

void drawTextEntry(void *, const char *);
extern "C" void setUiText(void *target, s32 arg1, const char *format, ...) {
    /* Format text and apply it to the UI element returned by arg0's vtable slot 1.
     * Warns if the formatted string reaches the 0x200-byte buffer limit. */
    class UIElementAccessor {
    public:
        virtual void f0();
        virtual void *getElement();
    };
    char text[0x200];
    va_list args;
    void *element = ((UIElementAccessor *)target)->getElement();
    if (element != 0) {
        va_start(args, format);
        vsprintf(text, format, args);
        va_end(args);
        if (strlen(text) >= 0x200) {
            s32 textLength = strlen(text);
            Abend_Panic(sOversizeTextPanicMsg, textLength, format);
        }
        drawTextEntry(element, (u32)text);
    }
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* Formats varargs text into a 512-byte stack buffer and applies it to the HUD text object via drawTextEntryRaw; panics if the result reaches the buffer size. */ extern "C" void hudSetEntryTextRaw(void *entry, const char *format, ...) {
    /* Format varargs text into a stack buffer and append it to the text object.
       If the formatted result would be >= 0x200 bytes (including terminator), log
       an oversized-text error via Abend_Panic with the length and format string,
       but still pass the buffer to drawTextEntryRaw. No-op if arg0 is NULL. */
    char buffer[0x200];
    if (entry != 0) {
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        if (strlen(buffer) >= 0x200)
            Abend_Panic(sOversizeTextPanicMsg, strlen(buffer), format);
        drawTextEntryRaw(entry, (u32)buffer);
    }
}
#pragma dont_inline reset
#pragma scheduling on
/* Formats a printf-style message and sends it through the object's second virtual handler; logs when the text would exceed the 0x200-byte buffer. */
/* Format `format` and the varargs into a 0x200-byte buffer and pass it to the text drawer of the UI element that `target`'s vtable slot 1 returns; panic if the text fills the buffer. */ extern "C" void setUiTextRaw(void *target, s32 arg1, const char *format, ...) {
    class V {
    public:
        virtual void f0();
        virtual void *f1();
    };
    char text[0x200];
    va_list args;
    void *uiElement = ((V *)target)->f1();
    if (uiElement != 0) {
        va_start(args, format);
        vsprintf(text, format, args);
        va_end(args);
        if (strlen(text) >= 0x200) {
            s32 length = strlen(text);
            Abend_Panic(sOversizeTextPanicMsg, length, format);
        }
        drawTextEntryRaw(uiElement, (u32)text);
    }
}

/* Draw this UI text entry with the format argument stored at entry+0x1C. */ extern "C" void drawEntryText(void *entry) {
    if (entry != 0)
        drawTextEntry(entry, *(u32 *)((u8 *)entry + 0x1c));
}

#pragma scheduling on
/* 0x28-byte 2D icon ("art panel") style.  interpolateDrawStyle interpolates one of these
   toward another (every field but the word at 0x00), and drawArtPanel paints one: it maps
   the position through the screen-edge placement modes gameXToScreenX knows about and hands
   the four corners of the box to the draw list. */
struct DrawStylePanel {
    u32 kind;    /* 0x00 copied as-is, never interpolated */
    f32 x;       /* 0x04 left edge, game space */
    f32 y;       /* 0x08 anchor edge, game space */
    s32 mode;    /* 0x0C placement flags, read by gameXToScreenX / aspectCorrectWidth */
    f32 width;   /* 0x10 divided by the aspect ratio when mode & 0x20 */
    f32 height;  /* 0x14 added to y for the far edge */
    f32 u0;      /* 0x18 u of the x/y corner */
    f32 v0;      /* 0x1C v of the x/y corner */
    f32 u1;      /* 0x20 u of the x+width corner */
    f32 v1;      /* 0x24 v of the y+height corner */
};

/* Draw one 2D icon ("art panel") into the current 2D draw list: select the icon texture slot
   `texSlot` in draw mode 2, and once pass 4 begins submit the panel's four screen-space corners
   with colour `colorId` at screen depth sZeroDepth - the width is aspect-corrected through the
   panel's placement mode and the far edge is the anchor edge plus the panel height - then end
   the mesh pass and restore normal mode. */
void drawArtPanel(void *panel, s32 colorId, s32 texSlot) {
    DrawStylePanel *style = (DrawStylePanel *)panel;
    if (style != 0) {
        DrawList_ResetAndBeginMode2(texSlot);
        if (beginDrawListPass(4) != 0) {
            /* The four corners of the box, in order: top-left, top-right, bottom-left,
               bottom-right (side 0 is the anchor edge, side 1 the opposite one).
               gameXToScreenX / aspectCorrectWidth are reached through mismatched
               function-pointer casts so the int argument lands in r3 and the float in
               f1 (the callee's real parameter order) and neither call is inlined. */
            updateDrawListActiveFlag(
                colorId, 0,
                ((f32 (*)(f32, s32))gameXToScreenX)(style->x, style->mode),
                gameYToScreenY(style->y), sZeroDepth,
                style->u0,
                style->v0);

            updateDrawListActiveFlag(
                colorId, 0,
                ((f32 (*)(f32, s32))gameXToScreenX)(style->x, style->mode) + ((f32 (*)(f32, s32))aspectCorrectWidth)(style->width, style->mode),
                gameYToScreenY(style->y), sZeroDepth,
                style->u1,
                style->v0);

            updateDrawListActiveFlag(
                colorId, 1,
                ((f32 (*)(f32, s32))gameXToScreenX)(style->x, style->mode),
                gameYToScreenY(style->y + style->height), sZeroDepth,
                style->u0,
                style->v1);

            updateDrawListActiveFlag(
                colorId, 1,
                ((f32 (*)(f32, s32))gameXToScreenX)(style->x, style->mode) + ((f32 (*)(f32, s32))aspectCorrectWidth)(style->width, style->mode),
                gameYToScreenY(style->y + style->height), sZeroDepth,
                style->u1,
                style->v1);
            DrawList_endMeshPass();
        }
        DrawList_RestoreNormalMode();
    }
}

/* Draw one HUD widget pair: resolve the art entry and art set through the owner's vtable (entry(), then artSet(artSetIndex)) and hand both plus the picture index to drawArtEntry when both are non-null. */ extern "C" void hudDrawWidgetPair(void *owner, s32 unusedId, s32 artSetIndex, s32 pictureIndex) {
    class V {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual s32 first();
        virtual s32 second(s32);
    };
    s32 entry;
    s32 artSet;
    entry = ((V *)owner)->first();
    artSet = ((V *)owner)->second(artSetIndex);
    if (entry != 0 && artSet != 0)
        ((void (*)(void *, void *, u32))drawArtEntry)((void *)entry, (void *)artSet, (u32)pictureIndex);
}

#pragma push
#pragma dont_inline on
/* Resolve the widget's art entry via its vtable (slot 3); if the entry and the given art set are both non-null, draw the widget art with drawArtEntry using pictureIndex. */ extern "C" void hudDrawWidgetWithArtSet(void *owner, s32 unused, s32 artSet, s32 pictureIndex) {
    /* Look up a text entry via the widget's vtable (slot 3); if found and a resource is provided, draw it with drawArtEntry. */
    class V {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual s32 f3();
    };
    s32 textEntry = ((V *)owner)->f3();
    if (textEntry != 0 && artSet != 0)
        drawArtEntry((void *)textEntry, (void *)artSet, (u32)pictureIndex);
}
#pragma pop
#pragma push
#pragma dont_inline on
/* Resolve an art set via the owner's vtable (slot 4, key artSetIndex) and, if both the entry and the set are non-null, draw the widget art with drawArtEntry. */ extern "C" void hudDrawWidgetArt(void *owner, s32 artEntry, s32 artSetIndex, s32 pictureIndex) {
    /* Look up an object via arg0's vtable (slot f(arg2)); if arg1 and the result are non-null, forward them to drawArtEntry. */
    class V {
    public:
        virtual void a();
        virtual void b();
        virtual void c();
        virtual void d();
        virtual s32 f(s32);
    };
    s32 artSet = ((V *)owner)->f(artSetIndex);
    if (artEntry != 0 && artSet != 0)
        drawArtEntry((void *)artEntry, (void *)artSet, (u32)pictureIndex);
}
#pragma pop
  extern "C" void interpolateHudEntry(void *, s32, s32, f32);
/* Formats a message with vsprintf, checks for overflow, builds a prefix via interpolateHudEntry, then forwards it for output. */
/* Print a formatted HUD line between two entry states: format the message and the interpolation weight into text, build the entry interpolated from fromEntry/toEntry by value, and set that entry's text to the formatted string. */ extern "C" void hudPrintFormatted(void *fromEntry, void *toEntry, const char *format, f64 value, ...) {
    char text[0x200];
    char entry[0x20];
    va_list args;
    va_start(args, value);
    vsprintf(text, format, args);
    if (strlen(text) >= 0x200)
        Abend_Panic(sOversizeTextPanicMsg, strlen(text), format);
    ((void (*)(void *, s32, s32, f64))interpolateHudEntry)(entry, (s32)fromEntry, (s32)toEntry, value);
    hudSetEntryText(entry, (const char *)&sPercentSStr, text);
}

/* Formats a message with vsprintf, checks for buffer overflow, builds a prefix, and emits the final log line. */
/* Draw a formatted HUD line between two entry states: format the message and interpolation weight into text, build the entry interpolated from fromEntry/toEntry by value, and draw that entry with the formatted string. */ extern "C" void hudDrawFormatted(void *fromEntry, void *toEntry, const char *format, f64 value, ...) {
    char text[0x200];
    char entry[0x20];
    va_list args;
    va_start(args, value);
    vsprintf(text, format, args);
    if (strlen(text) >= 0x200)
        Abend_Panic(sOversizeTextPanicMsg, strlen(text), format);
    ((void (*)(void *, s32, s32, f64))interpolateHudEntry)(entry, (s32)fromEntry, (s32)toEntry, value);
    hudDrawEntryText(entry, (const char *)&sPercentSStr, text);
}

/* --- a 2D icon style of the on-screen drawing code ------------------------ */
typedef DrawStylePanel DrawStyle80147BD0; /* the 0x28-byte style, declared above for drawArtPanel */

/* Draw one 2D icon whose 0x28-byte style is interpolated between style and target by t, with its packed colour lerped from color toward targetColor by t. */ extern "C" void drawLerpedIcon(DrawStyle80147BD0 *style, DrawStyle80147BD0 *target,
                            u32 color, u32 targetColor, s32 drawList, f32 t) {
    s32 styleRecord[12]; /* the style interpolateDrawStyle fills in and drawArtPanel draws */
    ((void (*)(void *, s32, s32))interpolateDrawStyle)((u32 *)styleRecord, (s32)style, (s32)target);
    drawArtPanel((u32 *)styleRecord, lerpPackedColor(color, targetColor, t), drawList);
}

#pragma push
#pragma use_lmw_stmw off
/* Lerp each RGBA byte of packed colour `from` toward packed colour `to` by `weight` and return the packed result. */ extern "C" s32 lerpPackedColor(u32 from, u32 to, f32 weight) {
    /* Lerp each byte of a packed 32-bit color value from arg0 toward arg1 by arg2. */
    s32 red = lerpColorChannel(from & 0xFF, to & 0xFF, weight);
    s32 green = lerpColorChannel((from >> 8) & 0xFF, (to >> 8) & 0xFF, weight);
    s32 blue = lerpColorChannel((from >> 16) & 0xFF, (to >> 16) & 0xFF, weight);
    s32 alpha = lerpColorChannel(from >> 24, to >> 24, weight);
    s32 redGreen = (red & 0xFF) | ((green & 0xFF) << 8);
    s32 blueAlpha = ((alpha & 0xFF) << 24) | ((blue & 0xFF) << 16);
    return redGreen | blueAlpha;
}
#pragma pop
extern "C" void interpolateHudEntry(void *arg0, s32 arg1, s32 arg2, f32 arg3)
{
  union Pair
  {
    struct 
    {
      f32 x;
      f32 y;
    } f;
    f64 raw;
  };
  u8 *dst = (u8 *) arg0;
  u8 *src = (u8 *) arg1;
  u8 *other = (u8 *) arg2;
  f32 factor = (f32) arg3;
  f32 zSource = *((f32 *) (src + 0x10));
  f32 zOther = *((f32 *) (other + 0x10));
  f32 yOther = *((f32 *) (other + 8));
  f32 xOther = *((f32 *) (other + 4));
  f32 xSource = *((f32 *) (src + 4));
  f32 ySource = *((f32 *) (src + 8));
  yOther = yOther - ySource;
  xOther = xOther - xSource;
  zOther = zOther - zSource;
  f32 y = ySource + (factor * yOther);
  f32 x = xSource + (factor * xOther);
  f32 z = zSource + (factor * zOther);
  Pair second;
  Pair first;
  first.f.y = y;
  first.f.x = x;
  second.raw = first.raw;
  u32 w1c = *((u32 *) (src + 0x1C));
  u32 w18 = *((u32 *) (src + 0x18));
  u32 w14 = *((u32 *) (src + 0x14));
  u32 wc = *((u32 *) (src + 0xC));
  u32 w0 = *((u32 *) (src + 0));
  u32 w4 = *((u32 *) (src + 4));
  u32 w8 = *((u32 *) (src + 8));
  u32 other18 = *((u32 *) (other + 0x18));
  volatile u32 *d = (volatile u32 *) dst;
  *((f32 *) (dst + 0x10)) = zSource;
  d[1] = w4;
  d[2] = w8;
  d[0] = w0;
  d[3] = wc;
  d[5] = w14;
  d[6] = w18;
  d[7] = w1c;
  *((f32 *) (dst + 4)) = second.f.x;
  *((f32 *) (dst + 8)) = second.f.y;
  *((f32 *) (dst + 0x10)) = z;
  d[6] = lerpPackedColor(w18, other18, factor);
}
extern "C" void interpolateDrawStyle(void *dst, s32 srcArg, s32 endArg, f32 t)
{
  struct State
  {
    s32 m0;
    f32 m4;
    f32 m8;
    u32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
  };
  union Pair
  {
    struct 
    {
      f32 x;
      f32 y;
    } f;
    f64 raw;
  };
  volatile State *src = (volatile State *) srcArg;
  volatile State *end = (volatile State *) endArg;
  register f32 out4;
  register f32 out8;
  f32 end4;
  f32 src4;
  f32 end8;
  f32 diff8;
  f32 end20;
  f32 src1C;
  f32 src18;
  f32 diff4;
  f32 src10;
  f32 prod8;
  f32 prod4;
  f32 diff20;
  f32 diff18;
  f32 end10;
  f32 src14;
  f32 src20;
  f32 diff1C;
  f32 diff10;
  f32 prod18;
  f32 prod20;
  f32 prod1C;
  f32 prod10;
  f32 src8;
  f32 out20;
  f32 end24;
  f32 end14;
  f32 src24;
  f32 diff24;
  f32 out18;
  f32 diff14;
  f32 out1C;
  f32 prod24;
  u32 wC;
  f32 prod14;
  f32 out10;
  f32 out24;
  f32 out14;
  u32 w0;
  u32 w4;
  u32 w8;
  f64 pair;
  end8 = end->m8;
  src8 = src->m8;
  end4 = end->m4;
  src4 = src->m4;
  diff8 = end8 - src8;
  src18 = src->m18;
  diff4 = end4 - src4;
  prod8 = t * diff8;
  src1C = src->m1C;
  src10 = src->m10;
  diff4 = t * diff4;
  out8 = src8 + prod8;
  src20 = src->m20;
  end20 = end->m20;
  out4 = src4 + diff4;
  diff20 = end20 - src20;
  end20 = end->m18;
  diff18 = end20 - src18;
  end10 = end->m10;
  diff1C = end->m1C - src1C;
  src14 = src->m14;
  diff10 = end10 - src10;
  diff18 = t * diff18;
  prod20 = t * diff20;
  w0 = *((u32 *) (((u8 *) srcArg) + 0));
  w4 = *((u32 *) (((u8 *) srcArg) + 4));
  prod1C = t * diff1C;
  prod10 = t * diff10;
  wC = *((u32 *) (((u8 *) srcArg) + 0xC));
  out20 = src20 + prod20;
  end24 = end->m24;
  end14 = end->m14;
  src24 = src->m24;
  diff24 = end24 - src24;
  w8 = *((u32 *) (((u8 *) srcArg) + 8));
  out18 = src18 + diff18;
  diff14 = end14 - src14;
  out1C = src1C + prod1C;
  prod24 = t * diff24;
  prod14 = t * diff14;
  out10 = src10 + prod10;
  out24 = src24 + prod24;
  out14 = src14 + prod14;
  volatile State *d = (volatile State *) dst;
  d->m1C = src1C;
  d->m10 = src10;
  d->m18 = src18;
  *((volatile u32 *) (((u8 *) dst) + 4)) = w4;
  *((volatile u32 *) (((u8 *) dst) + 8)) = w8;
  *((volatile u32 *) (((u8 *) dst) + 0)) = w0;
  *((volatile u32 *) (((u8 *) dst) + 0xC)) = wC;
  {
    Pair p;
    p.f.x = out4;
    p.f.y = out8;
    pair = p.raw;
  }
  {
    Pair p;
    p.raw = pair;
    d->m4 = p.f.x;
    d->m8 = p.f.y;
  }
  d->m24 = out24;
  d->m18 = out18;
  d->m1C = out1C;
  d->m20 = out20;
  d->m10 = out10;
  d->m14 = out14;
}

#pragma dont_inline off
/* Scale a rectangle's size by `scale` about its centre: the top-left moves to
 * the centre, the size is scaled, then the top-left moves back out by half the
 * new size, so the centre stays put. */
extern "C" void scaleRectAboutCenter(void *rectData, f32 scale)
{
    /* The sprite record these rectangles are drawn from: a kind, the position at
     * +0x4/+0x8, a mode word, the size at +0x10/+0x14 and the four parameters
     * the corners are drawn with from +0x18. */
    struct Rect {
        u32 kind;
        f32 x;
        f32 y;
        u32 mode;
        f32 width;
        f32 height;
        f32 corner18;
        f32 corner1C;
        f32 corner20;
        f32 corner24;
    };
    Rect *rect = (Rect *)rectData;
    f32 half = 0.5f;

    rect->x += rect->width * half;
    rect->y += rect->height * half;
    rect->width *= scale;
    rect->height *= scale;
    rect->x -= rect->width * half;
    rect->y -= rect->height * half;
}

extern "C" void drawScreenSpaceQuads(s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#pragma dont_inline gameYToScreenY
/* Transform the first two float coordinates and forward the full argument set to drawScreenSpaceQuads. */
/* Convert game-space (x, y) to screen space, then forward all arguments to drawScreenSpaceQuads to draw `count` shapes on `layer` with `color`. */ extern "C" void drawScreenSpaceLines(s32 color, s32 count, s32 layer,
                            f32 x, f32 y, f32 z, f32 scaleX,
                            f32 scaleY, f32 rot, f32 param7, f32 param8,
                            f32 param9, f32 param10) {
    f32 transformedY = gameYToScreenY(y);
    f32 transformedX = ((f32 (*)(s32, f32))gameXToScreenX)(0, x);
    drawScreenSpaceQuads(color, count, layer, transformedX, transformedY, z, scaleX,
                scaleY, rot, param7, param8, param9, param10);
}
/* Draw the 9-slice frame the style describes: drawUiFrameAlt lays the default
 * art set's nine pictures (four corners, four edges, centre) over the box,
 * tinted with the packed colour `color`.  The width is unscaled by the
 * aspect ratio when the style's 0x20 placement flag is set, and the position
 * goes through the letterbox/widescreen transforms (gameXToScreenX slides x
 * toward the screen edge, gameYToScreenY flips y to the drawer's origin). */
extern "C" void drawUiFrame(void * __restrict styleDesc, s32 color) {
    DrawStyle80147BD0 *style = (DrawStyle80147BD0 *)styleDesc;
    f32 screenY;
    f32 scaledWidth;
    f32 width = style->width;
    s32 mode = style->mode;
    scaledWidth = aspectCorrectWidth(mode, width);
    screenY = gameYToScreenY(style->y);
    f32 x = style->x;
    s32 placeMode = style->mode;
    f32 screenX = ((f32 (*)(s32, f32))gameXToScreenX)(placeMode, x);
    drawUiFrameAlt(color, screenX, screenY, scaledWidth, style->height);
}

extern "C" void drawUiFrameAt(s32, s32, f64, f64, f32, f32);
#pragma scheduling invalid_target
extern "C" void drawUiFrameArtSet(void *__restrict style, s32 color, s32 artSet) {
    /* Draw the 9-slice frame of art set `artSet`, tinted with packed colour `color`,
     * over the 2D style box at `style`: the width is aspect-corrected when the mode's
     * 0x20 flag is set, the position goes through the letterbox/widescreen transforms
     * (gameXToScreenX/gameYToScreenY), then the frame drawer lays the art set's nine
     * pictures over the box. */
    f32 screenY;
    f32 scaledWidth;
    f32 width = *(f32 *)((u8 *)style + 0x10);
    s32 mode = *(s32 *)((u8 *)style + 0xC);
    scaledWidth = aspectCorrectWidth(mode, width);
    screenY = gameYToScreenY(*(f32 *)((u8 *)style + 0x8));
    f32 x = *(f32 *)((u8 *)style + 0x4);
    s32 placeMode = *(s32 *)((u8 *)style + 0xC);
    ((void (*)(s32, s32, f64, f64, f32, f32))drawUiFrameAt)(color, artSet, ((f64 (*)(s32, f32))gameXToScreenX)(placeMode, x), screenY, scaledWidth, *(f32 *)((u8 *)style + 0x14));
}
#pragma scheduling on

extern "C" void *lbl_8032D1D8;
extern "C" f32 gameYToScreenY(f32);
extern "C" f32 sZeroDepth;
extern "C" void drawScreenQuad(s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
/* Draw the 2D pane `pane` as an untextured quad: its rectangle x/y/width/height through the screen-space transforms, filled with its packed colour (+0x18) and placed with its coordinate mode (+0xC). */ extern "C" void drawPaneQuad(void *pane) {
    /* Draw an untextured quad from the 2D pane descriptor at `pane`: x/y/width/height, coordinate mode and draw state. */
    f32 x = *(f32 *)((u8 *)pane + 4);
    f32 y = *(f32 *)((u8 *)pane + 8);
    f32 width = *(f32 *)((u8 *)pane + 0x10);
    f32 height = *(f32 *)((u8 *)pane + 0x14);
    s32 color = *(s32 *)((u8 *)pane + 0x18);
    s32 mode = *(s32 *)((u8 *)pane + 0xC);
    drawScreenQuad(color, -1, mode, x, y, width, height,
        sZeroDepth, sZeroDepth, sZeroDepth, sZeroDepth);
}

#pragma dont_inline on
/* Converts a game-space point to screen space, writing the results into whichever of the two output pointers is non-null (X through gameXToScreenX with the entry's justification mode, Y through gameYToScreenY). */ extern "C" void gameToScreenPosition(f32 *outX, f32 *outY, s32 mode, f32 inputX, f32 inputY) {
    /* Computes screen-space X/Y outputs into the provided pointers when non-null, using helpers for axis conversion. */
    if (outX == 0) goto computeY;
    *outX = ((f32 (*)(s32, f32))gameXToScreenX)(mode, inputX);
computeY:
    if (outY == 0) goto done;
    *outY = gameYToScreenY(inputY);
done:
    return;
}
#pragma dont_inline reset
/* Save the current screen-space origin (sScreenOriginX/Y) as two floats at out, then shift the origin by (deltaX, deltaY) — paired with popScreenOffset. */ extern "C" void pushScreenOffset(void *out, f32 deltaX, f32 deltaY) {
    // Copies the current screen-space origin (sScreenOriginX/sScreenOriginY, the 2D translation added by the
    // screen-coordinate helpers gameXToScreenX/gameYToScreenY) into out as two consecutive floats, then advances it by the delta.
    *(f32 *)out = sScreenOriginX;
    *(f32 *)((u8 *)out + 4) = sScreenOriginY;
    sScreenOriginX += deltaX;
    sScreenOriginY += deltaY;
}

extern "C" void *findElementByName(const char *, void *);
extern "C" f32 sScreenOriginX;
extern "C" f32 sScreenOriginY;
// Captures the first two floats from an object and optionally finalizes it when the flag is positive.
extern "C" void *popScreenOffset(void *saved, s32 freeFlag) {
    /* Restore the screen-space origin saved by pushScreenOffset (the first two floats of
     * `saved` into sScreenOriginX/Y); when freeFlag is positive, free the saved buffer
     * through the ring allocator (fn_80128668 = MemFreeRing(saved, 3)). Returns saved. */
    if (saved != NULL) {
        sScreenOriginX = *(f32 *)saved;
        sScreenOriginY = *(f32 *)((u8 *)saved + 4);
        if (freeFlag > 0) {
            fn_80128668(saved);
        }
    }
    return saved;
}

/* Does nothing: the first of the five default (unimplemented) virtuals of this
 * file's UI class group -- the run of stubs uiClassNoopVirtual / uiClassFalseQueryStub /
 * uiClassFalseQueryStub2 / uiClassNoopStub / uiClassEmptyStub that sits between the 2D-drawing
 * helpers (drawPaneQuad .. popScreenOffset) and the adapter sub-object's virtuals
 * (getInvalidMenuItemValue .. adapterSubobjectNoopDtor, vtable sAdapterVtable).  Nothing in the game's
 * code names them, so they run only through the pointer table they sit in. */
/* First of the five unimplemented UI-class virtuals in this file; runs only through its vtable slot, does nothing. */ extern "C" void uiClassNoopVirtual(void) {
}

/* No-op predicate stub: the second of the five unimplemented virtuals of this
 * file's UI class group (uiClassNoopVirtual .. uiClassEmptyStub); always reports 0 (false). */
extern "C" s32 uiClassFalseQueryStub(void) {
    return 0;
}

/* No-op default implementation: the third of the five unimplemented virtuals
 * uiClassNoopVirtual / uiClassFalseQueryStub / uiClassFalseQueryStub2 / uiClassNoopStub / uiClassEmptyStub, a run
 * of empty callbacks between this file's 2D-drawing helpers and the adapter
 * sub-object's virtuals (vtable sAdapterVtable). Nothing calls it by name, so it
 * runs only through the pointer table its slot occupies. */
extern "C" void uiClassFalseQueryStub2(void) {
}

/* No-op default implementation: the last of the four unimplemented virtual
 * stubs uiClassNoopVirtual / uiClassFalseQueryStub / uiClassFalseQueryStub2 / uiClassNoopStub that sit between
 * this file's 2D-drawing helpers (drawPaneQuad .. popScreenOffset) and the adapter
 * sub-object's virtuals (getInvalidMenuItemValue .. adapterSubobjectNoopDtor, vtable sAdapterVtable).
 * Nothing in the game's code calls it by name, so it runs only when reached
 * through the pointer table its entry sits in. */
/* Empty per-element destructor passed to constructNewArray by collectNamedItems; named items need no cleanup. */ extern "C" void uiClassNoopStub(void) {
}

/* Empty noop virtual at slot +0x30 of the adapter sub-object's vtable sAdapterVtable
 * (between getDisabledMenuItemColor at +0x2C and adapterDefaultFalseQuery at +0x34).
 * Nothing calls it by name; it runs only through the pointer table its slot occupies. */
extern "C" void adapterSlot30Noop(void) {
}

/* Default answer of the adapter sub-object's virtual at slot 0x34 of vtable
   sAdapterVtable (installed by initAdapterSubobject at +0x40 of the object createSaveObject
   builds).  That sub-object forwards most of its calls to its owner (kept at
   +4, see adapterForwardsToOwner) and answers the rest with defaults (-1 index,
   DISABLED_ITEM_COLOR); this query has nothing to report, so it says no. */
/* Default answer for virtual slot 0x34 of sAdapterVtable: the adapter sub-object has nothing to report, so this query returns FALSE (0). */ extern "C" s32 adapterDefaultFalseQuery(void) {
    return 0;
}

/* Adapter virtual that tail-forwards to slot 8 (offset 0x28) of the owner interface vtable stored at +4 of the adapter object. */ extern "C" void adapterForwardsToOwner(void *params) {
    /* Calls virtual slot 8 (offset 0x28) of the interface vtable stored at +4 of this params object. */
    struct VTable {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
    };
    VTable *vtable = *(VTable **)((u8 *)params + 4);
    vtable->f8();
}

extern "C" u32 sSaveMenuLabel;
/* Return the address of the static "Save" label string held in sSaveMenuLabel. */
/* Getter for the adapter sub-object's label text (vtable slot 0x18): returns the address of the static "Save" string. */ extern "C" u32 *getSaveMenuLabel(void) {
    return &sSaveMenuLabel;
}

/* SDK DVDGetCurrentDiskID: this build has no on-disc ID loaded, so it returns the
 * fixed address 0x40000000 (normally the address of the current DVDDiskID). */
extern "C" s32 DVDGetCurrentDiskID(void) {
    return 0x40000000;
}

/* Fixed-value stub: always returns the sentinel constant 0xC0C0C0C0. */
/* Fixed-value default of the adapter sub-object's virtuals: returns the sentinel colour 0xC0C0C0C0. */ extern "C" s32 getAdapterDefaultColor(void) {
    return 0xC0C0C0C0;
}

/* Empty destructor of the adapter sub-object (the one initAdapterSubobject installs at
 * +0x40 of its owner).  Its vtable sAdapterVtable replaces the base class's
 * deleting destructor (slot 0x8 of the base vtable sOverlayLayoutBaseVtable ->
 * freeObjectIfDestroyRequested, which frees the object when the delete flag is positive) with a
 * no-op, because this sub-object is embedded in its owner and is never freed
 * on its own; the same empty body also answers the base's pure virtual at slot
 * 0x24. */
/* Empty per-element destructor passed to constructNewArray by collectNamedItems; named items need no cleanup. */ extern "C" void adapterSubobjectNoopDtor(void) {

}

/* Look up a 0x20-byte table entry by name: obj holds the table pointer at +0x30 and name is the case-insensitive lookup key. */
/* Look up a 0x20-byte layout element by name in the table at obj+0x30 (case-insensitive). */ extern "C" void findLayoutElement(void *layout, s32 name) {
    findElementByName((const char *)name, *(void **)((u8 *)layout + 0x30));
}

#pragma push
#pragma use_lmw_stmw off
/* Find the element whose name matches `name` (case-insensitively) in a layout
   object's element table: the table holds an entry count at +4 and, at +0, an
   array of 0x20-byte element entries whose first word is the name string.
   Returns the matching entry, or NULL. */
extern "C" void *findElementByName(const char *name, void *table) {
    s32 offset = 0;
    s32 i = 0;
    while (i < *(s32 *)((u8 *)table + 4)) {
        if (stricmp(*(const char **)(*(u32 *)table + offset), name) == 0) {
            return (void *)(*(u32 *)table + i * 0x20);
        }
        offset += 0x20;
        i++;
    }
    return NULL;
}
#pragma pop
extern "C" void *findArtEntry(s32, s32, void *);
/* Look up a 0x28-byte table entry by name: obj holds the table pointer at +0x2C and name is the case-insensitive lookup key. */
/* Look up a 0x28-byte tabular-art entry by name: obj holds the table pointer at +0x2C, name is the case-insensitive lookup key. */ extern "C" void findTabArtEntry(void *obj, s32 name) {
    findArtEntry(name, *(s32 *)((u8 *)obj + 0x2C), obj);
}

/* Find a 0x28-byte tabular-art entry (ArtEntry) in the table by case-insensitively matching its name string. */
extern "C" void *findArtEntry(s32 entryName, s32 artTable, void *owner) {
    s32 offset = 0;
    s32 i = 0;
    while (i < *(s32 *)((u8 *)artTable + 4)) {
        if (stricmp(*(const char **)(*(u32 *)artTable + offset), (const char *)entryName) == 0) {
            return (void *)(*(u32 *)artTable + i * 0x28);
        }
        offset += 0x28;
        i++;
    }
    return NULL;
}

extern "C" void *findNamedEntryInTable(const char *, void *);
/* Look up a 0x1C-byte table entry by name: obj holds the table pointer at +0x34 and name is the case-insensitive lookup key. */
/* Look up a 0x1C-byte table entry by name: obj holds the table pointer at +0x34, name is the case-insensitive lookup key. */ extern "C" void findTableEntryByName(void *obj, s32 name) {
    findNamedEntryInTable((const char *)name, *(void **)((u8 *)obj + 0x34));
}

#pragma push
#pragma use_lmw_stmw off
/* Finds an entry in a table by case-insensitively matching its name string. */
extern "C" void *findNamedEntryInTable(const char *name, void *table) {
    s32 entryOffset = 0;
    s32 index = 0;
    while (index < *(s32 *)((u8 *)table + 4)) {
        if (stricmp(*(const char **)(*(u32 *)table + entryOffset), name) == 0) {
            return (void *)(*(u32 *)table + index * 0x1C);
        }
        entryOffset += 0x1C;
        index++;
    }
    return NULL;
}
#pragma pop

extern "C" void *findGartSetEntry(const char *, void *);
/* Returns the resource stored in the named "gart_set" entry of this params object, or 0 if absent. */
extern "C" s32 getGartSetEntryValue(void *params, const char *name) {
    void *entry = findGartSetEntry(name, *(void **)((u8 *)params + 0x3C));
    if (entry != NULL) return *(s32 *)((u8 *)entry + 8);
    return 0;
}

extern "C" int stricmp(const char *, const char *);
#pragma push
#pragma use_lmw_stmw off
/* Find a 0xC-byte "gart_set" table entry by case-insensitive name match; the table holds an entry count at +4 and the entry array at +0. */ extern "C" void *findGartSetEntry(const char *name, void *table) {
    /* Find a 0xC-byte table entry by case-insensitively matching its name string. */
    s32 offset = 0;
    s32 index = 0;
    while (index < *(s32 *)((u8 *)table + 4)) {
        if (stricmp(*(const char **)(*(u32 *)table + offset), name) == 0) {
            return (void *)(*(u32 *)table + index * 0xC);
        }
        offset += 0xC;
        index++;
    }
    return NULL;
}
#pragma pop
extern "C" {
char *gameStrrchr(char *, int);
char *strcpy(char *, const char *);
char *strchr(const char *, int);
s32 FileOpenSecondary(const char *);
void closeFileHandle(s32 *);
__declspec(section ".sdata") extern char sTxtExt[5];
extern char sTableInfoFmt[];
}
#pragma dont_inline on
#pragma scheduling invalid_target
/* Dump an object's four data tables (+0x2C/+0x30/+0x34/+0x3C) to a text file: swap the object's +5 name's extension to ".txt", open it with FileOpenSecondary, write the "table info" header, dump each table, write "end" and close. */ extern "C" void dumpObjectTables(void *object) {
    /* Replace an object's name extension with ".txt", resolve it, apply loaded data to sub-objects at +0x2C/+0x30/+0x34/+0x3C, and release the handle. */
    strcpy(gameStrrchr((char *)object + 5, '.'), sTxtExt);
    char *name = (char *)object;
    name += 5;
    if (strchr(name, '/') != 0)
        name = strchr(name, '/') + 1;
    s32 file = FileOpenSecondary(name);
    if (file != -1) {
        File_writef(file, sTableInfoFmt, 1);
        dumpArtTable(*(void **)((u8 *)object + 0x2C), file);
        dumpExtendedTextEntries(*(void **)((u8 *)object + 0x30), file);
        dumpTextSizeTable(*(void **)((u8 *)object + 0x34), file);
        dumpGartSetTable(*(void **)((u8 *)object + 0x3C), (const char *)file);
        File_writef(file, sEndMarker);
        closeFileHandle(&file);
    }
}
#pragma scheduling on
#pragma dont_inline reset
/* Toggle this named resource object's enabled flag (byte at +4); getter is getObjectEnabled. */ extern "C" void toggleObjectEnabled(void *object) {
    /* Toggle the boolean "enabled" flag (byte at offset 4) of this object. */
    bool *enabled = (bool *)((u8 *)object + 4);
    *enabled = !*enabled;
}

/* Return this object's "enabled" boolean flag (the byte at offset 4);
 * counterpart of toggleObjectEnabled. */
extern "C" u8 getObjectEnabled(void *obj) { return ((u8 *)obj)[4]; }

extern "C" s32 PumpAndPopPointerEvent(void *);
extern "C" void queueColoredQuad(s32, f32, f32, f32, f32);
extern "C" __declspec(section ".data") f32 s_floatEpsilon;
extern "C" f32 __fabsf(f32);
extern "C" f32 lbl_80561614;
extern "C" f32 lbl_8056161C;
extern "C" f32 lbl_80561618;
extern "C" f32 lbl_80561620;
extern "C" f32 lbl_80561624;
extern "C" char sCoordPairFormat[];
extern "C" void fn_8014862C(void *arg0) {
    struct Table {
        void *data;
        s32 count;
        s32 cap;
        void *end;
    };
    struct ParentObj {
        const char *name;
        f32 x;
        f32 y;
        u32 pad;
    };
    struct Handler {
        virtual void onDrag(f32 *delta, void *parent);
        virtual s32 getSelectedColor();
        virtual s32 getNormalColor();
        virtual void onClick();
        virtual const char *getLabel();
    };
    struct WidgetEntry {
        f32 x;
        f32 y;
        f32 w;
        f32 h;
        ParentObj *parent;
        Handler *handler;
    };
    struct Item28 {
        const char *name;
        f32 x;
        f32 y;
        u32 unk0C;
        f32 w;
        f32 h;
        u32 pad[4];
    };
    struct Item1C {
        const char *name;
        f32 x;
        f32 y;
        u32 unk0C;
        f32 w;
        f32 h;
        u32 color;
    };
    struct Cur {
        WidgetEntry *cur;
        WidgetEntry *sel;
        u8 flag;
        u8 pad[3];
        Table *tab;
        f32 x10;
        f32 y14;
    };
    struct Obj {
        u8 pad[4];
        u8 en;
        u8 p[39];
        Table *t2c;
        u8 pad2[4];
        Table *t34;
        u8 q[0x14];
        Cur *cur;
    };
    struct PointerEvent {
        s32 type;
        f32 x;
        f32 y;
        u32 buttons;
        u32 pad;
    };
    struct StackPtrArray {
        void **data;
        s32 count;
        s32 cap;
        inline StackPtrArray(void **buf, s32 c) : data(buf), cap(c), count(0) {}
        inline ~StackPtrArray() { data = 0; count = 0; cap = 0; }
        inline void push(void *p) { data[count++] = p; }
    };
    struct Picker {
        static inline WidgetEntry *pick(Cur *cur, f32 px, f32 py) {
            ParentObj defaultParent;
            defaultParent.x = 0.0f;
            defaultParent.y = 0.0f;
            void *candBuf[10];
            StackPtrArray cand(candBuf, 10);
            for (s32 i = 0; i < cur->tab->count; i++) {
                WidgetEntry *e = &((WidgetEntry *)cur->tab->data)[i];
                if (e->handler != 0) {
                    ParentObj *pr = e->parent ? e->parent : &defaultParent;
                    f32 x0 = e->x + pr->x;
                    if (px >= x0 && px < x0 + e->w) {
                        f32 y0 = e->y + pr->y;
                        if (py >= y0 && py < y0 + e->h) {
                            cand.push(e);
                        }
                    }
                }
            }
            if (cand.count >= 1) {
                return (WidgetEntry *)cand.data[0];
            }
            return 0;
        }
    };

    Obj *obj = (Obj *)arg0;
    if (obj->en == 0) {
        return;
    }

    PointerEvent sbuf;
    while (PumpAndPopPointerEvent(&sbuf) != 0) {
        Cur *cur = obj->cur;
        FloatPair80145A24 pos = pointerSampleToScreen(&sbuf);
        if (cur->cur != 0) {
            if (sbuf.buttons & 1) {
                f32 delta[2];
                delta[0] = pos.first - cur->x10;
                delta[1] = pos.second - cur->y14;
                if ((f32)__fabs(delta[0]) > s_floatEpsilon || (f32)__fabs(delta[1]) > s_floatEpsilon) {
                    cur->flag = 1;
                }
                WidgetEntry *w = cur->cur;
                w->handler->onDrag(delta, w->parent);
            } else {
                if (cur->flag == 0 && sbuf.type == 1) {
                    cur->cur->handler->onClick();
                }
                cur->cur = 0;
            }
        } else {
            WidgetEntry *pick = Picker::pick(cur, pos.first, pos.second);
            cur->sel = pick;
            if (pick != 0 && pick->handler != 0 && sbuf.type == 0) {
                cur->cur = pick;
                cur->flag = 0;
            }
        }
        cur->x10 = pos.first;
        cur->y14 = pos.second;
    }

    {
        Cur *cur = obj->cur;
        for (s32 i = 0; i < cur->tab->count; i++) {
            WidgetEntry *e = &((WidgetEntry *)cur->tab->data)[i];
            if (e->parent != 0 && cur->cur != 0 && e->parent == cur->cur->parent) {
                continue;
            }
            s32 color;
            if (e == cur->sel) {
                color = e->handler->getSelectedColor();
            } else {
                color = e->handler->getNormalColor();
            }
            if (e->parent != 0) {
                f32 y = gameYToScreenY(e->parent->y + e->y);
                f32 x = gameXToScreenX(4, e->parent->x + e->x);
                queueColoredQuad(color, x, y, e->w, e->h);
            } else {
                f32 y = gameYToScreenY(e->y);
                f32 x = gameXToScreenX(4, e->x);
                queueColoredQuad(color, x, y, e->w, e->h);
            }
            const char *label = e->handler->getLabel();
            if (label != 0) {
                if (e->parent == 0) {
                    f32 y = gameYToScreenY(e->y);
                    f32 x = gameXToScreenX(4, e->x);
                    ((void (*)(s32, s32, const char *, f32, f32, f32, ...))drawScaledText)(
                        -1, 9, (const char *)&sPercentSStr, 0.6f, x, y, label);
                } else if (e == cur->sel) {
                    f32 y = gameYToScreenY((e->y + e->parent->y) - 10.0f);
                    f32 x = gameXToScreenX(4, e->x + e->parent->x);
                    ((void (*)(s32, s32, const char *, f32, f32, f32, ...))drawScaledText)(
                        -1, 12, (const char *)&sPercentSStr, 0.6f, x, y, label);
                    f32 by = gameYToScreenY(60.0f);
                    f32 bx = gameXToScreenX(4, 20.0f);
                    queueColoredQuad(0x40000000, bx, by, 150.0f, 15.0f);
                    f32 ty = gameYToScreenY(60.0f);
                    f32 tx = gameXToScreenX(4, 20.0f);
                    ((void (*)(s32, s32, const char *, f32, f32, f32, ...))drawScaledText)(
                        -1, 9, (const char *)&sPercentSStr, 0.6f, tx, ty, e->parent->name);
                }
            }
        }
    }

    for (s32 i = 0; i < obj->t2c->count; i++) {
        Cur *cur = obj->cur;
        Item28 *e = &((Item28 *)obj->t2c->data)[i];
        s32 flag = 1;
        if (cur->sel != 0 && e == (Item28 *)cur->sel->parent) {
            flag = 0;
        }
        s32 color = flag ? 0x70FFFFFF : 0xC0FFFFFF;
        f32 y = gameYToScreenY(e->y);
        f32 x = gameXToScreenX(4, e->x);
        queueColoredQuad(color, x, y, e->w, e->h);
        if (cur->cur != 0 && e == (Item28 *)cur->cur->parent) {
            f32 by = gameYToScreenY(e->y - 15.0f);
            f32 bx = gameXToScreenX(4, e->x);
            queueColoredQuad(0x40000000, bx, by, 100.0f, 15.0f);
            f32 ty = gameYToScreenY(e->y - 15.0f);
            f32 tx = gameXToScreenX(4, e->x);
            ((void (*)(s32, s32, const char *, f32, f32, f32, ...))drawScaledText)(
                -1, 9, sCoordPairFormat, 0.6f, tx, ty, e->x, e->y, e->w, e->h);
        }
    }

    for (s32 i = 0; i < obj->t34->count; i++) {
        Cur *cur = obj->cur;
        Item1C *e = &((Item1C *)obj->t34->data)[i];
        s32 flag = 1;
        if (cur->sel != 0 && e == (Item1C *)cur->sel->parent) {
            flag = 0;
        }
        s32 color = flag ? ((e->color & 0x00FFFFFF) | 0x70000000) : 0xC0FFFFFF;
        f32 y = gameYToScreenY(e->y);
        f32 x = gameXToScreenX(4, e->x);
        queueColoredQuad(color, x, y, e->w, e->h);
        if (cur->cur != 0 && e == (Item1C *)cur->cur->parent) {
            f32 by = gameYToScreenY(e->y - 15.0f);
            f32 bx = gameXToScreenX(4, e->x);
            queueColoredQuad(0x40000000, bx, by, 100.0f, 15.0f);
            f32 ty = gameYToScreenY(e->y - 15.0f);
            f32 tx = gameXToScreenX(4, e->x);
            ((void (*)(s32, s32, const char *, f32, f32, f32, ...))drawScaledText)(
                -1, 9, sCoordPairFormat, 0.6f, tx, ty, e->x, e->y, e->w, e->h);
        }
    }
}

/* Destroy a baseline object: reset its vtable, release the three item tables at +0x14/+0x10/+0xC, delete the thread system it owns when the flag at +4 is set, and free the object when deleting. */ extern "C" void *destroyBaseline(void *object, s32 deleting) {
    /* Destroy this object: reset vtable, tear down subobjects, delete threads if owned, and optionally free. */
    if (object != 0) {
        *(void **)object = &lbl_8032D1D8;
        releaseBoxCmdTable((u8 *)object + 0x14);
        releaseItemList1((u8 *)object + 0x10);
        releaseItemList0((u8 *)object + 0xC);
        if (*((u8 *)object + 4) != 0)
            deleteThreads__6SystemFv((u8 *)object + 8);
        if (deleting > 0)
            fn_80128668(object);
    }
    return object;
}

extern "C" void releaseBoxCmdTable(void *);
/* Release the box_cmd item table an object holds at the given slot (+0x14 of the baseline object): free its record array, clear the header, free the table block, empty the slot. */ extern "C" void releaseBoxCmdTable(void *slot) {
    /* ReleaseItemTable: tears down the item table an object holds in the slot it
     * is given -- the member at +0x14 of the "baseline" object fn_80146C2C builds
     * (its "box_cmd" table), released by that object's destructor destroyBaseline.
     * The record array is the table's "end" field: unlike the tables released by
     * releaseNamedItemTable(), it was allocated whole by operatorNewArray() instead of being
     * carved out of a block with a 0x10-byte header, so it is freed as it stands
     * (freeNewArrayBlock frees an array block).  The table's header is then cleared and
     * the table block itself (from operatorNew) is freed (fn_80128668 frees an
     * object block), leaving the slot empty. */
    NamedItemTable80145FEC *table = *(NamedItemTable80145FEC **)slot;
    if (table != NULL) {
        if (table != NULL) {
            freeNewArrayBlock((s32)table->end);
            if (table != NULL) {
                table->data = NULL;
                table->count = 0;
                table->size = 0;
            }
            fn_80128668(table);
        }
        *(void **)slot = NULL;
    }
}

extern "C" void releaseItemList1(void *);
/* Release the list1 item table held at *slot: free its item block, clear the header, free the table and null the slot. */ extern "C" void releaseItemList1(void *slot) {
    /* Release the object stored at *arg0: free its resource handle, clear its
       header fields, free the object, and null the slot. */
    void *object = *(void **)slot;
    if (object != NULL) {
        if (object != NULL) {
            freeNewArrayBlock(((s32 *)object)[3]);
            if (object != NULL) {
                ((s32 *)object)[0] = 0;
                ((s32 *)object)[1] = 0;
                ((s32 *)object)[2] = 0;
            }
            fn_80128668(object);
        }
        *(void **)slot = NULL;
    }
}

extern "C" void releaseItemList0(void *);
/* Release the "list0" item table an object holds at the given slot (+0xC of the
   baseline object): free its record array, clear the header, free the table block
   and empty the slot. The redundant inner null check is the inlined destructor's
   own guard, so it stays. */
extern "C" void releaseItemList0(void *listSlot) {
    NamedItemTable80145FEC *table = *(NamedItemTable80145FEC **)listSlot;
    if (table != NULL) {
        if (table != NULL) {
            freeNewArrayBlock((s32)table->end);
            if (table != NULL) {
                table->data = NULL;
                table->count = 0;
                table->size = 0;
            }
            fn_80128668(table);
        }
        *(void **)listSlot = NULL;
    }
}

extern "C" void deleteThreads__6SystemFv(void *system) {
    /* If this system owns a thread object, destroy it (deleting storage) and
     * clear the slot. The redundant null check matches the original. */
    ThreadObject80144F40 *thread = *(ThreadObject80144F40 **)system;
    if (thread) {
        if (thread)
            thread->destroy(1);
        *(ThreadObject80144F40 **)system = 0;
    }
}

#pragma push
#pragma scheduling on
#pragma dont_inline on
/* Refresh a UI screen's contents: when it has a handler at +8, walk its three element
   lists: 0xC-byte art records resolved through the handler and forwarded to drawUiFrameArtSet,
   12-byte records via hudDrawWidgetPair, and 8-byte text records via setUiText with the "%s"
   format, updating each element in turn. The second parameter is required but ignored. */
extern "C" void refreshUiScreenElements(void *uiScreen, void *unused) {
    struct ScreenHandler {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual s32 v3(u32);
        virtual void *v4(u32);
    };
    struct ArtRecord { u32 id; u32 field4; u32 field8; };
    struct TextRecord { u32 id; u32 arg; };
    struct ArtList { ArtRecord *data; s32 count; };
    struct TextList { TextRecord *data; s32 count; };
    u8 *screen = (u8 *)uiScreen;
    s32 i;
    s32 artOffset;
    u8 *artRecord;
    s32 artIndex;
    #pragma unused(unused)
    if (*(ScreenHandler **)(screen + 8) != 0) {
        artIndex = 0;
        artOffset = 0;
        while (artIndex < *(s32 *)(*(u8 **)(screen + 0x14) + 4)) {
            artRecord = *(u8 **)(*(u8 **)(screen + 0x14)) + artOffset;
            void *resource = (*(ScreenHandler **)(screen + 8))->v4(*(u32 *)(artRecord + 4));
            s32 found = (*(ScreenHandler **)(screen + 8))->v3(*(u32 *)artRecord);
            if (found != 0 && resource != 0)
                drawUiFrameArtSet((void *)found, *(s32 *)(artRecord + 8), (s32)resource);
            artOffset += 0xC;
            artIndex++;
        }
        for (i = 0; i < (*(ArtList **)(screen + 0x10))->count; i++) {
            ArtRecord *e = &(*(ArtList **)(screen + 0x10))->data[i];
            hudDrawWidgetPair(*(ScreenHandler **)(screen + 8), e->id, e->field4, e->field8);
        }
        for (i = 0; i < (*(TextList **)(screen + 0xC))->count; i++) {
            TextRecord *e = &(*(TextList **)(screen + 0xC))->data[i];
            setUiText(*(ScreenHandler **)(screen + 8), e->id, (const char *)&sPercentSStr, e->arg);
        }
    }
}
#pragma pop

/* No-op default implementation: the last of the five unimplemented virtual
 * stubs uiClassNoopVirtual / uiClassFalseQueryStub / uiClassFalseQueryStub2 / uiClassNoopStub / uiClassEmptyStub
 * that sit between this file's 2D-drawing helpers (drawPaneQuad .. popScreenOffset)
 * and the adapter sub-object's virtuals (getInvalidMenuItemValue .. adapterSubobjectNoopDtor, vtable
 * sAdapterVtable).  Nothing calls it by name, so it runs only when reached
 * through the pointer table its entry sits in. */
/* Empty no-op virtual stub, last of the five unimplemented uiClass stubs; runs only when reached through the vtable pointer table. */ extern "C" void uiClassEmptyStub(void) {

}

extern "C" s32 getInvalidMenuItemValue(void) {
    /* Sentinel for "no menu item selected": returns -1 so callers can tell an
       invalid index from a real one (companion of getDisabledMenuItemColor). */
    return -1;
}

/* Opaque mid-grey ARGB, the colour menu code uses for disabled entries. */
#define DISABLED_ITEM_COLOR 0xFF808080
/* Return the disabled-menu-item colour: opaque mid-grey (ARGB 0xFF808080). */
/* Returns the disabled-menu-item colour: opaque mid-grey (ARGB 0xFF808080). */ extern "C" s32 getDisabledMenuItemColor(void) {
    return DISABLED_ITEM_COLOR;
}

