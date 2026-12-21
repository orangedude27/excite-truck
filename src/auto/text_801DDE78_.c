// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;
typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;
typedef s32 (*UnkFunc)(s32);
extern void* lbl_8055E9C0;
extern void* lbl_8055E9BC;
extern s32 sTunableParamCount;
extern void* lbl_8055E9C8;
extern void* lbl_8055E9CC;
extern u32 lbl_80339478[];
extern u32 sTunableParamTable[];
#define sParamCount sTunableParamCount /* number of records gathered in sParamTable */
#define sParamTable sTunableParamTable /* 28-byte tunable-parameter records */
#define TUNE_BLOCK_OFFSET 0x32C   /* offset to a vehicle's tunable-parameter block */
/* One tunable-parameter record of sParamTable, as addTunableParamRecord gathers them. */
typedef struct TunableParam {
    /* 0x00 */ const char *name;   // parameter name, the row's first column
    /* 0x04 */ const char *unit;   // unit suffix, printed after the value
    /* 0x08 */ f32 *value;         // the live value the vehicle reads
    /* 0x0C */ f32 defaultVal;     // what the reset row restores it to
    /* 0x10 */ f32 min;            // lowest the left key may take it
    /* 0x14 */ f32 max;            // highest the right key may take it
    /* 0x18 */ f32 step;           // how far one key press moves it
} TunableParam;
s32 createSaveObject(void*);
extern u32 gCarTable[];
s32 getVehicleSlotIndex(s32);
s32 getActiveVehicle(void);
void addTunableParamRecord(s32, f32*, s32, f32, f32, f32);
s32 KERNEL_GetTimeMs(void);
typedef struct DbgRec { s32 a; s32 b; s32 c; s32 d; f32 e; s32 f; s32 g; s32 h; } DbgRec;
typedef s32 (*UnkFunc2)(void*, s32);
typedef struct UnkObj { UnkFunc2 *vtable; } UnkObj;
#pragma dont_inline on
/* Return the currently selected value from the gCarTable table, using the
   index that getVehicleSlotIndex reports for slot 0; callers treat it as the active
   vehicle identifier when gathering the garage's tunable parameters. */
/* Return the active (slot 0) vehicle's gCarTable entry, used as the garage tuning target. */ s32 getActiveVehicle(void) {
    return gCarTable[getVehicleSlotIndex(0)];
}

/**
 * Returns the address of the active vehicle's tunable-parameter block: the
 * vehicle value from getActiveVehicle plus the 0x32C block offset. The caller
 * passes it to syncSuspensionTuning to reset the vehicle's tuning floats.
 */
/* Return the active vehicle's tunable-parameter block (vehicle record + TUNE_BLOCK_OFFSET) for the garage tuning UI. */ s32 getActiveTuneBlock(void) {
    return getActiveVehicle() + TUNE_BLOCK_OFFSET;
}
#pragma push
#pragma scheduling invalid_target
/* Appends one tunable-parameter record (name, unit, value pointer/value, min, max, step) to the garage overlay's entry table. */
void addTunableParamRecord(s32 name, f32* value, s32 unit, f32 min, f32 max, f32 step) {
    u32* entry;
    s32 index = sTunableParamCount;
    entry = &sTunableParamTable[index * 7];
    entry[0] = (u32)name;
    entry[1] = (u32)unit;
    sTunableParamCount = index + 1;
    entry[2] = (u32)value;
    *(f32*)&entry[3] = *value;
    *(f32*)&entry[4] = min;
    *(f32*)&entry[5] = max;
    *(f32*)&entry[6] = step;
}
#pragma pop
extern void CarPhysics_registerTunables();
extern double lbl_80562BC8;
extern f32 lbl_80562BC0;
extern f32 lbl_80562BC4;
extern u8 lbl_803394A4[];
extern void *lbl_8055E9C8;
void fn_801DDF0C(void)
{
  void *sp8;
  u32 value;
  u8 *entry;
  unsigned int i;
  f32 x;
  f32 rounded;
  f32 *ptr;
  f32 off;
  f32 thr;
  value = getActiveVehicle();
  if (value != ((u32) lbl_8055E9C8))
  {
    sp8 = lbl_803394A4;
    lbl_8055E9C8 = (void *) (value & 0xFFu);
    sTunableParamCount = 0;
    CarPhysics_registerTunables(value, &sp8);
    thr = lbl_80562BC4;
    off = lbl_80562BC0;
    entry = (u8 *) sTunableParamTable;
    i = 0;
    while (((long) i) < sTunableParamCount)
    {
      ptr = *((f32 **) (entry + 8));
      x = (*ptr) / (*((f32 *) (entry + 0x18)));
      if (x < thr)
      {
        rounded = x - off;
      }
      else
      {
        rounded = off + x;
      }
      *ptr = (*((f32 *) (entry + 0x18))) * ((f32) ((s32) rounded));
      *((f32 *) (entry + 0xC)) = *(*((f32 **) (entry + 8)));
      entry += 0x1C;
      i++;
    }

  }
}

#pragma push
#pragma processor 750
/* Copies two float blocks forward by 0x24 bytes (0x80..0xA0 -> 0xA4..0xC4, 0xC8..0xE8 -> 0xEC..0x10C). */
/* Copies the tuned front-suspension floats (+0x80..+0xA0) and rear-suspension floats (+0xC8..+0xE8) of the vehicle's tune block forward by 0x24 into the applied blocks at +0xA4 and +0xEC, so applyVehicleTuning reads the edited values. */ void syncSuspensionTuning(void* tuneBlock) {
    float temp_e8; float temp_e4; float temp_e0; float temp_dc;
    float temp_d8; float temp_d4; float temp_d0; float temp_cc; float temp_c8;
    float temp_a0; float temp_9c; float temp_98; float temp_94; float temp_90;
    float temp_8c; float temp_88; float temp_84; float temp_80;
    temp_80 = *(float*)((unsigned char*)tuneBlock + 0x80);
    temp_84 = *(float*)((unsigned char*)tuneBlock + 0x84);
    temp_88 = *(float*)((unsigned char*)tuneBlock + 0x88);
    temp_8c = *(float*)((unsigned char*)tuneBlock + 0x8c);
    temp_90 = *(float*)((unsigned char*)tuneBlock + 0x90);
    temp_94 = *(float*)((unsigned char*)tuneBlock + 0x94);
    temp_98 = *(float*)((unsigned char*)tuneBlock + 0x98);
    temp_9c = *(float*)((unsigned char*)tuneBlock + 0x9c);
    temp_a0 = *(float*)((unsigned char*)tuneBlock + 0xa0);
    temp_c8 = *(float*)((unsigned char*)tuneBlock + 0xc8);
    temp_cc = *(float*)((unsigned char*)tuneBlock + 0xcc);
    temp_d0 = *(float*)((unsigned char*)tuneBlock + 0xd0);
    temp_d4 = *(float*)((unsigned char*)tuneBlock + 0xd4);
    temp_d8 = *(float*)((unsigned char*)tuneBlock + 0xd8);
    temp_dc = *(float*)((unsigned char*)tuneBlock + 0xdc);
    temp_e0 = *(float*)((unsigned char*)tuneBlock + 0xe0);
    temp_e4 = *(float*)((unsigned char*)tuneBlock + 0xe4);
    temp_e8 = *(float*)((unsigned char*)tuneBlock + 0xe8);
    *(float*)((unsigned char*)tuneBlock + 0xa4) = temp_80;
    *(float*)((unsigned char*)tuneBlock + 0xa8) = temp_84;
    *(float*)((unsigned char*)tuneBlock + 0xac) = temp_88;
    *(float*)((unsigned char*)tuneBlock + 0xb0) = temp_8c;
    *(float*)((unsigned char*)tuneBlock + 0xb4) = temp_90;
    *(float*)((unsigned char*)tuneBlock + 0xb8) = temp_94;
    *(float*)((unsigned char*)tuneBlock + 0xbc) = temp_98;
    *(float*)((unsigned char*)tuneBlock + 0xc0) = temp_9c;
    *(float*)((unsigned char*)tuneBlock + 0xc4) = temp_a0;
    *(float*)((unsigned char*)tuneBlock + 0xec) = temp_c8;
    *(float*)((unsigned char*)tuneBlock + 0xf0) = temp_cc;
    *(float*)((unsigned char*)tuneBlock + 0xf4) = temp_d0;
    *(float*)((unsigned char*)tuneBlock + 0xf8) = temp_d4;
    *(float*)((unsigned char*)tuneBlock + 0xfc) = temp_d8;
    *(float*)((unsigned char*)tuneBlock + 0x100) = temp_dc;
    *(float*)((unsigned char*)tuneBlock + 0x104) = temp_e0;
    *(float*)((unsigned char*)tuneBlock + 0x108) = temp_e4;
    *(float*)((unsigned char*)tuneBlock + 0x10c) = temp_e8;
}
#pragma pop
/* Start the garage screen's live parameter overlay: create it from "garage.val", reset the entry list/state, and stamp the fade-out time. */ void initGarageOverlay(void) {
    /* RealName: GarageOverlay_Init
     * Starts up the garage screen's live parameter overlay: creates the
     * OverlayLayout that draws "garage.val" and clears the state that goes
     * with it -- the list of tunable entries (count and the table it was
     * built from), the row the +/- keys edit, and the time stamp the
     * on-screen text fades out from (fn_801DE154 fades after 5000 ms). */
#define garageOverlay   lbl_8055E9C0 /* OverlayLayout made from "garage.val" */
#define editRow         lbl_8055E9BC /* entry the up/down keys select */
#define entrySet        lbl_8055E9C8 /* table the entry list was built from */
#define entryCount      sTunableParamCount /* entries gathered in sTunableParamTable */
#define lastEditMs      lbl_8055E9CC /* ms of the last edit, see KERNEL_GetTimeMs */
#define garageValName   lbl_80339478 /* "garage.val" */
#define OverlayLayoutCreate createSaveObject /* OverlayLayout* by .val file name */
#define GetTimeMs       KERNEL_GetTimeMs  /* ms since the timer's first call */

    editRow = 0;
    entrySet = 0;
    entryCount = 0;
    garageOverlay = (void *)OverlayLayoutCreate(garageValName);
    lastEditMs = (void *)GetTimeMs();

#undef garageOverlay
#undef editRow
#undef entrySet
#undef entryCount
#undef lastEditMs
#undef garageValName
#undef OverlayLayoutCreate
#undef GetTimeMs
}

#pragma push
#pragma cplusplus on
/* Destroys the garage overlay layout object (created from "garage.val") if present, then clears the global pointer. */ extern "C" void destroyGarageOverlay(void) {
#define garageOverlay lbl_8055E9C0
    class OverlayLayout {
    public:
        virtual void destroy(int);
    };
    if (garageOverlay != 0) {
        ((OverlayLayout *)garageOverlay)->destroy(1);
    }
    garageOverlay = 0;
#undef garageOverlay
}
#pragma cplusplus reset
#pragma pop
#define lastEditMs lbl_8055E9CC /* ms of the last edit, see KERNEL_GetTimeMs */
#define GetTimeMs KERNEL_GetTimeMs /* ms since the timer's first call */
/* Stamp the current time (ms since the timer's first call) as the garage editor's last-edit time. */
void stampGarageLastEditTime(void) {
    lastEditMs = (void *)GetTimeMs();
}

/* Empty stub / no-op placeholder. */
/* Empty no-op stub in the garage-tuning unit; no callers found. */ void noopGarageUnitStub(void) {

}

extern void initDefaultViewMatrix(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(f32, f32, f32);
extern void hudSetEntryText(void *, const char *, ...);
extern void flushQueuedDrawing(void);
extern f32 lbl_80562BD0;
extern f32 lbl_80562BD4;
extern f32 lbl_80562BD8;
extern f32 lbl_80562BDC;
__declspec(section ".sdata") extern const char lbl_8055ADC0[];
__declspec(section ".sdata") extern const char lbl_8055ADC8[];
__declspec(section ".sdata") extern const char lbl_8055ADD0[];
__declspec(section ".sdata") extern const char lbl_8055ADD8[];
__declspec(section ".sdata") extern const char lbl_8055ADDC[];
__declspec(section ".sdata") extern const char lbl_8055ADE0[];
__declspec(section ".sdata") extern const char lbl_8055ADE4[];
__declspec(section ".sdata") extern const char lbl_8055ADE8[];
extern char lbl_80339484[];
extern char lbl_80339490[];
typedef DbgRec *(*DbgGet)(void *, const char *);
typedef void (*DbgVoid)(void *);
#pragma push
#pragma scheduling 603
#pragma processor 750
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void fn_801DE154(void) {
    class Gui {
    public:
        virtual void v0();
        virtual DbgRec *v1(const char *);
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
    };
    f32 pad[12];
    DbgRec ra, rb, rc;
    f32 ca[2];
    DbgRec lineA, lineC;
    u8 *e;
    s32 n, i, t;
    s32 r5, r7;
    f32 x, y;
    s32 xa, ya;
    f32 *value;
    DbgRec *p;
    f32 thr, lim, off;
    fn_801DDF0C();
    initDefaultViewMatrix(pad);
    DrawList_loadMatrix(pad);
    setCameraProjection(lbl_80562BD0, lbl_80562BD4, lbl_80562BD8);
    ((Gui *)lbl_8055E9C0)->v5();
    p = ((Gui *)lbl_8055E9C0)->v1(lbl_8055ADC0);
    ra.a = p->a; ra.b = p->b; ra.c = p->c; ra.d = p->d;
    ra.e = p->e; ra.f = p->f; ra.g = p->g; ra.h = p->h;
    p = ((Gui *)lbl_8055E9C0)->v1(lbl_8055ADC8);
    rb.a = p->a; rb.b = p->b; rb.c = p->c; rb.d = p->d;
    rb.e = p->e; rb.f = p->f; rb.g = p->g; rb.h = p->h;
    ca[0] = *(f32 *)&rb.b - *(f32 *)&ra.b;
    ca[1] = *(f32 *)&rb.c - *(f32 *)&ra.c;
    p = ((Gui *)lbl_8055E9C0)->v1(lbl_8055ADD0);
    rc.a = p->a; rc.b = p->b; rc.c = p->c; rc.d = p->d;
    rc.e = p->e; rc.f = p->f; rc.g = p->g; rc.h = p->h;
    n = KERNEL_GetTimeMs() - (s32)lbl_8055E9CC;
    if (n >= 0x1388) {
        s32 temp;
        s32 temp2;
        temp2 = ((n - 0x1388) * 0xC0) / 1000;
        temp = temp2;
        t = temp;
        t = t & (((-t) & ~t) >> 31);
        t = (t < 0xC0) ? t : 0xC0;
        ra.g -= t << 24;
        rb.g -= t << 24;
        rc.g -= t << 24;
    }
    thr = lbl_80562BC4;
    off = lbl_80562BC0;
    lim = lbl_80562BDC;
    e = (u8 *)sTunableParamTable - 0x1C;
    i = -1;
    while (i < sTunableParamCount) {
        lineA.a = ra.a;
        *(double *)&lineA.b = *(double *)&ra.b;
        lineA.d = ra.d;
        lineA.e = ra.e;
        lineA.f = ra.f;
        lineA.g = ra.g;
        lineA.h = ra.h;
        lineC.a = rc.a;
        *(double *)&lineC.b = *(double *)&rc.b;
        lineC.d = rc.d;
        lineC.e = rc.e;
        lineC.f = rc.f;
        lineC.g = rc.g;
        lineC.h = rc.h;
        *(f32 *)&lineA.b += ca[0] * (f32)i;
        *(f32 *)&lineA.c += ca[1] * (f32)i;
        *(f32 *)&lineC.b += ca[0] * (f32)i;
        *(f32 *)&lineC.c += ca[1] * (f32)i;
        if (i == (s32)lbl_8055E9BC) {
            lineA.g = rb.g;
            lineC.g = rb.g;
        }
        if (i >= 0) {
            TunableParam *tp = (TunableParam *)e;
            hudSetEntryText(&lineA, lbl_8055ADD8, tp->name);
            x = tp->defaultVal / tp->step;
            if (x < thr) {
                x -= off;
            } else {
                x = off + x;
            }
            xa = (s32)x;
            value = tp->value;
            y = *value / tp->step;
            if (y < thr) {
                y = y - (off);
            } else {
                y = (off) + y;
            }
            ya = (s32)y;
            if (ya == xa) {
                r7 = (s32)lbl_8055ADDC;
            } else if (*value > tp->defaultVal) {
                r7 = (s32)lbl_8055ADE0;
            } else {
                r7 = (s32)lbl_8055ADE4;
            }
            r5 = (tp->step > lim) ? 0 : 2;
            hudSetEntryText(&lineC, lbl_80339484, r5, tp->unit, r7, *value);
        } else {
            hudSetEntryText(&lineA, lbl_80339490);
            if (i == (s32)lbl_8055E9BC) {
                hudSetEntryText(&lineC, lbl_8055ADE8);
            }
        }
        e += 0x1C;
        i++;
    }
    flushQueuedDrawing();
}
#pragma cplusplus reset
#pragma pop
#pragma scheduling invalid_target
extern void applyVehicleTuning(s32);
/* The garage overlay's key handler.  The four arrow keys drive the list of
 * tunable parameters fn_801DDF0C gathered for the vehicle being edited: up and
 * down move the selected row (row -1 is the header above the list), left and
 * right take the selected parameter one step down or up, clamped to its min and
 * max, and re-apply the vehicle's tuning with the new value.  The reset key on
 * the header row puts every parameter back on its default instead.  Whatever of
 * them happened stamps the time, which is what fn_801DE154 fades the on-screen
 * text from.  Always returns 0. */
/* Garage overlay key handler: arrows move the selected tuning row or step its value between min/max and reapply tuning, reset on the header restores all defaults; any edit stamps the current time for the fade-out text. Always returns 0. */ s32 handleGarageTuningInput(s32 key) {
    #define editRow     lbl_8055E9BC /* row the arrows select, -1 for the header */
    #define lastEditMs  lbl_8055E9CC /* ms of the last edit, see KERNEL_GetTimeMs */
    #define KEY_LEFT    0x125        /* one step down */
    #define KEY_UP      0x126        /* previous row */
    #define KEY_RIGHT   0x127        /* one step up */
    #define KEY_DOWN    0x128        /* next row */
    #define KEY_RESET   0x58         /* on the header row: restore every default */
    f32 *value;
    TunableParam *entry;
    s32 edited;
    s32 index;
    s32 i;
    s32 vehicle;
    f32 x;
    f32 limit;

    fn_801DDF0C();
    edited = 0;
    switch (key) {
    case KEY_UP:
        edited = 1;
        editRow = (void *)(((s32)editRow - 1 > -1) ? ((s32)editRow - 1) : -1);
        break;
    case KEY_DOWN:
        edited = 1;
        index = (s32)editRow + 1;
        editRow = (void *)((index < sParamCount - 1) ? index : sParamCount - 1);
        break;
    case KEY_LEFT:
    case KEY_RIGHT:
        edited = 1;
        index = (s32)editRow;
        if (index >= 0 && index < sParamCount) {
            vehicle = getActiveVehicle();
            entry = (TunableParam *)sParamTable + (s32)editRow;
            if ((u32)key == (u32)KEY_RIGHT) {
                value = entry->value;
                x = *value + entry->step;
                limit = entry->max;
                *value = (limit < x) ? limit : x;
            } else {
                value = entry->value;
                x = *value - entry->step;
                limit = entry->min;
                *value = (limit > x) ? limit : x;
            }
            syncSuspensionTuning((void *)getActiveTuneBlock());
            applyVehicleTuning(vehicle);
        }
        break;
    case KEY_RESET:
        if ((s32)editRow == -1) {
            edited = 1;
            vehicle = getActiveVehicle();
            entry = (TunableParam *)sParamTable;
            for (i = 0; i < sParamCount; i++) {
                *entry->value = entry->defaultVal;
                entry++;
            }
            applyVehicleTuning(vehicle);
            editRow = (void *)0;
        }
        break;
    }
    if (edited) lastEditMs = (void *)KERNEL_GetTimeMs();
    return 0;

    #undef editRow
    #undef lastEditMs
    #undef KEY_LEFT
    #undef KEY_UP
    #undef KEY_RIGHT
    #undef KEY_DOWN
    #undef KEY_RESET
}
#pragma scheduling on

typedef void (*ThunkFn)(s32, s32, s32);
/* Drop the unused first argument and forward (name, value, unit) to addTunableParamRecord. */
/* Callback thunk: drops the unused context argument and forwards (name, value, unit) to addTunableParamRecord. */ void addTunableParamThunk(s32 unused, s32 name, s32 value, s32 unit) {
    (*(void(*)(s32, f32*, s32))addTunableParamRecord)(name, (f32*)value, unit);
}

