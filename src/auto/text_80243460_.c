// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <string.h>
extern void fn_80241354(void*);
extern s32 lbl_803428B0[][16][3];
/* One row of the menu table: one of 16 selectable items.
 * field 0 is the item's label (a char *, 0 when unused), field 1 its width
 * in grid cells and field 2 its kind (1 label, 2/5 text field, 3 back, 4 action). */
typedef struct MenuTableEntry {
    /* 0x00 */ char *label;
    /* 0x04 */ s32 width;
    /* 0x08 */ s32 kind;
} MenuTableEntry;
/* The whole menu table: 5 groups (pages) of 16 entries each. */
typedef MenuTableEntry MenuTable[5][16];
/* The table under its entry type. */
#define MENU_TABLE (*(MenuTable *)lbl_803428B0)

/* Input codes a menu list handles. The arrows are the Windows virtual-key codes
 * with a 0x100 base; Return and Escape keep their plain ASCII codes.
 * Left/right walk the 16 entries of the current group, up/down switch groups. */
enum {
    MENU_KEY_RETURN = 0xD,
    MENU_KEY_ESCAPE = 0x1B,
    MENU_KEY_LEFT = 0x125,
    MENU_KEY_UP = 0x126,
    MENU_KEY_RIGHT = 0x127,
    MENU_KEY_DOWN = 0x128
};

/* The menu list widget the functions in this file drive. */
typedef struct MenuListObject {
    /* 0x00 */ void *vtable;
    /* 0x04 */ u8 pad_04[0x10];
    /* 0x14 */ s32 field_14;
    /* 0x18 */ char *text;     /* string the player is typing in */
    /* 0x1C */ s32 textLimit;  /* its buffer size, at most 11 */
    /* 0x20 */ void *font;     /* gText font block, loaded by loadFontTexture */
    /* 0x24 */ void *image;    /* image handle, loaded by gxGetImageArt */
    /* 0x28 */ u8 edited;
    /* 0x29 */ u8 toggle;      /* flips between the two labels of a 2-char entry */
    /* 0x2C */ s32 groupIndex; /* menu table group (page) the cursor is on */
    /* 0x30 */ s32 entryIndex; /* entry of that group the cursor is on */
    /* 0x34 */ s32 field_34;
} MenuListObject;
extern char sMenuListVTable[];
s32 getMenuTableEntryCount(s32);
extern s32 MenuList_GetTextLength(void *);
extern void screenToCentered(float *, float *, int, int);
extern void computeHighlightPulse(signed char *, float *, long, long);
extern void drawSolidRect(void *, float, float, float, float, float);
extern void drawTextLine(char *, s32, s32, s32, float, float, float, float, float);
extern double getActiveTimeSeconds(void);
extern double fmodThunk(double, double);
extern float lbl_80563798, lbl_8056379C, lbl_805637A0, lbl_805637A4;
extern float lbl_805637A8, lbl_805637AC, lbl_805637B0, lbl_805637B4, lbl_805637B8;
extern float lbl_805637BC, lbl_805637C0, lbl_805637C4, lbl_805637D0;
extern float lbl_805637D4, lbl_805637D8, lbl_805637DC, lbl_805637E0;
extern float lbl_805637E4;
extern double lbl_805637C8, lbl_805637E8;

/* This-adjusting virtual thunk: the received this is the music-roll widget's base
 * subobject at +0x10; recover the owning object and tail-call its key handler
 * fn_80241354, which moves the selected record on LEFT/RIGHT. */
void handleMRollKeyFromChild(void* subObject) {
    fn_80241354((u8*)subObject - 0x10);
}

extern void renderMrollStrip(void*);
/* Vtable callback for the music-roll widget: `child` points 0x10 into the owning
 * object, so recover its base before delegating to the mroll renderer renderMrollStrip. */
/* Vtable callback: recovers the owning mroll object base (childPtr is 0x10 into it) and delegates to the mroll renderer. */ void drawMRollFromChild(void* childPtr) {
    renderMrollStrip((u8*)childPtr - 0x10);
}

extern void MRollCarIcon_deletingDestructor(void*);
/* Destructor thunk for MRollCarIcon: `child` points 0x10 into the object (a secondary
 * base); recover the MRollCarIcon base and tail-call its destructor MRollCarIcon_deletingDestructor.
 * The delete flag passes through to it in r4 from our caller. */
/* Secondary-base destructor thunk: recovers the MRollCarIcon base (child-0x10) and tail-calls its deleting destructor; delete flag passes through in r4. */ void MRollCarIcon_deletingDestructorThunk(void* child) {
    MRollCarIcon_deletingDestructor((u8*)child - 0x10);
}

#pragma dont_inline on
/* Count the used entries in a menu-table group: entries up to the first one
 * with a null label (at most 16). */
s32 getMenuTableEntryCount(s32 group) {
    #pragma scheduling 603
    MenuTableEntry *entry = MENU_TABLE[group];
    s32 count = 0;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (entry->label == 0) break;
        count++;
        entry++;
    }
    return count;
}

/* MenuTable_OffsetOfEntry: return the cumulative horizontal offset (in grid
 * cells) of a menu entry -- the sum of the `width` fields of entries 0 through
 * entryIndex-1 in the given menu-table group (see MenuTableEntry/MENU_TABLE above).
 * MenuList_MoveCursor uses it to keep the cursor at the same offset when it moves
 * to another group. */
s32 getMenuTableEntryOffset(s32 entryIndex, s32 group) {
    MenuTableEntry *entries = (MenuTableEntry *)((s32 *)lbl_803428B0 + group * 48);
    s32 offset = 0;
    s32 i;
    for (i = 0; i < entryIndex; i++) {
        offset += entries[i].width;
    }
    return offset;
}
/* MenuTable_EntryAtOffset: given a cumulative horizontal offset (the sum of
 * entry widths before the cursor, from MenuTable_OffsetOfEntry) within a menu
 * group, find the entry whose width range contains it, falling back to the
 * last entry that has a nonzero width. */
/* Finds the menu-table entry whose cumulative width range contains the given offset, falling back to the last entry with a nonzero width. */ s32 getMenuTableEntryAtOffset(s32 offset, s32 group) {
    s32 width;
    s32 startOffset = 0;
    s32 lastEntry = 0;
    s32 entry = 0;
    s32 endOffset;
    for (entry = 0; entry < 16; entry++) {
        width = MENU_TABLE[group][entry].width;
        endOffset = startOffset + width;
        if (width > 0) lastEntry = entry;
        if (offset >= startOffset && offset < endOffset) return entry;
        startOffset = endOffset;
    }
    return lastEntry;
}
#pragma unroll reset

/* Whether entryIndex names an entry of the menu table's group -- 0 through
 * the group's entry count inclusive, so one past the last entry passes too. */
s32 isMenuTableEntryIndexValid(s32 entryIndex, s32 group) {
    s32 valid = 0;
    if (entryIndex >= 0 && entryIndex <= getMenuTableEntryCount(group)) valid = 1;
    return valid;
}

/* Menu cursor hold: the group/entry the cursor rested on when it last moved,
 * -1/-1 when there is nothing to hold on to (kept by MenuList_MoveCursor). */
__declspec(section ".sdata") extern s32 lbl_8055BE0C; /* s_cursorHoldGroup */
__declspec(section ".sdata") extern s32 lbl_8055BE10; /* s_cursorHoldEntry */
#define s_cursorHoldGroup lbl_8055BE0C
#define s_cursorHoldEntry lbl_8055BE10
extern s32 updateUiAnimationClock(s32);
extern s32 getMenuTableEntryOffset(s32, s32);
extern s32 getMenuTableEntryAtOffset(s32, s32);
extern s32 isMenuTableEntryIndexValid(s32, s32);
#pragma push
#pragma use_lmw_stmw off
/* Move the menu cursor: entryDelta steps through the entries of the current
 * group and groupDelta between the five groups, both wrapping. Switching
 * groups keeps the same cumulative entry width and swaps the remembered hold
 * entry so stepping back restores the old entry. Returns 1 (and refreshes the
 * menu timer through updateUiAnimationClock) when the cursor moved. */
s32 moveMenuCursor(s32 *entryIndex, volatile s32 *groupIndex, s32 entryDelta, s32 groupDelta) {
    s32 oldEntry = *entryIndex;
    s32 oldGroup = *groupIndex;
    s32 newGroup = oldGroup + groupDelta;
    s32 entry, newCount, current;
    s32 oldCount;
    if ((*groupIndex = newGroup) < 0) *groupIndex = 4;
    else if (newGroup > 4) *groupIndex = 0;
    if (*groupIndex != oldGroup) {
        /* the entry widths the cursor covered in the old group choose its entry here */
        entry = getMenuTableEntryAtOffset(getMenuTableEntryOffset(*entryIndex, oldGroup), *groupIndex);
        newCount = getMenuTableEntryCount(*groupIndex);
        oldCount = getMenuTableEntryCount(oldGroup);
        if (oldCount != newCount) {
            if (isMenuTableEntryIndexValid(s_cursorHoldGroup, *groupIndex) && *entryIndex == s_cursorHoldEntry) {
                /* take the entry saved for this group and leave ours behind */
                entry = s_cursorHoldGroup;
                s_cursorHoldGroup = s_cursorHoldEntry;
                s_cursorHoldEntry = entry;
            } else {
                s32 leftEntry = *entryIndex;
                s_cursorHoldEntry = entry;
                s_cursorHoldGroup = leftEntry;
            }
        } else {
            /* both groups hold the same entries, so there is nothing to remember */
            s_cursorHoldEntry = -1;
            s_cursorHoldGroup = -1;
        }
        *entryIndex = entry;
    }
    current = *entryIndex + entryDelta;
    *entryIndex = current;
    if (current < 0) *entryIndex = getMenuTableEntryCount(*groupIndex) - 1;
    else if (*entryIndex > getMenuTableEntryCount(*groupIndex) - 1) *entryIndex = 0;
    if (*entryIndex != s_cursorHoldEntry) {
        s_cursorHoldGroup = -1;
        s_cursorHoldEntry = -1;
    }
    if (oldEntry != *entryIndex || oldGroup != *groupIndex) {
        updateUiAnimationClock(0);
        return 1;
    }
    return 0;
}
#pragma pop
// Remove a trailing '_' marker from the end of a string, if present.
/* Remove a trailing '_' placeholder marker from the end of a string, if present. */ void trimTrailingPlaceholder(char *str) {
    s32 len = strlen(str);
    if (len > 0) {
        u8 *end = (u8 *)((u32)len + (u32)str);
        if ((s32)end[-1] == '_') end[-1] = 0;
    }
}

__declspec(section ".sdata") extern char lbl_8055BE14[];
/* Appends the "_" placeholder suffix to a menu text buffer in place, unless it already ends in '_' or lacks room (capacity is a pointer-sized buffer size); truncates to fit. */
/* Append the "_" placeholder suffix to a menu text buffer in place, unless it already ends in '_' or the numeric capacity (passed as a pointer) has no room; truncates the copy to fit. */ void appendTextPlaceholder(char *text, char *capacityValue) {
#define kPlaceholderSuffix lbl_8055BE14
    register int textLength = strlen(text);
    register char *cursor = text;
    register char *suffix;

    if (textLength != 0) {
        if (text[textLength - 1] == '_') goto done;
    }
    if (textLength + 1 >= (s32)capacityValue) goto done;

    suffix = kPlaceholderSuffix;
    goto scan_test;

scan_body:
    capacityValue = (char *)(capacityValue - 1);
    cursor += 1;

scan_test:
    if (*cursor != 0) goto scan_body;
    if ((s32)capacityValue <= 0) goto done;
    goto copy_body;

copy_check:
    capacityValue = (char *)(capacityValue - 1);
    if ((s32)capacityValue > 0) goto copy_body;
    cursor[-1] = 0;
    goto done;

copy_body:
    while ((*cursor++ = *suffix++) != 0) goto copy_check;

done:
    return;
#undef kPlaceholderSuffix
}

#pragma scheduling 603
/* MenuList_Init: initialize a menu-list object: install the vtable
 * (sMenuListVTable), store the text buffer and its capacity (clamped to 0xB),
 * clear the cursor fields, and enable the two-label toggle (toggle=1, edited=0). */
void initMenuList(MenuListObject *menuList, char *text, s32 textLimit) {
#define kMenuListVTable sMenuListVTable
    s32 clampedLimit = 0xB;
    volatile s32 *textLimitField = &menuList->textLimit;
    menuList->text = text;
    menuList->vtable = kMenuListVTable;
    menuList->field_14 = 0;
    *textLimitField = textLimit;
    if (textLimit <= 0xB)
        clampedLimit = textLimit;
    *textLimitField = clampedLimit;
    menuList->field_34 = 0;
    menuList->entryIndex = 0;
    menuList->groupIndex = 0;
    menuList->toggle = 1;
    menuList->edited = 0;
#undef kMenuListVTable
}
#pragma scheduling on

extern s32 loadFontTexture(s32);
extern s32 gxGetImageArt(s32);
extern void Abend_Log(const char *, ...);
extern s32 getLocalizedText(const char *);
#pragma push
#pragma use_lmw_stmw off
#pragma optimize_for_size on
#pragma pool_data on
void fn_80243A38(void *arg0) {
    char *globalBase = (char *)lbl_803428B0;
    s32 *base;
    s32 *entry;
    s32 group;
    s32 i;

    *(s32 *)((u8 *)arg0 + 0x20) = loadFontTexture((s32)(globalBase + 0x3C0));
    *(s32 *)((u8 *)arg0 + 0x24) = gxGetImageArt((s32)(globalBase + 0x3CC));
    if (*(s32 *)((u8 *)arg0 + 0x24) == 0)
        Abend_Log(globalBase + 0x3D8);
    appendTextPlaceholder(*(char **)((u8 *)arg0 + 0x18), *(char **)((u8 *)arg0 + 0x1C));

    base = (s32 *)globalBase;
    group = 0;
    do {
        entry = base;
        i = 0;
        while (i < getMenuTableEntryCount(group)) {
            switch (entry[2]) {
            case 3:
                if (entry[0] == 0 || strlen((char *)entry[0]) < 1)
                    entry[0] = getLocalizedText(globalBase + 0x3FC);
                break;
            case 2:
                if (entry[0] == 0 || strlen((char *)entry[0]) < 1)
                    entry[0] = getLocalizedText(globalBase + 0x410);
                break;
            case 5:
                if (entry[0] == 0 || strlen((char *)entry[0]) < 1)
                    entry[0] = getLocalizedText(globalBase + 0x420);
                break;
            default:
                break;
            }
            entry += 3;
            i++;
        }
        group++;
        base += 48;
    } while (group < 5);
}
#pragma optimize_for_size reset
#pragma pop
extern s32 releaseFontBlock(char *);
extern s32 releaseImageArt(char *);
/* MenuList_ReleaseResources: the menu list widget's release method (vtable
 * sMenuListVTable slot +0x10, the counterpart of the load in fn_80243A38).
 * Drops the '_' marker left on the text the player typed and gives back the
 * image handle and the gText font block the widget loaded, clearing both. */
void menuListReleaseResources(void *arg0) {
    MenuListObject *menuList = (MenuListObject *)arg0;
    trimTrailingPlaceholder(menuList->text);
    releaseImageArt(menuList->image);
    menuList->image = 0;
    releaseFontBlock(menuList->font);
    menuList->font = 0;
}

extern s32 fn_80128668(void);
extern void markChildWidgetDirty(void);
extern s32 releaseFontBlock(char*);
extern s32 releaseImageArt(char*);
extern char sMenuListVTable[];
/* Scalar deleting destructor for MenuListObject (sMenuListVTable slot +0x8): free the non-null object through the pool allocator when deleteFlag is positive, then return it. */ s32 MenuList_deletingDestructor(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Widget-wrapper vtable slot that forwards to the helper marking the wrapped VfWidget dirty. */ void markWrappedWidgetDirtyThunk(void) {
    /* Widget-wrapper vtable method: forward to the helper that marks the wrapped VfWidget dirty. */
    markChildWidgetDirty();
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_80243C1C(void *arg0)
{
    MenuListObject *menu = (MenuListObject *)arg0;
    float baseX;
    float baseY;
    float pulseScale;
    s32 pulseColor;
    u8 pulseFlag;
    char buffer[32];
    u32 selected;
    s32 (*rowPtr)[16][3];
    s32 *entry;
    char *str;
    s32 page;
    s32 row;
    s32 col;
    s32 textColor;
    float curY;
    float curX;
    s32 kind;
    float textScale;
    s32 left;
    char *dst;
    s32 rectColor;
    float dx;
    float dy;
    float inputX;
    float inputY;
    s32 limit;
    s32 len;
    s32 maxIdx;
    s32 blinkOn;
    s32 idx;
    s32 drawCursor;

    screenToCentered(&baseX, &baseY, *(s32 *)((u8 *)arg0 + 4), *(s32 *)((u8 *)arg0 + 8));

    page = 0;
    do {
        rowPtr = lbl_803428B0;
        row = 0;
        do {
            entry = (*rowPtr)[0];
            curX = baseX;
            curY = baseY - 38.0f * (float)row;
            col = 0;
            do {
                selected = 0;
                if (row == menu->groupIndex && col == menu->entryIndex) {
                    selected = 1;
                }
                str = (char *)entry[0];
                if (str != 0) {
                    if (entry[2] == 1) {
                        textScale = 0.6f;
                    } else {
                        textScale = 0.45f;
                    }
                    textColor = 0xE0FFFFFF;
                    if (selected != 0) {
                        textColor = 0xE00000FF;
                    }
                    if (entry[2] == 1 && strlen(str) == 2) {
                        buffer[0] = str[menu->toggle];
                        buffer[1] = 0;
                    } else {
                        dst = buffer;
                        left = 32;
                        while ((*dst++ = *str++) != 0) {
                            if (--left <= 0) {
                                dst[-1] = 0;
                                break;
                            }
                        }
                    }
                    pulseFlag = 0;
                    pulseScale = 0.0f;
                    if (selected != 0) {
                        pulseColor = 0;
                        computeHighlightPulse((signed char *)&pulseFlag, &pulseScale, (long)&pulseColor, 0);
                        textColor = pulseColor;
                        rectColor = 0xFFC34C05;
                    } else if (entry[2] == 1) {
                        rectColor = 0x50000000;
                    } else if ((entry[2] == 5 || entry[2] == 2) && MenuList_GetTextLength(arg0) == 0) {
                        rectColor = 0x78000000;
                        textColor = 0x28000000;
                    } else {
                        rectColor = 0x50000078;
                    }
                    if (page == 0 || (selected != 0 && pulseFlag != 0)) {
                        dx = 0.0f;
                        dy = 0.0f;
                        if (page == 1) {
                            dx = 32.0f * pulseScale;
                            dy = 38.0f * pulseScale;
                            rectColor = ((u32)pulseFlag << 24) | (rectColor & 0x00FF0000) | (rectColor & 0xFFFF);
                        }
                        drawSolidRect(
                            (void *)rectColor,
                            (1.0f + curX) - dx,
                            dy + (curY - 1.0f),
                            dx + ((curX + 32.0f * (float)entry[1]) - 2.0f),
                            (2.0f + (curY - 38.0f)) - dy,
                            0.0f
                        );
                    }
                    if (selected == (page == 1)) {
                        drawTextLine(
                            buffer,
                            (s32)menu->font,
                            textColor,
                            0x14,
                            -3.0f + (curX + 0.5f * (32.0f * (float)entry[1])),
                            curY - 19.0f,
                            textScale,
                            0.0f,
                            1.0f
                        );
                    }
                }
                col++;
                curX += 32.0f * (float)entry[1];
                entry += 3;
            } while (col < 16);
            row++;
            rowPtr++;
        } while (row < 5);
        page++;
    } while (page < 2);

    inputX = 50.0f + baseX;
    inputY = 37.0f + baseY;
    limit = menu->textLimit - 1;
    len = MenuList_GetTextLength(arg0);
    maxIdx = limit - 1;
    if (len < maxIdx) {
        maxIdx = len;
    }
    blinkOn = (float)fmodThunk(getActiveTimeSeconds(), (double)0.6f) > 0.3f;
    for (idx = 0; idx < limit; idx++) {
        drawCursor = (blinkOn && idx == maxIdx);
        textColor = -1;
        if (drawCursor) {
            textColor = 0xFF000000;
        }
        char ch[2] = {0, 0};
        ch[0] = menu->text[idx];
        if (drawCursor) {
            drawSolidRect(
                (void *)0x80FFFF00L,
                2.0f + (inputX + 23.0f * (float)idx),
                (17.0f + inputY) - 2.0f,
                4.0f + ((inputX + 23.0f * (float)(idx + 1)) - 3.0f),
                inputY - 17.0f,
                0.0f
            );
        }
        drawTextLine(
            idx < MenuList_GetTextLength(arg0) ? ch : lbl_8055BE14,
            (s32)menu->font,
            textColor,
            0x14,
            inputX + 23.0f * (0.5f + (float)idx),
            inputY,
            0.57f,
            0.0f,
            1.0f
        );
    }
}
#pragma pop
extern float getTextWidth(s32, char *, float);
extern char lbl_80342CE0[];
__declspec(section ".sdata") extern char lbl_8055BE18[];
extern float lbl_805637AC;
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Update the selected menu-list entry's text field: action, character insertion, back, or finalize. */ extern "C" void MenuList_UpdateTextEntry(void *menu) {
    struct MenuListVtbl {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22();
        virtual void onAction(); virtual void onBack();
    };
    /* Menu-list text-field update: measure the field width, then handle the
       selected entry's kind -- run the action callback (4), insert the chosen
       character/label into the typed string (1/2), go back (3), or finalize (5). */
    float spacing = 1.0f;
    s32 *entry;
    s32 charBuf[8];
    char *source;
    s32 remaining, group, index;
    char *dest;
    char ch;
    getTextWidth(*(s32 *)((u8 *)menu+0x20), lbl_80342CE0, spacing);
    entry = lbl_803428B0[*(s32 *)((u8 *)menu+0x2c)][*(s32 *)((u8 *)menu+0x30)];
    switch (entry[2]) {
    case 4:
        ((MenuListVtbl *)menu)->onAction();
        break;
    case 1:
    case 2:
        if (MenuList_GetTextLength(menu) >= *(s32 *)((u8 *)menu+0x1c)-1) ((MenuListVtbl *)menu)->onAction();
        if (MenuList_GetTextLength(menu)+1 < *(s32 *)((u8 *)menu+0x1c)) {
            trimTrailingPlaceholder(*(char **)((u8 *)menu+0x18));
            charBuf[0]=0; charBuf[1]=0; charBuf[2]=0; charBuf[3]=0;
            charBuf[4]=0; charBuf[5]=0; charBuf[6]=0; charBuf[7]=0;
            if (entry[2] == 2) {
                if (**(char **)((u8 *)menu+0x18)) {
                    source=lbl_8055BE18;
                    dest=(char *)charBuf;
                    remaining=32;
                    goto copy1_body;
copy1_check:
                    if (--remaining > 0) goto copy1_body;
                    dest[-1]=0;
                    goto copy1_done;
copy1_body:
                    while ((*dest++ = *source++) != 0) goto copy1_check;
copy1_done:;
                } else ((char *)charBuf)[0]=0;
            } else {
                source=(char *)entry[0];
                if (strlen(source)==2) {
                    ((char *)charBuf)[0]=source[*((u8 *)menu+0x29)];
                    ((char *)charBuf)[1]=0;
                } else {
                    s32 remaining2; char *dest2;
                    dest2=(char *)charBuf; remaining2=32;
                    goto copy2_body;
copy2_check:
                    if (--remaining2 > 0) goto copy2_body;
                    dest2[-1]=0;
                    goto copy2_done;
copy2_body:
                    while ((*dest2++ = *source++) != 0) goto copy2_check;
copy2_done:;
                }
            }
            s32 remaining3=*(s32 *)((u8 *)menu+0x1c);
            char *dest3=*(char **)((u8 *)menu+0x18);
            while (*dest3) { remaining3--; dest3++; }
            if (remaining3>0) {
                source=(char *)charBuf;
                goto copy3_body;
copy3_check:
                if (--remaining3 > 0) goto copy3_body;
                dest3[-1]=0;
                goto copy3_done;
copy3_body:
                while ((*dest3++ = *source++) != 0) goto copy3_check;
copy3_done:;
            }
            appendTextPlaceholder(*(char **)((u8 *)menu+0x18), *(char **)((u8 *)menu+0x1c));
            if (*(s32 *)((u8 *)menu+0x1c)==MenuList_GetTextLength(menu)+1) {
                for (group=0;group<5;group++) {
                    for (index=0;index<16;index++) {
                        if (lbl_803428B0[group][index][2]==5) {
                            *(s32 *)((u8 *)menu+0x2c)=group;
                            *(s32 *)((u8 *)menu+0x30)=index;
                            break;
                        }
                    }
                }
            }
        }
        break;
    case 3:
        ((MenuListVtbl *)menu)->onBack();
        break;
    case 5:
        if (strlen(*(char **)((u8 *)menu+0x18))>1) {
            *((u8 *)menu+0x28)=1;
            trimTrailingPlaceholder(*(char **)((u8 *)menu+0x18));
        }
        break;
    }
}
#pragma pop

extern void appendTextPlaceholder(char *, char *);
extern void trimTrailingPlaceholder(char *);
/* Backspace a menu text field: drop a trailing '_' placeholder marker, remove the
 * last character and re-append the placeholder suffix. */
void backspaceMenuTextEntry(void *menu) {
    char *text;
    trimTrailingPlaceholder(*(char **)((char *)menu + 0x18));
    text = *(char **)((char *)menu + 0x18);
    if (strlen(text) != 0) {
        int length = strlen(text);
        char *end = (char *)(length + (int)text);
        *(end - 1) = 0;
    }
    appendTextPlaceholder(*(char **)((char *)menu + 0x18), *(char **)((char *)menu + 0x1C));
}

/* Toggles the two-label flag (byte at +0x29) of this menu list. */ void toggleMenuListTwoLabelFlag(void *menu) {
    /* Toggle the two-label flag (MenuListObject.toggle at +0x29) of this menu list. */
    *(s8 *)((u8 *)menu + 0x29) = !*(u8 *)((u8 *)menu + 0x29);
}

extern s32 MenuList_GetTextLength(void *);
#pragma push
#pragma cplusplus on
/* Vtable-only view of the menu list, so slots can be called by index:
 * f22 handles Enter, f23 handles Esc while the text field is non-empty. */
struct MenuListInputVtable {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
};
/* Handle one input event for the menu list: directional events move the
 * cursor, Enter and Esc go to vtable slots f22/f23 (Esc only with text).
 * Returns 1 when the event was handled, 0 otherwise. */
/* Handle one input event for the menu list: arrow keys move the cursor, Enter and Esc go to vtable slots f22/f23 (Esc only when the text field is non-empty). Returns 1 when the event was handled, 0 otherwise. */ extern "C" s32 menuListHandleInput(void *list, s32 key) {
    switch (key) {
    case MENU_KEY_LEFT: moveMenuCursor(&((MenuListObject *)list)->entryIndex, &((MenuListObject *)list)->groupIndex, -1, 0); goto handled;
    case MENU_KEY_RIGHT: moveMenuCursor(&((MenuListObject *)list)->entryIndex, &((MenuListObject *)list)->groupIndex, 1, 0); goto handled;
    case MENU_KEY_UP: moveMenuCursor(&((MenuListObject *)list)->entryIndex, &((MenuListObject *)list)->groupIndex, 0, -1); goto handled;
    case MENU_KEY_DOWN: moveMenuCursor(&((MenuListObject *)list)->entryIndex, &((MenuListObject *)list)->groupIndex, 0, 1); goto handled;
    case MENU_KEY_RETURN:
        ((MenuListInputVtable *)list)->f22();
        goto handled;
    case MENU_KEY_ESCAPE:
        if (MenuList_GetTextLength(list) > 0) {
            ((MenuListInputVtable *)list)->f23();
            goto handled;
        }
        return 0;
    default: return 0;
    }
handled:
    return 1;
}
#pragma cplusplus off
/* MenuList_GetEdited: returns the edited flag (MenuListObject.edited at +0x28), set when the text field is finalized. */
/* MenuList_GetEdited: returns the edited flag (MenuListObject.edited at +0x28), set when the text field is finalized. */ u8 menuListGetEdited(void *menuList) {
    return ((MenuListObject *)menuList)->edited;
}

/* Return the length of the menu list's text field, not counting a trailing '_' placeholder marker. */ s32 MenuList_GetTextLength(void *list) {
    char *text = *(char **)((u8 *)list + 0x18);
    s32 len = strlen(text);
    if (len > 0 && *(s8 *)((u32)len + (u32)text - 1) == '_') len--;
    return len;
}

