#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"

extern char unlockListVTable[];
extern char lbl_80342E38[];
extern int lbl_802FA338[5];
extern int sModuleStateBlock_80498878[5];
extern char lbl_8055BE20, sEmptyItemLabel, dbgEmptyLabel;
extern void uiAnimeScriptGetSetValue(void);
extern int loadFontTexture(void *);
extern int gxGetImageArt(void *);
extern int getUnlockableCount(void);
extern int getReputationRating(void);
extern int *getUnlockableEntry(int);
extern int runDescriptorUiFlow(void *, int, int, int);
extern int sprintf(char *, const char *, ...);
extern void Abend_Log(const char *, ...);
typedef struct { int label, type, value, flags, id; } Ent2449;
typedef struct {
    int one;
    int hdr[5];
    Ent2449 e[6];
    char *p98;
    int pad9c[4];
    int spAC, spB0, spB4;
    char buf[0x80];
    int sp138, sp13C;
    int pad140[2];
    int sp148, sp14C;
} Frame2449;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Menu callback: resume the UI animation tail by clearing its suspend flag via
 * clearUiAnimeDirectionFlag (the argument is ignored); returns 1 to report it was handled. */
/* Unlockable-list menu callback (entry id 0x1B): clears the uiAnime tail suspend flag via clearUiAnimeDirectionFlag and returns 1 as handled. */ s32 unlockListResumeUiAnimeCallback(void *context) {
    clearUiAnimeDirectionFlag(context);
    return 1;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling 603
void fn_802449A0(void) {
    struct Header {
        int v[5];
    };
    struct MenuEntry {
        void *label;
        int type;
        void *value;
        int flags;
        int id;
    };
    struct UnlockList {
        void *vtable;
        int pad04[4];
        int sp14;
        int count;
        int sp1C;
        char buf[0x80];
        int spA0;
        int spA4;
        int padA8[2];
        int font;
        int icon;
    };

    struct UnlockList win;
    struct MenuEntry e[6];
    struct Header hdr;
    int one;
    int i;
    char *base = lbl_80342E38;

    win.vtable = unlockListVTable;
    win.sp14 = 0;
    win.font = loadFontTexture(base + 0xC);
    win.icon = gxGetImageArt(base + 0x18);
    win.count = getUnlockableCount();
    win.sp1C = 0;
    sprintf(win.buf, base + 0x28, getReputationRating());
    win.spA4 = 0;
    win.spA0 = 0;
    Abend_Log(base + 0x48, win.count);
    for (i = 0; i < win.count; i++) {
        int *t = getUnlockableEntry(i);
        Abend_Log(base + 0x68, i, t[0], t[1], t[2]);
    }

    one = 1;
    e[0].type = 2;
    e[0].label = base + 0x80;
    e[0].value = &one;
    e[0].flags = 0;
    e[0].id = 0;

    e[1].type = 3;
    e[1].label = &lbl_8055BE20;
    e[1].value = win.buf;
    e[1].flags = 0x80;
    e[1].id = 0;

    e[2].type = 5;
    e[2].label = base + 0x90;
    e[2].value = &win;
    e[2].flags = 0;
    e[2].id = 0;

    e[3].type = 6;
    e[3].label = &sEmptyItemLabel;
    e[3].value = (void *)unlockListResumeUiAnimeCallback;
    e[3].flags = -1;
    e[3].id = 0x1B;

    e[4].type = 8;
    e[4].label = &dbgEmptyLabel;
    e[4].value = (void *)uiAnimeScriptGetSetValue;
    e[4].flags = 2;
    e[4].id = 0;

    {
        register int *f = sModuleStateBlock_80498878;
        register int f0 = f[0];
        register int f1 = f[1];
        register int f2 = f[2];
        register int f3 = f[3];
        register int f4 = f[4];
        e[5].label = (void *)f0;
        e[5].type = f1;
        e[5].value = (void *)f2;
        e[5].flags = f3;
        e[5].id = f4;
    }

    hdr = *(struct Header *)lbl_802FA338;
    hdr.v[1] = (int)e;
    runDescriptorUiFlow(hdr.v, -999, -999, 1);

    win.vtable = unlockListVTable;
    releaseFontBlock(win.font);
    win.font = 0;
    releaseImageArt(win.icon);
    win.icon = 0;
}
#pragma pop
/* Deleting destructor of the unlockable-list window opened by fn_802449A0:
 * reinstall its vtable, release the row font (+0xB0, unl_font) and the lock
 * icon (+0xB4, unl_icon_img), clear both handles, and free the window itself
 * when freeFlag > 0.  Returns the window. */
void *UnlockList_Destructor(void *window, s32 freeFlag) {
    if (window != 0) {
        *(void **)window = unlockListVTable;
        releaseFontBlock(*(s32 *)((char *)window + 0xB0), unlockListVTable);
        *(s32 *)((char *)window + 0xB0) = 0;
        releaseImageArt(*(s32 *)((char *)window + 0xB4));
        *(s32 *)((char *)window + 0xB4) = 0;
        if (freeFlag > 0) fn_80128668(window);
    }
    return window;
}

void loadCarClassObjects(void);
void freeCarClassObjects(void);
s32 KERNEL_GetTimeMs(void);
extern char unlockListVTable[];
/* Unlockable-list window thunk: load the car classes from "carclass.val" into
 * the class registry so car rows can resolve their display names. */
/* Thunk: load carclass.val into the car-class registry so unlock-list car rows can resolve display names. */ void UnlockList_LoadCarClasses(void) { loadCarClassObjects(); }

/* Callback that tears down the car-class search manager used for car-name
 * lookups, delegating to freeCarClassObjects (clear class cache, release the loaded
 * manager and null its global).  Pairs with UnlockList_LoadCarClasses, which loads it. */
/* Teardown callback that frees the car-class search manager via freeCarClassObjects; loaded by UnlockList_LoadCarClasses. */ void UnlockList_carClassTeardownCallback(void) { freeCarClassObjects(); }

/* The window's fields, read through these offsets; the game's symbols cannot
 * be named, so these accessors are what the code uses. */
#define unl_screen_x(w)   (*(int *)((char *)(w) + 0x04)) /* window origin, screen pixels */
#define unl_screen_y(w)   (*(int *)((char *)(w) + 0x08))
#define unl_width(w)      (*(int *)((char *)(w) + 0x0C)) /* width of a row */
#define unl_count(w)      (*(int *)((char *)(w) + 0x18)) /* entries in the list */
#define unl_top(w)        (*(int *)((char *)(w) + 0x1C)) /* index of the top row */
#define unl_font(w)       (*(int *)((char *)(w) + 0xB0)) /* "uifnt.gtx" */
#define unl_icon_img(w)   (*(int *)((char *)(w) + 0xB4)) /* "chcklock.img" */
#define UNLOCK_ROWS       3            /* rows drawn per frame */

/* Scroll-message handler of the unlockable-list window: command 0x126 moves the
 * top row up and 0x128 down, stamping KERNEL_GetTimeMs() at +0xA8 (up) / +0xAC
 * (down) so UnlockList_UpdateScrollRepeat's auto-repeat keeps the list scrolling while a direction
 * is held.  The top index is then clamped into [0, count - UNLOCK_ROWS] so a
 * full screen of rows always stays on screen.  Returns 1 when the command was
 * handled, 0 otherwise. */
s32 UnlockList_ScrollMessage(void *window, s32 command)
{
#pragma scheduling invalid_target
    s32 *topPtr = (s32 *)&unl_top(window); /* index of the top visible row */
    s32 topValue;
    s32 upperBound;
    s32 clamped;

    switch (command) {
    case 0x126: /* scroll up */
        *(s32 *)((char *)window + 0xA8) = KERNEL_GetTimeMs();
        *topPtr = *topPtr - 1;
        break;
    case 0x128: /* scroll down */
        *(s32 *)((char *)window + 0xAC) = KERNEL_GetTimeMs();
        *topPtr = *topPtr + 1;
        break;
    default:
        return 0;
    }

    topValue = *topPtr;
    upperBound = unl_count(window) - UNLOCK_ROWS;
    clamped = topValue & ((-topValue & ~topValue) >> 31); /* topValue clamped at 0 */
    if (clamped < upperBound) {
        upperBound = clamped;
    }
    *topPtr = upperBound;
    return 1;
}

/* Scroll auto-repeat.  UnlockList_ScrollMessage stamps the time (+0xA8 for a scroll-up
 * message, +0xAC for scroll-down) it last received one; the two flags the
 * update below writes (+0xA0 up, +0xA4 down) stay set for SCROLL_REPEAT_MS
 * after it, which is what keeps the list scrolling while a direction is held. */
#define SCROLL_REPEAT_MS 250 /* ms one scroll step takes before it stops */
#pragma scheduling invalid_target
/* Window update (vtable slot 0x1C) of the unlockable list: refresh its two
 * scroll auto-repeat flags.  Each direction counts as still held while the
 * clock is within SCROLL_REPEAT_MS of the time UnlockList_ScrollMessage stamped for its
 * last message (+0xA8 up, +0xAC down). */
/* Window update (vtable slot 0x1C) of the unlockable list: mark each scroll direction as still held while the clock is within SCROLL_REPEAT_MS of the timestamp UnlockList_ScrollMessage left at +0xA8 (up) / +0xAC (down), writing the flags at +0xA0 (up) / +0xA4 (down). */ void UnlockList_UpdateScrollRepeat(void *window) {
    int nowMs = KERNEL_GetTimeMs(); /* milliseconds since the clock started */
    int *repeatFlags = (int *)((char *)window + 0xA0); /* [0]/[1]: up/down held, [2]/[3]: last pressed */
    int deadline;
    deadline = repeatFlags[2] + SCROLL_REPEAT_MS;
    repeatFlags[0] = nowMs <= deadline;
    deadline = repeatFlags[3] + SCROLL_REPEAT_MS;
    repeatFlags[1] = nowMs <= deadline;
}
#pragma scheduling reset
extern void screenToCentered(float *, float *, int, int);
extern int gxGetImageWidth(int);
extern int fontGlyphHeight(int);
extern void findChassisClassType(int);
extern int getCarClassNameByType(void);
extern int stricmp(const char *, const char *);
extern char *strcpy(char *, const char *);
extern void drawTextLine(const char *, int, int, int, float, float, float, float, float);
extern void gxDrawPictureAt(int, int, float, float, float);
extern void drawFormattedTextLine(int, int, int, const char *, ...);
extern char lbl_80342F98[];
extern char lbl_8055BE28, lbl_8055BE2C, lbl_8055BE34, lbl_8055BE3C, lbl_8055BE44;
extern float lbl_80563800, lbl_80563804, lbl_80563808, lbl_8056380C, lbl_80563810, lbl_80563814, lbl_80563818, lbl_8056381C, lbl_80563820, lbl_80563824;

/* ---------------------------------------------------------------------
 * The unlockable-list window.  fn_802449A0 opens it from the strings at
 * lbl_80342E38: the layout "unlock.lyt", the font "uifnt.gtx" (handle at
 * 0xB0) and the lock icon "chcklock.img" (handle at 0xB4), with the
 * player's Game Reputation Rating (getReputationRating) in its header.
 * UnlockList_ScrollMessage scrolls the top row (0x1C) through the list and UnlockList_DrawRows
 * draws UNLOCK_ROWS of them: the unlockable's name on the left, a
 * description under it, the rating it costs and the lock icon, which
 * shows unlocked once the rating reaches the entry's requirement.
 *
 * A list entry is 0x14 bytes, getUnlockableEntry by index and getUnlockableCount of
 * them:
 *   0x00 char *type;   "car" or "track"; anything else logs the error
 *   0x04 char *name;   the object's own name, drawn as the row's label
 *   0x08 int   rating; Game Reputation Rating needed to unlock it
 *   0x0C u8    flag;   shows the icon unlocked whatever the rating is
 *
 * ------------------------------------------------------------------- */

/* The two entry types the window can describe, and what it says. */
#define unl_type_car      lbl_8055BE28 /* "car" */
#define unl_desc_car      lbl_8055BE2C /* "%s Car", with the car's display name */
#define unl_type_track    lbl_8055BE34 /* "track" */
#define unl_desc_track    lbl_8055BE3C /* "Track" */
#define unl_fmt_rating    lbl_8055BE44 /* "%d Pts" */
#define unl_err_type      lbl_80342F98 /* "Unknown unlockable type %s for %s" */

/* Row layout in pixels.  The text sizes are divided by the font's own
 * height (byte 4 of the font object) to get the drawer's scale. */
#define unl_row_step      lbl_80563824 /* 33.0 from one row to the next */
#define unl_name_dy       lbl_80563810 /* 3.0: label above the row anchor */
#define unl_desc_dy       lbl_80563814 /* 4.0: description below it */
#define unl_icon_dy       lbl_80563818 /* 2.0: icon below it */
#define unl_name_size     lbl_80563808 /* 22.0 tall label */
#define unl_desc_size     lbl_8056380C /* 20.0 tall description and rating */
#define unl_desc_div      lbl_80563804 /* 2.8: description at x + width/2.8 */
#define unl_rating_inset  lbl_80563800 /* 15.0 left of the icon */
#define unl_angle         lbl_8056381C /* 0.0: nothing is rotated */
#define unl_unit          lbl_80563820 /* 1.0: the drawers' last transform */

#define unl_name_color    0xffdfdf20   /* colour of the label */
#define unl_color_auto    (-1)         /* the drawer's default colour */
#define unl_style_row     9            /* text style of label and description */
#define unl_style_rating  10           /* text style of the "%d Pts" */
#define unl_icon_locked   2            /* "chcklock.img" frame: still locked */
#define unl_icon_open     3            /* frame: unlocked */

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma scheduling invalid_target
/* Draws the visible rows of the unlockable list: for the UNLOCK_ROWS entries
 * from the top row down, the unlockable's name, its description, the Game
 * Reputation Rating it costs and the lock icon, unlocked once the player's
 * rating reaches the entry's.  Positions and sizes are the unl_* constants
 * above; the window's own fields are the unl_* accessors. */
/* Draws the visible rows of the unlockable list: each row's name, description, required Game Reputation Rating and lock icon (shown unlocked once the player's rating meets the entry's). */ void UnlockList_DrawRows(void *window) {
    char *win = (char *)window;
    float x, y;
    float xpos, mid, step, dy_icon, dy_desc, dy_name, width, xicon, xrating, name_scale, desc_scale, row;
    int rating, i;
    screenToCentered(&x, &y, unl_screen_x(win), unl_screen_y(win)); /* origin, from the screen's centre */
    width = (float)unl_width(win);
    {
    float icon_width = (float)gxGetImageWidth(unl_icon_img(win));
    xpos = x;
    xicon = xpos + width - icon_width; /* icon flush with the row's right edge */
    }
    xrating = xicon - unl_rating_inset;
    mid = xpos + width / unl_desc_div;
    name_scale = unl_name_size / (float)fontGlyphHeight(unl_font(win));
    desc_scale = unl_desc_size / (float)fontGlyphHeight(unl_font(win));
    rating = getReputationRating(); /* the player's Game Reputation Rating */
    row = y;
    dy_name = unl_name_dy; dy_desc = unl_desc_dy; dy_icon = unl_icon_dy; step = unl_row_step;
    for (i=0; i<UNLOCK_ROWS; i++, row -= step) {
        int *entry;
        float y1, y2, y3;
        int icon;
        if (unl_top(win) + i >= unl_count(win)) break;
        entry = getUnlockableEntry(unl_top(win) + i);
        {
        char desc[64] = {0};
        y2 = row - dy_desc;
        y1 = row - dy_name;
        y3 = dy_icon + row;
        if (stricmp((char *)entry[0], &unl_type_car) == 0) {
            /* the car's display name, through the object tables */
            findChassisClassType(entry[1]);
            sprintf(desc, &unl_desc_car, getCarClassNameByType());
        } else if (stricmp((char *)entry[0], &unl_type_track) == 0) {
            strcpy(desc, &unl_desc_track);
        } else {
            Abend_Log(unl_err_type, entry[0], entry[1]);
        }
        drawTextLine((char *)entry[1], unl_font(win), unl_name_color, unl_style_row, xpos, y1, name_scale, unl_angle, unl_unit);
        icon = unl_icon_locked;
        if (entry[2] <= rating || *((u8 *)entry + 0xc)) icon = unl_icon_open;
        gxDrawPictureAt(unl_icon_img(win), icon, xicon, y3, unl_angle);
        drawFormattedTextLine(unl_font(win), unl_color_auto, unl_style_rating, &unl_fmt_rating, xrating, y2, unl_angle, desc_scale, unl_unit, entry[2]);
        drawTextLine(desc, unl_font(win), unl_color_auto, unl_style_row, mid, y2, desc_scale, unl_angle, unl_unit);
        }
    }
}
#pragma pop

