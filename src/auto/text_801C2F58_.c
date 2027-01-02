#include <types.h>
#include <string.h>
typedef int M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
#define M2C_BITWISE(T, x) (*(T *)&(x))
#define M2C_STRUCT_COPY(d, s, n) do { char *_d=(char*)(d), *_s=(char*)(s); int _n=(n); while(_n--) *_d++=*_s++; } while(0)
extern char lbl_8055E7E1;
extern char sDebugModeEnabled;
extern char lbl_8055E7E3;
extern void __AXDSPInitCallback_801769E0(void);
extern f32 getEventElapsed(void);
extern void Abend_Panic(void *, ...);
extern void Abend_Log(const char *, ...);
extern char lbl_8055AA48[];
extern void DBPrintf_80179758(const char *, ...);

/* Debug event timeline drawn by this unit: 0x30C-byte entries appended by
 * appendTimelineEntry and kept sorted by compareTimelineEntries on the time at entry+0x0.
 * entry+0x4 is the rank among entries sharing a time, entry+0x8 the event type
 * (0..7, which selects the fields drawEntryDetails prints). */
#define sTimelineEntries   sTimelineEntryTable /* entry table, 0xC300 bytes = 100 entries */
#define sTimelineCount     sTimelineEntryCount /* entries in sTimelineEntries */
#define sTimelineSelection lbl_8055E828 /* entry the overlay shows details for */
#define sTimelinePage      lbl_8055E82C /* entry-list page = selection / 10 */
#define sTimelineTypeNames lbl_80562950 /* '\\0'-separated name per event type */
#define STR_TIMELINE_TYPE  lbl_80337944 /* "type: %s" */
#define STR_TIMELINE_TIME  lbl_8055AB10 /* "t: %.2f" */
#define text_line_height   getTextLineHeight  /* overlay line advance: (int)(0.4f * font height) */
#define debug_draw_text    drawOverlayTextUp3Alias  /* x, y, text, color (-1 = default) */
#define nth_string         nthPackedString  /* string blob, index -> index-th string */
#define draw_entry_details drawEntryDetails  /* entry, x, y, line advance */



/* Text field the debug menu's "set ..." items read; the strings it copies into
 * hold space-separated name lists, which parseWhoListMask turns into a player mask
 * (the entry mask is mask(sWhoList) & ~mask(sWhoNotList)). */
#define sInputLine           consoleLine /* 256-byte line the on-screen text field edits */
#define sWhoList             lbl_80438280 /* names the entry applies to */
#define sWhoNotList          lbl_80438380 /* names the entry skips */
#define sInterludeWhoList     lbl_804384A8 /* names the AI-think interlude entry applies to */
#define sInterludeWhoNotList lbl_804385A8 /* names the AI-think interlude entry skips ("EXCEPT?") */
#define sMenuAction          lbl_8055E868 /* action run by the selected item; no-op when idle */
#define sTextFieldFlag       lbl_8055E83A /* text field in use: gates the (empty) noopTextFieldDraw draw */
#define sInterludeMenuFlag   lbl_8055E83C /* AI-think interlude submenu active flag */
#define sDebugMenuFlag       lbl_8055E83D /* debug menu active flag */
#define STR_EMPTY      emptyLineString /* "" - clears a text field */
#define STR_NOBODY     lbl_8055A95C /* "nobody" - default for a name list */
#define STR_ALL        lbl_8055A964 /* "all" - default for a name list */
#define set_text_entry setDebugTextEntryActive  /* (1) clear the line and edit it, (0) close it */
#define menu_action_active showNearestObjectIndex /* the action installed while the text field is being edited */
#define FLOAT_ZERO lbl_80562970 /* 0.0f */
#define STR_INVALID_TIME lbl_80336F0C /* "Invalid time change!!!" - rejected offset message */
#define FLOAT_FIVE lbl_805629B4 /* 5.0f: default z of an interlude position */
typedef void (*MenuActionFn)(void); /* a menu action handler: takes nothing, returns nothing */

/* AI-think interlude command the debug menu builds up; appendAiThinkEntry appends it as an
 * entry of type 5, taking the behaviour from sInterludeMode, the index from
 * sInterludeIndex (typed into the text field) and the position from sInterludeX/Z. */
#define sInterludeMode lbl_8055E854 /* entry+0x210: behaviour picked from the submenu (0 = Park, 3 = Follow) */
#define sInterludeX    sTimelineEventBoundMin /* entry+0x21C: x, from the debug cursor when set by the position submenu */
#define sInterludeZ    sTimelineEventBoundMax /* entry+0x220: z */

__declspec(section ".sdata") extern char lbl_8055AAF0[], lbl_8055AAF4[], lbl_8055AAF8[];
extern void File_writef(s32, const char *, ...);
extern double acosThunk(double);
extern f32 lbl_805629BC;
extern f64 atof(const char *);
extern f32 sTimelineEventBoundMin;
extern f32 sTimelineEventBoundMax;
extern f32 lbl_805629B4;
extern char lbl_8055AA4C[6];
extern char lbl_80336B00[];
extern f32 sTimelineTimeScale;
extern s32 lbl_80562954, lbl_80562958, lbl_8056295C, lbl_80562960;
__declspec(section ".sdata") extern char lbl_8055AB00[], lbl_8055AB08[];
extern void loadSelectedInterludeFile(void);
extern void captureMatrixAndOpenTextEntry(void);
extern void fn_801C6E40(void);
extern void selectInterludeFollow(void);
extern void debugSelectTimelineEventType4(void);
extern void consoleSetInterludeIndex(void);
extern void moveTimelineSelectionUp(void);
extern void moveTimelineSelectionDown(void);
extern void confirmTimelineTimeEdit(void);
extern void applyTimelineTimeOffset(void);
extern void disableGlobalEventTime(void);
extern void setGlobalEventTime(void);
#include <internal/printf.h>
#include <revolution/MTX/vec.h>
extern Vec lbl_80438498;
static inline void fn_801C7C04_load2(f32 *out, Vec *v) {
    out[0] = v->x;
    out[1] = v->z;
}
extern char emptyLineString[4];

extern char gTimelineEntryListShown;
extern s32 lbl_8055E828;
extern s32 gDebugMenuIndex;
extern s32 gDebugMenuItem;
extern s32 sSelectedSlot;
extern char sConsoleTextActive;
extern u8 sDebugTimelineFlag;
extern u8 sSampleMusicFlag;
extern u8 *sDebugMenuTable;
extern s32 lbl_8055E870;
extern char debugTypeTable[];
extern char lbl_80438464[];
extern char lbl_8043846C[];
extern char lbl_80438478[];
extern char lbl_80438484[];
extern char lbl_80438490[];
extern char lbl_80438564[];
extern char lbl_804383F8[];
extern char lbl_80438408[];
extern char lbl_8055AA54[5];
  
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDebugModeEnabled;
extern s32 sPlayerCount;
#define gNumPlayers sPlayerCount
extern f32 lbl_805629CC;
extern u8* getRegisteredObject(s32);
extern Vec sDebugRefPosition;
extern Vec sDebugPosSlot;
extern char consoleLine[256];
extern f32 sSavedFov;
extern f32 sCurrentFov;
extern s32 sCurrentDebugMatrix[];
extern s32 sCapturedMatrix[];
extern s32 sPendingBannerState[];
extern void *appendTimelineEntry(void);
extern void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *));
extern s32 compareTimelineEntries(const void *, const void *);
extern s32 parseInterludeWhoMask(char *);
extern char *strcpy(char *, const char *);
extern char sDebugConsoleLine[304];
extern char sFadeoutAddedFormat[];
extern char sTextMessageAddedFormat[];
extern char lbl_80336F0C[];
extern s32 sTimelineEntryCount;
extern s32 sTimelineEntryTable;
extern s32 sCurrentDebugMatrix[12];
extern s32 sSavedDebugMatrix[12];
extern s32 sCapturedMatrix[12];
extern f32 sOneFloat;
extern f32 sCurrentGameTime;
extern const f32 lbl_80562970;
extern f32 cos(f32);
extern f32 sin(f32);
extern void setupGroundCameraFrame(s32, s32, f32 *);
extern void *getSessionOwner(void);
extern void applyPathSampleMode1(s32, void *, f32, f32);
extern void buildEulerRotationMatrix(void *, f32 *);
extern void mat33Mul(s32, void *, s32);
extern f32 sTenFloat;
extern f32 lbl_80562980;
extern f32 lbl_80562994;
extern f32 lbl_80562974;
extern f32 lbl_805629C8;
extern s32 sPendingBannerState[3];
extern f32 s_floatEpsilon[];
extern double mslSqrt(float);
extern void slerpQuat(float *, float *, float *, float);
extern f32 sOneFloat, lbl_80562974;
static inline void mtx_to_quat(float m[3][3], float *q) {
    register float *dst asm("r31");
    float sum = m[0][0] + m[1][1] + m[2][2];
    float inv, q3, q0, q1, q2, sn;
    int i, j, k;
    if (sum > lbl_80562970) {
        sn = (float)mslSqrt(sOneFloat + sum);
        inv = lbl_80562974 / sn;
        q3 = lbl_80562974 * sn;
        q0 = inv * (m[1][2] - m[2][1]);
        q1 = inv * (m[2][0] - m[0][2]);
        q2 = inv * (m[0][1] - m[1][0]);
        q[3] = q3; q[0] = q0; q[1] = q1; q[2] = q2;
    } else {
        dst = q;
        i = 0;
        if (m[1][1] > m[0][0]) i = 1;
        if (m[2][2] > m[i][i]) i = 2;
        j = (i + 1) % 3;
        k = (j + 1) % 3;
        sn = (float)mslSqrt(sOneFloat + (m[i][i] - (m[j][j] + m[k][k])));
        inv = lbl_80562974 / sn;
        q3 = lbl_80562974 * sn;
        q0 = inv * (m[j][k] - m[k][j]);
        q1 = inv * (m[i][j] + m[j][i]);
        q2 = inv * (m[i][k] + m[k][i]);
        dst[i] = q3; dst[3] = q0; dst[j] = q1; dst[k] = q2;
    }
}
#pragma scheduling invalid_target
/* Returns factor raised to the non-negative integer power count by repeated multiplication from 1.0f. */ f32 floatPow(s32 count, f32 factor) {
    // Return factor^count for non-negative count (accumulates from 1.0f).
    f32 product = sOneFloat;
    s32 n;

    for (n = 0; n < count; n++) {
        product *= factor;
    }
    return product;
}
#pragma scheduling on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma scheduling invalid_target
void slerpTransformMatrices(float *out, float *a, float *b, float weight)
{
  float av[4];
  float bv[4];
  float q[4];
  float tv[3];
  mtx_to_quat((float (*)[3]) a, av);
  mtx_to_quat((float (*)[3]) b, bv);
  slerpQuat(q, av, bv, weight);
  {
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float x2 = ((double) 2) * x;
    float y2 = 2 * y;
    float z2 = 2 * z;
    tv[0] = a[11] + (weight * (b[11] - a[11]));
    tv[2] = a[10] + (weight * (b[10] - a[10]));
    tv[1] = a[9] + (weight * (b[9] - a[9]));
    out[11] = tv[0];
    out[4] = 1.0f - ((x * x2) + (z * (2 * z)));
    out[7] = (y * (2 * z)) - (w * x2);
    out[2] = (x * (2 * z)) - (w * y2);
    out[5] = (y * (2 * z)) + (w * x2);
    out[6] = (x * (2 * z)) + (w * y2);
    out[0] = 1.0f - ((y * y2) + (z * (2 * z)));
    out[3] = (x * y2) - (w * (2 * z));
    out[1] = (x * y2) + (w * (2 * z));
    out[8] = 1.0f - ((x * x2) + (y * y2));
    out[9] = tv[1];
    out[10] = tv[2];
  }
}
#pragma pop

#pragma dont_inline on
#pragma push
#pragma processor 750
/* Truncate a value to two decimal places: scale it by 10*10 (the powf-like
 * floatPow(n, x) is x to the n), cut it to a whole number toward zero and
 * scale it back, so the debug overlay's "%.2f" fields never show a digit that
 * only came from float noise. */
/* Truncates a value to two decimal places via scale/truncate/rescale by 100. */ f32 truncateToTwoDecimals(f32 value) {
    f32 scale = floatPow(2, sTenFloat);
    f32 rounded = (f32)(s32)(value * floatPow(2, sTenFloat));
    return rounded / scale;
}
#pragma pop
#pragma dont_inline reset

#pragma dont_inline on
/* Test two floats for approximate equality within the game's epsilon (2^-23):
 * the timeline sorter uses this to detect entries recorded at the same time. */
/* Test two floats for approximate equality within the game's epsilon (2^-23); the timeline sorter uses it to spot entries recorded at the same time. */ s32 floatsNearlyEqual(f32 x, f32 y) {
    f32 difference = x - y;
    f64 absDifference = __fabs((f64)difference);
    return (f32)absDifference <= s_floatEpsilon[0];
}
#pragma dont_inline reset

/* Convert an angle from radians to degrees: x * 180 / pi
 * (lbl_80562988 = 180, lbl_8056298C = pi). */
/* Convert an angle from radians to degrees: x * 180 / pi. */ f32 radiansToDegrees(f32 radians) {
    extern f32 lbl_80562988;
    extern f32 lbl_8056298C;
    return (lbl_80562988 * radians) / lbl_8056298C;
}

/* Return nonzero when `player` is set in the player bitmask `mask`. */
/* Return nonzero when the player's bit (1 << player) is set in the who-list bitmask mask. */ s32 isPlayerInMask(s32 mask, s32 player) {
    return (mask & (1 << player)) != 0;
}

#pragma dont_inline on
// Turns one "who" token of an interlude (cutscene script) command into a mask of
// player bits: the words below, or a player number ("3", "-2" counts back from
// the last player). parseWhoListMask ORs the tokens of a whole list together.
s32 parseInterludeWhoMask(char *who) {
    extern char lbl_8055A95C[7];  // "nobody"
    extern char lbl_8055A964[7];  // "all"
    extern char lbl_8055A968[5];  // "last"
    extern char lbl_8055A970[2];  // "0"
    extern char lbl_8055A974[6];  // "first"
    extern char lbl_8055A97C[7];  // "player"
    extern char lbl_80336BC0[11]; // "eve_leader"
    extern char lbl_8055A984[5];  // "even"
    extern char lbl_8055A98C[4];  // "odd"
    extern char lbl_80336BCC[];   // "interlude: bad who %s"
    extern void Abend_Log(const char *, ...);
    extern s32 getVehicleSlotIndex(s32);
    extern s32 sPlayerCount;      // number of players in the game
    extern s32 sEveLeaderPlayerBit;      // player bit of the Eve leader

    if (strcmp(who, lbl_8055A95C) == 0) return 0;
    if (strcmp(who, lbl_8055A964) == 0) return -1;
    if (strcmp(who, lbl_8055A968) == 0) return 1 << (sPlayerCount - 1);
    if (strcmp(who, lbl_8055A970) == 0 || strcmp(who, lbl_8055A974) == 0) return 1;
    if (strcmp(who, lbl_8055A97C) == 0) return 1 << getVehicleSlotIndex(0);
    if (strcmp(who, lbl_80336BC0) == 0) return 1 << sEveLeaderPlayerBit;
    if (strcmp(who, lbl_8055A984) == 0) {
        s32 playerMask = 0;
        s32 player;
        for (player = 0; player < sPlayerCount; player += 2) playerMask |= 1 << player;
        return playerMask;
    }
    if (strcmp(who, lbl_8055A98C) == 0) {
        s32 playerMask = 0;
        s32 player;
        for (player = 1; player < sPlayerCount; player += 2) playerMask |= 1 << player;
        return playerMask;
    }
    {
        s32 playerNumber = (s32) atoi(who);
        if (playerNumber > 0) return 1 << playerNumber;
        if (playerNumber < 0) return 1 << (sPlayerCount - playerNumber);
    }
    Abend_Log(lbl_80336BCC, who);
    return 0;
}
#pragma dont_inline reset

#pragma auto_inline off
s32 parseWhoListMask(s32 whoList) {
    /* Parse a space-separated list of "who" tokens into a combined player mask. */
    char copy[0x100];
    char *token;
    char *cursor;
    s32 mask;
    strcpy(copy, (char *)whoList);
    token = copy;
    cursor = token;
    mask = 0;
    do {
        s32 isLastToken = 0;
        char c;
        while ((c = *cursor) != ' ' && c != 0) cursor++;
        if (c == 0) isLastToken = 1;
        *cursor = 0;
        mask |= parseInterludeWhoMask(token);
        if (isLastToken) break;
        cursor++;
        token = cursor;
    } while (1);
    return mask;
}
#pragma scheduling invalid_target
/* Return the index of the single player selected by a one-bit player mask, or -1 if the mask names no active player. */ s32 playerIndexFromMask(u32 playerMask) {
    /* Return the index of the single player selected by a one-bit player mask,
       or -1 if the mask does not name one of the active players. */
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < gNumPlayers; playerIndex++) {
        if (playerMask == (1U << playerIndex))
            return playerIndex;
    }
    return -1;
}
#pragma scheduling on
extern f32 cos(f32);
extern f32 sin(f32);
extern void setupGroundCameraFrame(s32, s32, f32 *);
extern void *getSessionOwner(void);
extern void applyPathSampleMode1(s32, void *, f32, f32);
extern void buildEulerRotationMatrix(void *, f32 *);
extern void mat33Mul(s32, void *, s32);
#pragma push
#pragma processor 750
/* Places the object along the session owner's path (distance = the first
   non-flagged node's base offset + yOffset, via applyPathSampleMode1), then
   rotates the object's transform by zRotation around the Z axis. */
void applyYOffsetAndZRotation(s32 target, f32 yOffset, f32 zRotation) {
    char rotMatrix[0x24];
    f32 angles[3];
    void *owner = getSessionOwner();
    void *node = *(void **)(*(char **)((char *)owner + 0x2C) + 0x20);
    while (node != 0 && *(u8 *)((char *)node + 0x34) != 0)
        node = *(void **)((char *)node + 0x14);
    {
        f32 nodeOffset = (node != 0) ? *(f32 *)((char *)node + 0x1C) : FLOAT_ZERO;
        applyPathSampleMode1(target, owner, FLOAT_ZERO, nodeOffset + yOffset);
    }
    angles[0] = FLOAT_ZERO;
    angles[1] = zRotation;
    angles[2] = FLOAT_ZERO;
    buildEulerRotationMatrix(rotMatrix, angles);
    mat33Mul(target, rotMatrix, target);
}
#pragma push
#pragma processor 750
/* Builds a 2D direction vector (sin(angle), cos(angle)) and passes it to setupGroundCameraFrame. */
/* Build a 2D direction (sin(angle), cos(angle)) and pass it to setupGroundCameraFrame. */ void setupCameraFrameFromAngle(s32 camera, s32 target, f32 angle) {
    f32 direction[2];
    f32 cosine;
    f32 sine;
    cosine = (f32)((f64 (*)(f32))cos)(angle);
    sine = (f32)((f64 (*)(f32))sin)(angle);
    direction[0] = sine;
    direction[1] = cosine;
    setupGroundCameraFrame(camera, target, &direction[0]);
}
#pragma pop
s32 *getRaceStateBlock(void);
void *getContestSlotEntry(s32);
/* getRaceStateBlock is one of the game's address-of stubs: it hands
 * back the current race's state block, whose first word is the contest being
 * raced (its AX name is a wrong symbol guess).  getContestSlotEntry(i) answers with
 * entry i of the global contest table (contestEntryTable, stride 0x28); +0x20 of an
 * entry is that contest's parameter table object. */
#define current_contest_index (*getRaceStateBlock())
#define getContestEntry       getContestSlotEntry
extern f32 lbl_80562990;
extern f32 sEventTimeBase;
/* Return the current event/contest elapsed time: the stored time base (sEventTimeBase)
 * plus the current game time (sCurrentGameTime). */
/* Returns the current event/contest elapsed time: stored time base plus current game time. */ f32 getEventElapsed(void) {
    register f32 gameTime = sCurrentGameTime;
    return sEventTimeBase + gameTime;
}

#pragma dont_inline floatsNearlyEqual
/* qsort comparator for 0x30C-byte timeline entries: orders by time at +0
 * (sentinel -1.0f sorts after valid times); ties (floatsNearlyEqual) by rank at +4. */
/* qsort comparator for 0x30C-byte timeline entries: sort by time at +0 (the -1.0f sentinel sorts last), breaking ties by rank at +4. */ s32 compareTimelineEntries(const void *leftEntry, const void *rightEntry) {
    if (*(f32 *)rightEntry < -1.0f) {
        return -1;
    }
    if (*(f32 *)leftEntry < -1.0f) {
        return 1;
    }
    if (floatsNearlyEqual(*(f32 *)leftEntry, *(f32 *)rightEntry)) {
        return *(s32 *)((char *)leftEntry + 4) - *(s32 *)((char *)rightEntry + 4);
    }
    if (*(f32 *)leftEntry < *(f32 *)rightEntry) {
        return -1;
    }
    return 1;
}

#pragma push
#pragma scheduling on
/* Removes the timeline entry at the given index: clears it, marks its time as
 * the -999 sentinel so qsort moves it past valid entries, re-sorts, then
 * decrements the entry count. */
/* Remove timeline entry index: clear it, mark it with the -999 sentinel so qsort moves it last, re-sort, decrement count. */ void removeTimelineEntry(s32 index) {
    s32 offset = index * 0x30C;
    memset((void *)(sTimelineEntryTable + offset), 0, 0x30C);
    *(f32 *)(sTimelineEntryTable + offset) = lbl_80562994;
    qsort((void *)sTimelineEntryTable, sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
    sTimelineEntryCount--;
}
#pragma pop
extern char sEventTimeFixed;
extern f32 sFixedEventTime;
#pragma scheduling invalid_target
/* Allocate the next timeline entry, initialize its time key, and assign a rank one higher than any existing entry with the same key. */ void *appendTimelineEntry(void) {
    /* Allocate the next 0x30C-byte entry in sTimelineEntryTable, initialize its key at +0,
       then assign a rank at +4 one higher than any existing entry with the same key. */
    register s32 byteOffset;
    register char *newEntry;
    register s32 maxRank;
    register s32 index;
    newEntry = (char *)sTimelineEntryTable + sTimelineEntryCount++ * 0x30C;
    if ((u8)sEventTimeFixed != 0) {
        *(f32 *)newEntry = sFixedEventTime;
    } else {
        getEventElapsed();
        *(f32 *)newEntry = ((f32 (*)(void))truncateToTwoDecimals)();
    }
    maxRank = 0;
    index = 0;
    byteOffset = 0;
    goto test;
loop:
    if (floatsNearlyEqual(*(f32 *)newEntry, *(f32 *)((char *)sTimelineEntryTable + byteOffset))) {
        if (*(s32 *)((char *)sTimelineEntryTable + byteOffset + 4) > maxRank)
            maxRank = *(s32 *)((char *)sTimelineEntryTable + byteOffset + 4);
    }
    byteOffset += 0x30C;
    index += 1;
test:
    if (index < sTimelineEntryCount - 1)
        goto loop;
    *(s32 *)(newEntry + 4) = maxRank + 1;
    return newEntry;
}
#pragma scheduling on
extern void freeNewArrayBlock(s32);
extern s32 operatorNewArray(s32, void *);
extern void fn_801C3D88(void *);
extern char sActionListAllocTag[];
extern char sInterludeValFileName[];
extern char lbl_8055E7E8;
extern char lbl_8055E7E9;
extern char lbl_8055E7E3;
extern s32 sEveLeaderPlayerBit;

/* Returns the parameter-table object (ContestEntry+0x20) of the contest currently being
 * raced; the debug menu here uses it as the scene's named-variable table. */
s32 getContestVarTable(void) {
    return *(s32 *)((char *)getContestEntry(current_contest_index) + 0x20);
}

extern s32 isResourceRegistered(void *);
extern s32 lbl_8055E814;
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern const char *getEventNameById(u32);
extern char lbl_8055A990[];
void fn_801C3D88(void *arg0) {
    register int i;
    u8 *base = (u8 *)sTimelineEntryTable;
    memset(base, 0, 0xC300);
    for (i = 0; i < 4; i++) {
        u8 *p = ((u8 *)sTimelineEntryTable) + i * 0x1860;
        *(f32 *)(p + 0x000) = lbl_80562994;
        *(f32 *)(p + 0x30c) = lbl_80562994;
        *(f32 *)(p + 0x618) = (unsigned)lbl_80562994;
        *(f32 *)(p + 0x924) = lbl_80562994;
        *(f32 *)(p + 0xc30) = lbl_80562994;
        *(f32 *)(p + 0xf3c) = lbl_80562994;
        *(f32 *)(p + 0x1248) = (unsigned)lbl_80562994;
        *(f32 *)(p + 0x1554) = (unsigned)lbl_80562994;
    }
    sEveLeaderPlayerBit = 0;
    sTimelineEntryCount = 0;
    if (isResourceRegistered(arg0) != 0) {
        register void *obj = getValueFile(arg0);
        unsigned val = lbl_8055E814;
        if ((u32)val == 0) {
            void *cfg = (void *)getContestVarTable();
            register unsigned long r = (*(s32(**)(void *, char *))(*(u8 **)cfg + 0xc))(cfg, lbl_80336B00 + 0x130);
            if (!r) {
                r = (s32)getEventNameById(getRaceStateBlock()[1]);
            } else {
                r = (*(s32(**)(void *, char *))(*(u8 **)cfg + 0x14))(cfg, lbl_80336B00 + 0x130);
                cfg = (void *)getContestVarTable();
            }
            val = r;
        }
        if ((*(s32(**)(void *, s32))(*(u8 **)obj + 0x10))(obj, val) == 0) {
            Abend_Log(lbl_80336B00 + 0xe4, val);
            val = (s32)lbl_8055A990;
        }
        if ((*(s32(**)(void *, s32))(*(u8 **)obj + 0x10))(obj, val) == 0) {
            releaseValueFile(obj);
            Abend_Log(lbl_80336B00 + 0xe4, val);
            Abend_Panic(lbl_80336B00 + 0x140, val, arg0);
            return;
        }
    } else {
        Abend_Log(lbl_80336B00 + 0xe4, arg0);
        Abend_Panic(lbl_80336B00 + 0x100, arg0);
        return;
    }
}

void resetTypeTableSelection(void);
#define sPendingFlag   lbl_8055E7E9   /* overlay pending flag, cleared here */
#define sAutoPlay      lbl_8055E7E8   /* autoplay flag */
#define sTimerExpired  lbl_8055E7E3   /* timer-expiry latch */
#define sTimeBase      sEventTimeBase   /* event time offset added to the game clock */
#define sTimerInactive lbl_80562994   /* inactive marker stored in the pending timer */
/* Reset the debug action timeline: clear the pending/autoplay flags, debug mode and the
   timer-expiry latch, reset the timeline/player counts and the Eve-leader bit, zero the
   time base, mark the pending timer inactive, then rescan the event-type table. */
void resetDebugActionTimeline(void) {
    sPendingFlag = 0;
    sAutoPlay = 0;
    sDebugModeEnabled = 0;
    sTimerExpired = 0;
    sTimelineCount = 0;
    sPlayerCount = 0;
    sEveLeaderPlayerBit = 0;
    sTimeBase = FLOAT_ZERO;
    *(f32 *)&sPendingBannerState[2] = sTimerInactive;
    *(s32 *)&sPendingBannerState[0] = 0;
    resetTypeTableSelection();
}

extern void callShutdownDebugMenuTable(void);

#pragma scheduling on
#define UNK_80437D88_DEFINED
extern struct Unk_80437D88 {
    char x00[0x9C];
    s32 x9C;
    s32 xA0;
    f32 xA4;
    char pad_0[0x4D4 - 0xA8];
    Vec f_4D4;
    Vec f_4E0;
    char pad_1[0x6F8 - 0x4EC];
    Vec f_6F8;
} lbl_80437D88;
typedef struct Unk_80437D88 Unk_80437D88;
extern s32 lbl_8055E800, lbl_8055E7F4, sTimelineEntryCount;
extern char lbl_8055E7FC, lbl_8055E7E8, lbl_8055E7E9, lbl_8055E7E3;
extern f32 lbl_805629A8;
extern u32 getActivePhysicsCommandFlags(void);
extern s32 getVehicleSlotIndex(s32);
extern void musicPreRaceSoundCommandStub(void);
extern void musicPreRaceAllTracksStub(void);
/* Count registered objects into sPlayerCount, allocate the 0xC300-byte "action_list" timeline table, and seed it from the intrlude.val value file (fn_801C3D88). */ void initDebugTimeline(void) {
    /* Count active player slots, allocate the action list buffer, and initialize it. */
    for (sPlayerCount = 0; getRegisteredObject(sPlayerCount); sPlayerCount++) {
    }
    sTimelineEntryTable = operatorNewArray(0xC300, sActionListAllocTag);
    fn_801C3D88(sInterludeValFileName);
}


/* Shut down the debug event timeline: release overlay draws, then free and clear the timeline entry table. */ void shutdownDebugTimeline(void) {
    /* Shut down the debug event timeline: release the overlay draw entries,
     * then free the timeline entry table and clear its pointer. */
    callShutdownDebugMenuTable();
    if (sTimelineEntries != 0) {
        freeNewArrayBlock(sTimelineEntries);
        sTimelineEntries = 0;
    }
}

#pragma push
#pragma pool_data on
#pragma opt_common_subs on
/* Initialize the debug overlay: reset its flags, time base and timeline cursor,
   fill the built-in parameter tables, then enable debug mode when bit 14 of the
   active physics command's flags is set. */
/* Initialize the debug action timeline: reset its pause/autoplay flags, time base and cursor, fill the built-in overlay parameter tables, flush the pending music request, then enable debug playback when bit 14 of the active physics command's flags is set. */ void initDebugActionTimeline(void) {
#define sPauseCountdown lbl_8055E800
#define sPauseFlag      lbl_8055E7FC
#define sAutoPlay       lbl_8055E7E8
#define sTimelineCursor lbl_8055E7F4
#define sTimerExpired   lbl_8055E7E3
#define sTimeBase       sEventTimeBase
#define sDebugEnabled   sDebugModeEnabled
#define sPendingFlag    lbl_8055E7E9
#define sFloatOne       sOneFloat
#define sTimerInactive  lbl_80562994
#define sHalfPi         lbl_805629A8
#define sOverlayParams  bss_00
#define sPendingTimer   bss_9C
#define sActionBuffer   bss_A8
    static char bss_00[0x9C];
    static struct { s32 a; s32 b; f32 c; } bss_9C;
    static char bss_A8[0x190];
    register s32 zeroValue;
    s32 debugFlag;
    zeroValue = 0;
    sPauseCountdown = zeroValue;
    sPauseFlag = 1;
    sAutoPlay = zeroValue;
    sTimelineCursor = zeroValue;
    sTimerExpired = zeroValue;
    sTimeBase = FLOAT_ZERO;
    memset(sOverlayParams, zeroValue, 0x9C);
    *(f32 *)(sOverlayParams + 0x14) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x18) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x1C) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x20) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x24) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x28) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x2C) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x30) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x34) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x50) = sHalfPi;
    *(f32 *)(sOverlayParams + 0x68) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x6C) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x70) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x74) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x78) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x7C) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x80) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x84) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x88) = sFloatOne;
    *(f32 *)(sOverlayParams + 0x8C) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x90) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x94) = FLOAT_ZERO;
    *(f32 *)(sOverlayParams + 0x98) = sHalfPi;
    sPendingTimer.c = sTimerInactive;
    sPendingTimer.a = zeroValue;
    if (sTimelineCount == 0) {
        sDebugEnabled = zeroValue;
        return;
    }
    if ((u8)sPendingFlag != 0) {
        musicPreRaceSoundCommandStub();
        musicPreRaceAllTracksStub();
        sPendingFlag = 0;
    }
    debugFlag = (getActivePhysicsCommandFlags() >> 14) & 1;
    sDebugEnabled = debugFlag;
    if (debugFlag != 0) {
        memset(sActionBuffer, zeroValue, 0xA0);
        getRegisteredObject(getVehicleSlotIndex(0));
    }
#undef sActionBuffer
#undef sPendingTimer
#undef sOverlayParams
#undef sHalfPi
#undef sTimerInactive
#undef sFloatOne
#undef sPendingFlag
#undef sDebugEnabled
#undef sTimeBase
#undef sTimerExpired
#undef sTimelineCursor
#undef sAutoPlay
#undef sPauseFlag
#undef sPauseCountdown
}
#pragma pop
extern float lbl_8055A958;
extern void setGameFlowState(s32);
extern s32 getOverlayFadeValue(void);
extern s32 countLoadingModPoolEntries(void);
extern s32 requestPhysicsMode(s32, s32);
extern float lbl_8055A958, lbl_805629B0, lbl_805629AC;
extern s32 getRaceStepCount(void);
extern void triggerRaceRestartFade(void);
extern s32 lbl_8055E7EC;
extern void unloadCurrentStreamBank(s32, s32);
extern void musicPreRaceNamedTrackStub(void);
extern double atan2Thunk(f32, f32);
extern f32 getAIGapDistance(void);
extern u8 *getLeagueData(s32);
extern void dispatchStartPlacement(void *, s32, s32);
extern void applyPathSampleMode0(void *, s32, f32, f32);
extern s32 carTypeIsReal(s32, s32);
extern void updateTrailerCar(s32);
extern void *getDeitySlotThunk(s32);
__declspec(section ".sdata") extern char lbl_8055AA48[];
#pragma push
#pragma use_lmw_stmw off
void fn_801C4CE8(void) {
    struct Mtx33 { f32 m[9]; };
    struct Mtx34 { struct Mtx33 rot; Vec trans; };
    struct Placement { struct Mtx34 m; Vec pos; u32 unk3c; s16 id; };
    struct PlayerXf { struct Placement place; u32 extra[3]; };
    struct Placement place;
    struct PlayerXf xf;
    struct PlayerXf *src;
    struct Mtx34 mtx;
    f32 rot[9];
    Vec d;
    f32 euler[3];
    f32 lane[2];
    f32 xz[2];
    f32 pos2[2];
    f32 t;
    u8 *rec;
    s32 n;
    s32 wait;
    s32 j;
    register u8 *p;
    f32 lift;
    f32 x;
    f32 z;
    f32 angle;
    f32 scale;
    f32 one;
    f32 minDot;
    f32 liftBase;
    struct Placement *pl;
    u8 *dst = (u8 *)&lbl_80437D88;
    char *str = lbl_80336B00;

    if ((u8)lbl_8055E7E1 != 0) {
        __AXDSPInitCallback_801769E0();
        lbl_8055E7E1 = 0;
    }
    if ((u8)sDebugModeEnabled == 0) {
        lbl_8055E7E3 = 0;
        return;
    }
    t = getEventElapsed();
    if (t > lbl_8055A958) {
        if ((u8)lbl_8055E7E3 != 0) return;
        lbl_8055E7E3 = 1;
        Abend_Log(str + 0x2a0, t);
        requestPhysicsMode(0x8102, 0);
        return;
    }
    lbl_8055E7E3 = 0;
    setGameFlowState(1);
    if ((u8)lbl_8055E7E8 != 0) {
        lbl_8055E7E8 = (getOverlayFadeValue() != 0);
    }
    wait = 0;
    if ((u8)lbl_8055E7FC != 0 && lbl_8055E800 > 4 && countLoadingModPoolEntries() == 0) {
        Abend_Log(str + 0x2cc);
        lbl_8055E7FC = 0;
    }
    if ((u8)lbl_8055E7FC != 0) {
        sEventTimeBase = -sCurrentGameTime;
    }
    liftBase = lbl_805629B0;
    minDot = lbl_805629AC;
    pl = &place;
    one = sOneFloat;
    while (wait == 0 && (int)lbl_8055E7F4 < sTimelineEntryCount) {
        rec = (u8 *)sTimelineEntryTable + lbl_8055E7F4 * 0x30c;
        if (!(t >= *(f32 *)rec)) return;
        lbl_8055E7F4++;
        switch (*(u32 *)(rec + 8)) {
        case 6:
            switch (*(s32 *)(rec + 0xc)) {
            case 0:
                wait = 1;
                for (j = 0; j < sPlayerCount; j++) {
                    if (((s32 (*)(s32, s32))isPlayerInMask)(*(s32 *)(rec + 0x10), j) != 0) {
                        p = getRegisteredObject(j);
                        if (p != 0) {
                            d.x = *(f32 *)(p + 0x94) - *(f32 *)(rec + 0x214);
                            d.y = *(f32 *)(p + 0x98) - *(f32 *)(rec + 0x218);
                            d.z = *(f32 *)(p + 0x9c) - *(f32 *)(rec + 0x21c);
                            if (PSVECDotProduct(&d, (Vec *)(p + 0x118)) > minDot) wait = 0;
                        }
                    }
                }
                break;
            default:
                Abend_Panic(str + 0x2e8);
                break;
            }
            break;
        case 0:
            Abend_Log(str + 0x310, rec + 0xc);
            DBPrintf_80179758(lbl_8055AA48, rec + 0xc);
            break;
        case 1:
            *(f32 *)(lbl_80437D88.x00 + 0x0) = *(f32 *)(rec + 0x0);
            *(f32 *)(lbl_80437D88.x00 + 0x4) = *(f32 *)(rec + 0x58);
            *(f32 *)(lbl_80437D88.x00 + 0x8) = *(f32 *)(rec + 0xc);
            *(f32 *)(lbl_80437D88.x00 + 0xc) = *(f32 *)(rec + 0x10);
            *(f32 *)(lbl_80437D88.x00 + 0x10) = *(f32 *)(rec + 0x14);
            *(Vec *)(lbl_80437D88.x00 + 0x14) = *(Vec *)(rec + 0x18);
            *(Vec *)(lbl_80437D88.x00 + 0x20) = *(Vec *)(rec + 0x24);
            *(Vec *)(lbl_80437D88.x00 + 0x2c) = *(Vec *)(rec + 0x30);
            *(f32 *)(lbl_80437D88.x00 + 0x38) = *(f32 *)(rec + 0x3c);
            *(f32 *)(lbl_80437D88.x00 + 0x3c) = *(f32 *)(rec + 0x40);
            *(f32 *)(lbl_80437D88.x00 + 0x40) = *(f32 *)(rec + 0x44);
            *(f32 *)(lbl_80437D88.x00 + 0x44) = *(f32 *)(rec + 0x48);
            *(f32 *)(lbl_80437D88.x00 + 0x48) = *(f32 *)(rec + 0x4c);
            *(f32 *)(lbl_80437D88.x00 + 0x4c) = *(f32 *)(rec + 0x50);
            *(f32 *)(lbl_80437D88.x00 + 0x50) = *(f32 *)(rec + 0x54);
            *(u8 *)(lbl_80437D88.x00 + 0x54) = *(u8 *)(rec + 0x5c);
            *(u32 *)(lbl_80437D88.x00 + 0x58) = *(u32 *)(rec + 0x60);
            *(u32 *)(lbl_80437D88.x00 + 0x5c) = *(u32 *)(rec + 0x64);
            *(u32 *)(lbl_80437D88.x00 + 0x60) = *(u32 *)(rec + 0x68);
            *(f32 *)(lbl_80437D88.x00 + 0x64) = *(f32 *)(rec + 0x6c);
            break;
        case 2:
            wait = 1;
            if ((u8)lbl_8055E7E8 == 0) {
                lbl_8055E7E8 = 1;
                lbl_8055E7EC = getRaceStepCount();
                triggerRaceRestartFade();
            } else if (lbl_8055E7EC == getRaceStepCount()) {
            } else {
                wait = 0;
            }
            break;
        case 3:
            switch (*(s32 *)(rec + 0x10)) {
            case 0:
                unloadCurrentStreamBank(*(s32 *)(rec + 0xc), 0);
                break;
            case 1:
                Abend_Log(str + 0x320, *(s32 *)(rec + 0xc), *(u8 *)(rec + 0x15), *(u8 *)(rec + 0x14));
                if (*(u8 *)(rec + 0x15) != 0) musicPreRaceSoundCommandStub();
                if (*(u32 *)(rec + 0xc) == 0xFFFFFFFF) musicPreRaceAllTracksStub();
                else musicPreRaceNamedTrackStub();
                if (*(u8 *)(rec + 0x14) == 0) lbl_8055E7E9 = 1;
                else lbl_8055E7E9 = 0;
                break;
            }
            break;
        case 4: {
            n = 0;
            for (j = 0; j < sPlayerCount; j++) {
                if (((s32 (*)(s32, s32))isPlayerInMask)(*(s32 *)(rec + 0xc), (int)j) == 0) continue;
                if (carTypeIsReal(*(s32 *)(getRegisteredObject(j) + 0x1f0), 0) == 0) continue;
                p = getRegisteredObject(j);
                if (p == 0) break;
                place.id = -1;
                place.m.rot.m[0] = one;
                place.m.rot.m[1] = lbl_80562970;
                place.m.rot.m[2] = lbl_80562970;
                place.m.rot.m[3] = lbl_80562970;
                place.m.rot.m[4] = one;
                place.m.rot.m[5] = lbl_80562970;
                place.m.rot.m[6] = lbl_80562970;
                place.m.rot.m[7] = lbl_80562970;
                place.m.rot.m[8] = one;
                place.m.trans.x = lbl_80562970;
                place.m.trans.y = lbl_80562970;
                place.m.trans.z = lbl_80562970;
                switch (*(s32 *)(rec + 0x210)) {
                case 1:
                    applyYOffsetAndZRotation((s32)pl, *(f32 *)(rec + 0x218) + (f32)n * *(f32 *)(rec + 0x21c), *(f32 *)(rec + 0x220));
                    break;
                case 0:
                    lane[0] = *(f32 *)(rec + 0x218) + *(f32 *)(rec + 0x224) * (f32)n;
                    lane[1] = *(f32 *)(rec + 0x21c) + *(f32 *)(rec + 0x228) * (f32)n;
                    setupCameraFrameFromAngle((s32)pl, (s32)lane, *(f32 *)(rec + 0x220));
                    break;
                case 2:
                    ((u32 *)xz)[0] = *(u32 *)(rec + 0x218);
                    ((u32 *)xz)[1] = *(u32 *)(rec + 0x21c);
                    if (getRaceStateBlock()[1] & 0x100) {
                        src = (struct PlayerXf *)(p + 0x274);
                        xf.place.m.rot = src->place.m.rot;
                        xf.place.m.trans = src->place.m.trans;
                        xf.place.pos = src->place.pos;
                        xf.place.unk3c = src->place.unk3c;
                        xf.place.id = src->place.id;
                        xf.extra[0] = src->extra[0];
                        xf.extra[1] = src->extra[1];
                        xf.extra[2] = src->extra[2];
                        dispatchStartPlacement(&xf, j, *(s32 *)(p + 0x1f0));
                        place.m.rot = xf.place.m.rot;
                        place.m.trans = xf.place.m.trans;
                        place.pos = xf.place.pos;
                        place.unk3c = xf.place.unk3c;
                        place.id = xf.place.id;
                    } else if (getRaceStateBlock()[1] & 0x100) {
                        register u8 *obj;
                        lift = liftBase + (*(f32 *)(getLeagueData(-1) + 4) + getAIGapDistance());
                        obj = (u8 *)getDeitySlotThunk(j);
                        applyPathSampleMode0(pl, (*(s32 (**)(void *))(*(u8 **)obj + 0x18))(obj), lbl_80562970,
                                    xz[1] + -lift * (f32)n);
                    } else {
                        mtx.rot = ((struct Mtx34 *)(p + 0x274))->rot;
                        mtx.trans = ((struct Mtx34 *)(p + 0x274))->trans;
                        euler[1] = *(f32 *)(rec + 0x220);
                        euler[0] = lbl_80562970;
                        euler[2] = lbl_80562970;
                        buildEulerRotationMatrix(rot, euler);
                        mat33Mul((s32)&mtx, rot, (s32)&mtx);
                        x = xz[0];
                        mtx.trans.y += mtx.rot.m[1] * x;
                        mtx.trans.x += mtx.rot.m[0] * x;
                        mtx.trans.z += mtx.rot.m[2] * x;
                        
                        mtx.trans.y += mtx.rot.m[7] * (xz[1]);
                        mtx.trans.x += mtx.rot.m[6] * (xz[1]);
                        mtx.trans.z += (xz[1]) * mtx.rot.m[8];
                        angle = atan2Thunk(mtx.rot.m[6], mtx.rot.m[8]);
                        pos2[1] = mtx.trans.z;
                        pos2[0] = mtx.trans.x;
                        setupCameraFrameFromAngle((s32)pl, (s32)pos2, angle);
                    }
                    break;
                default:
                    Abend_Panic(str + 0x340);
                    break;
                }
                scale = *(f32 *)(rec + 0x214);
                place.pos.x = place.m.rot.m[6] * scale;
                place.pos.y = place.m.rot.m[7] * scale;
                place.pos.z = place.m.rot.m[8] * scale;
                (*(void (**)(u8 *, struct Placement *))(*(u8 **)p + 0x54))(p, &place);
                if (carTypeIsReal(*(s32 *)(p + 0x1f0), 0) != 0 && (getRaceStateBlock()[1] & 0x1400)) {
                    updateTrailerCar(j);
                }
                n++;
            }
            
            }break;
        case 5: {
            u8 *slot = dst + 0xa8;
            for (j = 0; j < sPlayerCount; j++) {
                if (((s32 (*)(s32, s32))isPlayerInMask)(*(s32 *)(rec + 0xc), j) != 0) {
                    *(u32 *)(slot + 0x0) = *(u32 *)(rec + 0x210);
                    *(u32 *)(slot + 0x4) = *(u32 *)(rec + 0x214);
                    *(f32 *)(slot + 0x8) = *(f32 *)(rec + 0x218);
                    *(f32 *)(slot + 0xc) = *(f32 *)(rec + 0x21c);
                    *(f32 *)(slot + 0x10) = *(f32 *)(rec + 0x220);
                }
                slot += 0x14;
            }
            break;
        }
        case 7:
            lbl_80437D88.x9C = (s32)(rec + 0x10c);
            lbl_80437D88.xA0 = (s32)(rec + 0xc);
            lbl_80437D88.xA4 = sCurrentGameTime;
            break;
        default:
            Abend_Log(str + 0x22c, *(u32 *)(rec + 8));
            break;
        }
        if (wait) {
            sEventTimeBase = sEventTimeBase - (t - *(f32 *)rec);
            lbl_8055E7F4--;
            return;
        }
    }
}
#pragma pop
void setTruckFloat25EC(void *, float);
void setTruckFloat25E8(void *, float);
void resetCarGearDir(void *);
void setTruckSteerValue(void *, float);
void setTruckSteeringField25E0(void *, float);
void setTruckBrakeValue(void *, float);
void *getDeitySlotThunk(s32);
void pathFollowerStepThunk(void *, float *);
void advancePathFollower(void *, float *, float *, void *, void *, float);
float classifyMotionPair(float *, float, float);
extern float lbl_805629AC;
extern float lbl_805629B8;
extern float lbl_805629BC;
extern char lbl_80437E30[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_801C56AC(void)
{
  struct DeitySlot {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void *getPath(void);
  };
  char *cfg;
  s32 i;
  void *obj;
  void *vobj;
  void *obj2;
  float buf[20];
  float var_f23;
  if (((u8) sDebugModeEnabled) == 0)
  {
    return;
  }
  cfg = lbl_80437E30;
  i = 0;
  for (;;)
  {
    obj = getRegisteredObject(i);
    if (obj == 0)
    {
      return;
    }
    var_f23 = *((float *) (cfg + 8));
    setTruckFloat25EC(obj, 0.0f);
    setTruckFloat25E8(obj, 1.0f);
    resetCarGearDir(obj);
    setTruckSteerValue(obj, 0.0f);
    vobj = ((DeitySlot *) getDeitySlotThunk(i))->getPath();
    buf[6] = *((float *) (((u8 *) obj) + 0x60));
    buf[7] = *((float *) (((u8 *) obj) + 0x68));
    pathFollowerStepThunk(vobj, &buf[6]);
    if ((*((s32 *) (cfg + 0))) == 5)
    {
      goto L2ac8;
    }
    if ((*((s32 *) (cfg + 0))) == 0)
    {
      goto L2ac8;
    }
    {
      s32 idx;
      s32 cfg4;
      cfg4 = *((s32 *) (cfg + 4));
      idx = 1;
      buf[4] = 0.0f;
      buf[5] = 0.0f;
      if (cfg4 > 1)
      {
        idx = ((i + sPlayerCount) - cfg4) % sPlayerCount;
      }
      obj2 = getRegisteredObject(idx);
      if ((*((s32 *) (cfg + 0))) == 2)
      {
        buf[4] = *((float *) (cfg + 0xC));
        buf[5] = *((float *) (cfg + 0x10));
      }
      else
        if (((*((s32 *) (cfg + 0))) == 1) || ((*((s32 *) (cfg + 0))) == 4))
      {
        float amount;
        float k;
        amount = *((float *) (cfg + 0x10));
        if (5.0f > amount)
        {
          amount = 5.0f;
        }
        advancePathFollower(vobj, &buf[4], &buf[2], 0, 0, amount);
        k = *((float *) (cfg + 0xC));
        buf[4] = buf[4] + (buf[2] * k);
        buf[5] = buf[5] + (buf[3] * k);
      }
      else
      {
        float o44;
        float o3c;
        buf[4] = *((float *) (((u8 *) obj2) + 0x60));
        buf[5] = *((float *) (((u8 *) obj2) + 0x68));
        o44 = *((float *) (((u8 *) obj) + 0x44));
        o3c = *((float *) (((u8 *) obj) + 0x3C));
        buf[1] = o44;
        buf[0] = o3c;
        buf[5] = buf[5] + (o44 * (*((float *) (cfg + 0xC))));
        buf[4] = buf[4] + (o3c * (*((float *) (cfg + 0xC))));
      }
      {
        float vx;
        float vy;
        vx = buf[4] - buf[6];
        vy = buf[5] - buf[7];
        buf[4] = vx;
        buf[5] = vy;
        buf[11] = vx;
        buf[12] = 0.0f;
        buf[13] = vy;
        {
          float dot;
          float v;
          dot = PSVECDotProduct((Vec *) (&buf[11]), (Vec *) (((u8 *) obj) + 0x3C));
          v = (0.1f * dot) + (0.9f * (-(*((float *) (((u8 *) obj) + 0x128)))));
          v = (1.0f < v) ? (1.0f) : (v);
          v = (v > -1.0f) ? (v) : (-1.0f);
          setTruckSteerValue(obj, v);
        }
      }
      if (((u32) ((*((s32 *) (cfg + 0))) - 3)) <= 1U)
      {
        float tmp16;
        float o2_25d4;
        buf[8] = (*((float *) (((u8 *) obj2) + 0x60))) - (*((float *) (((u8 *) obj) + 0x60)));
        buf[9] = (*((float *) (((u8 *) obj2) + 0x64))) - (*((float *) (((u8 *) obj) + 0x64)));
        buf[10] = (*((float *) (((u8 *) obj2) + 0x68))) - (*((float *) (((u8 *) obj) + 0x68)));
        var_f23 = PSVECDotProduct((Vec *) (&buf[8]), (Vec *) (((u8 *) obj) + 0x54)) - (*((float *) (cfg + 0x10)));
        tmp16 = 0.5f + ((*((float *) (cfg + 8))) - (*((float *) (((u8 *) obj) + 0x25D4))));
        buf[17] = 0.0f;
        o2_25d4 = *((float *) (((u8 *) obj2) + 0x25D4));
        buf[18] = o2_25d4;
        buf[19] = 0.0f;
        buf[14] = -var_f23;
        buf[15] = *((float *) (((u8 *) obj) + 0x25D4));
        buf[16] = tmp16;
        {
          float t;
          float f21;
          float v0;
          float v1;
          float base;
          t = classifyMotionPair(&buf[14], buf[16], o2_25d4);
          f21 = t;
          v0 = 10.0f * t;
          v0 = (1.0f < v0) ? (1.0f) : (v0);
          v0 = (v0 > 0.0f) ? (v0) : (0.0f);
          setTruckSteeringField25E0(obj, v0);
          v1 = -f21;
          v1 = (1.0f < v1) ? (1.0f) : (v1);
          v1 = (v1 > 0.0f) ? (v1) : (0.0f);
          setTruckBrakeValue(obj, v1);
          base = *((float *) (((u8 *) obj2) + 0x25D4));
          base += 0.5f * ((*((float *) (cfg + 8))) - base);
          if (var_f23 > 0.0f)
          {
            var_f23 = base + (0.5f * (var_f23 * (*((float *) (cfg + 8)))));
          }
          else
          {
            var_f23 = base + (2.0f * (var_f23 * (*((float *) (cfg + 8)))));
          }
        }
      }
    }
    L2ac8:
    {
      s32 _t = *((s32 *) (cfg + 0));
      if (_t == 5)
      {
        setTruckSteeringField25E0(obj, 1.0f);
        setTruckBrakeValue(obj, 0.0f);
        {
          float x;
          x = *((float *) (cfg + 0xC));
          x = (1.0f < x) ? (1.0f) : (x);
          x = (x > -1.0f) ? (x) : (-1.0f);
          setTruckSteerValue(obj, x);
        }
        goto LloopEnd;
      }
      if (_t == 3)
      {
        goto LloopEnd;
      }
      if (_t == 4)
      {
        goto LloopEnd;
      }
    }

    {
      float o;
      double fabs_tmp;
      float absf;
      o = *((float *) (((u8 *) obj) + 0x25D4));
      fabs_tmp = __fabs((double) var_f23);
      absf = (float) fabs_tmp;
      if (!(absf <= s_floatEpsilon[0]))
      {
        float a;
        float b;
        a = 0.5f * (var_f23 - o);
        a = (1.0f < a) ? (1.0f) : (a);
        a = (a > 0.0f) ? (a) : (0.0f);
        setTruckSteeringField25E0(obj, a);
        b = 0.5f * (o - var_f23);
        b = (1.0f < b) ? (1.0f) : (b);
        b = (b > 0.0f) ? (b) : (0.0f);
        setTruckBrakeValue(obj, b);
      }
      else
      {
        setTruckSteeringField25E0(obj, 0.0f);
        setTruckBrakeValue(obj, 1.0f);
        setTruckFloat25EC(obj, 0.0f);
        setTruckFloat25E8(obj, 1.0f);
        resetCarGearDir(obj);
      }
    }
    LloopEnd:
    i += 1;

    cfg += 0x14;
    if (i < 8)
    {
      continue;
    }
    return;
  }

}
#pragma pop
/* Returns the debug-mode-enabled flag stored in sDebugModeEnabled: nonzero while the
 * debug overlay/input mode (toggled via initDebugActionTimeline) is active. */
/* Report the debug-mode flag in sDebugModeEnabled (nonzero while debug overlay/input mode is active). */ s32 isDebugModeEnabled(void) {
    return (u8)sDebugModeEnabled;
}

extern s32 lbl_8055E800;
extern u8 lbl_8055E818, lbl_8055E819;
extern f32 lbl_805629A0, lbl_805629AC, lbl_805629C0, lbl_805629C4;
extern char lbl_80336E88[];
extern s32 getVehicleSlotIndex(s32);
extern f32 dotProduct3(f32, f32, f32, f32, f32, f32);
extern void transformPoint(void *, void *, void *);
extern void setSoundManagerSlotData(void *, s32);
extern void Abend_Panic(void *, ...);
extern struct Unk_80437D88 lbl_80437D88;
#pragma scheduling invalid_target
#pragma push
#pragma use_lmw_stmw off
s32 fn_801C5B68(char *arg0, s32 arg1) {
    extern char lbl_8055E80C;
    struct Unk_80437D88 *state = &lbl_80437D88;
    void *sp28;
    void *sp24;
    s32 sp20;
    union { f32 rotation[9]; f32 basis[12]; } matrixTemp;
    f32 saved[12];
    union { f32 velocity[3]; f32 axis[3]; } vectorTemp;
    union { f32 translated[3]; f32 offset[3]; } resultTemp;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f23;
    float var_f29;
    s32 temp_r10;
    s32 temp_r5;
    s32 var_r29;
    char *temp_r31;
    char *temp_r4;
    char *temp_r5_2;
    char *temp_r6;
    char *temp_r9;

    if (arg1 == 0) {
        lbl_8055E800 += 1;
    }
    if ((isDebugModeEnabled() != 0) && ((u8) lbl_8055E80C == 0)) {
        temp_f0 = (f32) (*(f32 *)((char *)(state) + 0x50));
        (*(f32 *)((char *)(&sCurrentDebugMatrix) + 0x24)) = (f32) (*(f32 *)((char *)(state) + 8));
        (*(f32 *)((char *)(&sCurrentDebugMatrix) + 0x28)) = (f32) (*(f32 *)((char *)(state) + 0xC));
        (*(f32 *)((char *)(&sCurrentDebugMatrix) + 0x2C)) = (f32) (*(f32 *)((char *)(state) + 0x10));
        {
            u32 *src = (u32 *)((char *)state + 0x14);
            u32 *dst = (u32 *)sCurrentDebugMatrix;
            u32 copy8 = src[8];
            u32 copy7 = src[7];
            u32 copy6 = src[6];
            u32 copy5 = src[5];
            u32 copy4 = src[4];
            u32 copy3 = src[3];
            u32 copy2 = src[2];
            u32 copy1 = src[1];
            u32 copy0 = src[0];
            dst[0] = copy0;
            dst[1] = copy1;
            dst[2] = copy2;
            dst[3] = copy3;
            dst[4] = copy4;
            dst[5] = copy5;
            dst[6] = copy6;
            dst[7] = copy7;
            dst[8] = copy8;
        }
        sCurrentFov = temp_f0;
    }
    if ((isDebugModeEnabled() == 0) || ((u8) lbl_8055E80C != 0)) {
        return 0;
    }
    if ((s8) lbl_8055E818 == 0) {
        lbl_8055E818 = 1;
    }
    if ((s8) lbl_8055E819 == 0) {
        lbl_8055E819 = 1;
    }
    memset(arg0, 0, 0xE0);
    var_r29 = getVehicleSlotIndex(arg1);
    if ((s32) (*(s32 *)((char *)(state) + 0x58)) >= 0) {
        var_r29 = (*(s32 *)((char *)(state) + 0x58));
    }
    temp_r31 = (char *)getRegisteredObject(var_r29);
    (*(s32 *)((char *)(arg0) + 0x68)) = (s32) ((*(s32 *)((char *)(arg0) + 0x68)) | 5);
    if (getEventElapsed() > (*(f32 *)((char *)(state) + 4))) {
        var_f29 = (*(f32 *)((char *)(state) + 4)) - (*(f32 *)((char *)(state) + 0));
    } else {
        var_f29 = getEventElapsed() - (*(f32 *)((char *)(state) + 0));
    }
    temp_f2 = (*(f32 *)((char *)(state) + 4)) - (*(f32 *)((char *)(state) + 0));
    if (temp_f2 > lbl_805629AC) {
        temp_f3 = var_f29 / temp_f2;
        var_f0 = lbl_80562990;
        if (temp_f3 < var_f0) {

        } else {
            var_f0 = sOneFloat;
            if (temp_f3 > var_f0) {

            } else if (temp_f3 > lbl_80562970) {
                var_f0 = (temp_f3 * (lbl_805629C0 * temp_f3 * temp_f3)) + (lbl_805629C4 * temp_f3 * temp_f3);
            } else {
                var_f0 = (temp_f3 * (lbl_805629C0 * temp_f3 * temp_f3)) - (lbl_805629C4 * temp_f3 * temp_f3);
            }
        }
        if ((s32) (*(u8 *)((char *)(state) + 0x54)) != 0) {
            var_f29 = var_f0 * temp_f2;
        }
    }
    (*(f32 *)((char *)(arg0) + 0x24)) = (f32) (*(f32 *)((char *)(state) + 8));
    (*(f32 *)((char *)(arg0) + 0x28)) = (f32) (*(f32 *)((char *)(state) + 0xC));
    (*(f32 *)((char *)(arg0) + 0x2C)) = (f32) (*(f32 *)((char *)(state) + 0x10));
    (*(f32 *)((char *)(arg0) + 0)) = (f32) (*(f32 *)((char *)(state) + 0x14));
    (*(f32 *)((char *)(arg0) + 4)) = (f32) (*(f32 *)((char *)(state) + 0x18));
    (*(f32 *)((char *)(arg0) + 8)) = (f32) (*(f32 *)((char *)(state) + 0x1C));
    (*(f32 *)((char *)(arg0) + 0xC)) = (f32) (*(f32 *)((char *)(state) + 0x20));
    (*(f32 *)((char *)(arg0) + 0x10)) = (f32) (*(f32 *)((char *)(state) + 0x24));
    (*(f32 *)((char *)(arg0) + 0x14)) = (f32) (*(f32 *)((char *)(state) + 0x28));
    (*(f32 *)((char *)(arg0) + 0x18)) = (f32) (*(f32 *)((char *)(state) + 0x2C));
    (*(f32 *)((char *)(arg0) + 0x1C)) = (f32) (*(f32 *)((char *)(state) + 0x30));
    (*(f32 *)((char *)(arg0) + 0x20)) = (f32) (*(f32 *)((char *)(state) + 0x34));
    temp_f8 = (*(f32 *)((char *)(state) + 0x38)) * var_f29;
    temp_f6 = (*(f32 *)((char *)(state) + 0x3C)) * var_f29;
    temp_f7 = (*(f32 *)((char *)(state) + 0x40)) * var_f29;
    vectorTemp.velocity[0] = temp_f8;
    vectorTemp.velocity[1] = temp_f6;
    vectorTemp.velocity[2] = temp_f7;
    if (&resultTemp.translated[0] == &vectorTemp.velocity[0]) {
        f32 translatedX = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x18))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 0))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0xC))));
        f32 translatedY = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x1C))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 4))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0x10))));
        f32 translatedZ = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x20))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 8))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0x14))));
        resultTemp.translated[0] = translatedX;
        resultTemp.translated[1] = translatedY;
        resultTemp.translated[2] = translatedZ;
    } else {
        resultTemp.translated[0] = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x18))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 0))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0xC))));
        resultTemp.translated[1] = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x1C))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 4))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0x10))));
        resultTemp.translated[2] = (temp_f7 * (*(f32 *)((char *)(arg0) + 0x20))) + ((temp_f8 * (*(f32 *)((char *)(arg0) + 8))) + (temp_f6 * (*(f32 *)((char *)(arg0) + 0x14))));
    }
    (*(f32 *)((char *)(arg0) + 0x24)) = (f32) ((*(f32 *)((char *)(arg0) + 0x24)) + resultTemp.translated[0]);
    (*(f32 *)((char *)(arg0) + 0x28)) = (f32) ((*(f32 *)((char *)(arg0) + 0x28)) + resultTemp.translated[1]);
    (*(f32 *)((char *)(arg0) + 0x2C)) = (f32) ((*(f32 *)((char *)(arg0) + 0x2C)) + resultTemp.translated[2]);
    temp_f2_2 = (*(f32 *)((char *)(state) + 0x44)) * var_f29;
    temp_f1 = (*(f32 *)((char *)(state) + 0x48)) * var_f29;
    vectorTemp.axis[0] = temp_f2_2;
    vectorTemp.axis[1] = temp_f1;
    vectorTemp.axis[2] = (*(f32 *)((char *)(state) + 0x4C)) * var_f29;
    temp_f1_2 = PSVECMag((Vec *)&vectorTemp.axis[0]);
    if (temp_f1_2 > lbl_805629A0) {
        temp_f4 = sOneFloat / temp_f1_2;
        temp_f31 = temp_f4 * vectorTemp.axis[0];
        temp_f24 = temp_f4 * vectorTemp.axis[1];
        temp_f23 = temp_f4 * vectorTemp.axis[2];
        temp_f30 = (f32) sin(temp_f1_2);
        temp_f9 = (f32) cos(temp_f1_2);
        temp_f0 = sOneFloat - temp_f9;
        temp_f3_2 = temp_f30 * temp_f23;
        temp_f6_2 = temp_f0 * temp_f31;
        temp_f4_2 = temp_f24 * temp_f6_2;
        matrixTemp.rotation[0] = temp_f9 + (temp_f0 * (temp_f31 * temp_f31));
        temp_f6_3 = temp_f23 * temp_f6_2;
        temp_f2_3 = temp_f30 * temp_f24;
        matrixTemp.rotation[1] = temp_f4_2 + temp_f3_2;
        temp_f3_3 = temp_f23 * (temp_f0 * temp_f24);
        temp_f0_2 = temp_f30 * temp_f31;
        matrixTemp.rotation[3] = temp_f4_2 - temp_f3_2;
        matrixTemp.rotation[2] = temp_f6_3 - temp_f2_3;
        matrixTemp.rotation[4] = temp_f9 + (temp_f0 * (temp_f24 * temp_f24));
        matrixTemp.rotation[5] = temp_f3_3 + temp_f0_2;
        matrixTemp.rotation[6] = temp_f6_3 + temp_f2_3;
        matrixTemp.rotation[7] = temp_f3_3 - temp_f0_2;
        matrixTemp.rotation[8] = temp_f9 + (temp_f0 * (temp_f23 * temp_f23));
    } else {
        matrixTemp.rotation[1] = lbl_80562970;
        matrixTemp.rotation[0] = sOneFloat;
        matrixTemp.rotation[2] = lbl_80562970;
        matrixTemp.rotation[3] = lbl_80562970;
        matrixTemp.rotation[4] = sOneFloat;
        matrixTemp.rotation[5] = lbl_80562970;
        matrixTemp.rotation[6] = lbl_80562970;
        matrixTemp.rotation[7] = lbl_80562970;
        matrixTemp.rotation[8] = sOneFloat;
    }
    if ((void *)arg0 != (void *)&matrixTemp.rotation[0]) {
        temp_f31_2 = dotProduct3((*(f32 *)((char *)(arg0) + 0)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0xC)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[2]);
        temp_f30_2 = dotProduct3((*(f32 *)((char *)(arg0) + 0)), matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0xC)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[5]);
        temp_f28 = dotProduct3((*(f32 *)((char *)(arg0) + 0)), matrixTemp.rotation[6], (*(f32 *)((char *)(arg0) + 0xC)), matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[8]);
        temp_f27 = dotProduct3((*(f32 *)((char *)(arg0) + 4)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0x10)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[2]);
        temp_f26 = dotProduct3((*(f32 *)((char *)(arg0) + 4)), matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0x10)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[5]);
        temp_f25 = dotProduct3((*(f32 *)((char *)(arg0) + 4)), matrixTemp.rotation[6], (*(f32 *)((char *)(arg0) + 0x10)), matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[8]);
        temp_f24_2 = dotProduct3((*(f32 *)((char *)(arg0) + 8)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0x14)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[2]);
        temp_f23_2 = dotProduct3((*(f32 *)((char *)(arg0) + 8)), matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0x14)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[5]);
        temp_f1_3 = dotProduct3((*(f32 *)((char *)(arg0) + 8)), matrixTemp.rotation[6], (*(f32 *)((char *)(arg0) + 0x14)), matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[8]);
        (*(f32 *)((char *)(arg0) + 0)) = temp_f31_2;
        (*(f32 *)((char *)(arg0) + 0xC)) = temp_f30_2;
        (*(f32 *)((char *)(arg0) + 0x18)) = temp_f28;
        (*(f32 *)((char *)(arg0) + 4)) = temp_f27;
        (*(f32 *)((char *)(arg0) + 0x10)) = temp_f26;
        (*(f32 *)((char *)(arg0) + 0x1C)) = temp_f25;
        (*(f32 *)((char *)(arg0) + 8)) = temp_f24_2;
        (*(f32 *)((char *)(arg0) + 0x14)) = temp_f23_2;
        (*(f32 *)((char *)(arg0) + 0x20)) = temp_f1_3;
    } else {
        temp_f1_4 = dotProduct3((*(f32 *)((char *)(arg0) + 0)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0xC)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[2]);
        (*(f32 *)((char *)(arg0) + 0)) = temp_f1_4;
        temp_f1_5 = dotProduct3((f32) temp_f1_4, matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0xC)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[5]);
        (*(f32 *)((char *)(arg0) + 0xC)) = temp_f1_5;
        (*(f32 *)((char *)(arg0) + 0x18)) = dotProduct3((*(f32 *)((char *)(arg0) + 0)), matrixTemp.rotation[6], (f32) temp_f1_5, matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x18)), matrixTemp.rotation[8]);
        temp_f1_6 = dotProduct3((*(f32 *)((char *)(arg0) + 4)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0x10)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[2]);
        (*(f32 *)((char *)(arg0) + 4)) = temp_f1_6;
        temp_f1_7 = dotProduct3((f32) temp_f1_6, matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0x10)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[5]);
        (*(f32 *)((char *)(arg0) + 0x10)) = temp_f1_7;
        (*(f32 *)((char *)(arg0) + 0x1C)) = dotProduct3((*(f32 *)((char *)(arg0) + 4)), matrixTemp.rotation[6], (f32) temp_f1_7, matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x1C)), matrixTemp.rotation[8]);
        temp_f1_8 = dotProduct3((*(f32 *)((char *)(arg0) + 8)), matrixTemp.rotation[0], (*(f32 *)((char *)(arg0) + 0x14)), matrixTemp.rotation[1], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[2]);
        (*(f32 *)((char *)(arg0) + 8)) = temp_f1_8;
        temp_f1_9 = dotProduct3((f32) temp_f1_8, matrixTemp.rotation[3], (*(f32 *)((char *)(arg0) + 0x14)), matrixTemp.rotation[4], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[5]);
        (*(f32 *)((char *)(arg0) + 0x14)) = temp_f1_9;
        (*(f32 *)((char *)(arg0) + 0x20)) = dotProduct3((*(f32 *)((char *)(arg0) + 8)), matrixTemp.rotation[6], (f32) temp_f1_9, matrixTemp.rotation[7], (*(f32 *)((char *)(arg0) + 0x20)), matrixTemp.rotation[8]);
    }
    if ((s32) (*(s32 *)((char *)(state) + 0x58)) >= 0) {
        {
            u32 *src = (u32 *)arg0;
            u32 *dst = (u32 *)saved;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            dst[8] = src[8];
            dst[9] = src[9];
            dst[10] = src[10];
            dst[11] = src[11];
        }
        switch ((s32) (*(s32 *)((char *)(state) + 0x5C))) { /* irregular */
        case 0:
            matrixTemp.basis[1] = lbl_80562970;
            matrixTemp.basis[0] = sOneFloat;
            matrixTemp.basis[2] = lbl_80562970;
            matrixTemp.basis[3] = lbl_80562970;
            matrixTemp.basis[4] = sOneFloat;
            matrixTemp.basis[5] = lbl_80562970;
            matrixTemp.basis[6] = lbl_80562970;
            matrixTemp.basis[7] = lbl_80562970;
            matrixTemp.basis[8] = sOneFloat;
            matrixTemp.basis[9] = lbl_80562970;
            matrixTemp.basis[10] = lbl_80562970;
            matrixTemp.basis[11] = lbl_80562970;
            break;
        case 1:
            matrixTemp.basis[0] = (*(f32 *)((char *)(temp_r31) + 0x274));
            matrixTemp.basis[1] = (*(f32 *)((char *)(temp_r31) + 0x278));
            matrixTemp.basis[2] = (*(f32 *)((char *)(temp_r31) + 0x27C));
            matrixTemp.basis[3] = (*(f32 *)((char *)(temp_r31) + 0x280));
            matrixTemp.basis[4] = (*(f32 *)((char *)(temp_r31) + 0x284));
            matrixTemp.basis[5] = (*(f32 *)((char *)(temp_r31) + 0x288));
            matrixTemp.basis[6] = (*(f32 *)((char *)(temp_r31) + 0x28C));
            matrixTemp.basis[7] = (*(f32 *)((char *)(temp_r31) + 0x290));
            matrixTemp.basis[8] = (*(f32 *)((char *)(temp_r31) + 0x294));
            matrixTemp.basis[9] = (*(f32 *)((char *)(temp_r31) + 0x298));
            matrixTemp.basis[10] = (*(f32 *)((char *)(temp_r31) + 0x29C));
            matrixTemp.basis[11] = (*(f32 *)((char *)(temp_r31) + 0x2A0));
            break;
        case 2:
            matrixTemp.basis[0] = (*(f32 *)((char *)(temp_r31) + 0x70));
            matrixTemp.basis[1] = (*(f32 *)((char *)(temp_r31) + 0x74));
            matrixTemp.basis[2] = (*(f32 *)((char *)(temp_r31) + 0x78));
            matrixTemp.basis[3] = (*(f32 *)((char *)(temp_r31) + 0x7C));
            matrixTemp.basis[4] = (*(f32 *)((char *)(temp_r31) + 0x80));
            matrixTemp.basis[5] = (*(f32 *)((char *)(temp_r31) + 0x84));
            matrixTemp.basis[6] = (*(f32 *)((char *)(temp_r31) + 0x88));
            matrixTemp.basis[7] = (*(f32 *)((char *)(temp_r31) + 0x8C));
            matrixTemp.basis[8] = (*(f32 *)((char *)(temp_r31) + 0x90));
            matrixTemp.basis[9] = (*(f32 *)((char *)(temp_r31) + 0x94));
            matrixTemp.basis[10] = (*(f32 *)((char *)(temp_r31) + 0x98));
            matrixTemp.basis[11] = (*(f32 *)((char *)(temp_r31) + 0x9C));
            break;
        default:
            Abend_Panic(&lbl_80336E88);
            break;
        }
        if ((s32) (*(s32 *)((char *)(state) + 0x5C)) != 1) {
            transformPoint(arg0 + 0x24, &saved[9], &matrixTemp.basis[0]);
            mat33Mul((s32)arg0, &saved[0], (s32)&matrixTemp.basis[0]);
        } else {
            (*(f32 *)((char *)(arg0) + 0x24)) = matrixTemp.basis[9];
            (*(f32 *)((char *)(arg0) + 0x28)) = matrixTemp.basis[10];
            (*(f32 *)((char *)(arg0) + 0x2C)) = matrixTemp.basis[11];
            if (((void *)arg0 == (void *)&saved[0]) || ((void *)arg0 == (void *)&matrixTemp.basis[0])) {
                temp_f23_3 = dotProduct3(matrixTemp.basis[0], saved[0], matrixTemp.basis[3], saved[1], matrixTemp.basis[6], saved[2]);
                temp_f24_3 = dotProduct3(matrixTemp.basis[0], saved[3], matrixTemp.basis[3], saved[4], matrixTemp.basis[6], saved[5]);
                temp_f25_2 = dotProduct3(matrixTemp.basis[0], saved[6], matrixTemp.basis[3], saved[7], matrixTemp.basis[6], saved[8]);
                temp_f26_2 = dotProduct3(matrixTemp.basis[1], saved[0], matrixTemp.basis[4], saved[1], matrixTemp.basis[7], saved[2]);
                temp_f27_2 = dotProduct3(matrixTemp.basis[1], saved[3], matrixTemp.basis[4], saved[4], matrixTemp.basis[7], saved[5]);
                temp_f28_2 = dotProduct3(matrixTemp.basis[1], saved[6], matrixTemp.basis[4], saved[7], matrixTemp.basis[7], saved[8]);
                temp_f31_3 = dotProduct3(matrixTemp.basis[2], saved[0], matrixTemp.basis[5], saved[1], matrixTemp.basis[8], saved[2]);
                temp_f30_3 = dotProduct3(matrixTemp.basis[2], saved[3], matrixTemp.basis[5], saved[4], matrixTemp.basis[8], saved[5]);
                temp_f1_10 = dotProduct3(matrixTemp.basis[2], saved[6], matrixTemp.basis[5], saved[7], matrixTemp.basis[8], saved[8]);
                (*(f32 *)((char *)(arg0) + 0)) = temp_f23_3;
                (*(f32 *)((char *)(arg0) + 0xC)) = temp_f24_3;
                (*(f32 *)((char *)(arg0) + 0x18)) = temp_f25_2;
                (*(f32 *)((char *)(arg0) + 4)) = temp_f26_2;
                (*(f32 *)((char *)(arg0) + 0x10)) = temp_f27_2;
                (*(f32 *)((char *)(arg0) + 0x1C)) = temp_f28_2;
                (*(f32 *)((char *)(arg0) + 8)) = temp_f31_3;
                (*(f32 *)((char *)(arg0) + 0x14)) = temp_f30_3;
                (*(f32 *)((char *)(arg0) + 0x20)) = temp_f1_10;
            } else {
                (*(f32 *)((char *)(arg0) + 0)) = dotProduct3(matrixTemp.basis[0], saved[0], matrixTemp.basis[3], saved[1], matrixTemp.basis[6], saved[2]);
                (*(f32 *)((char *)(arg0) + 0xC)) = dotProduct3(matrixTemp.basis[0], saved[3], matrixTemp.basis[3], saved[4], matrixTemp.basis[6], saved[5]);
                (*(f32 *)((char *)(arg0) + 0x18)) = dotProduct3(matrixTemp.basis[0], saved[6], matrixTemp.basis[3], saved[7], matrixTemp.basis[6], saved[8]);
                (*(f32 *)((char *)(arg0) + 4)) = dotProduct3(matrixTemp.basis[1], saved[0], matrixTemp.basis[4], saved[1], matrixTemp.basis[7], saved[2]);
                (*(f32 *)((char *)(arg0) + 0x10)) = dotProduct3(matrixTemp.basis[1], saved[3], matrixTemp.basis[4], saved[4], matrixTemp.basis[7], saved[5]);
                (*(f32 *)((char *)(arg0) + 0x1C)) = dotProduct3(matrixTemp.basis[1], saved[6], matrixTemp.basis[4], saved[7], matrixTemp.basis[7], saved[8]);
                (*(f32 *)((char *)(arg0) + 8)) = dotProduct3(matrixTemp.basis[2], saved[0], matrixTemp.basis[5], saved[1], matrixTemp.basis[8], saved[2]);
                (*(f32 *)((char *)(arg0) + 0x14)) = dotProduct3(matrixTemp.basis[2], saved[3], matrixTemp.basis[5], saved[4], matrixTemp.basis[8], saved[5]);
                (*(f32 *)((char *)(arg0) + 0x20)) = dotProduct3(matrixTemp.basis[2], saved[6], matrixTemp.basis[5], saved[7], matrixTemp.basis[8], saved[8]);
            }
            if ((void *)arg0 == (void *)&saved[9]) {
                f32 offsetX = (saved[11] * (*(f32 *)((char *)(arg0) + 0x18))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 0))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0xC))));
                f32 offsetY = (saved[11] * (*(f32 *)((char *)(arg0) + 0x1C))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 4))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0x10))));
                f32 offsetZ = (saved[11] * (*(f32 *)((char *)(arg0) + 0x20))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 8))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0x14))));
                resultTemp.offset[0] = offsetX;
                resultTemp.offset[1] = offsetY;
                resultTemp.offset[2] = offsetZ;
            } else {
                resultTemp.offset[0] = (saved[11] * (*(f32 *)((char *)(arg0) + 0x18))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 0))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0xC))));
                resultTemp.offset[1] = (saved[11] * (*(f32 *)((char *)(arg0) + 0x1C))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 4))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0x10))));
                resultTemp.offset[2] = (saved[11] * (*(f32 *)((char *)(arg0) + 0x20))) + ((saved[9] * (*(f32 *)((char *)(arg0) + 8))) + (saved[10] * (*(f32 *)((char *)(arg0) + 0x14))));
            }
            (*(f32 *)((char *)(arg0) + 0x24)) = (f32) ((*(f32 *)((char *)(arg0) + 0x24)) + resultTemp.offset[0]);
            (*(f32 *)((char *)(arg0) + 0x28)) = (f32) ((*(f32 *)((char *)(arg0) + 0x28)) + resultTemp.offset[1]);
            (*(f32 *)((char *)(arg0) + 0x2C)) = (f32) ((*(f32 *)((char *)(arg0) + 0x2C)) + resultTemp.offset[2]);
        }
    }
    
    if (((f32) __fabs((*(f32 *)((char *)(state) + 0x64)))  > s_floatEpsilon[0]) && (var_f29 < (*(f32 *)((char *)(state) + 0x64)))) {
        var_f23 = var_f29 / (*(f32 *)((char *)(state) + 0x64));
        if ((s32) (*(s32 *)((char *)(state) + 0x60)) == 1) {
            var_f0_2 = lbl_80562990;
            if (var_f23 < var_f0_2) {

            } else {
                var_f0_2 = sOneFloat;
                if (var_f23 > var_f0_2) {

                } else if (var_f23 > lbl_80562970) {
                    var_f0_2 = (var_f23 * (lbl_805629C0 * var_f23 * var_f23)) + (lbl_805629C4 * var_f23 * var_f23);
                } else {
                    var_f0_2 = (var_f23 * (lbl_805629C0 * var_f23 * var_f23)) - (lbl_805629C4 * var_f23 * var_f23);
                }
            }
            var_f23 = var_f0_2;
        }
        slerpTransformMatrices((f32 *)arg0, (f32 *)((char *)state + 0x68), (f32 *)arg0, var_f23);
        (*(f32 *)((char *)(state) + 0x50)) = (f32) ((*(f32 *)((char *)(state) + 0x98)) + (var_f23 * ((*(f32 *)((char *)(state) + 0x50)) - (*(f32 *)((char *)(state) + 0x98)))));
    } else {
        {
            u32 *src = (u32 *)arg0;
            u32 *dst = (u32 *)((char *)state + 0x68);
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            dst[8] = src[8];
            dst[9] = src[9];
            dst[10] = src[10];
            dst[11] = src[11];
        }
        (*(f32 *)((char *)(state) + 0x98)) = (f32) (*(f32 *)((char *)(state) + 0x50));
    }
    temp_r5 = arg1 * 0x30;
    (*(f32 *)((char *)(arg0) + 0x30)) = (f32) (*(f32 *)((char *)(state) + 0x50));
    temp_r4 = (char *)state + 0x148;
    *(u32 *)(temp_r4 + temp_r5) = ((u32 *)arg0)[0];
    temp_r9 = temp_r4 + temp_r5;
    temp_r10 = arg1 * 0xC;
    *(u32 *)(temp_r9 + 4) = ((u32 *)arg0)[1];
    temp_r6 = (char *)state + 0x208;
    temp_r5_2 = temp_r6 + temp_r10;
    *(u32 *)(temp_r9 + 8) = ((u32 *)arg0)[2];
    *(u32 *)(temp_r9 + 0xC) = ((u32 *)arg0)[3];
    *(u32 *)(temp_r9 + 0x10) = ((u32 *)arg0)[4];
    *(u32 *)(temp_r9 + 0x14) = ((u32 *)arg0)[5];
    *(u32 *)(temp_r9 + 0x18) = ((u32 *)arg0)[6];
    *(u32 *)(temp_r9 + 0x1C) = ((u32 *)arg0)[7];
    *(u32 *)(temp_r9 + 0x20) = ((u32 *)arg0)[8];
    *(u32 *)(temp_r9 + 0x24) = ((u32 *)arg0)[9];
    *(u32 *)(temp_r9 + 0x28) = ((u32 *)arg0)[10];
    *(u32 *)(temp_r9 + 0x2C) = ((u32 *)arg0)[11];
    ((f32 *)temp_r6)[arg1 * 3] = (*(f32 *)((char *)(temp_r31) + 0x118));
    ((f32 *)temp_r6)[arg1 * 3 + 1] = (*(f32 *)((char *)(temp_r31) + 0x11C));
    ((f32 *)temp_r6)[arg1 * 3 + 2] = (*(f32 *)((char *)(temp_r31) + 0x120));
    (*(s32 *)((char *)(arg0) + 0x60)) = var_r29;
    (*(s32 *)((char *)(arg0) + 0x5C)) = 0xB;
    (*(s32 *)((char *)(arg0) + 0x58)) = 0xB;
    (*(s16 *)((char *)(arg0) + 0x64)) = (s16) (*(s16 *)((char *)(temp_r31) + 0x6C));
    sp20 = var_r29;
    sp24 = temp_r9;
    sp28 = temp_r5_2;
    setSoundManagerSlotData(&sp20, 0);
    return 1;
}
#pragma pop
/* Debug lookup: return the index of the registered object whose position (at
 * +0x60) is within a squared distance of 2.25 from `position`, or -1 if no
 * registered object is that close. */
s32 findNearestObjectIndex(const Vec *position) {
    register float nearSquareDistance = 2.25f;
    s32 nearestIndex = -1;
    s32 objectIndex = 0;

    goto check;
body:
    if (PSVECSquareDistance((Vec *)(getRegisteredObject(objectIndex) + 0x60), position) < nearSquareDistance) {
        nearestIndex = objectIndex;
        goto done;
    }
    objectIndex++;
check:
    if (objectIndex < sPlayerCount) {
        goto body;
    }
done:
    return nearestIndex;
}
#pragma paired_single reset
#pragma paired reset
#pragma scheduling reset
/* No operation. */
/* The debug menu's do-nothing action: an empty callback the menu installs (sMenuAction) as the idle state once an item has run. */ void menuActionIdle(void) {
    return;
}

/* Callback: open the debug text entry (setDebugTextEntryActive with enabled = 1). */ void openDebugTextEntry(void) {
#define setEnabled setDebugTextEntryActive
    /* Callback that switches on the feature controlled by setDebugTextEntryActive (enabled = 1). */
    setEnabled(1);
#undef setEnabled
}

#pragma inline off
/* Debug text entry callback: appends the nearest registered-object index for the debug reference position (sDebugRefPosition) to consoleLine using the "%s %d" format. */ void showNearestObjectIndex(void) {
    /* Appends the nearest-index result for the debug reference position to the debug text buffer. */
#define debugTextBuffer consoleLine
#define debugTextFormat lbl_8055AA4C
#define debugRefPosition sDebugRefPosition
#define Debug_FindNearestIndex findNearestObjectIndex

    sprintf(debugTextBuffer, debugTextFormat, debugTextBuffer, Debug_FindNearestIndex(&debugRefPosition));

#undef debugTextBuffer
#undef debugTextFormat
#undef debugRefPosition
#undef Debug_FindNearestIndex
}
#pragma inline auto
/* Save the current debug camera matrix and field of view so the debug camera object can be respawned from them. */ void saveDebugCameraState(void) {
    /* Copy a 12-word matrix/state block and an associated value from one global location to another. */
    struct MtxCopy {
        s32 data[12];
    };
    *(struct MtxCopy *)sSavedDebugMatrix = *(struct MtxCopy *)sCurrentDebugMatrix;
    sSavedFov = sCurrentFov;
}

void closeDebugTextEntry(void);
/* Menu callback: close the on-screen debug text-entry field (setDebugTextEntryActive with enabled = 0). */ void closeDebugTextEntry(void) {
    /* Menu callback: close the on-screen text-entry field. */
    set_text_entry(0);
}

/* Set the selected entry to type 2, format its fadeout timestamp, and resort the entry table. */
/* Adds a timeline entry of type 2 (fadeout), formats its timestamp into the debug console line, and resorts the entry table by time/rank */ void addFadeoutEntry(void) {
    void *entry = appendTimelineEntry();
    ((s32 *)entry)[2] = 2;
    sprintf(sDebugConsoleLine, sFadeoutAddedFormat, ((f32 *)entry)[0]);
    qsort((void *)(s32)sTimelineEntryTable, (size_t)sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
}

extern char sTextMessageAddedFormat[];
/* Debug-menu callback: append a type-7 timeline entry holding the typed console text, log 'Text message added at %.2f seconds', resort the entry table and close the text entry. */ void addTextMessageEntry(void) {
    /* Initializes a race/event text entry (type 7), copies its label, formats a timestamp message, sorts the entry table, and refreshes display state. */
    void *entry = appendTimelineEntry();
    ((s32 *)entry)[2] = 7;
    strncpy((char *)entry + 0x10C, consoleLine, 0x1FF);
    sprintf(sDebugConsoleLine, sTextMessageAddedFormat, (double)((f32 *)entry)[0]);
    qsort((void *)(s32)sTimelineEntryTable, (size_t)sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
    setDebugTextEntryActive(0);
}

void cancelDebugTextEntry(void);
/* Menu "Cancel" callback: aborts the pending debug-timeline action by clearing its active state. */
/* Debug-menu "Cancel" callback: closes the debug text entry. */ void cancelDebugTextEntry(void) {
    setDebugTextEntryActive(0);
}

void showEntryListPanel(void) {
#define sEntryListShown gTimelineEntryListShown
    /* Raise the flag that shows the debug timeline entry-list panel. */
    sEntryListShown = 1;
#undef sEntryListShown
}

extern char gTimelineEntryListShown;
void hideTimelineEntryList(void) {
    /* Hide the debug timeline entry-list panel. */
    gTimelineEntryListShown = 0;
}

/* RealName: TimelineDeleteSelectedEntry (rename_symbol unavailable)
 * Removes the selected debug timeline entry and clamps the selection to the
 * last remaining entry.
 */
/* Remove the selected debug timeline entry and clamp the selection to the last remaining entry. */ void deleteSelectedTimelineEntry(void) {
    s32 lastIndex;

    if (sTimelineCount > 0) {
        removeTimelineEntry(sTimelineSelection);
        lastIndex = sTimelineCount - 1;
        if (sTimelineSelection > lastIndex) {
            sTimelineSelection = lastIndex;
        }
    }
}

/* Move the debug timeline selection up one entry.  When the selected entry and
 * the preceding one share the same time (floatsNearlyEqual), swaps their tie-breaking
 * ranks at +0x4 and re-sorts sTimelineEntries. */
/* Debug overlay "Move up" command: shifts the selected timeline entry up one slot, swapping tie-break ranks and re-sorting when the two entries share a time. */ void moveTimelineSelectionUp(void) {
    typedef struct TimelineEntry {
        f32 time; /* +0x0: sort key of the entry */
        s32 rank; /* +0x4: order among entries sharing the time */
    } TimelineEntry; /* one 0x30C-byte entry of sTimelineEntries */
    register long selectedIndex = sTimelineSelection;
    long prevIndex = selectedIndex - 1;
    int entryCount = sTimelineCount;
    if (entryCount) {
        if (0 <= (int)prevIndex) {
            if (prevIndex < entryCount) {
                long prevOff = prevIndex * 0x30C;
                long selectedOff = selectedIndex * 0x30C;
                TimelineEntry *selected = (TimelineEntry *)((char *)(s32)sTimelineEntries + selectedOff);
                TimelineEntry *prev = (TimelineEntry *)((char *)(s32)sTimelineEntries + prevOff);
                if (floatsNearlyEqual(selected->time, prev->time)) {
                    /* both entry addresses are rebuilt here to trade their rank words */
                    s32 *selectedRank = (s32 *)((char *)sTimelineEntries + selectedOff);
                    s32 *prevRank = (s32 *)((char *)sTimelineEntries + prevOff);
                    int swappedRank = selectedRank[1];
                    selectedRank[1] = prevRank[1];
                    prevRank[1] = swappedRank;
                    qsort((void *)sTimelineEntries, (size_t)sTimelineCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
                }
            }
        }
    }
}

#pragma scheduling invalid_target
/* Move the debug timeline selection down one entry.  When the entry left and the
 * one entered were recorded at the same time (floatsNearlyEqual compares the entry
 * times), their ranks at +0x4 are swapped so the player's order wins over the
 * stored one, and the table is re-sorted the way its writers do. */
/* Debug overlay "Move down" command: shifts the selected timeline entry down one slot, swapping tie-break ranks and re-sorting when the two entries share a time. */ void moveTimelineSelectionDown(void) {
    typedef struct TimelineEntry {
        f32 time; /* +0x0: sort key of the entry */
        s32 rank; /* +0x4: order among entries sharing the time */
    } TimelineEntry; /* one 0x30C-byte entry of sTimelineEntries */
    register long selectedIndex = sTimelineSelection;
    long nextIndex = selectedIndex + 1;
    int entryCount = sTimelineCount;
    if (entryCount) {
        if (0 <= (int)nextIndex) {
            if (nextIndex < entryCount) {
                long nextOff = nextIndex * 0x30C;
                long selectedOff = selectedIndex * 0x30C;
                TimelineEntry *selected = (TimelineEntry *)((char *)(s32)sTimelineEntries + selectedOff);
                TimelineEntry *following = (TimelineEntry *)((char *)(s32)sTimelineEntries + nextOff);
                if (floatsNearlyEqual(selected->time, following->time)) {
                    /* both entry addresses are rebuilt here to trade their rank words */
                    s32 *selectedRank = (s32 *)((char *)sTimelineEntries + selectedOff);
                    s32 *followingRank = (s32 *)((char *)sTimelineEntries + nextOff);
                    int swappedRank = selectedRank[1];
                    selectedRank[1] = followingRank[1];
                    followingRank[1] = swappedRank;
                    qsort((void *)sTimelineEntries, (size_t)sTimelineCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
                }
            }
        }
    }
}
#pragma scheduling on
/* Begin editing the selected timeline entry's time in the input line. */
/* Debug timeline menu callback: open the text input line and print the selected timeline entry's time into it with "%.2f" so the player can edit it (confirmed by confirmTimelineTimeEdit). */ void beginTimelineTimeEdit(void) {
    s32 entryByteOffset;
    set_text_entry(1);
    entryByteOffset = sTimelineSelection * 0x30C;
    sprintf(sInputLine, lbl_8055AA54, *(f32 *)(sTimelineEntries + entryByteOffset));
}

#pragma push
#pragma paired reset
#pragma paired_single reset
#pragma scheduling reset
/* confirmTimelineTimeEdit: finish editing the selected timeline entry's time.
 * Parses sInputLine as the new time, finds the highest rank among the entries
 * that share it (floatsNearlyEqual compares times approximately), writes the truncated
 * time (truncateToTwoDecimals) and highestRank + 1 into the selected entry, shifts that
 * entry's +0x58 field by the same delta when its +0x8 flag is 1, re-sorts
 * sTimelineEntries, and closes the text input. */
void confirmTimelineTimeEdit(void) {
    register f64 parsedValue;
    register u32 entryOffset;
    register s32 highestRank;
    register s32 i;
    if (sTimelineCount <= 0)
        goto done;
    parsedValue = (f64)(f32)atof(sInputLine);
    highestRank = 0;
    i = 0;
    entryOffset = 0;
    goto check;
loop:
    if (floatsNearlyEqual(*(f32*)((u8*)sTimelineEntries + entryOffset), (f32)parsedValue)) {
        s32 rank = *(s32*)((u8*)sTimelineEntries + entryOffset + 4);
        if (rank > highestRank)
            highestRank = rank;
    }
    entryOffset += 0x30C;
    i++;
check:
    if (i < sTimelineCount)
        goto loop;
    {
        register s32 selectedIndex = sTimelineSelection;
        register u8 *entryBase = (u8*)sTimelineEntries;
        if (*(s32*)(entryBase + selectedIndex * 0x30C + 8) == 1) {
            *(f32*)(entryBase + selectedIndex * 0x30C + 0x58) =
                (f32)parsedValue + (*(f32*)(entryBase + selectedIndex * 0x30C + 0x58) -
                                    ((f32*)entryBase)[selectedIndex * 195]);
        }
    }
    *(f32*)((u8*)sTimelineEntries + sTimelineSelection * 0x30C) =
        truncateToTwoDecimals((f32)parsedValue);
    *(s32*)((u8*)sTimelineEntries + sTimelineSelection * 0x30C + 4) = highestRank + 1;
    qsort((void*)sTimelineEntries, sTimelineCount, 0x30C,
          (int (*)(const void*, const void*))compareTimelineEntries);
done:
    set_text_entry(0);
}
#pragma pop
/* Debug-console command: shift every timeline entry from the selected one by the typed time offset, rejecting changes that would go below zero, then re-sort and close the text field. */ void applyTimelineTimeOffset(void) {
    s32 entryOffset;
    s32 entryIndex;
    f32 deltaTime;
    f32 entryTime;
    f32 adjustedTime;
    /* Apply the time offset entered in the input line to the debug timeline:
     * starting at the selected entry, reject the change if it would make that
     * entry's time negative, otherwise adjust each following entry's time via
     * truncateToTwoDecimals, re-sort the timeline, and close the text field. */
        if (sTimelineCount > 0) {
        deltaTime = (f32)atof(consoleLine);
        entryIndex = sTimelineSelection;
        entryOffset = entryIndex * 0x30C;
        entryTime = *(f32 *)((char *)(*(volatile s32 *)&sTimelineEntries) + entryOffset);
        if (deltaTime + entryTime < FLOAT_ZERO) {
            sprintf(sDebugConsoleLine, STR_INVALID_TIME);
        } else {
            while (entryIndex < sTimelineCount) {
                entryTime = *(f32 *)((char *)(*(volatile s32 *)&sTimelineEntries) + entryOffset);
                adjustedTime = truncateToTwoDecimals(deltaTime + entryTime);
                *(f32 *)((char *)(*(volatile s32 *)&sTimelineEntries) + entryOffset) = adjustedTime;
                entryIndex++;
                entryOffset += 0x30C;
            }
            qsort((void *)sTimelineEntries, sTimelineCount, 0x30C,
                (int (*)(const void *, const void *))compareTimelineEntries);
        }
    }
    set_text_entry(0);
}
#pragma pop

extern u8 sSampleOverlapFlag;
extern u8 sUseRandomSample;
extern s32 sTypedSampleNumber;
#define sSampleRandom sUseRandomSample /* nonzero: append a random sample (-1) instead of a numbered one */
#define sSampleNumber sTypedSampleNumber /* numeric sound-sample index typed into sInputLine */
extern char lbl_8055E83A;
extern char lbl_8055E83C;
extern void (*sMenuAction)(void); /* the active debug-menu action callback */
extern s32 sDebugCurveMode;
extern int atoi(const char *);
extern char sDebugPosFlag;
extern char lbl_8055E83D;
extern Vec savedDebugPosition;
#ifndef UNK_80437D88_DEFINED
#define UNK_80437D88_DEFINED
typedef struct Unk_80437D88 {
    char pad_0[0x4D4];
    Vec f_4D4;
    Vec f_4E0;
    char pad_1[0x6F8 - 0x4EC];
    Vec f_6F8;
} Unk_80437D88;
#endif
extern Unk_80437D88 lbl_80437D88;
extern void saveDebugReferencePosition(void);
extern s32 lbl_8055E828;
extern char lbl_8055AA54[5];
extern s32 floatsNearlyEqual(f32, f32);
#pragma scheduling off
extern s32 lbl_8055E82C;
void fn_801C855C(void);
extern unsigned char sSampleOverlapFlag;
/* Debug-menu checkbox callback: toggle the sound-sample Overlap flag sSampleOverlapFlag that addSoundSampleToTimeline tags entries with. */ void toggleSampleOverlapDebugFlag(void) {
    /* Toggle the debug sound-sample "Overlap" flag sSampleOverlapFlag via its menu callback. */
    *(s8*)&sSampleOverlapFlag = !sSampleOverlapFlag;
}

/* Toggle the debug-timeline boolean flag sDebugTimelineFlag via its menu callback. */ void toggleDebugTimeline(void) {
    /* Toggle the debug-timeline boolean flag sDebugTimelineFlag via its menu callback. */
    *(s8*)&sDebugTimelineFlag = !sDebugTimelineFlag;
}

/* Toggle the debug sound-sample "Music" flag sSampleMusicFlag via its menu callback. */
/* Toggle the debug sound-sample "Music" flag sSampleMusicFlag via its menu callback. */ void toggleSampleMusic(void) {
    *(s8*)&sSampleMusicFlag = !sSampleMusicFlag;
}

/* Toggle sSampleRandom: append a random (-1) instead of a numbered sound sample. */
/* Toggle sSampleRandom: append a random (-1) instead of a numbered sound sample. */ void toggleSampleRandom(void) {
    *(s8*)&sSampleRandom = !sSampleRandom;
}

#pragma scheduling on
/* Confirm the sample-number text field: parse the typed number into sSampleNumber,
 * switch back to numbered mode and close the text input. */
/* Confirm the sample-number text field: parse the typed number into sSampleNumber, switch back to numbered mode and close the text input. */ void confirmSampleNumberEntry(void) {
    sSampleNumber = atoi(sInputLine);
    sSampleRandom = 0;
    setDebugTextEntryActive(0);
}

extern u8 sDebugTimelineFlag;
extern u8 sSampleMusicFlag;
extern char sRandomSampleText;
extern char sSampleNumberFormat;
extern char sSoundSampleAddedFormat[];
/* Debug-menu "add sample" action: append a sound-sample entry to the debug timeline --
   tag it with type 3 and the overlap/music/timeline debug flags, and give it the sample
   number (-1 for a random sample) -- then build the entry's display name ("RANDOM" or the
   typed number), report it on the console line and re-sort the timeline. */
void addSoundSampleToTimeline(void) {
    char sampleName[0x10];
    void *entry = appendTimelineEntry();
    s32 flag;

    *(s32 *)((char *)entry + 8) = 3;  /* entry type: sound sample */
    *(u8 *)((char *)entry + 0x15) = sDebugTimelineFlag;
    *(u8 *)((char *)entry + 0x14) = sSampleOverlapFlag;
    flag = sSampleMusicFlag;
    *(s32 *)((char *)entry + 0x10) = flag != 0;
    flag = sUseRandomSample;
    if (flag != 0)
        *(s32 *)((char *)entry + 0xC) = -1;  /* random sample: number -1 */
    else
        *(s32 *)((char *)entry + 0xC) = sTypedSampleNumber;
    if (flag != 0) {
        strcpy(sampleName, (const char *)&sRandomSampleText);
    } else {
        sprintf(sampleName, (const char *)&sSampleNumberFormat, sTypedSampleNumber);
    }
    sprintf(sDebugConsoleLine, sSoundSampleAddedFormat, sampleName, *(f32 *)entry);
    qsort((void *)sTimelineEntryTable, sTimelineEntryCount, 0x30C,
          (int (*)(const void *, const void *))compareTimelineEntries);
}

#pragma auto_inline off
/* Enable the debug text/menu mode and install showNearestObjectIndex as the active handler. */
void enableNearestIndexDebugMenu(void) {
    sInterludeMenuFlag = 1;
    setDebugTextEntryActive(1);
    sTextFieldFlag = 1;
    sMenuAction = showNearestObjectIndex;
}
/* Enter debug text/menu mode and select debug curve mode 2 (end-point/loop path). */ void selectDebugCurveMode2(void) {
    /* Enter debug text/menu mode and select debug curve mode 2 (end-point/loop path). */
    enableNearestIndexDebugMenu();
    sDebugCurveMode = 2;
}

/* Debug-menu callback: restore the idle menu action and clear the curve mode, returning the idle handler. */
MenuActionFn clearDebugCurveMode(void) {
    sTextFieldFlag = 1;
      sDebugCurveMode = 0;
  sMenuAction = menuActionIdle;
    return menuActionIdle;
}

#pragma scheduling on
void saveDebugReferencePosition(void) {
    /* Copy the debug reference position into the saved debug position slot. */
    Vec *src = &sDebugRefPosition;
    Vec *dst = &savedDebugPosition;
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
static inline void sndvec_copy(Vec *dst, Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

#pragma push
#pragma opt_propagation on
/**
 * Debug-menu item callback (id 0x11). Copies the debug reference position into the
 * menu position slot and into the saved debug position, sets sDebugPosFlag, installs
 * saveDebugReferencePosition as the active menu action and returns it. Mirror of
 * resetDebugPosition (id 0x12), which resets the slot and clears the flag.
 *
 * The file-local statics below stand in for data slots the original never named:
 * pad_238 reserves the preceding slots and debugRefSlot.pad the trailing ones, so
 * their order and sizes are load-bearing and must not be changed.
 */
funcptr_t setDebugPositionToReference(void) {
    static char pad_238[0x4D4 - 0x238];
    static Vec savedPosSlot;
    static struct {
        Vec pos;
        char pad[0x6F8 - 0x4E0 - 12];
    } debugRefSlot;
    static Vec menuPosSlot;

    sndvec_copy(&menuPosSlot, &debugRefSlot.pos);
    sDebugPosFlag = 1;
    sndvec_copy(&savedPosSlot, &debugRefSlot.pos);
    sMenuAction = saveDebugReferencePosition;
    return saveDebugReferencePosition;
}
void resetDebugPosition(void) {
    /* Debug-menu item callback: reset the debug position slot to the reference position,
     * clear the position flag, pick the idle menu action and re-enable the debug menu. */
    Vec *debugRef = &sDebugRefPosition;
    Vec *posSlot = &sDebugPosSlot;

    posSlot->x = debugRef->x;
    posSlot->y = debugRef->y;
    posSlot->z = debugRef->z;
      sDebugPosFlag = 0;
      sMenuAction = menuActionIdle;
    sDebugMenuFlag = 1;
}

extern char lbl_80438280[];
extern char lbl_80438380[];
extern char lbl_8055A95C[7];
extern char emptyLineString[4];
extern s32 sInterludeIndex;
extern Vec lbl_80438498;
extern char lbl_8055E83D;
/* Debug-menu item: reset the menu position to the reference position, clear text-entry state, select the idle action, then enable the nearest-index debug menu. */ void resetMenuPositionAndEnableDebugMenu(void) {
    #define sMenuPosition     lbl_80438498
    #define debugRefPosition  sDebugRefPosition
    #define enterDebugMenuMode enableNearestIndexDebugMenu
    /* Reset the debug menu position to the reference position, clear text-entry
     * state, select the idle menu action, then enter debug menu mode. */
    sMenuPosition.x = debugRefPosition.x;
    sMenuPosition.y = debugRefPosition.y;
    sMenuPosition.z = debugRefPosition.z;
      sTextFieldFlag = 0;
  sMenuAction = menuActionIdle;
  sDebugMenuFlag = 0;
    enterDebugMenuMode();
    #undef sMenuPosition
    #undef debugRefPosition
    #undef enterDebugMenuMode
}

extern f64 atof(const char *);
/* Parses the input line as a float, stores it as the menu position Z with X/Y zeroed,
 * and clears the input line. */
/* Parse the console input line as a float, store it as the menu position Z with X/Y zeroed, and clear the input line. */ void setMenuPositionZ(void) {
    f32 zValue = (f32)atof(consoleLine);
    lbl_80438498.x = lbl_80562970;
    lbl_80438498.y = lbl_80562970;
    lbl_80438498.z = zValue;
    strcpy(consoleLine, emptyLineString);
}

#pragma push
#pragma small_data off
#pragma pop
extern Vec sDebugPosSlot;
/* Save the current string buffer into the "who" buffer, clear the current buffer,
   and default the "who" buffer to "nobody" if it ended up empty. */
void applyWhoList(void) {
    /* Save the current string buffer into sWhoList, clear sInputLine,
       and default sWhoList to "nobody" if it ended up empty. */
    strcpy(sWhoList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sWhoList[0] == 0) strcpy(sWhoList, STR_NOBODY);
}
void applyWhoNotList(void) {
    /* Save the console line as the "who not" name list (defaulting to "nobody" when empty),
       clear the text field and return the debug menu to its idle state. */
    strcpy(sWhoNotList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sWhoNotList[0] == 0)
              strcpy(sWhoNotList, STR_NOBODY);
  sMenuAction = menuActionIdle;
    sTextFieldFlag = 0;
}

#pragma push
#pragma small_data off
#pragma pop
/* Resets the debug menu text-input/filter state: clears menu flags, sets the idle menu action, empties the "who" and "who-not" name lists, and closes the text entry field. */
/* Resets the debug menu text-input/filter state: clears menu flags, sets the idle menu action, empties the "who" and "who-not" name lists, and closes the text entry field. */ void resetDebugMenuState(void) {
    void (*callback)(void) = menuActionIdle;
    sDebugMenuFlag = 0;
    sInterludeMenuFlag = 0;
    sDebugPosFlag = 0;
    sTextFieldFlag = 0;
    sMenuAction = callback;
    strcpy(sWhoList, STR_EMPTY);
    strcpy(sWhoNotList, STR_EMPTY);
    set_text_entry(0);
}

#pragma opt_propagation off
void fn_801C7C04(void) {
    extern f32 sTimelineTimeScale, lbl_8055E84C;
    extern char lbl_80336F4C[], lbl_80336F88[];
    extern double atan2Thunk(f32, f32);
    char *base = (char *)&lbl_80437D88;
    char *obj;
    f32 *sp = (f32 *)(base + 0x6F8), *mp = (f32 *)(base + 0x704), *ep = (f32 *)(base + 0x710);
    f32 a[2], b[2], c[2], d[2], e[2], f[2], g[2], h[2], i[2];
    f32 *q, *p;
    f32 len, scale;
    lbl_8055E84C = sTimelineTimeScale * (f32)atof(base + 0x368);
    setDebugTextEntryActive(0);
    obj = appendTimelineEntry();
    *(s32 *)(obj + 8) = 4;
    *(s32 *)(obj + 0x210) = sDebugCurveMode;
    strcpy(obj + 0x10, base + 0x4F8);
    strcpy(obj + 0x110, base + 0x5F8);
    *(s32 *)(obj + 0xC) = parseWhoListMask((s32)obj + 0x10);
    *(s32 *)(obj + 0xC) &= ~parseWhoListMask((s32)obj + 0x110);
    *(f32 *)(obj + 0x214) = lbl_8055E84C;
    switch (*(s32 *)(obj + 0x210)) {
    case 2:
        *(f32 *)(obj + 0x220) = lbl_80562970;
        b[1] = *(f32 *)((char *)ep + 8); b[0] = *ep;
        *(f32 *)(obj + 0x218) = b[0]; *(f32 *)(obj + 0x21C) = b[1];
        break;
    case 0:
        c[0] = *(f32 *)(base + 0x6F8); c[1] = sp[2];
        *(f32 *)(obj + 0x21C) = c[1]; *(f32 *)(obj + 0x218) = c[0];
        g[0] = lbl_80562970; g[1] = sOneFloat;
        d[1] = ep[2]; d[0] = *(f32 *)(base + 0x710);
        *(f32 *)(obj + 0x224) = d[0] - (f32)(f64)*(f32 *)(base + 0x6F8);
        *(f32 *)(obj + 0x228) = d[1] - *(f32 *)(obj + 0x21C);
        f[1] = sp[2]; e[1] = mp[2];
        e[0] = *(f32 *)(base + 0x704); f[0] = *(f32 *)(base + 0x6F8);
        a[1] = e[1] - f[1]; a[0] = e[0] - f[0];
        q = g; p = a;
        len = (a[1]*a[1]) + (a[0]*a[0]);
        if (!((f32)__fabs((f64)(len-sOneFloat)) <= s_floatEpsilon[0])) {
            i[0] = a[0]; i[1] = a[1];
            scale = sOneFloat / (f32)mslSqrt(len);
            i[0] *= scale; i[1] *= scale; p = i;
        }
        len = g[1]*g[1];
        len += g[0]*g[0];
        if (!((f32)__fabs((f64)(len-sOneFloat)) <= s_floatEpsilon[0])) {
            h[0] = g[0]; h[1] = g[1];
            scale = sOneFloat / (f32)mslSqrt(len);
            h[0] *= scale; h[1] *= scale; q = h;
        }
        *(f32 *)(obj + 0x220) = (f32)atan2Thunk(p[0]*q[1]-q[0]*p[1], p[0]*q[0]+p[1]*q[1]);
        break;
    default:
        Abend_Panic(lbl_80336F4C);
        return;
    }
    sprintf(base + 0x238, lbl_80336F88, *(f32 *)(base+0x6F8), sp[2], *(f32 *)obj);
    resetDebugMenuState();
    qsort((void *)sTimelineEntryTable, sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
}
extern s32 lbl_8055E850;
extern void enableNearestIndexDebugMenu(void);
/* Menu action: reset the selected name-list index to 0, then re-arm the
 * nearest-index debug menu (state flags + default handler). */
void openNearestIndexMenu(void) {
#define gNameListIndex lbl_8055E850
    gNameListIndex = 0;
#undef gNameListIndex
    enableNearestIndexDebugMenu();
}

extern char lbl_8055A964[7];
/* Debug-menu action "who": save the name list typed into the text field as
 * sWhoList (empty means every player, i.e. "all"), then clear the field. */
void applyWhoListAll(void) {
    strcpy(sWhoList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sWhoList[0] == 0) strcpy(sWhoList, STR_ALL);
}

#pragma push
#pragma small_data off
#pragma pop
/* Menu item "who not": saves the typed name list into sWhoNotList (defaulting to "nobody" when empty), clears and closes the text field, and returns the menu to its idle action. */ void commitWhoNotList(void) {
    strcpy(sWhoNotList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sWhoNotList[0] == 0) {
        strcpy(sWhoNotList, STR_NOBODY);
    }
      set_text_entry(0);
  sMenuAction = menuActionIdle;
    sTextFieldFlag = 1;
}

static inline void fn_801C7FE4_copyVec(Vec *dst, const Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

#pragma push
#pragma pool_data on
void fn_801C7FE4(void) {
    extern char lbl_80336FB0[];
    Unk_80437D88 *base = &lbl_80437D88;
    void *obj;
    lbl_8055E83A = 0;
    obj = appendTimelineEntry();
    *(s32 *)((char *)obj + 8) = 6;
    *(s32 *)((char *)obj + 0xC) = lbl_8055E850;
    strcpy((char *)obj + 0x14, (char *)base + 0x4F8);
    strcpy((char *)obj + 0x114, (char *)base + 0x5F8);
    *(s32 *)((char *)obj + 0x10) = parseWhoListMask((s32)obj + 0x14);
    *(s32 *)((char *)obj + 0x10) &= ~parseWhoListMask((s32)obj + 0x114);
    {
        Vec *src = &sDebugRefPosition;
        Vec *dst = (Vec *)((char *)obj + 0x214);
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    sprintf((char *)base + 0x238, lbl_80336FB0, *(f32 *)obj);
    qsort((void *)sTimelineEntryTable, sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
}
extern f32 lbl_805629B4;
extern f32 sTimelineEventBoundMin, sTimelineEventBoundMax;
extern s32 lbl_8055E854;
extern void enableNearestIndexDebugMenu(void);
/* "Park" debug-menu callback (id 0x18): select interlude mode 0 (Park) and reopen
 * the AI-think interlude's text field/menu. */
void selectParkInterludeMode(void) {
    sInterludeMode = 0;
    enableNearestIndexDebugMenu();
}

// Debug-menu item (id 0x17) of the AI-think interlude submenu: select mode 2, mark the text field in use, and reset the menu action to idle.
/* Debug-menu item (id 0x17) of the AI-think interlude submenu: select interlude mode 2, mark the text field in use, and reset the menu action to idle. */ void selectInterludeMode2(void) {
      sTextFieldFlag = 1;
  sMenuAction = menuActionIdle;
  sInterludeMode = 2;
}

/* Debug menu item "Follow" (id 0x1b) of the AI-think interlude submenu: select the
 * follow behaviour, start the command's position at x 0 / z 5 and open the console
 * text field so the index to follow can be typed in (consoleSetInterludeIndex reads it back). */
void selectInterludeFollow(void) {
    sInterludeMode = 3; /* Follow behaviour of the interlude */
    sInterludeZ = FLOAT_FIVE;
    sInterludeX = FLOAT_ZERO;
    sTextFieldFlag = 1;
    sMenuAction = menu_action_active;
    set_text_entry(1); /* open the console text field for the index to follow */
}

/* Debug-menu callback for the type-4 timeline event item: select event type 4,
 * load its default float bounds, and open the on-screen text field for editing. */
/* Debug-menu callback: select timeline event type 4, load its default float bounds (0.0 to 5.0), and open the text field for editing. */ void debugSelectTimelineEventType4(void) {
    lbl_8055E854 = 4;
    sTimelineEventBoundMax = lbl_805629B4;
    sTimelineEventBoundMin = lbl_80562970;
    sTextFieldFlag = 1;
    sMenuAction = showNearestObjectIndex;
    set_text_entry(1, showNearestObjectIndex, lbl_805629B4);
}

/* Console callback: parse the integer typed into the input line into sInterludeIndex, then clear the line. */ void consoleSetInterludeIndex(void) {
    /* Console callback: parse the integer typed into the input line into sInterludeIndex, then clear the line. */
    sInterludeIndex = atoi(sInputLine);
    strcpy(sInputLine, STR_EMPTY);
}

/* Debug-menu item of the AI-think interlude submenu: select interlude mode 1 and
   reopen the interlude's console text field/menu. */
void selectInterludeMode1(void) {
    sInterludeMode = 1;
    enableNearestIndexDebugMenu();
}

extern f32 sTimelineEventBoundMin;
extern f32 sTimelineEventBoundMax;
extern f32 lbl_8055A958;
extern s32 sInterludeIndex;
extern char sInterludeWhoList[];
extern char sInterludeWhoNotList[];
extern char lbl_80336FDC[];
extern void resetDebugMenuState(void);
/* Debug-menu callback: copy the debug reference position's x/z into the interlude position, then enable the nearest-index debug menu. */ void openNearestIndexDebugMenu(void) {
    /* Debug-menu callback: copy the debug reference position's x/z into the
     * AI-think interlude position, then enter debug menu mode. */
#define debugRefPosition sDebugRefPosition
#define enterDebugMenuMode enableNearestIndexDebugMenu
    sInterludeX = debugRefPosition.x;
    sInterludeZ = debugRefPosition.z;
    enterDebugMenuMode();
#undef debugRefPosition
#undef enterDebugMenuMode
}

extern char lbl_8055A964[7];
/* Copy the name list typed into the console input line into the AI-think
 * interlude "who" list, defaulting to "all" when left empty, and clear the
 * input line. */
/* Debug-menu callback: copy the typed console line into the AI-think interlude who list (default "all" when empty), then clear the line. */ void setInterludeWhoList(void) {
    strcpy(sInterludeWhoList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sInterludeWhoList[0] == 0) {
        strcpy(sInterludeWhoList, STR_ALL);
    }
}

/* Menu item "EXCEPT?" (id 0x1A): copy the name list typed into the console input
 * line into sInterludeWhoNotList, defaulting to "nobody" when left empty, clear
 * the input line, and return the menu to its idle state. */
/* Menu item "EXCEPT?": copy the console input line into sInterludeWhoNotList (defaulting to "nobody" when empty), clear the line, return the menu to idle. */ void setInterludeExceptNames(void) {
    strcpy(sInterludeWhoNotList, sInputLine);
    strcpy(sInputLine, STR_EMPTY);
    if (sInterludeWhoNotList[0] == 0)
        strcpy(sInterludeWhoNotList, STR_NOBODY);
      sTextFieldFlag = 0;
  sMenuAction = menuActionIdle;
  sInterludeMenuFlag = 0;
}
#pragma push
#pragma scheduling on
#pragma dont_inline on
/* Clear the interlude include/exclude name lists, reset the interlude index, and refresh the interlude menu state. */
/* Empty the AI-think interlude who/who-not name lists, reset the interlude index, and refresh the debug menu state. */ void clearInterludeState(void) {
    strcpy(sInterludeWhoList, STR_EMPTY);
    strcpy(sInterludeWhoNotList, STR_EMPTY);
    sInterludeIndex = 0;
    resetDebugMenuState();
}
#pragma scheduling on

/* Debug-menu item "AI Think": append a type-5 (AI think) timeline entry carrying
 * the mode, index, x/z position and player mask picked in the interlude submenu,
 * at the time typed into the duration field; report it on the console line,
 * re-sort the timeline and reset the submenu state. */
void appendAiThinkEntry(void) {
    extern char lbl_80336FC4[];   /* "Added AI Think at %.2f" */
    extern f32 sInterludeTime;
    Unk_80437D88 *base = &lbl_80437D88;
    void *entry;
    f32 duration = (f32)atof((char *)base + 0x368); /* duration typed into the text field */

    sInterludeTime = sTimelineTimeScale * duration;
    entry = appendTimelineEntry();
    *(s32 *)((char *)entry + 8) = 5;                     /* event type: AI think */
    *(s32 *)((char *)entry + 0x210) = sInterludeMode;    /* park (0) or follow (3) */
    strcpy((char *)entry + 0x10, (char *)base + 0x720);  /* names it applies to */
    strcpy((char *)entry + 0x110, (char *)base + 0x820); /* names it skips */
    *(s32 *)((char *)entry + 0xC) = parseWhoListMask((s32)entry + 0x10);
    *(s32 *)((char *)entry + 0xC) &= ~parseWhoListMask((s32)entry + 0x110);
    *(f32 *)((char *)entry + 0x21C) = sInterludeX;
    *(f32 *)((char *)entry + 0x220) = sInterludeZ;
    *(f32 *)((char *)entry + 0x218) = sInterludeTime;
    *(s32 *)((char *)entry + 0x214) = sInterludeIndex;
    sprintf((char *)base + 0x238, lbl_80336FC4, *(f32 *)entry); /* console status line */
    qsort((void *)sTimelineEntries, sTimelineCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
    clearInterludeState();
}

#pragma dont_inline off
#pragma pop
void parseInterludeDuration(void) {
    /* Set interlude duration from a text buffer and refresh the display string. */
#define sInterludeDurationText  consoleLine
#define sInterludeDurationLabel sDebugConsoleLine
#define sInterludeDurationFmt   lbl_80336FDC
#define sInterludeDuration      lbl_8055A958

    f32 duration = (f32)atof(sInterludeDurationText);
    sInterludeDuration = duration;
    sprintf(sInterludeDurationLabel, sInterludeDurationFmt, duration);
    setDebugTextEntryActive(0);

#undef sInterludeDurationText
#undef sInterludeDurationLabel
#undef sInterludeDurationFmt
#undef sInterludeDuration
}

extern char lbl_8055AA68[6];
extern s32 valueFileLoadHumanReadable(void *, void *, void *);
extern void clearHeapVerboseFlag(void);
extern void queueAndWaitForResourceSet(void *);
extern void releaseResourceSetStub(void *);
extern void setHeapVerboseFlag(void);
/* Debug-menu callback: ask valueFileLoadHumanReadable for the dir/name of the selected interlude file ("intrlude.txt"), build a "%s/%s" path, load its resource set and report on the console line; the load branch is dead on this platform because valueFileLoadHumanReadable is a stub that always returns 0. */ void loadSelectedInterludeFile(void) {
    /* Load the selected interlude file from the debug menu: query path/name parts, build the file path, load it, and report status. */
    char filePath[256];
    char *stringPool = lbl_80336B00;
    char *nameOut = stringPool + 0x4fc;
    char *dirOut = stringPool + 0x50c;

    if (valueFileLoadHumanReadable(stringPool + 0x51c, dirOut, nameOut) != 0) {
        sprintf(filePath, lbl_8055AA68, nameOut, dirOut);
        clearHeapVerboseFlag();
        queueAndWaitForResourceSet(nameOut);
        fn_801C3D88(filePath);
        releaseResourceSetStub(nameOut);
        setHeapVerboseFlag();
        sprintf(sDebugConsoleLine, stringPool + 0x52c);
    } else {
        sprintf(sDebugConsoleLine, stringPool + 0x544);
    }
}

#define sGlobalEventTimeFlag sEventTimeFixed /* when set, event entries use a fixed time */
#define sConsoleLine sDebugConsoleLine /* 304-byte sprintf'd console/status line */
#define kMsgGlobalEventTimeDisabled lbl_80337060 /* "Global event time disabled" */
extern char lbl_80337060[];
/* Disable global event time (clear sEventTimeFixed) and report it on the console status line. */ void disableGlobalEventTime(void) {
    /* Disable global event time and report it on the console status line. */
    sGlobalEventTimeFlag = 0;
    sprintf(sConsoleLine, kMsgGlobalEventTimeDisabled);
}

extern char lbl_8033707C[];
extern void cancelDebugTextEntry(void);
/* Parse the text-field input as a time value, quantize it, store it as the new event time, show the confirmation text, and close the text field. */
/* Confirm the text-field input as the new fixed global event time (two decimals), report it on the console line and close the entry. */ void setGlobalEventTime(void) {
    f32 eventTime = truncateToTwoDecimals((f32)atof(sInputLine));
    sFixedEventTime = eventTime;
    sEventTimeFixed = 1;
    sprintf(sDebugConsoleLine, lbl_8033707C, (f32)(f64)eventTime);
    cancelDebugTextEntry();
}

#undef sGlobalEventTimeFlag
#undef sConsoleLine
#undef kMsgGlobalEventTimeDisabled

extern char lbl_8055AA70;
extern char lbl_8055AA78;
extern char lbl_8055AA7C;
extern char lbl_8055AA80;
extern char lbl_8055AA88;
extern char lbl_8055AA90;
extern char lbl_8055AA98;
extern char lbl_8055AAA0;
extern char lbl_8055AAA8;
extern char lbl_8055AAB0;
extern char lbl_8055AAB8;
extern char lbl_8055AAC0;
extern char lbl_8055AAC8;
extern char lbl_8055AAD0;
extern char lbl_8055AAD8;
extern char lbl_8055AAE0;
extern char lbl_8055AAE8;
#pragma scheduling on
void fn_801C855C(void)
{
  struct Entry
  {
    void *name;
    void *callback;
    u32 id;
    s32 flags;
  };
  char *base = lbl_80336B00;
  void *root;
  struct Entry *items;
  void *cb4 = (void *) openDebugTextEntry;
  void *cb0 = (void *) menuActionIdle;
  void *temp;
  root = (void *) operatorNewArray(0x210, &lbl_8055AA70);
  sDebugMenuTable = root;
  memset(root, 0, 0x210);
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x4))[0] = (void *) (base + 0x5a0);
  temp = (void *) (base + 0x5b4);
  *((s32 *) (((char *) root) + 0x8)) = 0xb;
  items = (struct Entry *) operatorNewArray(0xb0, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x0)) = items;
  items[0].name = temp;
  items[0].callback = cb4;
  items[0].id = 0x1;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[1].name = (void *) (base + 0x5c8);
  items[1].callback = (void *) saveDebugCameraState;
  items[1].id = 0x2;
  items[1].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[2].name = (void *) (base + 0x5dc);
  items[2].callback = cb0;
  items[2].id = 0x3;
  items[2].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[3].name = (void *) (base + 0x5ec);
  items[3].id = 0x4;
  items[3].callback = cb0;
  items[3].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[4].name = (void *) (base + 0x5fc);
  items[4].callback = cb0;
  items[4].id = 0x5;
  items[4].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[5].name = (void *) (base + 0x610);
  items[5].callback = cb0;
  items[5].id = 0x6;
  items[5].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[6].name = (void *) (base + 0x624);
  items[6].callback = cb0;
  items[6].id = 0x7;
  items[6].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[7].name = (void *) (base + 0x634);
  items[7].callback = (void *) showEntryListPanel;
  items[7].flags = 0x0;
  items[7].id = 0xb;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[8].name = (void *) (base + 0x644);
  items[8].callback = cb4;
  items[8].id = 0xc;
  items[8].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[9].name = (void *) (base + 0x654);
  items[9].callback = cb0;
  items[9].id = 0x8;
  items[9].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x0)));
  items[10].name = (void *) (base + 0x668);
  items[10].callback = cb0;
  items[10].id = 0x9;
  items[10].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x94))[0] = (void *) (base + 0x680);
  *((s32 *) (((char *) root) + 0x98)) = 0x3;
  items = (struct Entry *) operatorNewArray(0x30, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x90)) = items;
  items[0].name = (void *) (&lbl_8055AA7C);
  items[0].flags = 0x0;
  items[0].callback = cb4;
  items[0].id = 0xa;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x90)));
  items[1].name = (void *) (base + 0x694);
  items[1].callback = (void *) disableGlobalEventTime;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x90)));
  items[2].name = (void *) (&lbl_8055AA80);
  items[2].callback = cb0;
  items[2].id = 0x0;
  items[2].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xa4))[0] = (void *) (base + 0x6a0);
  *((s32 *) (((char *) root) + 0xa8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xa0)) = items;
  items[0].name = (void *) (&lbl_8055AA7C);
  items[0].callback = (void *) setGlobalEventTime;
  items[0].flags = 0x0;
  items[0].id = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xa0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x84))[0] = (void *) (base + 0x6b0);
  *((s32 *) (((char *) root) + 0x88)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x80)) = items;
  items[0].name = (void *) (&lbl_8055AA88);
  items[0].callback = cb0;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x80)));
  items[1].name = (void *) (base + 0x6c0);
  items[1].callback = (void *) loadSelectedInterludeFile;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xc4))[0] = (void *) (base + 0x6cc);
  *((s32 *) (((char *) root) + 0xc8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xc0)) = items;
  items[0].name = (void *) (base + 0x6dc);
  items[0].callback = (void *) parseInterludeDuration;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xc0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x14))[0] = (void *) (base + 0x6ec);
  *((s32 *) (((char *) root) + 0x18)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x10)) = items;
  items[0].name = (void *) (base + 0x704);
  items[0].callback = (void *) addTextMessageEntry;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x10)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x34))[0] = (void *) (&lbl_8055AA90);
  *((s32 *) (((char *) root) + 0x38)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x30)) = items;
  items[0].name = (void *) (base + 0x710);
  items[0].callback = (void *) addFadeoutEntry;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x30)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = cb0;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x24))[0] = (void *) (base + 0x71c);
  *((s32 *) (((char *) root) + 0x28)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x20)) = items;
  items[0].name = (void *) (base + 0x730);
  items[0].callback = (void *) captureMatrixAndOpenTextEntry;
  items[0].id = 0x20;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x20)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) closeDebugTextEntry;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x204))[0] = (void *) (base + 0x750);
  *((s32 *) (((char *) root) + 0x208)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x200)) = items;
  items[0].name = (void *) (base + 0x768);
  items[0].callback = (void *) fn_801C6E40;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x200)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) closeDebugTextEntry;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x44))[0] = (void *) (base + 0x774);
  *((s32 *) (((char *) root) + 0x48)) = 0x7;
  items = (struct Entry *) operatorNewArray(0x70, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x40)) = items;
  items[0].name = (void *) (&lbl_8055AA98);
  items[0].callback = (void *) toggleSampleMusic;
  items[0].id = 0x4;
  items[0].flags = (s32) (&sSampleMusicFlag);
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[1].name = (void *) (&lbl_8055AAA0);
  items[1].callback = (void *) toggleSampleRandom;
  items[1].id = 0x4;
  items[1].flags = (s32) (&sUseRandomSample);
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[2].name = (void *) (&lbl_8055AAA8);
  items[2].callback = (void *) toggleSampleOverlapDebugFlag;
  items[2].id = 0x4;
  items[2].flags = (s32) (&sSampleOverlapFlag);
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[3].name = (void *) (base + 0x784);
  items[3].callback = (void *) toggleDebugTimeline;
  items[3].id = 0x4;
  items[3].flags = (s32) (&sDebugTimelineFlag);
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[4].name = (void *) (base + 0x790);
  items[4].callback = cb4;
  items[4].id = 0x1f;
  items[4].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[5].name = (void *) (base + 0x7a0);
  items[5].callback = (void *) addSoundSampleToTimeline;
  items[5].id = 0x0;
  items[5].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x40)));
  items[6].name = (void *) (&lbl_8055AA80);
  items[6].callback = cb0;
  items[6].id = 0x0;
  items[6].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1f4))[0] = (void *) (base + 0x7ac);
  *((s32 *) (((char *) root) + 0x1f8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1f0)) = items;
  items[0].name = (void *) (base + 0x7bc);
  items[0].callback = (void *) confirmSampleNumberEntry;
  items[0].id = 0x4;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1f0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0x4;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x54))[0] = (void *) (base + 0x7c8);
  *((s32 *) (((char *) root) + 0x58)) = 0x3;
  items = (struct Entry *) operatorNewArray(0x30, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x50)) = items;
  items[0].name = (void *) (base + 0x7d8);
  items[0].callback = (void *) selectDebugCurveMode2;
  items[0].id = 0xd;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x50)));
  items[1].name = (void *) (base + 0x7ec);
  items[1].callback = (void *) clearDebugCurveMode;
  items[1].id = 0x10;
  items[1].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x50)));
  items[2].name = (void *) (&lbl_8055AA80);
  items[2].callback = (void *) resetDebugMenuState;
  items[2].id = 0x0;
  items[2].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xd4))[0] = (void *) (&lbl_8055AAB0);
  *((s32 *) (((char *) root) + 0xd8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xd0)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) setMenuPositionZ;
  items[0].id = 0xe;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xd0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xe4))[0] = (void *) (base + 0x804);
  *((s32 *) (((char *) root) + 0xe8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xe0)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) applyWhoList;
  items[0].id = 0xf;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xe0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xf4))[0] = (void *) (base + 0x814);
  *((s32 *) (((char *) root) + 0xf8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xf0)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) applyWhoNotList;
  items[0].id = 0x13;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xf0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x104))[0] = (void *) (base + 0x820);
  *((s32 *) (((char *) root) + 0x108)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x100)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) setDebugPositionToReference;
  items[0].id = 0x11;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x100)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x114))[0] = (void *) (base + 0x830);
  *((s32 *) (((char *) root) + 0x118)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x110)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) resetDebugPosition;
  items[0].id = 0x12;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x110)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x124))[0] = (void *) (base + 0x840);
  *((s32 *) (((char *) root) + 0x128)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x120)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) resetMenuPositionAndEnableDebugMenu;
  items[0].id = 0xe;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x120)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x134))[0] = (void *) (base + 0x854);
  *((s32 *) (((char *) root) + 0x138)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x130)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) fn_801C7C04;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x130)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x64))[0] = (void *) (base + 0x860);
  *((s32 *) (((char *) root) + 0x68)) = 0x6;
  items = (struct Entry *) operatorNewArray(0x60, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x60)) = items;
  items[0].name = (void *) (base + 0x86c);
  items[0].callback = (void *) selectInterludeMode2;
  items[0].id = 0x17;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x60)));
  items[1].name = (void *) (&lbl_8055AAB8);
  items[1].callback = (void *) selectParkInterludeMode;
  items[1].id = 0x18;
  items[1].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x60)));
  items[2].name = (void *) (base + 0x87c);
  items[2].callback = (void *) selectInterludeMode1;
  items[2].id = 0x18;
  items[2].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x60)));
  items[3].name = (void *) (&lbl_8055AAC0);
  items[3].callback = (void *) selectInterludeFollow;
  items[3].id = 0x1b;
  items[3].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x60)));
  items[4].name = (void *) (base + 0x888);
  items[4].callback = (void *) debugSelectTimelineEventType4;
  items[4].id = 0x1b;
  items[4].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x60)));
  items[5].name = (void *) (&lbl_8055AA80);
  items[5].callback = cb0;
  items[5].id = 0x0;
  items[5].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x174))[0] = (void *) (base + 0x89c);
  *((s32 *) (((char *) root) + 0x178)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x170)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) openNearestIndexDebugMenu;
  items[0].id = 0x18;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x170)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) clearInterludeState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1b4))[0] = (void *) (base + 0x8a8);
  *((s32 *) (((char *) root) + 0x1b8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1b0)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) consoleSetInterludeIndex;
  items[0].id = 0x18;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1b0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) clearInterludeState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x184))[0] = (void *) (&lbl_8055AAC8);
  *((s32 *) (((char *) root) + 0x188)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x180)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) setInterludeWhoList;
  items[0].id = 0x19;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x180)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) clearInterludeState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x194))[0] = (void *) (&lbl_8055AAD0);
  *((s32 *) (((char *) root) + 0x198)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x190)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) setInterludeExceptNames;
  items[0].id = 0x1a;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x190)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) clearInterludeState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1a4))[0] = (void *) (&lbl_8055AAD8);
  *((s32 *) (((char *) root) + 0x1a8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1a0)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) appendAiThinkEntry;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1a0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) clearInterludeState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x74))[0] = (void *) (base + 0x8b4);
  *((s32 *) (((char *) root) + 0x78)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x70)) = items;
  items[0].name = (void *) (base + 0x8c0);
  items[0].callback = (void *) openNearestIndexMenu;
  items[0].id = 0x14;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x70)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = cb0;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x144))[0] = (void *) (base + 0x8cc);
  *((s32 *) (((char *) root) + 0x148)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x140)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) applyWhoListAll;
  items[0, 0].id = 0x15;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x140)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x154))[0] = (void *) (base + 0x8dc);
  *((s32 *) (((char *) root) + 0x158)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x150)) = items;
  items[0].name = (void *) (base + 0x7f8);
  items[0].callback = (void *) commitWhoNotList;
  items[0].id = 0x16;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x150)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x164))[0] = (void *) (base + 0x8f0);
  *((s32 *) (((char *) root) + 0x168)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x160)) = items;
  items[0].name = (void *) (base + 0x8fc);
  items[0].callback = (void *) fn_801C7FE4;
  items[0].id = 0x0;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x160)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) resetDebugMenuState;
  items[1].id = 0x0;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0xb4))[0] = (void *) (base + 0x90c);
  *((s32 *) (((char *) root) + 0xb8)) = 0x6;
  items = (struct Entry *) operatorNewArray(0x60, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0xb0)) = items;
  items[0].name = (void *) (&lbl_8055AAE0);
  items[0].callback = (void *) moveTimelineSelectionUp;
  items[0].id = 0xb;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xb0)));
  items[1].name = (void *) (base + 0x918);
  items[1].callback = (void *) moveTimelineSelectionDown;
  items[1].id = 0xb;
  items[1].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xb0)));
  items[2].name = (void *) (base + 0x924);
  items[2].callback = (void *) beginTimelineTimeEdit;
  items[2].id = 0x1d;
  items[2].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xb0)));
  items[3].name = (void *) (base + 0x930);
  items[3].callback = cb4;
  items[3].id = 0x1e;
  items[3].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xb0)));
  items[4].name = (void *) (&lbl_8055AAE8);
  items[4].callback = cb0;
  items[4].id = 0x1c;
  items[4].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0xb0)));
  items[5].name = (void *) (&lbl_8055AA80);
  items[5].callback = (void *) hideTimelineEntryList;
  items[5].id = 0x0;
  items[5].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1c4))[0] = (void *) (base + 0x940);
  *((s32 *) (((char *) root) + 0x1c8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1c0)) = items;
  items[0].name = (void *) (&lbl_8055AA80);
  items[0].callback = cb0;
  items[0].id = 0xb;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1c0)));
  items[1].name = (void *) (&lbl_8055AAE8);
  items[1].callback = (void *) deleteSelectedTimelineEntry;
  items[1].id = 0xb;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1d4))[0] = (void *) (base + 0x950);
  *((s32 *) (((char *) root) + 0x1d8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1d0)) = items;
  items[0].name = (void *) (base + 0x95c);
  items[0].callback = (void *) confirmTimelineTimeEdit;
  items[0].id = 0xb;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1d0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0xb;
  items[1].flags = 0x0;
  root = sDebugMenuTable;
  ((void **) (((char *) root) + 0x1e4))[0] = (void *) (base + 0x950);
  *((s32 *) (((char *) root) + 0x1e8)) = 0x2;
  items = (struct Entry *) operatorNewArray(0x20, &lbl_8055AA78);
  *((struct Entry **) (((char *) root) + 0x1e0)) = items;
  items[0].name = (void *) (base + 0x968);
  items[0].callback = (void *) applyTimelineTimeOffset;
  items[0].id = 0xb;
  items[0].flags = 0x0;
  items = (struct Entry *) (*((volatile struct Entry **) (((char *) root) + 0x1e0)));
  items[1].name = (void *) (&lbl_8055AA80);
  items[1].callback = (void *) cancelDebugTextEntry;
  items[1].id = 0xb;
  items[1].flags = 0x0;
  gDebugMenuIndex = 0;
  gDebugMenuItem = 0;
}

/* Free every debug-menu category's item array from sDebugMenuTable, clear the slots, then free and null the root table. */ void shutdownDebugMenuTable(void) {
    /* Free 0x21 entries (stride 0x10) from the table at sDebugMenuTable, clear each slot, then free and clear the table pointer. */
    s32 zero = 0;
    s32 offset = 0;
    s32 i = 0;
    u8 *table;
    do {
        table = sDebugMenuTable;
        freeNewArrayBlock(*(s32 *)(table + offset));
        table = sDebugMenuTable;
        i++;
        *(s32 *)(table + offset) = zero;
        offset += 0x10;
    } while (i < 0x21);
    freeNewArrayBlock((s32)sDebugMenuTable);
    sDebugMenuTable = 0;
}

#pragma scheduling invalid_target
/* Tail-call wrapper that forwards to drawOverlayTextUp3. */
/* Tail-call alias of drawOverlayTextUp3. */ void drawOverlayTextUp3Alias(void) {
    drawOverlayTextUp3();
}

/* Tail-call thunk that forwards to drawScreenRect. */
/* Tail-call thunk forwarding to drawScreenRect. */ void drawScreenRectThunk(void) {
    drawScreenRect();
}

/* Draw the console line the debug menu's actions report their result on at
 * (x, y) of the debug overlay, in a text pass of its own: beginOverlayTextPass
 * opens the overlay text renderer and endOverlayTextPass closes it, flushing the
 * line. The cast on debug_draw_text is load-bearing -- without it the call to
 * the drawOverlayTextUp3Alias thunk above gets inlined and the code changes. */
void drawDebugConsoleLine(s32 x, s32 y) {
    beginOverlayTextPass();
    ((void (*)(s32, s32, char *, s32))debug_draw_text)(x, y, (char *)((u32)sDebugConsoleLine | 0), -1);
    endOverlayTextPass();
}

extern void Sound_start(void);
extern void stepPhysicsState(void);
extern void __AXDSPInitCallback_801769E0(void);
#pragma push
#pragma processor 750
/* Advance game time by a short fixed step (lbl_805629AC seconds, ~0.1s) by
   running the simulation tick loop until the global time reaches the target,
   then fire the AX DSP init callback. (Proposed name: fast_forward_time) */
/* Fast-forward game time by ~0.1s: run the physics tick loop until the clock advances, then fire the AX DSP init callback. */ void fastForwardTime(void) {
    f32 targetTime;
    f32 startTime;
    startTime = sCurrentGameTime;
    Sound_start();
    targetTime = lbl_805629AC + startTime;
    while (sCurrentGameTime < targetTime && sCurrentGameTime >= startTime) {
        stepPhysicsState();
    }
    __AXDSPInitCallback_801769E0();
}

/* Opens (nonzero) or closes (zero) the debug text entry: clears the input line and marks the
 * selected character slot active, or marks it inactive, and records the active state. */
/* Open (nonzero) or close (zero) the debug text entry: clear the input line and mark the selected type-table slot busy (0x1E) or free (0xFF), record the active state, and return the table pointer. */ int setDebugTextEntryActive(int enabled)
{
    u8 *typeTable;
    if (enabled != 0) {
        strcpy(consoleLine, emptyLineString);
        typeTable = (u8 *)debugTypeTable;
        typeTable[sSelectedSlot] = 0x1E;
    } else {
        typeTable = (u8 *)debugTypeTable;
        typeTable[sSelectedSlot] = 0xFF;
    }
    sConsoleTextActive = enabled;
    return (int)typeTable;
}

#pragma pop
void menuActivate(f32 arg0)
{
  struct Entry
  {
    void *name;
    void (*callback)(void *);
    s32 id;
    s32 flags;
  };
  struct Entry *entry;
  s32 id;
  s32 prev;
  strcpy(sDebugConsoleLine, emptyLineString);
  entry = &(*((struct Entry **) (((char *) sDebugMenuTable) + (gDebugMenuIndex * 0x10))))[gDebugMenuItem];
  entry->callback(entry);
  id = ((struct Entry *)((gDebugMenuItem << 4) + *((u32 *)((u32)sDebugMenuTable + (gDebugMenuIndex << 4)))))->id;
  if (id == 0x22)
  {
    gDebugMenuIndex = lbl_8055E870;
  }
  else
  {
    prev = gDebugMenuIndex;
    lbl_8055E870 = (0, prev);
    gDebugMenuIndex = id;
    if (prev != id)
    {
      gDebugMenuItem = 0;
    }
  }
}

/* Moves the current menu item selection by delta, wrapping within the active menu's item count. */
/* Step the debug-menu item selection by delta, wrapping within the active menu's item count (count at +8 of the 0x10-byte category entry). */ void menuMove(s32 delta) {
    s32 newSelection = gDebugMenuItem + delta;
    gDebugMenuItem = newSelection;
    if (newSelection < 0) {
        gDebugMenuItem = *(s32 *)((u8 *)sDebugMenuTable + gDebugMenuIndex * 0x10 + 8) - 1;
        return;
    }
    if (newSelection >= *(s32 *)((u8 *)sDebugMenuTable + gDebugMenuIndex * 0x10 + 8)) {
        gDebugMenuItem = 0;
    }
}

/* Update the entry-list page (sTimelinePage) from the selected timeline entry. */
void updateTimelinePage(void) {
    sTimelinePage = sTimelineSelection / 10;
}

/*
 * Key handler of the debug console's text field (used while a console input is
 * active).  `key` is a debug keyboard code: '\r' runs the selected menu entry,
 * the cursor messages 0x126/0x128 step the menu selection, backspace (0x8) and
 * delete (0x12E) chop the last character off consoleLine, and any other
 * printable key - A..z, 0..9, ':', '.', ' ' or '-' - is appended to consoleLine
 * while it still has room for 255 characters.  Always returns 1: the key was
 * handled.
 */
s32 consoleTextKey(s32 key) {
    u32 temp;
    switch (key) {
    case '\r':
        ((void (*)(void))menuActivate)();
        break;
    case 0x126:
        menuMove(-1);
        break;
    case 0x128:
        menuMove(1);
        break;
    case 0x8:
    case 0x12E:
        if (strlen(consoleLine) != 0) {
            *(char*)((u32)consoleLine + strlen(consoleLine) - 1) = 0;
        }
        break;
    default:
        if ((key >= 0x41 && key <= 0x7A) ||
            (key >= 0x30 && key <= 0x39) ||
            key == 0x3A || key == 0x2E ||
            key == 0x20 || key == 0x2D) {
            u32 length = strlen(consoleLine);
            if (length < 0xFF) {
                consoleLine[length] = (char)key;
                temp = (u32)consoleLine;
                *(char*)(length + temp + 1) = 0;
            }
        }
        break;
    }
    return 1;
}
/* No operation. */
/* No-op text-field draw stub, called from the debug overlay when sTextFieldFlag says a text field is in use. */ void noopTextFieldDraw(void) {
    return;
}

extern void fn_801C855C(void);
/* Initializes/reloads state, finds the first 0xFF terminator in the byte table to set the active count, and clears the selection index. */
/* Rebuilds the debug action menu, selects the first 0xFF (free) slot of the byte table, and closes any open text input. */ void resetTypeTableSelection(void) {
    u8 *table;
    s32 slotPlus1;
    s32 slotPlus2;
    s32 slotPlus3;
    s32 slotPlus4;
    s32 scan;
    s32 slotIndex;

    fn_801C855C();
    table = (u8 *)debugTypeTable;
    slotIndex = 0;
    for (scan = 0; scan < 11; scan++) {
        if (table[0] == 0xFF) {
            sSelectedSlot = slotIndex;
            break;
        } else {
            slotPlus1 = slotIndex + 1;
            if (table[1] == 0xFF) {
                sSelectedSlot = slotPlus1;
                break;
            } else {
                slotPlus2 = slotPlus1 + 1;
                if (table[2] == 0xFF) {
                    sSelectedSlot = slotPlus2;
                    break;
                } else {
                    slotPlus3 = slotPlus2 + 1;
                    if (table[3] == 0xFF) {
                        sSelectedSlot = slotPlus3;
                        break;
                    } else {
                        slotPlus4 = slotPlus3 + 1;
                        if (table[4] == 0xFF) {
                            sSelectedSlot = slotPlus4;
                            break;
                        } else {
                            table += 5;
                            slotIndex = slotPlus4 + 1;
                        }
                    }
                }
            }
        }
    }
    sConsoleTextActive = 0;
}
#pragma scheduling on
/* Tail-call wrapper that forwards to shutdownDebugMenuTable. */
/* Tail-call alias of shutdownDebugMenuTable. */ void callShutdownDebugMenuTable(void) {
    shutdownDebugMenuTable();
}

#pragma scheduling on
/* Return a pointer to the index-th NUL-terminated string in a packed string
 * blob (nth_string): skip index strings, each terminated by a NUL byte. */
/* Return a pointer to the index-th NUL-terminated string in a packed string blob (nth_string): skip index strings, each terminated by a NUL byte. */ char *nthPackedString(char *blob, s32 index) {
    s32 i;
    for (i = 0; i < index; i++) {
        while (*blob != 0) blob++;
        blob++;
    }
    return blob;
}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" s32 fn_801C9920(s32 arg0, s32 arg1) {
    char *base = lbl_80336B00;
    f32 vec[3];
    f32 quatBuf[4];
    f32 *quat;
    f32 *rot;
    s32 handle = arg1;
    char *record = (char *)arg0;
    f32 trace;
    f32 root;
    f32 halfRoot;
    f32 angle;
    f32 sv;
    f32 scale;
    s32 i, j, k;
    File_writef(handle, base + 0x9b0);
    File_writef(handle, base + 0x9c0, *(f32 *)record);
    switch (*(u32 *)(record + 8)) {
    case 0:
        File_writef(handle, base + 0x9cc);
        File_writef(handle, base + 0x9dc, record + 0xC);
        break;
    case 1:
        File_writef(handle, base + 0x9e8);
        File_writef(handle, base + 0x9f8, ((f32 (*)(f32))radiansToDegrees)(*(f32 *)(record + 0x54)));
        File_writef(handle, base + 0xa08, *(f32 *)(record + 0xC), *(f32 *)(record + 0x10), *(f32 *)(record + 0x14));
        rot = (f32 *)(record + 0x18);
        trace = *(f32 *)(record + 0x18) + *(f32 *)(record + 0x28);
        trace = *(f32 *)(record + 0x38) + trace;
        if (trace > lbl_80562970) {
            root = (f32)mslSqrt(sOneFloat + trace);
            quatBuf[3] = lbl_80562974 * root;
            quatBuf[0] = (halfRoot = lbl_80562974 / root) * (rot[5] - rot[7]);
            quatBuf[1] = halfRoot * (rot[6] - rot[2]);
            quatBuf[2] = halfRoot * (rot[1] - rot[3]);
        } else {
            f32 (*m)[3] = (f32 (*)[3])rot;
            quat = quatBuf;
            i = 0;
            if (m[1][1] > m[0][0]) i = 1;
            if (m[2][2] > m[i][i]) i = 2;
            j = (i + 1) % 3;
            k = (j + 1) % 3;
            root = (f32)mslSqrt(sOneFloat + (m[i][i] - (m[j][j] + m[k][k])));
            quat[i] = lbl_80562974 * root;
            halfRoot = lbl_80562974 / root;
            quat[3] = halfRoot * (m[j][k] - m[k][j]);
            quat[j] = halfRoot * (m[i][j] + m[j][i]);
            quat[k] = halfRoot * (m[i][k] + m[k][i]);
        }
        angle = (f32)acosThunk(quatBuf[3]);
        sv = (f32)((f64 (*)(f64))sin)(angle);
        if ((f32)__fabs((f64)sv) > s_floatEpsilon[0]) {
            scale = (lbl_805629BC * angle) / sv;
            vec[0] = quatBuf[0] * scale;
            vec[1] = quatBuf[1] * scale;
            vec[2] = quatBuf[2] * scale;
        } else {
            vec[0] = lbl_80562970;
            vec[1] = lbl_80562970;
            vec[2] = lbl_80562970;
        }
        File_writef(handle, base + 0xa24, vec[0], vec[1], vec[2]);
        File_writef(handle, base + 0xa40, *(f32 *)(record + 0x3C), *(f32 *)(record + 0x40), *(f32 *)(record + 0x44));
        File_writef(handle, base + 0xa58, *(f32 *)(record + 0x48), *(f32 *)(record + 0x4C), *(f32 *)(record + 0x50));
        File_writef(handle, base + 0xa70, *(f32 *)(record + 0x58) - *(f32 *)record);
        File_writef(handle, base + 0xa84, *(u8 *)(record + 0x5C) ? lbl_8055AAF0 : lbl_8055AAF4);
        break;
    case 2:
        File_writef(handle, base + 0xa98);
        break;
    case 3:
        File_writef(handle, base + 0xaa8);
        File_writef(handle, base + 0xab8, nthPackedString((char *)lbl_80562960, *(s32 *)(record + 0x10)));
        File_writef(handle, base + 0xacc, *(u8 *)(record + 0x14) ? lbl_8055AAF0 : lbl_8055AAF4);
        File_writef(handle, base + 0xadc, *(u8 *)(record + 0x15) ? lbl_8055AAF0 : lbl_8055AAF4);
        File_writef(handle, base + 0xaf0, *(s32 *)(record + 0xC));
        break;
    case 4:
        File_writef(handle, base + 0xb00);
        File_writef(handle, base + 0xb14, *(f32 *)(record + 0x214));
        File_writef(handle, base + 0xb24, record + 0x10);
        File_writef(handle, base + 0xb30, record + 0x110);
        File_writef(handle, base + 0xb40, nthPackedString((char *)lbl_80562954, *(s32 *)(record + 0x210)));
        switch (*(s32 *)(record + 0x210)) {
        case 1:
            File_writef(handle, base + 0xb50, *(f32 *)(record + 0x218));
            File_writef(handle, base + 0xb60, *(f32 *)(record + 0x21C));
            File_writef(handle, base + 0xb74, *(f32 *)(record + 0x220));
            break;
        case 0:
            File_writef(handle, base + 0xb84, *(f32 *)(record + 0x218), *(f32 *)(record + 0x21C));
            File_writef(handle, base + 0xb74, *(f32 *)(record + 0x220));
            File_writef(handle, base + 0xb98, *(f32 *)(record + 0x224), *(f32 *)(record + 0x228));
            break;
        case 2:
            File_writef(handle, base + 0xb74, *(f32 *)(record + 0x220));
            File_writef(handle, base + 0xb98, *(f32 *)(record + 0x218), *(f32 *)(record + 0x21C));
            break;
        default:
            Abend_Panic(base + 0xbb0);
            break;
        }
        break;
    case 5:
        File_writef(handle, base + 0xbe8);
        File_writef(handle, base + 0xb24, record + 0x10);
        File_writef(handle, base + 0xb30, record + 0x110);
        File_writef(handle, base + 0xbf8, nthPackedString((char *)lbl_80562958, *(s32 *)(record + 0x210)));
        File_writef(handle, base + 0xb14, *(f32 *)(record + 0x218));
        File_writef(handle, base + 0xc04, *(f32 *)(record + 0x21C));
        File_writef(handle, base + 0xc14, *(f32 *)(record + 0x220));
        File_writef(handle, base + 0xc24, *(s32 *)(record + 0x214));
        if (*(s32 *)(record + 0x210) == 2)
            File_writef(handle, base + 0xb84, *(f32 *)(record + 0x21C), *(f32 *)(record + 0x220));
        break;
    case 6:
        File_writef(handle, base + 0xc34);
        File_writef(handle, base + 0xc44, nthPackedString((char *)lbl_8056295C, *(s32 *)(record + 0xC)));
        File_writef(handle, base + 0xb24, record + 0x14);
        File_writef(handle, base + 0xb30, record + 0x114);
        switch (*(s32 *)(record + 0xC)) {
        case 0:
            File_writef(handle, base + 0xc50, *(f32 *)(record + 0x214), *(f32 *)(record + 0x218), *(f32 *)(record + 0x21C));
            break;
        default:
            Abend_Panic(base + 0xc68);
            break;
        }
        break;
    case 7:
        File_writef(handle, base + 0xc94);
        File_writef(handle, base + 0x9dc, record + 0x10C);
        File_writef(handle, base + 0xca4, record + 0xC);
        break;
    default:
        Abend_Panic(base + 0xcb4);
        File_writef(handle, lbl_8055AAF8);
        break;
    }
}
#pragma cplusplus reset
#pragma pop
/* saveInterludeTableFile writes the debug interlude timeline out as a text "table" file.
 * The strings it prints live in the format pool at lbl_80336B00, so they are
 * named here by their offset into that pool. */
enum {
    OFF_INTERLUDE_VAR_NAME = 0x130, /* "interlude_name": variable holding the table name */
    OFF_TABLE_HEADER       = 0xD04, /* "table %s\r\n" */
    OFF_TABLE_DURATION     = 0xD10, /* "\tduration\t%.2f\r\n" */
    OFF_TABLE_FOOTER       = 0xD24, /* "end\r\nend\r\n" */
    OFF_TABLE_SAVED        = 0xD30, /* "Saved interlude to %s" */
    OFF_TABLE_SAVE_FAILED  = 0xD48  /* "Error: couldn't save interlude to %s!" */
};
#define sInterludeTableName  lbl_8055E814 /* name to save under; 0 = ask the scene's variable table */
#define sInterludeDuration   lbl_8055A958 /* interlude duration, set from the console */
#define console_message      sDebugConsoleLine /* console line the result is reported on */
#define file_create          File_Open  /* name -> write handle, -1 on failure */
#define file_printf          File_writef  /* handle, printf-style format, ... */
#define file_close           closeFileHandle  /* &handle */
#define timeline_write_entry fn_801C9920  /* entry, handle: one entry as text */
extern char lbl_80336B00[];
extern s32 lbl_8055E814;
extern s32 File_Open(const char *);
extern s32 fn_801C9920(s32, s32);
extern const char *getEventNameById(u32);
extern void closeFileHandle(s32 *);
extern void File_writef(s32, const char *, ...);
#pragma scheduling invalid_target
#pragma cplusplus on
/* Save the debug interlude timeline to fileName as a text "table" file: a
 * "table <name>" header, the duration, one block per timeline entry and the
 * "end"/"end" footer; then report on the console whether it was written. */
extern "C" void saveInterludeTableFile(char *fileName) {
 /* Named-variable table of the current scene: slot 0xC looks a name up and
  * slot 0x14 returns that variable's value as a string. */
 struct DebugVarTable {
  virtual void v0();
  virtual s32 find(char *name);
  virtual void v2();
  virtual char *valueOf(char *name);
 };
 char *formatPool=lbl_80336B00;
 s32 handle;
 s32 offset, i;
 s32 tableName;
 DebugVarTable *varTable;
 DebugVarTable *valueTable;
 s32 foundName;
 handle=file_create(fileName);
 if(handle!=-1) {
  tableName=sInterludeTableName;
  switch(tableName) {
  case 0:
   varTable=(DebugVarTable*)getContestVarTable();
   if(varTable->find(formatPool+OFF_INTERLUDE_VAR_NAME)!=0) {
    valueTable=(DebugVarTable*)getContestVarTable();
    foundName=(s32)valueTable->valueOf(formatPool+OFF_INTERLUDE_VAR_NAME);
   } else foundName=(s32)getEventNameById(getRaceStateBlock()[1]);
   tableName=foundName;
   break;
  default:
   goto common;
  }
 common:
  file_printf(handle,formatPool+OFF_TABLE_HEADER,tableName);
  file_printf(handle,formatPool+OFF_TABLE_DURATION,sInterludeDuration);
  for(i=0,offset=0;i<sTimelineCount;offset+=0x30C,i++)
   timeline_write_entry(sTimelineEntries+offset,handle);
  file_printf(handle,formatPool+OFF_TABLE_FOOTER);
  file_close(&handle);
  sprintf(console_message,formatPool+OFF_TABLE_SAVED,fileName);
 } else sprintf(console_message,formatPool+OFF_TABLE_SAVE_FAILED,fileName);
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Draw type-specific detail lines for the selected debug timeline entry at (x, y), advancing y by lineHeight between lines. */
extern "C" void drawEntryDetails(void *entry, s32 x, s32 y, s32 lineHeight) {
    char buf[256];
    char *base = lbl_80336B00;
    u8 *record = (u8 *)entry;
    if (sTimelineEntryCount == 0 || lbl_8055E828 >= sTimelineEntryCount)
        return;
    switch (*(u32 *)(record + 8)) {
    case 0:
        sprintf(buf, lbl_8055AB00, record + 0xC);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 2:
        sprintf(buf, base + 0xD70);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 3:
        sprintf(buf, base + 0xD84, nthPackedString((char *)lbl_80562960, *(s32 *)(record + 0x10)));
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 4:
        sprintf(buf, base + 0xD94, nthPackedString((char *)lbl_80562954, *(s32 *)(record + 0x210)));
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, lbl_8055AB08, record + 0x10);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, base + 0xDA8, record + 0x110);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, base + 0xDB4, *(f32 *)(record + 0x214) / sTimelineTimeScale);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 5:
        sprintf(buf, base + 0xDC0, nthPackedString((char *)lbl_80562958, *(s32 *)(record + 0x210)));
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, lbl_8055AB08, record + 0x10);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, base + 0xDA8, record + 0x110);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, base + 0xDB4, *(f32 *)(record + 0x218) / sTimelineTimeScale);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 6:
        sprintf(buf, base + 0xDD0, nthPackedString((char *)lbl_8056295C, *(s32 *)(record + 0xC)));
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, lbl_8055AB08, record + 0x14);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        sprintf(buf, base + 0xDA8, record + 0x114);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    case 7: {
        char text[50] = {0};
        strncpy(text, (char *)record + 0xC, 0x31);
        sprintf(buf, base + 0xDE0, text);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        y += lineHeight;
        strncpy(text, (char *)record + 0x10C, 0x31);
        sprintf(buf, base + 0xDEC, text);
        ((void (*)(s32, s32, char *, s32))drawOverlayTextUp3Alias)(x, y, buf, -1);
        break;
    }
    default:
        Abend_Panic(base + 0xDF8, *(u32 *)(record + 8));
        break;
    }
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus reset

extern void drawEntryDetails(void *, s32, s32, s32);
extern char lbl_80337944[];
extern s32 lbl_8055AB10;
extern s32 lbl_80562950;
extern int getTextLineHeight(void);
#pragma scheduling invalid_target
/* Details panel of the debug overlay for the timeline entry the player has
 * selected (sTimelineSelection).  With the timeline non-empty it prints the
 * entry's event-type name ("type: %s"; the name is the entry->type-th string of
 * the sTimelineTypeNames blob) at x=400, y=180, then its time ("t: %.2f") one
 * line advance below, and finally hands the entry to draw_entry_details to
 * print the fields that go with its type under both lines. */
/* Debug overlay detail panel for the selected timeline entry: its type name, its time, then drawEntryDetails' type-specific fields. */ void drawTimelineSelectionDetails(void) {
    if (sTimelineCount != 0) {
        typedef struct TimelineEntry {
            f32 time; /* +0x0: sort key of the entry */
            s32 rank; /* +0x4: order among entries sharing the time */
            s32 type; /* +0x8: event kind, indexes sTimelineTypeNames */
        } TimelineEntry; /* one 0x30C-byte entry of sTimelineEntries */
        char buffer[0x100];
        s32 lineHeight;
        s32 index;
        s32 y;
        f32 entryTime;
        TimelineEntry *record;
        lineHeight = text_line_height();
        index = sTimelineSelection;
        record = (TimelineEntry *)((char *)(s32)sTimelineEntries + index * 0x30C);
        sprintf(buffer, STR_TIMELINE_TYPE,
                ((char *(*)(u8 *, s32))nth_string)((u8 *)(s32)sTimelineTypeNames, record->type));
        ((void (*)(s32, s32, char *, s32))debug_draw_text)(0x190, 0xB4, buffer, -1);
        entryTime = record->time;
        y = lineHeight + 0xB4;
        sprintf(buffer, (char *)&STR_TIMELINE_TIME, entryTime);
        ((void (*)(s32, s32, char *, s32))debug_draw_text)(0x190, y, buffer, -1);
        draw_entry_details((char *)(s32)sTimelineEntries + sTimelineSelection * 0x30C, 0x190,
                           y + lineHeight, lineHeight);
    }
}

extern s32 lbl_8055E7DC;
extern char lbl_8055E7E0;
extern char lbl_8055E83A;
extern char lbl_8055E83C;
extern s32 lbl_8055E82C;
extern f32 lbl_8056299C;
extern f32 lbl_805629D0;
extern f32 lbl_805629D8;
extern char lbl_8055AB18[8], lbl_8055AB20[2], lbl_8055AB24[3], lbl_8055AB28[4], lbl_8055AB2C[4];
extern char lbl_8055A964[], lbl_8055A968[], lbl_8055A974[], lbl_8055A984[], lbl_8055A98C[];
extern void *getPlayerDrawListSlot(s32);
extern void DrawList_loadMatrix(void *);
extern void updateCameraProjectionFromProgress(s32);
extern void drawSphereAt(void *, s32, f32);
extern void invalidateIndex(void *);
extern f32 getGroundHeightAt(void *, f32, f32);
typedef struct DebugTimelineEntry {
    f32 time; /* +0x0 */
    s32 rank; /* +0x4 */
    s32 type; /* +0x8 */
    s32 mode; /* +0xC */
    u8 unknown0[0x200];
    s32 submode; /* +0x210 */
    f32 field214; /* +0x214 */
    f32 field218; /* +0x218 */
    f32 field21C; /* +0x21C */
    f32 field220; /* +0x220 */
    f32 field224; /* +0x224 */
    u8 unknown1[0xE4];
} DebugTimelineEntry;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
void fn_801CA67C(void)
{
    f32 color[3];
    f32 vecA[3];
    f32 vecB[3];
    f32 quat[4];
    f32 angle;
    f32 sinAngle;
    f32 timeNow;
    f32 scale;
    f32 spanEnd;
    s32 lineHeight;
    const char *strBase;
    f32 *q;
    f32 *rot;
    s32 prod;
    s32 rowHeight;
    s32 i;
    s32 base;
    s32 y;
    s32 x;
    s32 colorCode;
    s32 index;
    s32 bgColor;
    s16 groundIndex0;
    s16 groundIndex1;
    char buffer[0x100];
    char itemText[0x100];
    DebugTimelineEntry copy;
    u8 *panel;
    u8 *item;
    int temp;
    f32 trace;
    f32 root;
    f32 halfRoot;
    strBase = lbl_80336B00;
    lineHeight = getTextLineHeight();
    temp = 0x1b2 / lineHeight;
    y = temp;
    prod = y * lineHeight;
    rowHeight = lineHeight + 6;
    rot = (f32 *) sCurrentDebugMatrix;
    trace = rot[0] + rot[4];
    trace = rot[8] + trace;
    if (trace > lbl_80562970) {
        root = (f32) mslSqrt(sOneFloat + trace);
        quat[3] = lbl_80562974 * root;
        quat[0] = (halfRoot = lbl_80562974 / root) * (rot[5] - rot[7]);
        quat[1] = halfRoot * (rot[6] - rot[2]);
        quat[2] = halfRoot * (rot[1] - rot[3]);
    } else {
        f32 (*m)[3] = (f32 (*)[3]) rot;
        s32 ii = 0;
        s32 jj, kk;
        q = quat;
        if (*(volatile f32 *) &m[1][1] > *(volatile f32 *) &m[0][0]) ii = 1;
        if (m[2][2] > m[ii][ii]) ii = 2;
        jj = (ii + 1) % 3;
        kk = (jj + 1) % 3;
        root = (f32) mslSqrt(sOneFloat + (m[ii][ii] - (m[jj][jj] + m[kk][kk])));
        q[ii] = lbl_80562974 * root;
        halfRoot = lbl_80562974 / root;
        q[3] = halfRoot * (m[jj][kk] - m[kk][jj]);
        q[jj] = halfRoot * (m[ii][jj] + m[jj][ii]);
        q[kk] = halfRoot * (m[ii][kk] + m[kk][ii]);
    }
    angle = (f32) acosThunk(quat[3]);
    sinAngle = (f32) ((f64 (*)(f64)) sin)(angle);
    if ((f32) __fabs((f64) sinAngle) > s_floatEpsilon[0]) {
        scale = lbl_805629BC * angle / sinAngle;
        color[0] = quat[0] * scale;
        color[1] = quat[1] * scale;
        color[2] = quat[2] * scale;
    } else {
        color[0] = lbl_80562970;
        color[1] = lbl_80562970;
        color[2] = lbl_80562970;
    }
    beginOverlayTextPass();
    if ((u8) lbl_8055E7E0 != 0) {
        drawScreenRect(5, 5, 0x87, lineHeight + 0xf, lbl_8055E7DC);
        drawOverlayTextUp3(0xa, 0xa, (char *) (strBase + 0xe50), -1);
        endOverlayTextPass();
    } else {
        const char *modeStr;
        s32 debugMode;
        bgColor = lbl_8055E7DC;
        drawScreenRect(5, 5, 0x109, 0x6e, bgColor);
        drawOverlayTextUp3(0xa, 0xa, (char *) (strBase + 0xe60), -0x100);
        debugMode = isDebugModeEnabled();
        modeStr = strBase + 0xe78;
        if (debugMode != 0) {
            modeStr = strBase + 0xe6c;
        }
        drawOverlayTextUp3(0x6e, 0xa, (char *) modeStr, -1);
        timeNow = getEventElapsed();
        sprintf(buffer, strBase + 0xe84, timeNow, sEventTimeBase);
        drawOverlayTextUp3(0xa, 0x19, buffer, -1);
        sprintf(buffer, strBase + 0xe98, lbl_8055E7F4, sTimelineEntryCount);
        drawOverlayTextUp3(0x6e, 0x19, buffer, -1);
        sprintf(buffer, strBase + 0xea4,
                *(f32 *) ((char *) sCurrentDebugMatrix + 0x24),
                *(f32 *) ((char *) sCurrentDebugMatrix + 0x28),
                *(f32 *) ((char *) sCurrentDebugMatrix + 0x2c));
        drawOverlayTextUp3(0xa, 0x32, buffer, -1);
        sprintf(buffer, strBase + 0xebc, color[0], color[1], color[2]);
        drawOverlayTextUp3(0xa, 0x41, buffer, (s32) 0xffc0c0c0);
        sprintf(buffer, strBase + 0xed4, sCurrentFov / lbl_8056299C);
        drawOverlayTextUp3(0xc8, 0x41, buffer, -0x100);
        if (sTimelineEntryCount != 0) {
            s32 offset;
            drawScreenRect(0xa, 0x5a, 0x104, 0x69, 0x40000000);
            spanEnd = lbl_8055A958 > lbl_805629D0 ? lbl_8055A958 : lbl_805629D0;
            scale = lbl_805629D8 / spanEnd;
            i = 0;
            for (offset = 0; offset < sTimelineEntryCount; i += 0x30c, offset++) {
                u8 *table = (u8 *) (s32) sTimelineEntryTable;
                s32 near = floatsNearlyEqual(*(f32 *) (table + i),
                                             *(f32 *) (table + lbl_8055E828 * 0x30c));
                colorCode = 0xff000000;
                if (near != 0) {
                    colorCode = -1;
                }
                x = (s32) (0.5f + *(f32 *) (table + i) * scale) + 0xa;
                x = x > 0x104 ? 0x104 : x;
                drawScreenRect(x, 0x5a, x + 1, 0x69, colorCode);
            }
            x = ((s32) (0.5f + timeNow * scale) + 0xa) > 0x104 ? 0x104 : ((s32) (0.5f + timeNow * scale) + 0xa);
            drawScreenRect(x, 0x5a, x + 1, 0x69, -0x100);
        }
        panel = (u8 *) sDebugMenuTable + gDebugMenuIndex * 0x10;
        ((void (*)(s32, s32, s32, s32, s32)) drawScreenRectThunk)(0x18e, 8, 0x258, 0xa + rowHeight * (*(s32 *) (panel + 8) + 1), bgColor);
        ((void (*)(s32, s32, s32, s32, s32)) drawScreenRectThunk)(0x18e, 8, 0x258, lineHeight + 0xa, 0x32000000);
        ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x190, 0xa, *(char **) (panel + 4), -1);
        y = rowHeight + 0xa;
        for (i = 0; i < *(s32 *) (panel + 8); i++) {
            item = (u8 *) (*(s32 *) panel + i * 0x10);
            if (*(char **) (item + 0xc) != 0) {
                sprintf(itemText, lbl_8055AB18, (u8) * *(char **) (item + 0xc) != 0 ? lbl_8055AB20 : lbl_8055AB24,
                        *(s32 *) item);
            } else {
                strcpy(itemText, *(char **) item);
            }
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x190, y, itemText, gDebugMenuItem == i ? -0x100 : -1);
            y += rowHeight;
        }
        if ((u8) sConsoleTextActive != 0) {
            ((void (*)(s32, s32, s32, s32, s32)) drawScreenRectThunk)(0xc8, 0xc8, 0x190, lineHeight + 0xd4, bgColor);
            sprintf(buffer, lbl_8055AB28, consoleLine);
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0xce, 0xce, buffer, -1);
            if ((u8) lbl_8055E83C != 0) {
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, 5, (char *) (strBase + 0xee0), -1);
                y = lineHeight + 5;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, (char *) (strBase + 0xef0), -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, lbl_8055A964, -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, lbl_8055A984, -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, lbl_8055A98C, -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, lbl_8055A974, -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, lbl_8055A968, -1);
                y += lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, (char *) (strBase + 0xf04), -1);
            }
        } else {
            sprintf(buffer, strBase + 0xf20, 'p');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, 5, buffer, -1);
            y = lineHeight + 5;
            sprintf(buffer, strBase + 0xf30, 'r');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, buffer, -1);
            y += lineHeight;
            sprintf(buffer, strBase + 0xf40, 'c');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, buffer, -1);
            y += lineHeight;
            sprintf(buffer, strBase + 0xf50, 'i');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, buffer, -1);
            y += lineHeight;
            sprintf(buffer, strBase + 0xf60, 'l');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, buffer, -1);
            y += lineHeight;
            sprintf(buffer, strBase + 0xf6c, 'h');
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0x10e, y, buffer, -1);
        }
        if ((u8) gTimelineEntryListShown != 0) {
            s32 twoLines = lineHeight * 2;
            char *typeNames;
            ((void (*)(s32, s32, s32, s32, s32)) drawScreenRectThunk)(0xa, 0x7d, 0x104, lineHeight * 10 + lineHeight * 4 + 0x7d, bgColor);
            ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0xa, 0x7d, (char *) (strBase + 0xf78), 0xe6969696);
            y = twoLines + 0x7d;
            base = lbl_8055E82C * 0xa;
            typeNames = (char *) lbl_80562950;
            for (i = 0; i < 0xa && (index = base + i) < sTimelineEntryCount; i++) {
                sprintf(buffer, strBase + 0xf88,
                        *(f32 *) ((char *)(s32) sTimelineEntryTable + index * 0x30c),
                        *(s32 *) ((char *)(s32) sTimelineEntryTable + index * 0x30c + 4),
                        nthPackedString(typeNames, *(s32 *) ((char *)(s32) sTimelineEntryTable + index * 0x30c + 8)));
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0xa, y, buffer, index == lbl_8055E828 ? -0x100 : -1);
                y += lineHeight;
            }
            if (base < sTimelineEntryCount - 0xa) {
                s32 nextY;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0xa, y, lbl_8055AB2C, -1);
                nextY = y + lineHeight;
                ((void (*)(s32, s32, char *, s32)) drawOverlayTextUp3Alias)(0xa, nextY - 0xa, lbl_8055AB2C, -1);
            }
        }
        drawTimelineSelectionDetails();
        endOverlayTextPass();
    }
    if ((u8) lbl_8055E83A != 0) noopTextFieldDraw();
    if (sTimelineEntryCount > 0 && lbl_8055E828 < sTimelineEntryCount) {
        DrawList_loadMatrix(getPlayerDrawListSlot(0));
        updateCameraProjectionFromProgress(0);
        copy = *(DebugTimelineEntry *) ((char *)(s32) sTimelineEntryTable + lbl_8055E828 * 0x30c);
        switch (copy.type) {
        case 6:
            drawSphereAt(&copy.field214, 0xffffff00, lbl_805629BC);
            break;
        case 4:
            if (copy.submode == 0) {
                f32 z;
                invalidateIndex(&groundIndex0);
                z = copy.field21C;
                vecA[0] = copy.field218;
                vecA[1] = lbl_80562970;
                vecA[2] = z;
                vecA[1] = getGroundHeightAt(&groundIndex0, vecA[0], vecA[2]);
                drawSphereAt(vecA, 0xff0000ff, lbl_805629BC);
            }
            break;
        case 5:
            if (copy.submode == 2) {
                f32 z;
                invalidateIndex(&groundIndex1);
                z = copy.field220;
                vecB[0] = copy.field21C;
                vecB[1] = lbl_80562970;
                vecB[2] = z;
                vecB[1] = getGroundHeightAt(&groundIndex1, vecB[0], vecB[2]);
                drawSphereAt(vecB, 0xff00ff00, lbl_805629BC);
            }
            break;
        }
    }
    drawDebugConsoleLine(0xa, prod);
}
#pragma pop
extern char lbl_8055E7E0;
extern char lbl_8055E7E1;
extern char lbl_8055E80C;
extern char lbl_8033701C[]; /* "intrlude.txt" */
s32 consoleTextKey();
s32 requestPhysicsMode(s32, s32);
void fastForwardTime(void);

/* State of the debug interlude overlay that the key handler below drives; the
 * overlay itself is fn_801CA67C and its help text the "%c - ..." strings of the
 * lbl_80336B00 pool from +0xE50 ("Un/Pause", "Restart", "Change Cam",
 * "+0.1 Secs", "Save", "Hide", "[ and ] Scroll"). */
#define sTextInputActive  sConsoleTextActive /* a console text field is being typed into */
#define sOverlayHidden    lbl_8055E7E0 /* 'h': overlay shows only "HIDDEN ('H')" */
#define sRestartRequested lbl_8055E7E1 /* 'r': interlude restart was asked for */
#define sFreeCamera       lbl_8055E80C /* 'c': interlude stops driving the camera */
#define sEntryListShown   gTimelineEntryListShown /* the timeline entry list panel is up */
#define INTERLUDE_FILE    lbl_8033701C /* 'l' saves the timeline here */
#define KEY_CURSOR_LEFT   0x126        /* debug keyboard cursor messages */
#define KEY_CURSOR_RIGHT  0x128
#define console_text_key  consoleTextKey  /* edits the console line consoleLine */
#define physics_switch    requestPhysicsMode  /* new mode + PHYS_FLAG_* bits, extra byte */
#define save_interlude    saveInterludeTableFile  /* writes the timeline table to a file */
#define fast_forward_time fastForwardTime  /* ticks the game on by 0.1 s */
#define menu_move         menuMove  /* steps the menu item selection, wrapping */
#define timeline_page     updateTimelinePage  /* entry list page = selection / 10 */
#define menu_activate     menuActivate  /* runs the selected menu entry */
/* Key handler of the debug interlude overlay.  `key` is a debug keyboard code: a
 * typed character, or one of the cursor/Enter messages above 0x100.  While a
 * console text field is being typed into the key goes to the line editor
 * instead; 'h' hides the overlay, which then swallows every other key.  Of the
 * rest 'c' stops the interlude driving the camera, 'r' restarts it (physics mode
 * none), 'l' saves the recorded timeline to "intrlude.txt", 'i' fast-forwards
 * 0.1 s, the cursor keys step the menu selection, '[' and ']' scroll the
 * selected timeline entry while its list is shown, and Enter runs the selected
 * menu entry.  Returns the line editor's result, or 0. */
/* Key handler for the debug interlude overlay: typing goes to the console line editor; 'h' hides the overlay; otherwise 'c' toggles camera control, 'r' restarts, 'l' saves the timeline, 'i' steps time, the cursor keys move the menu selection, '['/']' scroll the timeline entry list, and Enter activates the selected item. */ s32 handleInterludeDebugKey(s32 key) {
    if ((u8)sTextInputActive != 0) return console_text_key(key);
    if (key == 'h') sOverlayHidden = (u8)sOverlayHidden == 0;
    if ((u8)sOverlayHidden != 0) return 0;
    switch (key) {
    case 'c': sFreeCamera = (u8)sFreeCamera == 0; break;
    case 'r': physics_switch(0x4200, 0); sRestartRequested = 1; break;
    case 'l': save_interlude(INTERLUDE_FILE); break;
    case 'i': fast_forward_time(); break;
    case KEY_CURSOR_LEFT: menu_move(-1); break;
    case KEY_CURSOR_RIGHT: menu_move(1); break;
    case '[':
        if ((u8)sEntryListShown != 0) {
            if (sTimelineSelection > 0) sTimelineSelection -= 1;
            timeline_page();
        } break;
    case ']':
        if ((u8)sEntryListShown != 0) {
            if (sTimelineSelection < sTimelineCount - 1) sTimelineSelection += 1;
            timeline_page();
        } break;
    case '\r': ((void (*)(void))menu_activate)(); break;
    }
    return 0;
}


extern void drawValueBanner(const char*);
extern void drawInterludeBanner(const char*);
extern f32 getEventElapsed(void);

extern void *appendTimelineEntry(void);
extern void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *));
extern s32 compareTimelineEntries(const void *, const void *);
extern char sDebugConsoleLine[304];
extern char sFadeoutAddedFormat[];
extern s32 sTimelineEntryCount;
extern s32 sTimelineEntryTable;
#pragma push
#pragma scheduling reset
void runPendingBannerMessages(void) {
    const char *valueBanner;
    const char *interludeBanner;

    /* If the pending timer at sPendingBannerState[2] is active, either reset it when out of window relative to sCurrentGameTime, or trigger actions for the two stored string names. */
    if (*(f32 *)&sPendingBannerState[2] >= lbl_80562970) {
        if ((sCurrentGameTime < *(f32 *)&sPendingBannerState[2]) || ((sCurrentGameTime - *(f32 *)&sPendingBannerState[2]) > sTenFloat)) {
            *(f32 *)&sPendingBannerState[2] = lbl_80562994;
            sPendingBannerState[0] = 0;
            sPendingBannerState[1] = 0;
            return;
        }
        valueBanner = (const char *)sPendingBannerState[1];
        if (strlen(valueBanner) != 0) {
            drawValueBanner(valueBanner);
        }
        interludeBanner = (const char *)sPendingBannerState[0];
        if (strlen(interludeBanner) != 0) {
            drawInterludeBanner(interludeBanner);
        }
    }
}
#pragma pop
/* When debug mode is enabled, raise *currentValue toward 255 based on the time remaining
 * (scaled from the event's elapsed time) since the event started. */
void fadeValueTowardMax(s32 *currentValue) {
    f32 elapsedTime;
    f32 scaledTime;
    f32 roundedValue;
    s32 intValue;
    s32 clampedValue;
    s32 result;

    if ((u8)sDebugModeEnabled != 0) {
        elapsedTime = getEventElapsed();
        if (elapsedTime < sOneFloat) {
            clampedValue = *currentValue;
            scaledTime = lbl_805629C8 * (sOneFloat - elapsedTime);
            if (scaledTime < lbl_80562970) {
                roundedValue = scaledTime - lbl_80562974;
            } else {
                roundedValue = lbl_80562974 + scaledTime;
            }
            intValue = (s32)roundedValue;
            if (intValue > clampedValue) {
                clampedValue = intValue;
            }
            result = 0xFF;
            if (clampedValue < 0xFF) {
                result = clampedValue;
            }
            *currentValue = result;
        }
    }
}

/* Debug-menu callback (id 0x20): copy the current 12-word debug matrix into the
 * capture buffer, then open the debug text entry for editing. */
void captureMatrixAndOpenTextEntry(void) {
    struct MtxCopy {
        s32 data[12];
    };
    *(struct MtxCopy*)sCapturedMatrix = *(struct MtxCopy*)sCurrentDebugMatrix;
    set_text_entry(1);
}

extern f32 lbl_8055E830;
extern f32 lbl_805629D0;
extern f32 lbl_805629BC;
extern char lbl_80336EA8[];
extern double acosThunk(double);
extern void transformVecByMatrix(f32 *, f32 *, f32 *);
extern void transpose3x3Matrix(void *);
extern double fabs(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801C6E40(void) {
    extern double __fabs(double);
    typedef struct {
        f32 m[3][3];
    } Mtx33_t;
    typedef struct {
        Vec r[3];
        Vec pos;
    } Transform_t;
    typedef struct {
        f32 f00;
        u32 f04;
        s32 f08;
        Vec pos;
        Vec r[3];
        Vec linVel;
        Vec angVel;
        f32 f54;
        f32 f58;
        u8 f5C;
    } Obj_t;
    static char bss_238[0x130];
    static char bss_368[0x100];
    static Transform_t bss_468;
    static Transform_t bss_498;
    Obj_t *obj;
    struct {
        Mtx33_t rot;
        Vec vec;
    } delta;
    Mtx33_t swz;
    f32 quat[4];
    f32 trace;
    f32 root;
    s32 i, j, k;
    f32 angle;
    f32 sv;
    f32 scale;
    f32 inv;

    lbl_8055E830 = (f32)atof(bss_368);
    obj = (Obj_t *)appendTimelineEntry();
    obj->f08 = 1;
    obj->f54 = sSavedFov;
    obj->pos.x = bss_468.pos.x;
    obj->pos.y = bss_468.pos.y;
    obj->pos.z = bss_468.pos.z;
    obj->r[0] = bss_468.r[0];
    obj->r[1] = bss_468.r[1];
    obj->r[2] = bss_468.r[2];
    obj->f58 = obj->f00 + lbl_8055E830;
    obj->f5C = 1;
    if (lbl_8055E830 > 0.01f) {
        swz = *(Mtx33_t *)&bss_468;
        transpose3x3Matrix(&swz);
        mat33Mul((s32)&delta.rot, &bss_498, (s32)&swz);
        transformVecByMatrix((f32 *)&delta.vec, (f32 *)&bss_498.pos, (f32 *)&bss_468);
        {
            f32 (*m)[3] = delta.rot.m;
            trace = delta.rot.m[0][0] + delta.rot.m[1][1] + delta.rot.m[2][2];
            if (trace > 0.0f) {
                f32 invRoot;
                root = (f32)mslSqrt(1.0f + trace);
                quat[3] = 0.5f * root;
                invRoot = 0.5f / root;
                quat[0] = invRoot * (delta.rot.m[1][2] - delta.rot.m[2][1]);
                quat[1] = invRoot * (delta.rot.m[2][0] - delta.rot.m[0][2]);
                quat[2] = invRoot * (delta.rot.m[0][1] - delta.rot.m[1][0]);
            } else {
                s32 i, k, j;
                f32 *qp = quat;
                f32 invRoot;
                i = 0;
                if (*(volatile f32 *)&delta.rot.m[1][1] > *(volatile f32 *)&delta.rot.m[0][0]) i = 1;
                if (m[2][2] > m[i][i]) i = 2;
                j = (i + 1) % 3;
                k = (j + 1) % 3;
                root = (f32)mslSqrt(1.0f + (m[i][i] - (m[j][j] + m[k][k])));
                qp[i] = 0.5f * root;
                invRoot = 0.5f / root;
                quat[3] = invRoot * (m[j][k] - m[k][j]);
                qp[j] = invRoot * (m[i][j] + m[j][i]);
                qp[k] = invRoot * (m[i][k] + m[k][i]);
            }
        }
        angle = (f32)acosThunk(quat[3]);
        sv = (f32)((f64 (*)(f64))sin)(angle);
        if ((f32)__fabs((double)sv) > s_floatEpsilon[0]) {
            scale = (2.0f * angle) / sv;
            obj->angVel.x = quat[0] * scale;
            obj->angVel.y = quat[1] * scale;
            obj->angVel.z = quat[2] * scale;
        } else {
            obj->angVel.x = 0.0f;
            obj->angVel.y = 0.0f;
            obj->angVel.z = 0.0f;
        }
        inv = 1.0f / lbl_8055E830;
        obj->angVel.x = obj->angVel.x * inv;
        obj->angVel.y = obj->angVel.y * inv;
        obj->angVel.z = obj->angVel.z * inv;
        inv = 1.0f / lbl_8055E830;
        obj->linVel.x = delta.vec.x * inv;
        obj->linVel.y = delta.vec.y * inv;
        obj->linVel.z = delta.vec.z * inv;
    } else {
        obj->angVel.x = 0.0f;
        obj->angVel.y = 0.0f;
        obj->angVel.z = 0.0f;
        obj->linVel.x = 0.0f;
        obj->linVel.y = 0.0f;
        obj->linVel.z = 0.0f;
    }
    sprintf(bss_238, lbl_80336EA8, obj->f00);
    qsort((void *)sTimelineEntryTable, (size_t)sTimelineEntryCount, 0x30C, (int (*)(const void *, const void *))compareTimelineEntries);
    setDebugTextEntryActive(0);
}
#pragma pop
/* Transpose a row-major 3x3 matrix in place by swapping its off-diagonal pairs. */ void transpose3x3Matrix(void *matrix) {
    /* Transpose a row-major 3x3 matrix in place by swapping its off-diagonal pairs. */
    f32 *m = (f32 *)matrix;
    f32 tmp;

    tmp = m[1]; m[1] = m[3]; m[3] = tmp;
    tmp = m[2]; m[2] = m[6]; m[6] = tmp;
    tmp = m[5]; m[5] = m[7]; m[7] = tmp;
}
