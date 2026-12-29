#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/MTX/vec.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void releaseArtSet(void *);
extern s32 sRankFontTextureBlock;
extern s32 carMarkerArtSet;
extern void releaseFontBlock(s32);
extern long loadFontTexture(void *);
extern long ArtSetGet(void *);
extern long sRankFontFileName[];
extern long sCarMarkerArtSetName[];
void loadCarMarkerResources(void) {
    #define sRankFont          sRankFontTextureBlock
    #define gCarMarkerArtSet   carMarkerArtSet
    #define FONT_FILE_NAME     sRankFontFileName  /* "uifnt_o.gtx" */
    #define ART_SET_NAME       sCarMarkerArtSetName  /* "mapgems.art" */
    /* Load the UI font texture block and the car-marker art set used by the debug markers. */
    sRankFont = loadFontTexture(&FONT_FILE_NAME);
    gCarMarkerArtSet = ArtSetGet(&ART_SET_NAME);
    #undef ART_SET_NAME
    #undef FONT_FILE_NAME
    #undef gCarMarkerArtSet
    #undef sRankFont
}

void shutdownCarMarkerText(void) {
    #define sRankFont          sRankFontTextureBlock
    #define gCarMarkerArtSet   carMarkerArtSet
    #define GTexBlock_release  releaseFontBlock
    #define ArtSet_release     releaseArtSet
    /* Release the car-marker texture block and art set, then clear both globals. */
    GTexBlock_release(sRankFont);
    sRankFont = 0;
    ArtSet_release((void *)gCarMarkerArtSet);
    gCarMarkerArtSet = 0;
    #undef ArtSet_release
    #undef GTexBlock_release
    #undef gCarMarkerArtSet
    #undef sRankFont
}

/* Empty subsystem init hook, called from resetAllEffectSystems's start-up sequence
 * (between resetWeatherSystems and initCarEffectEntries); does nothing in this build. */
/* Empty effect-system init hook in resetAllEffectSystems (between resetWeatherSystems and initCarEffectEntries); does nothing in this build. */ void noopEffectSystemInitHook(void) {
}

void CarMarkers_Draw(void);
void CarMarkers_DrawIfAllowed(void) {
    #define dbgIsEnabled      isDebugModeEnabled
    #define dbgGetModeObj     getSceneState
    #define dbgDrawCarMarkers CarMarkers_Draw
    /* Draw the car markers only while debug mode is off and the game mode word
     * (the u32 at dbgGetModeObj()+4) is not 0x180304. */
    if ((dbgIsEnabled() == 0) &&
        ((u32)(*(u32 *)((u8 *)dbgGetModeObj() + 4) + 0xFFE80000) != 0x304U)) {
        dbgDrawCarMarkers();
    }
    #undef dbgIsEnabled
    #undef dbgGetModeObj
    #undef dbgDrawCarMarkers
}

extern void *getCarRecord(void);
extern void projectWorldToScreen(float *, float *);
extern int isScreenPosVisible(float *, float);
extern void drawArtPicture(void *, int, float, float, float, float, float);
extern float lbl_805648F0;
extern float lbl_805648F4;
extern float lbl_805648F8;
extern float lbl_805648FC;
extern float lbl_80564900;
extern float lbl_80564904;
extern float lbl_80564908;
extern float lbl_8056490C;
#pragma processor 750
#pragma scheduling invalid_target
/* Project the tracked object to screen space and draw a distance-faded, scaled marker. */
/* Project the tracked car to screen space and draw a distance-faded team marker. */ void DrawCarTeamMarker(void *carIndex, float distance, int pictureIndex)
{
  unsigned int worldPos[3];
  float screenPos[3];
  unsigned int posXBits;
  void *carObj;
  float temp;
  float *tempPtr;
  float fade;
  float scaleFactor;
  float markerSize;
  unsigned int color;
  carObj = *((void **) (((char *) getCarRecord()) + 8));
  posXBits = *((unsigned int *) (((char *) carObj) + 0x24));
  worldPos[1] = *((unsigned int *) (((char *) carObj) + 0x28));
  temp = *((float *) (&worldPos[1]));
  worldPos[0] = posXBits;
  temp = (*(tempPtr = &temp)) + lbl_805648F0;
  worldPos[2] = *((unsigned int *) (((char *) carObj) + 0x2C));
  *((float *) (&worldPos[1])) = *tempPtr;
  projectWorldToScreen((float *) worldPos, screenPos);
  temp = (distance - lbl_805648F4) / lbl_805648F8;
  fade = lbl_805648F4;
  fade = (fade < (*tempPtr)) ? (fade) : (temp);
  if (1)
  {
    fade = (fade > lbl_805648FC) ? (fade) : (lbl_805648FC);
    fade = lbl_805648F4 + (fade * lbl_805648F8);
    color = (((unsigned int) ((int) (lbl_80564900 * fade))) << 24) | 0x00FFFFFF;
    temp = (distance - lbl_805648F4) / lbl_805648F8;
    scaleFactor = lbl_805648F4;
    scaleFactor = (scaleFactor < temp) ? (scaleFactor) : (temp);
  }
  scaleFactor = (scaleFactor > lbl_805648FC) ? (scaleFactor) : (lbl_805648FC);
  markerSize = lbl_80564904 + (scaleFactor * lbl_80564908);
  if (isScreenPosVisible(screenPos, lbl_805648FC))
  {
    ((void (*)(void *, int, unsigned int, float, float, float, float, float)) drawArtPicture)((void *) carMarkerArtSet, pictureIndex, color, screenPos[0] - (lbl_8056490C * markerSize), screenPos[1] - (lbl_8056490C * markerSize), lbl_805648FC, markerSize, markerSize);
  }
}
extern void getCurrentPlayerIndex(void);
extern void *getPrimaryCameraTransform(void);
extern f32 lbl_80564910;
extern f32 lbl_80564914;
extern f32 lbl_80564918;
extern f32 lbl_8056491C;
extern f32 lbl_80564920;
extern char lbl_8055CC30[4];
extern s32 isReplayPlayback(void);
extern s32 getRealCarRecordCount(void);
extern s32 GetPlayerCarIndex(s32);
extern s32 isAlternateModeEnabled(void);
extern void *lookupRegistryEntry(s32);
extern s32 isTeamModeEnabled(void);
extern s32 getLinkedOtherTeamId(void);
extern s32 isLinkedTeamRegistered(void);
extern s32 formatOrdinalString(u32, void *);
void qsort(void *, u32, u32, s32 (*)(s32 *, s32 *));
void drawFontTextf(s32 a, f32 b, s32 c, f32 d, ...);

/* ---- what CarMarkers_Draw draws its markers from ----
   Its cars are the records of the CarMgrEntry table of
   src/auto/text_801EA4C4_.c (getCarRecord(index) is one record); updateCarRecordLiveState
   refreshes 0x0C-0x40 of a record from the live car object every frame. */
struct CarRecord {
    u8 field00[4];              /* 0x00 */
    s32 index;                  /* 0x04 this record's number */
    void *object;               /* 0x08 the live car object the marker follows */
    s32 field0C;                /* 0x0C */
    s32 rank;                   /* 0x10 place in the race, drawn as "2nd" */
    u8 field14[0x30 - 0x14];
    s32 field30;                /* 0x30 no marker for the car while this is set */
    u8 field34[0xAC - 0x34];
    s32 team;                   /* 0xAC the team entry this car belongs to */
};

/* The live car object behind CarRecord.object: projectWorldToScreen projects the
   position at 0x24 and bit 0x40 of the flags at 0x6E hides its marker. */
struct CarObject {
    u8 field00[0x24];
    u32 xBits;                  /* 0x24 world position, as float bits */
    u32 yBits;                  /* 0x28 */
    u32 zBits;                  /* 0x2C */
    u8 field30[0x6E - 0x30];
    u16 flags;                  /* 0x6E */
};

/* One entry of the global list lookupRegistryEntry searches by key (gTeamRegistryBlock):
   isTeamModeEnabled asks about its 0xF0, getLinkedOtherTeamId answers its 0xF8 when that is
   set, and isLinkedTeamRegistered looks its 0xE8 up in the same list. */
struct TeamEntry {
    u8 field00[0xE8];
    s32 team;                   /* 0xE8 */
    s32 mode;                   /* 0xF0 */
    s32 otherTeam;              /* 0xF8 */
};

/* The loaded rank-font handle, the "%s" format and the marker float constants. */
#define sRankFont         sRankFontTextureBlock   /* loaded from "uifnt_o.gtx" */
#define STR_PERCENT_S     lbl_8055CC30   /* "%s" */
#define MARKER_ONE        lbl_805648F4   /* 1.0f: clamp low end, and the "1 -" of every fade */
#define MARKER_SLOPE      lbl_805648F8   /* -1.0f: fades fall as the distance grows */
#define MARKER_MARGIN     lbl_805648FC   /* 0.0f: clamp high end, and the on-screen margin */
#define MARKER_ALPHA_255  lbl_80564900   /* 255.0f: what the alpha is scaled to */
#define MARKER_LIFT       lbl_80564910   /* 2.0f: how far above the car the marker sits */
#define MARKER_NEAR_SQ    lbl_80564914   /* 100.0f: squared distance a label starts to fade */
#define MARKER_FAR_SQ     lbl_80564918   /* 7056.0f = 84*84: squared distance it is gone */
#define MARKER_TEXT_SCALE lbl_8056491C   /* 0.42f: the label's scale */
#define MARKER_TEAM_RANGE lbl_80564920   /* 3.0f: team icons fade over 3x MARKER_FAR_SQ */
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* qsort comparator for CarMarkers_Draw: orders two car indices by squared
   distance from the camera to the marker position (car world position at
   +0x24 of the live car object, lifted by MARKER_LIFT), farthest first --
   returns -1 when the first car is farther. */
s32 CarMarkers_CompareByDistance(s32 *indexA, s32 *indexB) {
    unsigned int pos[3];
    unsigned int xBits;
    f32 dist;
    s32 cameraTransform;
    struct CarObject *carObject;
    f32 lift;
    getCurrentPlayerIndex();
    cameraTransform = (s32)getPrimaryCameraTransform();
    carObject = ((struct CarRecord *)((void *(*)(int))getCarRecord)(*indexA))->object;
    xBits = carObject->xBits;
    pos[1] = carObject->yBits;
    lift = *(float *)&pos[1];
    lift = lift + MARKER_LIFT;
    pos[0] = xBits;
    pos[2] = carObject->zBits;
    *(float *)&pos[1] = lift;
    dist = PSVECSquareDistance((Vec *)pos, (Vec *)(cameraTransform + 0x24));
    carObject = ((struct CarRecord *)((void *(*)(int))getCarRecord)(*indexB))->object;
    ((float *)pos)[0] = *(float *)&carObject->xBits;
    ((float *)pos)[1] = *(float *)&carObject->yBits;
    ((float *)pos)[2] = *(float *)&carObject->zBits;
    ((float *)pos)[1] = ((float *)pos)[1] + MARKER_LIFT;
    if (dist > PSVECSquareDistance((Vec *)pos, (Vec *)(cameraTransform + 0x24))) {
        return -1;
    }
    return 1;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Markers over the other cars.  CarMarkers_DrawIfAllowed calls this every frame: it sorts
   the car records farthest-first (CarMarkers_CompareByDistance), and for every car but the
   local player's own, one whose live object is not flagged and whose record is
   free, projects its position MARKER_LIFT above the ground and draws its place
   in the race ("2nd", formatOrdinalString) there in white whose alpha falls from full
   at MARKER_NEAR_SQ to nothing at MARKER_FAR_SQ of squared distance from the
   camera.  In team play a car of the local player's own team also gets the
   team icon of DrawCarTeamMarker, style 3 when the team is the entry's 0xF8 and
   style 2 when it is the 0xE8 one. */
/* Draw distance-faded race-position markers over rival cars, plus a team icon in team play. */ void CarMarkers_Draw(void) {
    u32 worldPos[3];
    char rankText[8];
    f32 screen[3];
    s32 order[8];
    s32 *cursor;
    s32 value;                    /* loop counter, then the label's colour */
    struct CarRecord *car;
    s32 carIndex;
    s32 i;
    u32 xBits;
    struct CarObject *carObject;
    f32 norm;
    f32 alpha;
    f32 alphaByte;
    f32 sqDist;
    register f32 lift;            /* f31: MARKER_LIFT */
    register f32 nearSq;          /* f30: MARKER_NEAR_SQ */
    register f32 farSq;           /* f29: MARKER_FAR_SQ */
    register f32 teamRange;       /* f28: MARKER_TEAM_RANGE */
    register f32 alpha255;        /* f27: MARKER_ALPHA_255 */
    register f32 slope;           /* f26: MARKER_SLOPE */
    register f32 zero;            /* f25: MARKER_MARGIN */
    register f32 one;             /* f24: MARKER_ONE */
    f32 teamFade;

    if (isReplayPlayback() != 0) {
        return;
    }

    for (value = 0, cursor = order; value < getRealCarRecordCount(); cursor++, value++) {
        *cursor = value;
    }

    qsort(order, getRealCarRecordCount(), 4, CarMarkers_CompareByDistance);

    one = MARKER_ONE;
    cursor = order;
    zero = MARKER_MARGIN;
    lift = MARKER_LIFT;
    nearSq = MARKER_NEAR_SQ;
    farSq = MARKER_FAR_SQ;
    slope = MARKER_SLOPE;
    alpha255 = MARKER_ALPHA_255;
    teamRange = MARKER_TEAM_RANGE;

    for (i = 0; i < getRealCarRecordCount(); cursor++, i++) {
        carIndex = *cursor;
        if (carIndex == GetPlayerCarIndex(-1)) {
            continue;
        }

        car = ((void *(*)(int))getCarRecord)(carIndex);
        carObject = car->object;
        if (carObject->flags & 0x40) {
            continue;
        }
        if (car->field30 != 0) {
            continue;
        }

        xBits = carObject->xBits;
        worldPos[1] = carObject->yBits;
        norm = *(float *)&worldPos[1];
        worldPos[0] = xBits;
        norm = norm + lift;
        worldPos[2] = carObject->zBits;
        *(float *)&worldPos[1] = norm;
        projectWorldToScreen((float *)worldPos, screen);

        getCurrentPlayerIndex();
        sqDist = PSVECSquareDistance((Vec *)worldPos, (Vec *)((u8 *)getPrimaryCameraTransform() + 0x24));

        if (isScreenPosVisible(screen, MARKER_MARGIN) != 0) {
            norm = (sqDist - nearSq) / (farSq - nearSq);
            alpha = one;
            alpha = (alpha < norm) ? alpha : norm;
            alpha = (alpha > zero) ? alpha : zero;
            alpha = one + alpha * slope;
            alphaByte = alpha255 * alpha;
            value = ((unsigned int)(int)alphaByte << 24) | 0x00FFFFFF;

            drawFontTextf(sRankFont, screen[0], value, screen[1], MARKER_MARGIN, MARKER_TEXT_SCALE, 0x44, MARKER_ONE, STR_PERCENT_S, formatOrdinalString(car->rank, rankText));
        }

        if (isAlternateModeEnabled() != 0) {
            s32 team;
            s32 myTeam;
            norm = (sqDist - farSq) / (teamRange * farSq - farSq);
            alpha = one;
            alpha = (alpha < norm) ? alpha : norm;
            alpha = (alpha > zero) ? alpha : zero;
            team = car->team;
            teamFade = one + alpha * slope;
            myTeam = ((struct CarRecord *)((void *(*)(int))getCarRecord)(GetPlayerCarIndex(-1)))->team;

            lookupRegistryEntry(myTeam);
            if (isTeamModeEnabled() != 0) {
                lookupRegistryEntry(myTeam);
                if (team == getLinkedOtherTeamId()) {
                    DrawCarTeamMarker((void *)carIndex, teamFade, 3);
                }
            } else {
                lookupRegistryEntry(myTeam);
                if (isLinkedTeamRegistered() != 0) {
                    if (team == ((struct TeamEntry *)lookupRegistryEntry(myTeam))->team) {
                        DrawCarTeamMarker((void *)carIndex, teamFade, 2);
                    }
                }
            }
        }
    }
}
#pragma pop
