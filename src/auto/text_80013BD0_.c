#include "types.h"
typedef struct { f32 x, y, z; } Vec3_80015A20;
extern s32 isLapDisplayReversed(void);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float fabsf(float);
extern void *sRaceState;
extern f32 lbl_80560368, lbl_805603B4, lbl_80560360, lbl_8056039C, lbl_805603A0, lbl_805603A4, lbl_805603A8, lbl_805603AC, lbl_80562068;
extern f32 fmodThunk(void *, f32, f64);
extern void getLayoutRegionBaseX(s32);
extern void addTextToHudList2(void *, s32);
extern f64 lbl_80560400;
extern f32 lbl_805603BC;
extern u8 hybridWarnIssued;
extern u8 lbl_802FCE04[], lbl_802FCE88[];
extern u8 lbl_802FCD44[], lbl_802FCD78[];
extern u8 lbl_80558BA0;
extern void drawLapInfoHudRow(void *, void *, s32, char *, char *, f32, f32, f32);
extern void drawEntryText(void);
extern u8 lbl_80558BBC[6];
extern u8 lbl_802FCDB4[];
extern void mat33SetRotationX(void *, f32);
extern void mat33Mul(void *, void *, void *);
extern f64 cos(void);
extern f64 sin(f32);
extern void *lbl_803577E0[];
extern u8 lbl_802FCBEC[], lbl_802FCBF8[], lbl_802FCBC8[];
extern s32 isWidescreenMode(void);
/* The race HUD ("RaceOverlay"): one object per screen, registered by
 * initLapInfoHud and cleared by destroyRaceOverlay. Its +0x50 is the "raceovr.val"
 * layout (createSaveObject) whose elements the lap readout looks up by name. */
#define sRaceOverlays lbl_803577E0       /* RaceOverlay *, indexed by screen */
#define MSG_LAP_BODY_0 lbl_802FCBEC      /* "lap_body_0" */
#define MSG_LAP_BODY_1_WS lbl_802FCBF8   /* "lap_body_1_ws", the widescreen lap number */
#define MSG_LAP_DENOMINATOR lbl_802FCBC8 /* "lap_denominator", the 4:3 lap number */
extern void updateLapInfoHud(void *, s32, s32, s32);
typedef struct { void *vtable; s32 field4; } VtblObj;
extern f32 lbl_80560360, lbl_80560368, lbl_8056036C, lbl_80560370, lbl_80560374, lbl_80560398;
extern f32 readFrameTime(void);
extern f32 readFrameTime(void);
extern f32 lbl_80560360, gFadeDuration, lbl_80560398;
extern u8 lbl_802FCB98[];
extern u8 lbl_802FCE18[];
extern void writeTextNumber(void *, s32, s32);
extern void setUiText(void *, void *, ...);
extern char lbl_80558BA4, lbl_80558BA8, lbl_80558BAC, lbl_80558BB4;
extern f32 lbl_805603B8;
extern void DrawList_ResetAndBeginMode2(s32);
extern void beginMeshPass(s32);
extern void addMeshVertex(s32, s32, f32, f32, f32, f32, f32);
extern void endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern f32 lbl_805603E8, lbl_805603EC, lbl_805603F0, lbl_805603F4;
typedef struct { s32 a; f32 x; f32 y; s32 d; f32 e; f32 f; s32 g; } Rec7;
typedef struct { s32 a; f32 x; f32 y; s32 d; f32 e; s32 f; s32 g; s32 h; } Rec8;
extern f64 lbl_80560390;
#define VCALL(slot, ofs) ((void *(*)(void *, void *))(*(void ***)obj)[slot])(obj, lbl_802FCB98 + (ofs))
#define VC(slot, ofs) ((void *(*)(void *, void *))(*(void ***)obj)[slot])(obj, base + (ofs))
#define CP8(R, q) do { (R).a = (q)->a; *(s32 *)&(R).x = *(s32 *)&(q)->x; *(s32 *)&(R).y = *(s32 *)&(q)->y; (R).d = (q)->d; (R).e = (q)->e; (R).f = (q)->f; (R).g = (q)->g; (R).h = (q)->h; } while (0)
extern f32 getRegionAnchorX(s32);
extern f32 lbl_80560378, lbl_8056037C, lbl_80560380, lbl_80560384, lbl_80560388;
extern void Abend_Panic(void *, ...);
extern void hudSetEntryText(void *, void *, ...);
extern void formatTenthsTime(void *, s32, f32);
typedef struct { char pad0[4]; int f4; char pad8[4]; void *fC; char pad10[0x20]; void *f30; } State148;
f32 smoothStep(f32);
void updateLapInfoHudDisplay(void *);
s32 drawRaceWarnings(void *);
void drawRaceStandings(void);
void drawCountsHud(void *);
s32 showHybridRetryHint(void);
void drawHudArtSetGroup(void *);
void gameToScreenPosition(f32 *, f32 *, s32, f32, f32);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma pool_strings off
/* Update the lap counter display elements on a race overlay. */
/* Update the lap counter display elements (title, slash, numerator, optional denominator) on a race overlay. */ extern "C" void updateLapInfoHud(void *raceOverlay, s32 currentLap, s32 totalLaps, s32 showDenominator) {
    class Obj {
    public:
        virtual void v0();
        virtual void v1(void *);
    };
    char currentLapText[20];
    char totalLapText[20];
    ((Obj *)raceOverlay)->v1("lap_title");
    drawEntryText();
    ((Obj *)raceOverlay)->v1("lap_fwd_slash");
    drawEntryText();
    writeTextNumber(currentLapText, 20, currentLap);
    setUiText(raceOverlay, "lap_numerator\0\0\0\0", currentLapText);
    if (showDenominator) {
        writeTextNumber(totalLapText, 20, totalLaps);
        setUiText(raceOverlay, "lap_denominator", totalLapText);
    }
}
#pragma pop
/* Increase *value toward 1.0 over time (by delta/0.35 per frame while delta > 0), clamping at 1.0. */
/* Fade a HUD value in: while frame delta > 0, add delta/0.35 and clamp at 1.0 (lbl_80560368). */ void fadeInLapInfoHudValue(f32 *value) {
    f32 step;
    if (readFrameTime() > lbl_80560360) {
        step = readFrameTime() / gFadeDuration;
        step = *value + step;
        step = step < lbl_80560368 ? step : lbl_80560368;
        *value = step;
    }
}

/* Decay a value toward 0 by delta-time (readFrameTime / 0.35), clamping at 0 when dt > 0. */
/* Decay a fade value toward 0 by delta time (dt/0.35 per frame) while dt > 0, clamping at 0. */ void fadeOutValue(f32 *value) {
    f32 step;
    if (readFrameTime() > lbl_80560360) {
        step = readFrameTime() / gFadeDuration;
        step = *value - step;
        step = step > lbl_80560360 ? step : lbl_80560360;
        *value = step;
    }
}

/* Odd smoothstep: clamps x to [-1,1] and returns sign(x) * (3x^2 - 2x^3), the
 * S-curve that eases a signed blend factor between -1 and 1; 0 and 1 pass through.
 * (The curve is built as x*(-2x^2) +/- 3x^2 so both halves share one shape.) */
f32 smoothStep(f32 x) {
#define SM_MINUS_ONE lbl_8056036C /* -1.0f: lower clamp */
#define SM_ONE       lbl_80560368 /*  1.0f: upper clamp */
#define SM_ZERO      lbl_80560360 /*  0.0f: which half of the curve */
#define SM_THREE     lbl_80560374 /*  3.0f */
#define SM_MINUS_TWO lbl_80560370 /* -2.0f */
    f32 sq, cu;      /* 3x^2 and -2x^2, built up below */
    f32 clamped;
    if (SM_ZERO == x || SM_ONE == x)
        return x;
    clamped = SM_MINUS_ONE;
    if (x < clamped)
        clamped = SM_MINUS_ONE;
    else if (x > SM_ONE) {
        clamped = SM_ONE;
    } else if (x > SM_ZERO) {
        sq = SM_THREE;
        cu = SM_MINUS_TWO;
        cu *= x;
        sq *= x;
        cu *= x;
        sq *= x;
        x *= cu;
        clamped = x + sq;
    } else {
        sq = SM_THREE;
        cu = SM_MINUS_TWO;
        cu *= x;
        sq *= x;
        cu *= x;
        sq *= x;
        x *= cu;
        clamped = x - sq;
    }
    return clamped;
}

#pragma scheduling invalid_target
#pragma push
#pragma cplusplus on
extern "C" void *findLapBody0Element(s32 screen) {
    /* Look up the "lap_body_0" element of screen's race HUD layout (+0x50 of its
       RaceOverlay); callers read the returned 0x20-byte element entry. */
    class Layout {
    public:
        virtual void v0();
        virtual void *findElement(void *name); /* 0xC: stricmp over the element list */
    };
    return ((Layout *)*(void **)((u8 *)sRaceOverlays[screen] + 0x50))->findElement(MSG_LAP_BODY_0);
}
#pragma pop
#pragma push
#pragma cplusplus on
/* Look up the lap-number element of screen `screen`'s race HUD layout: the
   widescreen body element when the display is in widescreen mode, the plain lap
   denominator in 4:3. Returns the layout's 0x20-byte element entry, or 0. */
/* Look up the lap-number element of a screen's race HUD layout: "lap_body_1_ws" in widescreen mode, "lap_denominator" in 4:3. */ extern "C" void *findLapNumberElement(s32 screen) {
    class RaceOvrLayout {
    public:
        virtual void method0x8();              /* 0x8 */
        virtual void *findElement(void *name); /* 0xC findLayoutElement: stricmp over the element list */
    };
    if (isWidescreenMode() != 0) {
        return ((RaceOvrLayout *)*(void **)((u8 *)sRaceOverlays[screen] + 0x50))->findElement(MSG_LAP_BODY_1_WS);
    } else {
        return ((RaceOvrLayout *)*(void **)((u8 *)sRaceOverlays[screen] + 0x50))->findElement(MSG_LAP_DENOMINATOR);
    }
}
#pragma pop
/* Set the lap readout on one screen's race overlay: clamp the lap number to at least 1 and update the lap title/numerator without the total-laps denominator. */ void setLapReadout(s32 screenIndex, s32 currentLap, s32 totalLaps) {
    /* Set up the lap readout on a screen's RaceOverlay: get its "raceovr.val" layout, clamp the count to at least 1, then configure the label text. */
    void *overlay = *(void **)((u8 *)sRaceOverlays[screenIndex] + 0x50);
    s32 clampedLap = 1;
    if (currentLap >= 1) {
        clampedLap = currentLap;
    }
    updateLapInfoHud(overlay, clampedLap, totalLaps, 0);
}

#pragma cplusplus on
class Layout_80013EDC {
public:
  virtual void *m08(void *);
  virtual void *m0C(void *);
  virtual void *m10(void *);
  virtual void *m14(void *);
};
#pragma cplusplus reset

typedef struct { f32 x, y; } Pos2_80013EDC;
typedef struct { s32 a; Pos2_80013EDC pos; s32 d; f32 e; f32 f; s32 g; } Rec7_80013EDC;
typedef struct { s32 a; Pos2_80013EDC pos; s32 d; f32 e; s32 f; s32 g; s32 h; } Rec8_80013EDC;
#define CP8_80013EDC(R, q) do { (R).a = (q)->a; (R).pos = (q)->pos; (R).d = (q)->d; (R).e = (q)->e; (R).f = (q)->f; (R).g = (q)->g; (R).h = (q)->h; } while (0)

#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Draw the lap-info HUD row on a race overlay: ease the block's centre toward
 * the session's region anchor, then fill the optional lap-count row and the
 * first/second label+time rows. */
void drawLapInfoHudRow(void *hud, void *title, s32 displayMode, char *firstLabel, char *secondLabel, f32 fade, f32 value1, f32 value2)
{
  Rec7_80013EDC row;
  Rec8_80013EDC entry1;
  Rec8_80013EDC entry2;
  Rec8_80013EDC entry3;
  Rec8_80013EDC entry4;
  Rec8_80013EDC entry5;
  Rec8_80013EDC entry6;
  Rec8_80013EDC entry7;
  char numText[20];
  char firstTimeText[20];
  char secondTimeText[20];
  f32 fadeT;
  u8 *base = lbl_802FCB98;
  s32 rowIndex = 0;
  struct Layout_80013EDC *layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
  Rec7_80013EDC *rowRec = (Rec7_80013EDC *) layout->m14(base + 0x70);
  if (rowRec)
  {
    row.a = rowRec->a;
    row.pos = rowRec->pos;
    row.d = rowRec->d;
    row.e = rowRec->e;
    row.f = rowRec->f;
    row.g = rowRec->g;
  }
  else
  {
    Abend_Panic(base + 0x80);
    row.pos.x = lbl_80560378;
    row.pos.y = lbl_8056037C;
    row.e = lbl_80560380;
    row.f = lbl_80560384;
    row.d = 1;
    row.g = -1;
  }
  fadeT = smoothStep(fade);
  row.pos.x += fadeT * (((lbl_80560388 + (row.pos.x + row.e)) + getRegionAnchorX(*((s32 *) (((u8 *) sRaceState) + 0x1C)))) - row.pos.x);
  rowIndex = 0;
  if ((*((u8 *) (((u8 *) sRaceState) + 1))) != 0)
  {
    if (displayMode != 0)
    {
      Rec8_80013EDC *entry;
      layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
      entry = (Rec8_80013EDC *) layout->m0C(base + 0xC0);
      if (entry)
      {
        CP8_80013EDC(entry1, entry);
        entry1.pos.x = row.pos.x;
        entry1.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
        ((void (*)(void *)) drawEntryText)(&entry1);
      }
      layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
      entry = (Rec8_80013EDC *) layout->m0C(base + 0xD4);
      if (entry)
      {
        CP8_80013EDC(entry2, entry);
        entry2.pos.x = row.pos.x + row.e;
        entry2.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
        writeTextNumber(numText, 20, ((*((s32 *) (((u8 *) (*((void **) (((u8 *) sRaceState) + 0xC)))) + 8))) - (*((s32 *) (((u8 *) (*((void **) (((u8 *) sRaceState) + 0x30)))) + 0x10)))) + 1);
        hudSetEntryText(&entry2, numText);
      }
    }
    else
    {
      Rec8_80013EDC *entry;
      layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
      entry = (Rec8_80013EDC *) layout->m0C(base + 0xE0);
      if (entry)
      {
        CP8_80013EDC(entry3, entry);
        entry3.pos.x = row.pos.x;
        entry3.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
        ((void (*)(void *)) drawEntryText)(&entry3);
      }
    }
    rowIndex = 1;
  }
  if ((firstLabel != 0) && ((*firstLabel) != 0))
  {
    Rec8_80013EDC *entry;
    layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
    entry = (Rec8_80013EDC *) layout->m0C(base + 0xF4);
    if (entry)
    {
      CP8_80013EDC(entry4, entry);
      entry4.pos.x = row.pos.x;
      entry4.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
      ((void (*)(void *)) drawEntryText)(&entry4);
    }
    layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
    entry = (Rec8_80013EDC *) layout->m0C(base + 0x104);
    if (entry)
    {
      CP8_80013EDC(entry5, entry);
      entry5.pos.x = row.pos.x + row.e;
      entry5.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
      formatTenthsTime(firstTimeText, 20, value1);
      hudSetEntryText(&entry5, firstTimeText);
    }
    rowIndex++;
  }
  if ((secondLabel != 0) && ((*secondLabel) != 0))
  {
    Rec8_80013EDC *entry;
    layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
    entry = (Rec8_80013EDC *) layout->m0C(base + 0x110);
    if (entry)
    {
      CP8_80013EDC(entry6, entry);
      entry6.pos.x = row.pos.x;
      entry6.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
      ((void (*)(void *)) drawEntryText)(&entry6);
    }
    layout = *((struct Layout_80013EDC **) (((u8 *) hud) + 0x50));
    entry = (Rec8_80013EDC *) layout->m0C(base + 0x124);
    if (entry)
    {
      CP8_80013EDC(entry7, entry);
      entry7.pos.x = row.pos.x + row.e;
      entry7.pos.y = row.pos.y + (row.f * ((f32) rowIndex));
      formatTenthsTime(secondTimeText, 20, value2);
      hudSetEntryText(&entry7, secondTimeText);
    }
  }
}
#pragma pop
extern u8 lbl_80558B80;
extern void *ArtSetGet(void *);
extern void *RegisterTextureByName(void *, s32);
extern void LoadBoolOptionValue(s32, void *, void *);
extern void *TruckDraw_createRecord(s32);
extern s32 getRecordEntryCount(void);
extern void *createSaveObject(void *);
#pragma push
#pragma cplusplus on
/* Constructor/initializer for a game object: sets vtable and slot, clears flags,
 * resolves several resource handles from a base string table, stores the object
 * index/state, registers it, picks a mode-specific handle, then runs vfunc v5. */
/* Initialize one lap-info HUD object: install its vtable, register it in the per-screen HUD table lbl_803577E0, load its art sets and texture from the lap_title name table, bind its sound slot, attach the per-index record handle and create the mode-appropriate save object, then run the widget's init vfunc. */ extern "C" void *initLapInfoHud(void *hud, s32 index) {
    class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); };
    u8 *self = (u8 *)hud;
    u8 *nameTable = lbl_802FCB98;
    *(void **)self = lbl_802FCE18;
    lbl_803577E0[index] = hud;
    self[8] = 0;
    *(void **)(self + 0x34) = ArtSetGet(nameTable + 0x130);
    *(void **)(self + 0x38) = ArtSetGet(nameTable + 0x140);
    *(void **)(self + 0x3C) = ArtSetGet(nameTable + 0x14C);
    *(void **)(self + 0x40) = ArtSetGet(nameTable + 0x158);
    *(void **)(self + 0x44) = RegisterTextureByName(nameTable + 0x168, 0);
    *(s32 *)(self + 4) = index;
    self[0x4C] = 0;
    LoadBoolOptionValue(5, &lbl_80558B80, self + 0x4C);
    *(void **)(self + 0x48) = TruckDraw_createRecord(index);
    if (getRecordEntryCount() == 1)
        *(void **)(self + 0x50) = createSaveObject(nameTable + 0x178);
    else
        *(void **)(self + 0x50) = createSaveObject(nameTable + 0x184);
    ((Obj *)self)->v5();
    return hud;
}
#pragma pop

#pragma scheduling on
/* Reset an object's state fields to defaults: a count of 6, an inactive
 * distance of -1000.0, two zero flags and two unit scale factors.
 * Volatile stores preserve the required initialization order. */
/* Reset an object's state fields: 6 entries, an inactive offset of -1000.0, a cleared flag, a cleared index and unit scale factors. The volatile stores keep the original initialization order. */ void resetObjectDefaults(void *object) {
    f32 unitScale = lbl_80560368;
    s32 zero = 0;
    f32 inactiveOffset = lbl_80560398;
    s32 entryCount = 6;
    volatile u8 *fields = (volatile u8 *)object;
    *(s32 volatile *)(fields + 0x14) = entryCount;
    *(f32 volatile *)(fields + 0x1C) = inactiveOffset;
    *(u8 volatile *)(fields + 0x20) = zero;
    *(f32 volatile *)(fields + 0x2C) = unitScale;
    *(f32 volatile *)(fields + 0x28) = unitScale;
    *(s32 volatile *)(fields + 0x24) = zero;
}
#pragma scheduling reset
extern u8 lbl_802FCE18[];
extern void TruckDraw_destroyRecord(void *);
extern void releaseTextureRef(s32);
extern void releaseArtSet(void *);
extern void fn_80128668(void *);
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void *destroyRaceOverlay(void *hud, s32 deleting) {
    /* Destructor for one screen's race HUD (RaceOverlay, see initLapInfoHud): restores the
     * vtable, removes itself from sRaceOverlays, disposes of its "raceovr.val" save object,
     * frees its TruckDraw record and its art-set/texture handles (texture id left at -2),
     * and frees the object itself from the ring heap when deleting is set. */
    class SaveObject {
    public:
        virtual void dispose(int);
    };
    void *layout;
    if (hud != 0) {
        *(void **)hud = lbl_802FCE18;
        sRaceOverlays[*(s32 *)((u8 *)hud + 4)] = 0;
        layout = *(void **)((u8 *)hud + 0x50);
        if (layout != 0) {
            ((SaveObject *)layout)->dispose(1);
        }
        TruckDraw_destroyRecord(*(void **)((u8 *)hud + 0x48));
        *(void **)((u8 *)hud + 0x48) = 0;
        releaseTextureRef(*(s32 *)((u8 *)hud + 0x44));
        *(s32 *)((u8 *)hud + 0x44) = -2;
        releaseArtSet(*(void **)((u8 *)hud + 0x40));
        *(void **)((u8 *)hud + 0x40) = 0;
        releaseArtSet(*(void **)((u8 *)hud + 0x3C));
        *(void **)((u8 *)hud + 0x3C) = 0;
        releaseArtSet(*(void **)((u8 *)hud + 0x34));
        *(void **)((u8 *)hud + 0x34) = 0;
        releaseArtSet(*(void **)((u8 *)hud + 0x38));
        *(void **)((u8 *)hud + 0x38) = 0;
        if (deleting > 0) fn_80128668(hud);
    }
    return hud;
}
#pragma pop

extern int __cntlzw(unsigned int);
/* Queue the one-shot camera-mode 0x17 override for all players: when the session timer is within 2.75 of the state timestamp, or when the smoothed state value is in range and input flag 0x20 is clear. */ void queueCameraMode23(void *context) {
    void *session;
    void *gameState;
    void *input;
    f32 stateValue;
    s32 inRange;
    s32 inputFlagClear;

    /* Triggers transition 0x17 when flag set and timeout elapsed, or when state value is in range and button 0x20 pressed. */
    if (*(u8 *)((u8 *)context + 8)) {
        session = sRaceState;
        gameState = *(void **)((u8 *)session + 0xC);
        if (*(f32 *)((u8 *)session + 0x10) - *(f32 *)((u8 *)gameState + 0xC) <
            lbl_80562068 - lbl_8056039C)
            queuePlayerGameOverride(0x17, -1);
    } else {
        session = sRaceState;
        gameState = *(void **)((u8 *)session + 0xC);
        stateValue = *(f32 *)((u8 *)gameState + 0x10);
        inRange = 0;
        if (stateValue > lbl_8056039C) {
            if (stateValue < lbl_805603A0)
                goto set_result;
        }
        if (stateValue > lbl_805603A4) {
        set_result:
            inRange = 1;
        }
        input = *(void **)((u8 *)session + 0x2C);
        inputFlagClear = (u32)__cntlzw(*(u32 *)((u8 *)input + 0x2C0) & 0x20) >> 5;
        inRange = inRange && inputFlagClear;
        if (inRange != 0)
            queuePlayerGameOverride(0x17, -1);
    }
}

/* Seed the speed gauge overlay's displayed speed (+0x10) from the truck's real
 * speed (raceState +0x2C -> +0x4C), as used by updateSpeedAndBoostGauges. */
void initSpeedGaugeDisplay(void *overlay) {
    void *truck = *(void **)((u8 *)sRaceState + 0x2C);
    *(f32 *)((u8 *)overlay + 0x10) = *(f32 *)((u8 *)truck + 0x4C);
}

#pragma dont_inline on
extern float __fabsf(float);
extern double __fabs(double);
#pragma scheduling invalid_target
/* Copy the truck's boost value (+0x34) into the overlay's gauge at +0xC, then ease the overlay's displayed speed (+0x10) toward the truck's real speed (+0x4C) by a step clamped to [0.05, 1.0]. */ void updateSpeedAndBoostGauges(void *overlay) {
    void *truck;
    f32 factor;
    f32 amount;

    *(f32 *)((u8 *)overlay + 0xC) = *(f32 *)((u8 *)(*(void **)((u8 *)sRaceState + 0x2C)) + 0x34);
    truck = *(void **)((u8 *)sRaceState + 0x2C);
    amount = (4.0f / 9.0f) * ((f32)__fabs((f64)(*(f32 *)((u8 *)overlay + 0x10) - *(f32 *)((u8 *)truck + 0x4C))) / 10.0f);
    factor = 1.0f;
    factor = (factor < amount) ? factor : amount;
    factor = (factor > 0.05f) ? factor : 0.05f;
    *(f32 *)((u8 *)overlay + 0x10) =
        *(f32 *)((u8 *)overlay + 0x10) +
        factor * (*(f32 *)((u8 *)truck + 0x4C) -
                  *(f32 *)((u8 *)overlay + 0x10));
}

extern char *strcpy(char *, const char *);
extern u8 lbl_80558B88, lbl_80558B90, lbl_80558B98;
extern f32 lbl_805603B0;
#pragma processor 750
#pragma scheduling invalid_target
/* Builds the lap-info HUD line (title, labels, best/last/timed lap values) and redraws it on the given overlay. */ void buildLapInfoHudLine(void *hudOverlay) {
    /* Build the lap-info line of the race HUD (the HUD_LAPINFO block): which
     * title to show, the two labels beside it and the two times to fill in.
     *
     * Outside qualifying the title names the lap readout and, once a best lap
     * exists, the first slot becomes "Best:" with that time.  A last lap is
     * shown whenever there is one -- in qualifying only once the race has more
     * than one lap to run.  The kind-3 block (info->kind) instead reads
     * "LAP  INFO" / "QUALIFY  TIME:" while qualifying, and a finished readout
     * ("LAST  LAP", shown without its values) replaces the title once every
     * racer is through.  drawLapInfoHudRow() then redraws the line on this overlay. */
    struct LapInfo {
        u8 pad0[0x10];
        s32 lap;      /* 0x10: lap the readout was last built for */
        f32 current;  /* 0x14: time of the lap still running */
        f32 best;     /* 0x18: best lap so far */
        f32 last;     /* 0x1C: the lap just completed */
        u8 pad20[4];
        s32 kind;     /* 0x24: 3 in the "LAP  INFO" sessions */
    };
    struct LapRules {
        s32 lapsDone; /* 0x00 */
        s32 unk4;
        s32 lapCount; /* 0x08: laps to run */
    };
    struct HudState {
        s32 unk0;
        s32 mode;         /* 1 while qualifying */
        s32 unk8;
        struct LapRules *rules; /* 0x0C */
        u8 pad10[0x20];
        struct LapInfo *info;   /* 0x30 */
    };
#define kTitleNormal   ((char *)base + 0x194) /* title outside qualifying, kind != 3 */
#define kTitleKind3    ((char *)base + 0x1A0) /* title outside qualifying, kind == 3 */
#define kTitleLapInfo  ((char *)base + 0x1AC) /* "LAP  INFO" */
#define kQualifyTime   ((char *)base + 0x1B8) /* "QUALIFY  TIME:" */
#define kLastLap       ((char *)base + 0x1C8) /* "LAST  LAP" */
#define kTimedLap      ((char *)base + 0x1D4) /* "TIMED  LAP:" */
#define kBestLabel     ((char *)&lbl_80558B88) /* "Best:" */
#define kLastLabel     ((char *)&lbl_80558B90) /* "LAST:" */
#define kQualifyLabel  ((char *)&lbl_80558B98) /* "QUALIFY" */

    char name[0x40];
    char first[0x40];
    char second[0x40];
    f32 value1;
    f32 value2;
    u8 *base;
    s32 displayMode;
    u8 *overlay = (u8 *)hudOverlay;
    value1 = 0.0f;
    value2 = value1;
    base = lbl_802FCB98;
    displayMode = 1;
    first[0] = 0;
    second[0] = 0;
    if (((struct HudState *)sRaceState)->mode != 1) {
        strcpy(name, kTitleNormal);
        if (((struct HudState *)sRaceState)->info->best > 0.1f) {
            strcpy(first, kBestLabel);
            value1 = ((struct HudState *)sRaceState)->info->best;
        }
    }
    if (((struct HudState *)sRaceState)->info->last > 0.1f &&
        (((struct HudState *)sRaceState)->mode != 1 ||
         ((struct HudState *)sRaceState)->rules->lapCount > 1)) {
        strcpy(second, kLastLabel);
        value2 = ((struct HudState *)sRaceState)->info->last;
    }
    if (((struct HudState *)sRaceState)->info->kind == 3) {
        if (((struct HudState *)sRaceState)->mode != 1) {
            strcpy(name, kTitleKind3);
        } else {
            strcpy(name, kTitleLapInfo);
            strcpy(first, kQualifyTime);
            value1 = ((struct HudState *)sRaceState)->info->best;
        }
    } else if (((struct HudState *)sRaceState)->mode == 1) {
        strcpy(name, kQualifyLabel);
    } else {
        if (((struct HudState *)sRaceState)->info->lap == ((struct HudState *)sRaceState)->rules->lapCount ||
            ((struct HudState *)sRaceState)->rules->lapsDone >= ((struct HudState *)sRaceState)->rules->lapCount) {
            strcpy(name, kLastLap);
            displayMode = 0;
        }
    }
    if (((s32 (*)(void *))isLapDisplayReversed)(hudOverlay) != 0) {
        if (((struct HudState *)sRaceState)->info->kind == 3)
            value1 = ((struct HudState *)sRaceState)->info->last;
        else
            value1 = ((struct HudState *)sRaceState)->info->current;
        strcpy(first, kTimedLap);
    }
    ((void (*)(void *, void *, s32, void *, void *, f32, f32, f32))drawLapInfoHudRow)(
        hudOverlay, name, displayMode, first, second, *(f32 *)(overlay + 0x2C), value1, value2);

#undef kTitleNormal
#undef kTitleKind3
#undef kTitleLapInfo
#undef kQualifyTime
#undef kLastLap
#undef kTimedLap
#undef kBestLabel
#undef kLastLabel
#undef kQualifyLabel
}
void buildTimedLapHudLine(void *obj) {
    /* Build a "TIMED LAP" display entry using the current lap/sector value. */
    void *lapInfo;
    f32 lapValue;
    lapInfo = *(void **)((u8 *)sRaceState + 0x30);
    if (*(s32 *)((u8 *)lapInfo + 0x24) == 3)
        lapValue = *(f32 *)((u8 *)lapInfo + 0x1C);
    else
        lapValue = *(f32 *)((u8 *)lapInfo + 0x14);
    ((void (*)(void *, void *, s32, void *, void *, f32, f32, f32))drawLapInfoHudRow)(
        obj, lbl_802FCD44, 0, lbl_802FCD78, &lbl_80558BA0,
        *(f32 *)((u8 *)obj + 0x2C), lapValue, lbl_80560360);
}

/* Timer/progress-display reverse-direction query: this build never runs in reverse, so it always answers false. */
s32 isLapDisplayReversed(void) { return 0; }

s32 shouldShowLapInfo(void)
{
  char var_r7;
  s32 var_r6 = 0;
  s32 result;
  s32 var_r9;
  s32 var_r8;
  s32 *new_var;
  void *temp_r11;
  if (((*((s32 *) (((u8 *) sRaceState) + 4))) == 1) && ((*((s32 *) (((u8 *) (*((void **) (((u8 *) sRaceState) + 0x30)))) + 0x10))) > 0))
  {
    var_r6 = 1;
  }
  temp_r11 = *((void **) (((u8 *) sRaceState) + 0x30));
  result = 1;
  var_r7 = 0;
  var_r9 = (var_r8 = 1);
  if ((!((*((f32 *) (((u8 *) temp_r11) + 0x1C))) > lbl_80560368)) && ((*((s32 *) (((u8 *) temp_r11) + 0x10))) != (*((s32 *) (((u8 *) (*((void **) (((u8 *) sRaceState) + 0xC)))) + 8)))))
  {
    var_r9 = 0;
  }
  if ((var_r9 == 0) && (var_r6 == 0))
  {
    var_r8 = 0;
  }
  if ((var_r8 != 0) && ((*((f32 *) (((u8 *) temp_r11) + 0x14))) < lbl_805603B4))
  {
    var_r7 = 1;
  }
  new_var = (s32 *) (((u8 *) temp_r11) + 0x10);
  if ((var_r7 == 0) && (!((*new_var) > (*((s32 *) (((u8 *) (*((void **) (((u8 *) sRaceState) + 0xC)))) + 8))))))
  {
    result = 0;
  }
  return result;
}

extern void fadeInLapInfoHudValue(f32 *);
extern void fadeOutValue(f32 *);
extern void buildLapInfoHudLine(void *);
extern void buildTimedLapHudLine(void *);
extern s32 isLapDisplayReversed(void);
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
/* Drives the lap-info HUD line's fade/visibility state machine on the given overlay:
 * ramps the fade value at +0x2C toward 1.0 (hidden) or 0.0 (shown) depending on the
 * reverse and "show lap info" conditions, redraws the timed-lap or lap-info line, and
 * advances the state at +0x24 between hidden (0), normal (1) and reverse (2). */
void updateLapInfoHudDisplay(void *hudOverlay) {
    struct Obj {
        u8 pad0[0x24];
        s32 state;
        u8 pad28[4];
        f32 value;
    };
    struct Obj *obj = (struct Obj *)hudOverlay;
    s32 state, reversed, showLapInfo;

    reversed = isLapDisplayReversed();
    showLapInfo = ((s32 (*)(void *))shouldShowLapInfo)(obj);
    state = obj->state;
    if (state == 0) {
        if (reversed != 0 || showLapInfo != 0) {
            s32 newState;
            fadeOutValue(&obj->value);
            if (reversed != 0) buildTimedLapHudLine(obj);
            else buildLapInfoHudLine(obj);
            if (lbl_80560360 == obj->value) {
                newState = 1;
                if (reversed != 0) newState = 2;
                obj->state = newState;
            }
        } else {
            obj->value = lbl_80560368;
        }
    } else if (state == 2) {
        if (reversed != 0) {
            if (obj->value > lbl_80560360) fadeOutValue(&obj->value);
            buildTimedLapHudLine(obj);
        } else {
            fadeInLapInfoHudValue(&obj->value);
            buildTimedLapHudLine(obj);
            if (lbl_80560368 == obj->value) obj->state = 0;
        }
    } else {
        if (showLapInfo != 0) {
            if (obj->value > lbl_80560360) fadeOutValue(&obj->value);
            buildLapInfoHudLine(obj);
        } else {
            fadeInLapInfoHudValue(&obj->value);
            buildLapInfoHudLine(obj);
            if (lbl_80560368 == obj->value) obj->state = 0;
        }
    }
}
#pragma pop

/* The per-session state block (sSessionModeBlock) that sRaceState points at;
 * what the race HUD reads every frame. */
typedef struct RaceSession {
    u8 pad0[0x08];
    void *app;       /* 0x08: app object; the word at its +4 holds app flags */
    void *rules;     /* 0x0C: race rules; +0x08 is the lap count */
    f32 speed;       /* 0x10: this screen's speed */
    s32 playerCount; /* 0x14: racers taking part */
    s32 mode;        /* 0x18: race mode (1 = single player) */
    s32 playerIndex; /* 0x1C: screen/player whose HUD is being drawn */
    u32 hudMask;     /* 0x20: which readouts to refresh this frame */
    s32 racerIndex;  /* 0x24: this player's entry in the racer table */
    s32 field28;     /* 0x28: racer entry the standings list highlights */
    void *truck;     /* 0x2C: the player's truck; +0x28C.. position, +0x2C0 buttons */
    void *standing;  /* 0x30: the player's standing; +0x04 place, +0x10 lap */
} RaceSession;
#define gSession ((RaceSession *)sRaceState)

/* Bits of the HUD mask at state+0x20; each block of the HUD update draws one. */
#define HUD_LAP       0x0001 /* "lap <n> / <total>" */
#define HUD_PLACE     0x0002 /* place number and its ordinal suffix */
#define HUD_SPEED     0x0008 /* speed needle and the boost gauge */
#define HUD_DAMAGE    0x0010 /* off-screen marker for this player's damage */
#define HUD_INCIDENTS 0x0020 /* markers for the four arena incidents */
#define HUD_LAPINFO   0x0040 /* the lap-info line (updateLapInfoHudDisplay) */
#define HUD_WRONGWAY  0x0200 /* "wrong_way" warning text (drawRaceWarnings) */
#define HUD_RESETWARN 0x0400 /* "reset" warning text (drawRaceWarnings) */
#define HUD_TRACKMAP  0x1000 /* this player's mark on the track map */
#define HUD_STANDINGS 0x2000 /* the standings list (drawRaceStandings) */
#define HUD_COUNTS    0x4000 /* the two counters drawn over the map */

/* One screen's race HUD object (vtable lbl_802FCE18, see initLapInfoHud). */
typedef struct RaceOverlay {
    void *vtable;      /* 0x00: lbl_802FCE18 */
    s32 screen;        /* 0x04: index into sRaceOverlays */
    u8 pad08[0x08];
    f32 speed;         /* 0x10: smoothed speed, kept up to date by updateSpeedAndBoostGauges */
    u8 pad14[0x04];
    s32 racerIndex;    /* 0x18: racer the readouts were last built for */
    u8 pad1C[0x2C];
    s32 mapFrame;      /* 0x48: track-map marker object, 0 when there is none */
    void *messageSlot; /* 0x4C: written by the message hook LoadBoolOptionValue registers */
    void *layout;      /* 0x50: the "raceovr.val" layout the readouts live in */
} RaceOverlay;

/* Element names of the "raceovr.val" layout, in the string table at lbl_802FCB98. */
#define NAME_PLACE_NUMBER 0x1F0 /* "place_numerator" */
#define NAME_PLACE_SUFFIX 0x200 /* "place_suffix" */
#define NAME_TRACK_MAP    0x210 /* "track_map" */
#define FMT_INT           (&lbl_80558BA4)  /* "%d" */
#define FMT_STR           (&lbl_80558BA8)  /* "%s" */
#define MSG_DAMAGE        (&lbl_80558BAC)  /* "DAMAGE": off-screen marker name */
#define MSG_KILLED        (&lbl_80558BB4)  /* "KILLED": likewise, for a wrecked racer */
#define MSG_RESET         (&lbl_80558BBC)  /* "reset": warning shown when the player is reset */
#define MSG_WRONGWAY      (&lbl_802FCDB4)  /* "wrong_way": warning shown when driving the wrong way */

extern s32 Sound_isActive(void);
extern void drawCountdownTimer(void);
extern void addHudListMarker(void *, s32, s32, s32, f32);
extern void addHudListMarker3D(void *, s32, s32, s32, s32, f32);
extern void updateSpeedAndBoostGauges(void *);
extern void drawCarProgressBars(void *);
extern void drawTrackMapFrame(s32, f32, f32, f32, f32);
extern void applyOverheatHudOverlay(s32);
extern s32 getOrdinalText(s32);
extern s32 countsHudEnabled(void);
extern void *getArenaMaster(void);
extern void drawRaceHudMessage(void);
extern void fn_801DF93C(s32);
extern s32 getPlayerFrameData(void);
extern s32 GetPlayerCarIndex(s32);
extern void getSceneState(void);
extern s32 isInteriorViewEnabled(s32);
extern s32 getRacePhase(void);
extern s32 isArenaEventSlotInUse(s32);
extern s32 isAlternateModeEnabled(void *, f32, f32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma opt_propagation off
/* Per-frame update of one screen's race HUD (vtable lbl_802FCE18, slot 0x24).
 * While the session's HUD mask (state+0x20) is clear it does nothing; otherwise
 * it re-arms itself when the player's racer changes, and then refreshes exactly
 * the readouts the mask asks for: the place number and its "st/nd/rd/th" suffix,
 * the "lap n / total" line, the speed needle and boost gauge, off-screen DAMAGE
 * markers for this player and for the four arena incidents (KILLED when the
 * incident is a wreck), the lap-info line, the lap/reset warnings, the standings
 * list, the counters over the map and this player's mark on the track map.
 * A screen whose entry in the 4-slot pool at arenaEventSlots is in use shows the
 * arena-event master's own state instead of the race readouts. */
/* Per-frame update of one screen's race HUD: when the session HUD mask is set, re-arm on racer change, then refresh the mask-selected readouts (place, lap, speed/boost, damage and arena-incident markers, lap info and warnings, standings, map counters and track-map marker); during an arena event, show the arena master's state instead. */ extern "C" void updateRaceHudPerScreen(RaceOverlay *overlay) {
    /* The overlay's own slot 0xC, which this class leaves empty. */
    class Overlay {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void onRacerChanged();
    };
    /* The arena-event master getArenaMaster hands out; slot 0xA8 is its "show me"
     * question, answered here instead of drawing the race readouts. */
    class ArenaMaster {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual s32 v20();
    };
    class Layout {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void *findElement(void *name); /* 0xC: stricmp over the element list */
    };
    u8 *base = lbl_802FCB98;
    s32 skipGauge;
    f32 mapX, mapY;
    void *obj;
    if (gSession->hudMask != 0) {
        if (gSession->racerIndex != overlay->racerIndex) {
            ((Overlay *)overlay)->onRacerChanged();
        }
        overlay->racerIndex = gSession->racerIndex;
        if (isArenaEventSlotInUse(gSession->playerIndex) != 0) {
            obj = getArenaMaster();
            if (((ArenaMaster *)obj)->v20() != 0) {
                fn_801DF93C(gSession->playerIndex);
            }
        } else {
            s32 posX;
            RaceSession *session;
            void *marker;
            s32 posY, posZ;
            /* The start countdown is drawn once per frame, on the first screen. */
            if (gSession->playerIndex == 0) {
                drawCountdownTimer();
            }
            session = (RaceSession *)sRaceState;
            /* A player whose frame entry says he is out of the running keeps the
             * speed gauge hidden, whatever the mask asks for. */
            skipGauge = 0;
            if (session->racerIndex == GetPlayerCarIndex(session->playerIndex)) {
                if (isInteriorViewEnabled(session->playerIndex) != 0) {
                    skipGauge = 1;
                }
            }
            getSceneState();
            if (skipGauge == 0 && (gSession->hudMask & HUD_SPEED)) {
                if (Sound_isActive() == 0) {
                    updateSpeedAndBoostGauges(overlay);
                }
                if (*(u32 *)((u8 *)gSession->app + 0x4) & 0x80000) {
                    drawHudArtSetGroup(overlay);
                    applyOverheatHudOverlay(gSession->racerIndex);
                }
            }
            if (gSession->hudMask & HUD_PLACE) {
                setUiText(overlay->layout, base + NAME_PLACE_NUMBER, FMT_INT,
                            *(s32 *)((u8 *)gSession->standing + 0x4));
                setUiText(overlay->layout, base + NAME_PLACE_SUFFIX, FMT_STR,
                            getOrdinalText(*(s32 *)((u8 *)gSession->standing + 0x4)));
            }
            if (gSession->hudMask & HUD_LAP) {
                s32 lap = 1;
                s32 totalLaps;
                s32 curLap;
                totalLaps = *(s32 *)((u8 *)gSession->rules + 0x8);
                curLap = *(s32 *)((u8 *)gSession->standing + 0x10);
                if (curLap > 1) lap = curLap;
                updateLapInfoHud(overlay->layout, lap < totalLaps ? lap : totalLaps, totalLaps, 1);
            }
            if (gSession->hudMask & HUD_DAMAGE) {
                /* The truck's position is a 0..1 pair; 1.0 - it, times 100, is the
                 * distance of the marker pointing back at it. */
                marker = MSG_DAMAGE;
                obj = gSession->truck;
                posX = (s32)((lbl_80560368 - *(f32 *)((u8 *)obj + 0x28C)) * lbl_805603B8);
                posY = (s32)((lbl_80560368 - *(f32 *)((u8 *)obj + 0x290)) * lbl_805603B8);
                posZ = (s32)((lbl_80560368 - *(f32 *)((u8 *)obj + 0x294)) * lbl_805603B8);
                if (((s32 (*)(void))isAlternateModeEnabled)() != 0) {
                    addHudListMarker3D(marker, posX, posY, posZ, 7, lbl_80560368);
                } else {
                    addHudListMarker(marker, posX, posY, 6, lbl_80560368);
                }
            }
            if (gSession->hudMask & HUD_INCIDENTS) {
                f32 scale, one;
                u8 *incident;
                s32 i;
                /* The four incidents this player's frame entry keeps at +0x78. */
                s32 entry = getPlayerFrameData();
                entry += gSession->playerIndex * 0xE0;
                incident = (u8 *)(entry + 0x78);
                i = 0;
                one = lbl_80560368;
                scale = lbl_805603B8;
                do {
                    if (*(s32 *)incident >= 0) {
                        s32 kind = *(s32 *)(incident + 0x14);
                        if (kind > 9 && kind < 0xD) {
                            addHudListMarker(MSG_KILLED, (s32)(scale * (one - *(f32 *)(incident + 8))),
                                        (s32)(scale * (one - *(f32 *)(incident + 0xC))), 8, one);
                        } else {
                            addHudListMarker(MSG_DAMAGE, (s32)(scale * (one - *(f32 *)(incident + 8))),
                                        (s32)(scale * (one - *(f32 *)(incident + 0xC))), 8, one);
                        }
                    }
                    i += 1;
                    incident += 0x18;
                } while (i < 4);
            }
            if ((gSession->hudMask & HUD_LAPINFO) && gSession->mode < 3) {
                updateLapInfoHudDisplay(overlay);
            }
            {
                /* The speed warning of showHybridRetryHint only runs while no lap or reset
                 * warning is on screen. */
                s32 warning = 0;
                if ((gSession->hudMask & (HUD_WRONGWAY | HUD_RESETWARN)) && drawRaceWarnings(overlay) != 0) {
                    warning = 1;
                }
                if (getRacePhase() == 1 && warning == 0) {
                    ((s32 (*)(void *))showHybridRetryHint)(overlay);
                }
            }
            if ((gSession->hudMask & HUD_STANDINGS) && gSession->mode == 1) {
                ((void (*)(void *))drawRaceStandings)(overlay);
            }
            if ((gSession->hudMask & HUD_COUNTS) && countsHudEnabled() != 0) {
                drawCountsHud(overlay);
            }
            if (gSession->hudMask & HUD_TRACKMAP) {
                if (overlay->mapFrame != 0) {
                    /* Place the map marker where the "track_map" element sits. */
                    obj = overlay->layout;
                    obj = ((Layout *)obj)->findElement(base + NAME_TRACK_MAP);
                    if (obj != 0) {
                        f32 *pOutX = &mapX;
                        f32 *pOutY = &mapY;
                        s32 mode = *(s32 *)((u8 *)obj + 0xC);
                        f32 elemX = *(f32 *)((u8 *)obj + 4);
                        f32 elemY = *(f32 *)((u8 *)obj + 8);
                        gameToScreenPosition(pOutX, pOutY, mode, elemX, elemY);
                        drawTrackMapFrame(overlay->mapFrame, mapX, mapY,
                                    *(f32 *)((u8 *)obj + 0x10), *(f32 *)((u8 *)obj + 0x14));
                    }
                } else if (gSession->playerIndex == 0) {
                    drawCarProgressBars(overlay);
                }
            }
            drawRaceHudMessage();
        }
    }
}
#pragma pop

/* Always-enabled no-argument predicate (stub returning 1); no caller references it in source yet. */
s32 alwaysTrueEnabledQuery(void) { return 1; }

#pragma push
#pragma cplusplus on
/* Draw the session's HUD warning texts: "reset" when the reset-warning mask bit
   is set and the truck reports a reset (the word at truck+0x2C0 has bit 0x10),
   and "wrong_way" when the wrong-way mask bit is set and the player's standing
   entry has bit 0x2; returns 1 when the wrong-way warning was drawn. */
extern "C" s32 drawRaceWarnings(void *overlay) {
    class MessageLayout {
    public:
        virtual void v0();
        virtual void showWarning(const char *);
    };
    s32 wrongWay;
    RaceSession *session = gSession;
    void *messageObj;

    if ((session->hudMask & HUD_RESETWARN) &&
        (*(u32 *)((u8 *)session->truck + 0x2C0) & 0x10)) {
        messageObj = *(void **)((u8 *)overlay + 0x50);
        ((MessageLayout *)messageObj)->showWarning((const char *)MSG_RESET);
        drawEntryText();
    }

    session = gSession;
    wrongWay = 0;
    if ((*(u32 *)session->standing & 4) && (session->hudMask & HUD_WRONGWAY)) wrongWay = 1;
    if (wrongWay) {
        messageObj = *(void **)((u8 *)overlay + 0x50);
        ((MessageLayout *)messageObj)->showWarning((const char *)MSG_WRONGWAY);
        drawEntryText();
    }

    return wrongWay;
}
#pragma pop
extern f32 getPictureWidth(void *, s32);
extern f32 getPictureHeight(void *, s32);
extern void drawPictureAt(void *, s32, f32, f32, f32, f32);
#pragma push
#pragma processor 750
#pragma optimize_for_size on
#pragma use_lmw_stmw off
/* Place a car's progress-marker image along the HUD progress bar: interpolate its x by progress between barLeft and barLeft+barWidth with half-width centering, and put it above or below barY depending on whether the car has a result index. */ void placeCarProgressMarker(void *hud, u32 resultIndex, f32 progress, f32 barLeft, f32 barY, f32 barWidth, f32 markerOffset) {
    /* Position a UI element (hud+0x38) horizontally by interpolating progress between
     * barLeft and barLeft+barWidth with half-width centering, and place it above or
     * below barY based on resultIndex's sign bit, then apply the transform via drawPictureAt. */
    f32 width, height, half, left, y, bottom, x;
    s32 noResult;
    s32 hasResult = (resultIndex >> 31) ^ 1;
    width = getPictureWidth(*(void **)((u8 *)hud + 0x38), 0);
    height = getPictureHeight(*(void **)((u8 *)hud + 0x38), 0);
    noResult = hasResult == 0;
    half = width * lbl_805603BC;
    left = barLeft - half;
    bottom = barY - markerOffset;
    x = left + progress * (((barLeft + barWidth) - half) - left);
    y = barY + height;
    drawPictureAt(*(void **)((u8 *)hud + 0x38), noResult,
        x, hasResult ? y : bottom, lbl_80560360, lbl_80560360);
}

#pragma dont_inline on
#pragma use_lmw_stmw off
extern void queueColoredQuad(s32, f32, f32, f32, f32);
extern f32 getScreenLayoutBottom(void);
extern f32 getPathProgress(void);
extern void *getGameStateSub(void);
extern s32 getRealCarRecordCount();
extern void *getCarRecord(s32);
extern f32 lbl_805603C0, lbl_805603C4, lbl_805603C8;
extern f64 lbl_80560390;
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Draws per-participant progress bars in the results/progress UI. */
/* Draw per-car progress bars in the race HUD: for each car record compute its normalized progress (delta per frame scaled by frame count) and place a bar via placeCarProgressMarker. */ void drawCarProgressBars(void *hud) {
    f32 selected;
    f32 delta;
    f32 total;
    s32 frameCount;
    s32 activeCount;
    s32 index;
    s32 value;
    s32 resultIndex;
    void *entry;
    void *record;
    f32 progress;
    if (*(s32 *)((u8 *)sRaceState + 0x18) == 1) {
        selected = lbl_805603C0;
    } else {
        selected = getScreenLayoutBottom();
    }
    activeCount = 0;
    queueColoredQuad(0xC80000C8, lbl_805603C4, selected, lbl_805603C8, lbl_805603B4);
    delta = getPathProgress();
    frameCount = *(s32 *)((u8 *)getGameStateSub() + 8);
    index = 0;
    total = delta * (f32)frameCount;
    while (index < getRealCarRecordCount()) {
        record = getCarRecord(index);
        entry = *(void **)((u8 *)record + 8);
        progress = lbl_80560360;
        record = getCarRecord(index);
        value = *(s32 *)((u8 *)record + 0x1C);
        if (value > 0) {
            progress = (*(f32 *)((u8 *)entry + 0x2C8) +
                      (f32)(value - 1) * delta) / total;
        }
        record = getCarRecord(index);
        if (*(u8 *)record != 0) {
            resultIndex = activeCount;
            activeCount++;
        } else {
            resultIndex = -1;
        }
        placeCarProgressMarker(hud, (u32)resultIndex, progress, lbl_805603C4,
                    selected, lbl_805603C8, lbl_805603B4);
        index++;
    }
}
extern s32 getRealCarRecordCount(void);
extern s32 getCarMgrEntryForSlot(s32);
extern void drawScaledText(s32, s32, void *, s32, s32, f32, f32, f32, ...);
extern f32 lbl_80560368, lbl_80560384, lbl_805603CC, lbl_805603D0;
extern char lbl_80558BC4;
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Draws the race standings: a two-row window of places around the player's current place, with the player's own row highlighted at the split. */ /* Draw the race standings list: show a two-row window of places around the player's current place, then highlight the player's own row at the split. */ void drawRaceStandings(void)
{
  s32 racerCount;
  s32 *standings;
  register s32 playerPlace;
  register s32 rowsBefore;
  register s32 rowsAfter;
  register s32 firstPlace;
  register s32 place;
  register s32 splitPlace;
  register f32 screenY;
  register f32 rowStep;
  racerCount = getRealCarRecordCount();
  standings = *((s32 **) (((char *) sRaceState) + 0x30));
  rowsBefore = 2;
  rowsAfter = 2;
  playerPlace = standings[1];
  if (playerPlace <= 2)
  {
    rowsBefore = playerPlace - 1;
    rowsAfter = 2 - rowsBefore;
    rowsAfter = (rowsAfter & 0xFFFFFFFFu) + 2;
  }
  else
    if (playerPlace > (racerCount - 2))
  {
    rowsBefore = playerPlace - (racerCount - 2);
    rowsBefore = rowsBefore + (((((((((2 & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu);
    rowsAfter = racerCount - playerPlace;
  }
  screenY = lbl_805603CC;
  firstPlace = playerPlace - (rowsBefore & (~(rowsBefore >> 31)));
  rowsAfter = (rowsAfter & (~(rowsAfter >> 31))) & 0xFFFFFFFFu;
  place = 1;
  if (firstPlace >= 1)
  {
    place = firstPlace;
  }
  rowStep = lbl_80560384;
  for (; place < (splitPlace = *((s32 *) ((*((u8 **) (((u8 *) sRaceState) + 0x30))) + 4))); ++place)
  {
    drawScaledText(-1, 9, &lbl_80558BC4, place, getCarMgrEntryForSlot(place - 1) + 0x48, lbl_80560368, lbl_805603D0, screenY);
    screenY -= rowStep;
  }

  drawScaledText(-0x100, 9, &lbl_80558BC4, splitPlace, (*((s32 *) (((u8 *) sRaceState) + 0x28))) + 0x48, lbl_80560368, lbl_805603D0, screenY);
  rowStep = lbl_80560384;
  screenY -= rowStep;
  for (place = (*((s32 *) ((*((u8 **) (((u8 *) sRaceState) + 0x30))) + 4))) + 1; (place <= ((*((s32 *) ((*((u8 **) (((u8 *) sRaceState) + 0x30))) + 4))) + rowsAfter)) && (place <= getRealCarRecordCount()); ++place)
  {
    drawScaledText(-1, 9, &lbl_80558BC4, place, getCarMgrEntryForSlot(place - 1) + 0x48, lbl_80560368, lbl_805603D0, screenY);
    screenY -= rowStep;
  }

}
extern s32 queryGroupCount(void *, s32, void *);
extern f32 getLayoutRegionWidth(void *);
extern f32 getLayoutRegionTop(void *);
extern void drawPictureScaled(void *, s32, s32, f32, f32, f32, f32, f32);
extern f32 lbl_805603D4, lbl_805603D8, lbl_805603DC, lbl_805603E0, lbl_805603E4;
extern f32 lbl_80560360, lbl_805603A0;
#pragma push
#pragma use_lmw_stmw off
#pragma optimize_for_size off
/* HUD piece drawn while the race state (sRaceState) has flag 0x4000 set: a 60x45
 * sprite (entry 3 of the sprite group at arg0+0x3C, drawn by drawPictureScaled) placed at
 * the current entry's position -- getLayoutRegionWidth/getLayoutRegionTop of the float table indexed
 * by the entry number at state+0x1C, moved back by 60 (lbl_805603D4) and 314
 * (lbl_805603D8). Over it go the two values queryGroupCount reports for rows 0 and 1 of
 * the record picked by the id at state+0x24, drawn as "%d" text (0.94 scale) 22.5
 * pixels apart; readCountAndBestFlag also writes a range-check flag for each row into
 * row0Ok/row1Ok, which nothing here reads. */
void drawCountsHud(void *overlay) {
    char row0Ok;
    char row1Ok;
    f32 x;
    f32 y;
    s32 count0;
    s32 count1;
    count0 = queryGroupCount(*(void **)((u8 *)sRaceState + 0x24), 0, &row0Ok);
    count1 = queryGroupCount(*(void **)((u8 *)sRaceState + 0x24), 1, &row1Ok);
    x = getLayoutRegionWidth(*(void **)((u8 *)sRaceState + 0x1C)) - lbl_805603D4;
    y = getLayoutRegionTop(*(void **)((u8 *)sRaceState + 0x1C)) - lbl_805603D8;
    drawPictureScaled(*(void **)((u8 *)overlay + 0x3C), 3, -1, x, y, lbl_80560360, lbl_805603D4, lbl_805603DC);
    ((void (*)(s32, s32, void *, s32, ...))drawScaledText)(-0x100, 0xA, &lbl_80558BA4, count0, lbl_805603E0, x - lbl_805603A0, y);
    ((void (*)(s32, s32, void *, s32, ...))drawScaledText)(-0x100, 0xA, &lbl_80558BA4, count1, lbl_805603E0, x - lbl_805603A0, y - lbl_805603E4);
}
#pragma pop
void buildEulerRotationMatrix();
#pragma push
#pragma scheduling 603
/* Draw a rotated quad in screen space: local corners (-height/2, width-14) to
 * (height/2, -14), rolled by `roll` (buildEulerRotationMatrix, z axis), translated
 * to screen (x, y, 0.5), then emitted as a 4-vertex mode-2 mesh pass with u in
 * {0.910156, 1} and v in {lbl_805603F4, 1}. Called by drawHudArtSetGroup for the HUD
 * widget at art base+0x24c, passing the widget's w/h and a 0..1 level. */
void drawRotatedScreenQuad(void *hudContext, f32 x, f32 y, f32 width, f32 height, f32 roll)
{
    f32 vec[4];
    f32 mtx[12];
    f32 verts[4][3];
    f32 *p;
    f32 *q;
    s32 i;
    f32 z;
    f32 k1;
    f32 k2;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = roll;
    buildEulerRotationMatrix(mtx, vec);
    z = lbl_80560360;
    mtx[9] = x;
    mtx[10] = y;
    mtx[11] = z;
    k1 = lbl_805603BC;
    k2 = lbl_805603E8;
    p = verts[0];
    q = p;
    for (i = 0; i < 4; i++) {
        p[1] = (i % 2) != 0 ? (height * k1) : (-height * k1);
        p[0] = (i < 2) ? (width - k2) : lbl_805603EC;
        p[2] = z;
        if (p == q) {
            f32 tx = mtx[3] * p[1] + mtx[0] * p[0] + mtx[6] * p[2];
            f32 ty = mtx[4] * p[1] + mtx[1] * p[0] + mtx[7] * p[2];
            f32 tz = mtx[5] * p[1] + mtx[2] * p[0] + mtx[8] * p[2];
            p[0] = tx;
            p[1] = ty;
            p[2] = tz;
        } else {
            p[0] = mtx[3] * p[1] + mtx[0] * p[0] + mtx[6] * p[2];
            p[1] = mtx[4] * p[1] + mtx[1] * p[0] + mtx[7] * p[2];
            p[2] = mtx[5] * p[1] + mtx[2] * p[0] + mtx[8] * p[2];
        }
        p[0] += mtx[9];
        p[1] += mtx[10];
        p[2] += mtx[11];
        q += 3;
        p += 3;
    }

    DrawList_ResetAndBeginMode2(*(s32 *)((u8 *)hudContext + 0x44));
    beginMeshPass(4);
    p = verts[0];
    for (i = 0; i < 4; i++) {
        s32 flag = i > 1;
        f32 u = (i % 2) != 0 ? lbl_805603F0 : lbl_80560368;
        f32 v = (i < 2) ? lbl_805603F4 : lbl_80560368;
        addMeshVertex(-1, flag, p[0], p[1], p[2], u, v);
        p += 3;
    }

    endMeshPass();
    DrawList_RestoreNormalMode();
}
#pragma pop
void mat33SetRotationZ(void *, f32);
void mat33SetRotationY(void *, f32);
#pragma use_lmw_stmw off
#pragma optimize_for_size off
#pragma scheduling on
/* Build a 3x3 rotation matrix in outMatrix from the Euler angles in angles:
   start with the Y rotation, then multiply in an X rotation and a Z rotation,
   each built into a scratch matrix and applied with mat33Mul. */
/* Build a 3x3 rotation matrix in outMatrix from the Euler angles in angles: start with the Y (yaw) rotation, then multiply in the X (pitch) rotation and the Z (roll) rotation, each built into a scratch matrix and applied with mat33Mul. */ void buildEulerRotationMatrix(void *outMatrix, const Vec3_80015A20 *angles) {
    f32 stepMatrix[9];
    f32 yaw = angles->y;
    f32 pitch = angles->x;
    f32 roll = angles->z;
    mat33SetRotationY(outMatrix, yaw);
    mat33SetRotationX(stepMatrix, pitch);
    mat33Mul(outMatrix, stepMatrix, outMatrix);
    mat33SetRotationZ(stepMatrix, roll);
    mat33Mul(outMatrix, stepMatrix, outMatrix);
}
extern void drawEntryText(void);
extern u8 lbl_80558BBC[];
extern u8 lbl_802FCDB4[];
extern void mat33SetRotationX(void *, f32);
extern void mat33Mul(void *, void *, void *);
extern f64 cos(void);
extern f64 sin(f32);
#pragma scheduling on
/* Build the Z-axis (roll) step matrix for buildEulerRotationMatrix: column-major [c -s 0; s c 0; 0 0 1] with c = cos(angle), s = sin(angle). */ void mat33SetRotationZ(void *outMatrix, f32 angle) {
    f32 one;
    f32 negSine;
    f32 zero;
    f32 sine;
    f32 cosine;
    cosine = (f32)cos();
    sine = (f32)sin(angle);
    zero = 0.0f;
    one = 1.0f;
    *(f32 *)((u8 *)outMatrix + 0) = cosine;
    negSine = -sine;
    *(f32 *)((u8 *)outMatrix + 4) = sine;
    *(f32 *)((u8 *)outMatrix + 8) = zero;
    *(f32 *)((u8 *)outMatrix + 0xC) = negSine;
    *(f32 *)((u8 *)outMatrix + 0x10) = cosine;
    *(f32 *)((u8 *)outMatrix + 0x14) = zero;
    *(f32 *)((u8 *)outMatrix + 0x18) = zero;
    *(f32 *)((u8 *)outMatrix + 0x1C) = zero;
    *(f32 *)((u8 *)outMatrix + 0x20) = one;
}
#pragma push
#pragma scheduling 603
/* Row-major 3x3 matrix product out = a * b (9 floats each).  When out aliases a
   or b the operands are snapshotted into temporaries first, so in-place
   multiplication reads the original values; otherwise each output element is
   computed directly from the (unaliased) inputs. */
void mat33Mul(void *dest, void *srcA, void *srcB) {
    f32 *out = (f32 *)dest;
    f32 *a = (f32 *)srcA;
    f32 *b = (f32 *)srcB;
    f32 temp;

    if ((dest == srcA) || (dest == srcB)) {
        f32 temp_f10, temp_f1, temp_f19, temp_f12, temp_f3, temp_f9, temp_f0, temp_f20;
        f32 temp_f11, temp_f18, temp_f7, temp_f6, temp_f1_2, temp_f0_2, temp_f2;
        f32 temp_f4, temp_f5, temp_f8;

        temp_f10 = a[1]; temp_f1 = b[3]; temp_f12 = b[4]; temp_f3 = a[7];
        temp_f19 = a[4]; temp_f0 = b[0]; temp = a[0]; temp_f9 = temp; temp_f20 = a[3];
        temp_f11 = b[1]; temp_f18 = a[6]; temp_f7 = b[5]; temp_f6 = b[2];
        temp_f0_2 = b[6]; temp_f1_2 = a[2]; temp_f4 = a[8]; temp_f2 = a[5];
        temp_f5 = b[7]; temp_f8 = b[8];

        out[0] = (temp_f0_2 * temp_f1_2) + ((temp_f0 * temp_f9) + (temp_f1 * temp_f10));
        out[3] = (temp_f0_2 * temp_f2) + ((temp_f20 * temp_f0) + (temp_f1 * temp_f19));
        out[6] = (temp_f0_2 * temp_f4) + ((temp_f18 * temp_f0) + (temp_f1 * temp_f3));
        out[1] = (temp_f5 * temp_f1_2) + ((temp_f11 * temp_f9) + (temp_f12 * temp_f10));
        out[7] = (temp_f5 * temp_f4) + ((temp_f11 * temp_f18) + (temp_f12 * temp_f3));
        out[4] = (temp_f2 * temp_f5) + ((temp_f11 * temp_f20) + (temp_f12 * temp_f19));
        out[2] = (temp_f8 * temp_f1_2) + ((temp_f6 * temp_f9) + (temp_f7 * temp_f10));
        out[5] = (temp_f8 * temp_f2) + ((temp_f6 * temp_f20) + (temp_f7 * temp_f19));
        out[8] = (temp_f8 * temp_f4) + ((temp_f6 * temp_f18) + (temp_f7 * temp_f3));
    } else {
        { f32 a2, a0, a1; a1 = a[1]; a0 = a[0]; a2 = a[2]; out[0] = (b[6] * a2) + ((b[0] * a0) + (b[3] * a1)); }
        { f32 a5, a3, a4; a4 = a[4]; a3 = a[3]; a5 = a[5]; out[3] = (b[6] * a5) + ((b[0] * a3) + (b[3] * a4)); }
        { f32 a8, a6, a7; a7 = a[7]; a6 = a[6]; a8 = a[8]; out[6] = (b[6] * a8) + ((b[0] * a6) + (b[3] * a7)); }
        { f32 a2, a0, a1; a1 = a[1]; a0 = a[0]; a2 = a[2]; out[1] = (b[7] * a2) + ((b[1] * a0) + (b[4] * a1)); }
        { f32 a5, a3, a4; a4 = a[4]; a3 = a[3]; a5 = a[5]; out[4] = (b[7] * a5) + ((b[1] * a3) + (b[4] * a4)); }
        { f32 a8, a6, a7; a7 = a[7]; a6 = a[6]; a8 = a[8]; out[7] = (b[7] * a8) + ((b[1] * a6) + (b[4] * a7)); }
        { f32 a2, a0, a1; a1 = a[1]; a0 = a[0]; a2 = a[2]; out[2] = (b[8] * a2) + ((b[2] * a0) + (b[5] * a1)); }
        { f32 a5, a3, a4; a4 = a[4]; a3 = a[3]; a5 = a[5]; out[5] = (b[8] * a5) + ((b[2] * a3) + (b[5] * a4)); }
        { f32 a8, a6, a7; a7 = a[7]; a6 = a[6]; a8 = a[8]; out[8] = (b[8] * a8) + ((b[2] * a6) + (b[5] * a7)); }
    }
}
#pragma pop
/* Build the X-axis (pitch) step matrix used by buildEulerRotationMatrix: a column-major
 * 3x3 rotation [1 0 0; 0 c -s; 0 s c] with c = cos(angle), s = sin(angle). */
void mat33SetRotationX(void *outMatrix, f32 angle) {
    f32 negSine;
    f32 zero;
    f32 one;
    f32 sine;
    f32 cosine;
    cosine = (f32)cos();
    sine = (f32)sin(angle);
    zero = 0.0f;
    one = 1.0f;
    *(f32 *)((u8 *)outMatrix + 4) = zero;
    negSine = -sine;
    *(f32 *)((u8 *)outMatrix + 0) = one;
    *(f32 *)((u8 *)outMatrix + 8) = zero;
    *(f32 *)((u8 *)outMatrix + 0xC) = zero;
    *(f32 *)((u8 *)outMatrix + 0x10) = cosine;
    *(f32 *)((u8 *)outMatrix + 0x14) = sine;
    *(f32 *)((u8 *)outMatrix + 0x18) = zero;
    *(f32 *)((u8 *)outMatrix + 0x1C) = negSine;
    *(f32 *)((u8 *)outMatrix + 0x20) = cosine;
}
#pragma scheduling on
/* Build the Y-axis (yaw) step matrix used by buildEulerRotationMatrix: a column-major 3x3
 * rotation [c 0 s; 0 1 0; -s 0 c] with c = cos(angle), s = sin(angle). cos is called through
 * its legacy no-argument prototype, so it takes the angle from the register the parameter
 * already sits in; sin is called with the angle explicitly. */
void mat33SetRotationY(void *outMatrix, f32 angle) {
    f32 one;
    f32 negSine;
    f32 zero;
    f32 sine;
    f32 cosine;
    cosine = (f32)cos();
    sine = (f32)sin(angle);
    zero = 0.0f;
    one = 1.0f;
    *(f32 *)((u8 *)outMatrix + 0) = cosine;
    negSine = -sine;
    *(f32 *)((u8 *)outMatrix + 4) = zero;
    *(f32 *)((u8 *)outMatrix + 8) = negSine;
    *(f32 *)((u8 *)outMatrix + 0xC) = zero;
    *(f32 *)((u8 *)outMatrix + 0x10) = one;
    *(f32 *)((u8 *)outMatrix + 0x14) = zero;
    *(f32 *)((u8 *)outMatrix + 0x18) = sine;
    *(f32 *)((u8 *)outMatrix + 0x1C) = zero;
    *(f32 *)((u8 *)outMatrix + 0x20) = cosine;
}
extern f32 lbl_805603F8,lbl_805603FC,lbl_80560408,lbl_8056040C,lbl_80560410,lbl_80560414;
extern void hudDrawWidgetWithArtSet(void*,void*,s32,s32);
extern void drawScreenSpaceLines(s32,s32,s32,f32,f32,f32,f32,f32,f32,f32,f32,f32,f32);
extern void gameToScreenPosition(f32*,f32*,s32,f32,f32);
#pragma push
#pragma processor 750
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma processor 750
#pragma scheduling on
/* Draws the HUD widgets, rotated screen line/quad and text entry of one art-set
   group: widget frames via hudDrawWidgetWithArtSet, a screen-space line whose roll
   tracks the race-state value, and a rotated quad + text entry from the art set. */
extern "C" void drawHudArtSetGroup(void* hudContext) {
 struct Desc { s32 a; f32 x,y; s32 d; f32 w,h; s32 g,k; };
 struct Copy { s32 a,x,y,d; f32 w; s32 h,g,k; };
 class Obj { public:
 virtual void v0(); virtual Desc* get(void*); virtual void v2(); virtual Desc* find(void*);
 };
 struct Copy copy;
 f32 y,x;
 f32 value;
 f32 low;
 f32 high;
 f64 period=1.0;
 u8* base=lbl_802FCB98;
 low=3.92699075f;
 high=0.785398185f;
 void* mgr=*(void**)((u8*)sRaceState+0x2c);
 f32 speed=*(f32*)((u8*)sRaceState+0x10);
 value=*(f32*)((u8*)mgr+0x2a8);
 s32 positive=(f32)((f64(*)(void*,f32,f64))fmodThunk)(mgr,speed,period)>0.5f;
 s32 flag=0;
 void* obj;
 struct Desc* desc;
 if(value>0.66f && positive) flag=1;
 hudDrawWidgetWithArtSet(*(void**)((u8*)hudContext+0x50),base+0x228,*(s32*)((u8*)hudContext+0x40),3);
 obj=*(void**)((u8*)hudContext+0x50);
 desc=((Obj*)obj)->find(base+0x234);
 if(desc) {
  if(flag || *(f32*)((u8*)*(void**)((u8*)sRaceState+0x2c)+0x2c4)>lbl_80560360) {
   f32 a=lbl_8056040C*value;
   f32 b;
   s32 rounded;
   if(a<0.0f) b=a-0.5f; else b=0.5f+a;
   rounded=(s32)b;
   f32 scale=(high-low)/lbl_8056040C;
   ((void(*)(f32,f32,f32,f32,s32,s32,s32,f32,f32,f32,f32,f32,f32))drawScreenSpaceLines)(desc->x,desc->y,desc->w,desc->h,desc->g,rounded,*(s32*)((u8*)hudContext+0x44),low,scale,0.5f,0.0f,1.0859375f,0.5859375f);
  } else {
   f32 a=lbl_8056040C*value;
   f32 b;
   s32 rounded;
   if(lbl_80560360 > a) b=a-0.5f; else b=0.5f+a;
   rounded=(s32)b;
   f32 scale=(high-low)/lbl_8056040C;
   ((void(*)(f32,f32,f32,f32,s32,s32,s32,f32,f32,f32,f32,f32,f32))drawScreenSpaceLines)(desc->x,desc->y,desc->w,desc->h,desc->g,rounded,*(s32*)((u8*)hudContext+0x44),low,scale,0.0f,0.0f,0.5859375f,0.5859375f);
  }
 }
 hudDrawWidgetWithArtSet(*(void**)((u8*)hudContext+0x50),base+0x240,*(s32*)((u8*)hudContext+0x40),0);
 obj=*(void**)((u8*)hudContext+0x50);
 desc=((Obj*)obj)->find(base+0x24c);
 if(desc) {
  high=low+value*(high-low);
  f32 dx = desc->x;
  f32 dy = desc->y;
  gameToScreenPosition(&x,&y,desc->d,dx,dy);
  drawRotatedScreenQuad(hudContext,x,y,desc->w,desc->h,high);
 }
 obj=*(void**)((u8*)hudContext+0x50);
 Copy* src=(Copy*)((Obj*)obj)->get(base+0x258);
 if(src) { s32 __x, __y;
 copy.a=src->a; __x=src->x; __y=src->y; copy.x=__x; copy.y=__y; copy.d=src->d;
 copy.w=src->w; copy.h=src->h; copy.g=src->g; copy.k=src->k;
 if(flag) copy.g=0x80FFFF00;
 ((void(*)(void*))drawEntryText)(&copy);
 }
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma scheduling on
/* If the fractional part of the session speed is above 0.5 and a hybrid warning has been issued, queue the 'Please try again' text item at region 0's base X and return 1; otherwise return 0. */ s32 showHybridRetryHint(void) {
    f32 speedFraction = (f32)((f64 (*)(f64, f64))fmodThunk)(*(f32 *)((u8 *)sRaceState + 0x10), 1.0);
    s32 pastHalf = speedFraction > 0.5f;
    if (pastHalf != 0 && hybridWarnIssued != 0) {
        getLayoutRegionBaseX(0);
        addTextToHudList2(lbl_802FCE04, 0xC);
        return 1;
    }
    return 0;
}
#pragma pop
/* No-argument predicate (companion to the speed-based trigger check showHybridRetryHint) that always reports false in this build. */
/* RaceOverlay's message-consumer hook (vtable slot 0x30): it never consumes a HUD message. */ s32 isRaceOverlayMessageConsumer(void) { return 0; }

extern f32 fmodThunk(void *, f32, f64);
extern void getLayoutRegionBaseX(s32);
extern void addTextToHudList2(void *, s32);
extern f64 lbl_80560400;
extern f32 lbl_805603BC;
extern u8 hybridWarnIssued;
extern u8 lbl_802FCE04[];
extern u8 lbl_802FCE88[];
// Return the static data block at lbl_802FCE88 used as the AX FX LFO sine-table pointer.
void *__AXFXGetLfoSinTable(void) {
    return lbl_802FCE88;
}
extern f32 fmodThunk(void *, f32, f64);
extern void getLayoutRegionBaseX(s32);
extern void addTextToHudList2(void *, s32);
extern f64 lbl_80560400;
extern f32 lbl_805603BC;
extern u8 hybridWarnIssued;
extern u8 lbl_802FCE04[], lbl_802FCE88[];
