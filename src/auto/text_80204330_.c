// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

struct Text80204 {
    int unk_0x0, unk_0x4;
    float y;
    int unk_0xc;
    float unk_0x10;
    int unk_0x14, color, unk_0x1c;
};
extern void initDefaultViewMatrix(void *), DrawList_loadMatrix(void *);
extern void setCameraProjection(float, float, float);
extern void flushQueuedDrawing(void), drawEntryText(void);
extern int copyPadStateRecord(void *, int);
extern void hudSetEntryText(void *, const char *, ...);
extern void setUiText(int, const char *, ...);
extern char lbl_8055B428[8], lbl_8055B430[8], lbl_8055B438[8], lbl_8055B440[8];
extern char lbl_8055B448[4], lbl_8055B44C[8], lbl_8055B454[4], lbl_8055B458[4];
extern char lbl_8055B45C[4], lbl_8055B460[4];
extern float lbl_80563188;
extern void* lbl_8055ED48;
extern int KERNEL_GetTimeMs(void);
int getGuiElapsedMs(void);
extern const float lbl_80563168, lbl_8056316C, lbl_80563170, lbl_80563174, kFadeAlphaMax, kFadeAlphaSlope;
extern double lbl_80563180;
extern char lbl_80488BD0[];
struct Entry80204 { int unk_0x0, unk_0x4, unk_0x8; float unk_0xc, unk_0x10, unk_0x14; };
#pragma dont_inline on
void stampGuiTimestamp(void) {
#define getCurrentTime KERNEL_GetTimeMs
#define sGuiTimestamp  lbl_8055ED48
    /* Stamp the GUI timestamp with the current time when the screen opens. */
    sGuiTimestamp = (void*)getCurrentTime();
#undef sGuiTimestamp
#undef getCurrentTime
}
#pragma dont_inline off

int getGuiElapsedMs(void) {
#define getCurrentTime KERNEL_GetTimeMs
#define sGuiTimestamp  lbl_8055ED48
    /* Return the milliseconds elapsed since the GUI timestamp was set;
     * stampGuiTimestamp stamps it with the current time when the screen opens. */
    return getCurrentTime() - (int)sGuiTimestamp;
#undef sGuiTimestamp
#undef getCurrentTime
}

int KERNEL_GetTimeMs(void);
extern int createSaveObject(void*);
extern char sTuneDashStrings[];
extern int sGuiRowCount, sGuiSelection, lbl_8055ED44;
struct Obj80204 { void (*dtor)(void *, int); };
#pragma cplusplus on
struct Gui80204 {
    virtual void v0();
    virtual void *v1(const char *);
    virtual void v2();
    virtual void *v3(const char *);
    virtual void *v4(const char *);
    virtual void v5();
};
#pragma cplusplus off
#pragma dont_inline on
/* Tune Dash: true while the 3.5-second (3500 ms) intro/lockout window is still
 * active, i.e. the elapsed time since the screen's timestamp (getGuiElapsedMs)
 * is below 3500 ms. */
int isTuneDashIntroActive(void) {
    return getGuiElapsedMs() < 3500;
}
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Fade this text color's alpha from 255 to 0 between 2500 ms and 3500 ms after the GUI timestamp (Tune Dash fade-out). */ void updateTuneDashTextFade(int *colorPtr) {
    /* Compute a fade-in alpha from GUI elapsed time and write it into the high byte of the 32-bit color. */
    struct ColorBits {
        unsigned int a : 8;
        unsigned int rgb : 24;
    };
    int elapsedMs;
    int *color = colorPtr;
    float fadeProgress;
    float fade01;
    elapsedMs = getGuiElapsedMs();
    fadeProgress = ((float)elapsedMs - 2500.0f) / 1000.0f;
    fade01 = 1.0f;
    if (fade01 < fadeProgress) {
        fade01 = fade01;
    } else {
        fade01 = fadeProgress;
    }
    if (fade01 > 0.0f) {
        fade01 = fade01;
    } else {
        fade01 = 0.0f;
    }
    *color &= 0xFFFFFF;
    ((struct ColorBits *)color)->a = (int)(kFadeAlphaMax + fade01 * kFadeAlphaSlope);
}
#pragma pop
/* Start up the Tune Dash tuning screen: clear the entry count, selected row and
 * timestamp, then build the OverlayLayout from "tunedash.val". */
void fn_80204460(void) {
#define sGuiObjectCount sGuiRowCount
#define sGuiSelectedRow sGuiSelection
#define sGuiTimestamp lbl_8055ED48
#define sGuiObject lbl_8055ED44
#define OverlayLayoutCreate createSaveObject
#define kLayoutName sTuneDashStrings
    sGuiObjectCount = 0;
    sGuiSelectedRow = 0;
    sGuiTimestamp = 0;
    sGuiObject = OverlayLayoutCreate(kLayoutName);
#undef sGuiObjectCount
#undef sGuiSelectedRow
#undef sGuiTimestamp
#undef sGuiObject
#undef OverlayLayoutCreate
#undef kLayoutName
}

#pragma cplusplus on
extern "C" void shutdownTuneDashGui(void) {
    /* Shut down the Tune Dash GUI: reset the object count, destroy the shared
     * OverlayLayout object through its virtual destructor, and clear its pointer. */
#define sGuiObjectCount sGuiRowCount
#define sGuiObject lbl_8055ED44
    class Obj {
    public:
        virtual ~Obj();
    };
    sGuiObjectCount = 0;
    delete (Obj *)sGuiObject;
    sGuiObject = 0;
#undef sGuiObjectCount
#undef sGuiObject
}
 #pragma processor 750
 #pragma use_lmw_stmw off
 #pragma scheduling invalid_target
 #pragma cplusplus on
extern "C" int fn_802044E8(void) {
 char *base = sTuneDashStrings;
 unsigned char input[0x64];
 float matrix[12];
 struct Text80204 label, value;
 int normal, selected;
 struct Text80204 *a, *b, *c;
 char *area, *entry;
 int start, count, result, end, i;
 float step;
 initDefaultViewMatrix(matrix);
 DrawList_loadMatrix(matrix);
 setCameraProjection(lbl_80563168, lbl_80563170, lbl_80563188);
 ((Gui80204 *)lbl_8055ED44)->v5();
 result = isTuneDashIntroActive();
 if (result) {
  if (sGuiSelection >= 0 && sGuiSelection < sGuiRowCount) {
   a = (struct Text80204 *)((Gui80204 *)lbl_8055ED44)->v1(lbl_8055B428);
   b = (struct Text80204 *)((Gui80204 *)lbl_8055ED44)->v1(lbl_8055B430);
   c = (struct Text80204 *)((Gui80204 *)lbl_8055ED44)->v1(lbl_8055B438);
   area = (char *)((Gui80204 *)lbl_8055ED44)->v3(lbl_8055B440);
   if (a && b && c && area) {
    normal = a->color; selected = b->color;
    updateTuneDashTextFade(&normal); updateTuneDashTextFade(&selected);
    step = b->y - a->y;
    count = (int)(*(float *)(area+0x14)/step);
    label.unk_0x0=a->unk_0x0;
    { int t1=a->unk_0x4; int t2=*(int *)&a->y; *(int *)&label.y=t2; label.unk_0x4=t1; }
    label.unk_0xc=a->unk_0xc; label.unk_0x10=a->unk_0x10; label.unk_0x14=a->unk_0x14; label.color=a->color; start = sGuiSelection - sGuiSelection % count;
    label.unk_0x1c=a->unk_0x1c;
    value.unk_0x0=c->unk_0x0;
    { int t1=c->unk_0x4; int t2=*(int *)&c->y; value.unk_0x4=t1; *(int *)&value.y=t2; }
    value.unk_0xc=c->unk_0xc; value.unk_0x10=c->unk_0x10; value.unk_0x14=c->unk_0x14; value.color=c->color; value.unk_0x1c=c->unk_0x1c;
    entry = lbl_80488BD0 + start*0x18;
    end = start + count;
    for (i=start; i<end && i<sGuiRowCount; entry+=0x18,++i) {
     if (i==sGuiSelection) label.color=value.color=selected;
     else label.color=value.color=normal;
     hudSetEntryText(&label,lbl_8055B448,*(char **)entry);
     switch (*(int *)(entry+4)) {
     case 1: hudSetEntryText(&value,lbl_8055B44C,**(float **)(entry+8)); break;
     case 0: hudSetEntryText(&value,lbl_8055B448,**(unsigned char **)(entry+8) ? lbl_8055B454 : lbl_8055B458); break;
     }
     label.y += step; value.y += step;
    }
    if (start >= count) setUiText(lbl_8055ED44,base+0x10,lbl_8055B45C);
    if (end < sGuiRowCount) setUiText(lbl_8055ED44,base+0x1c,lbl_8055B460);
   }
  } else setUiText(lbl_8055ED44,lbl_8055B428,base+0x28);
 } else {
  ((Gui80204 *)lbl_8055ED44)->v1(base+0x38);
  drawEntryText();
  if (copyPadStateRecord(input,0) && input[0x25]) stampGuiTimestamp();
 }
 flushQueuedDrawing();
 return result;
}
#pragma cplusplus off
#pragma use_lmw_stmw on
#pragma processor gekko
extern int __cntlzw(unsigned int);
/* Handle one key for the tunable-parameter screen: arrows select the row and the
 * left/right keys step the selected float parameter (clamped to its range) or
 * flip its boolean, then refresh the timestamp; returns 1 when something changed. */
int handleTuneDashKey(int key) {
    struct Entry {
        int unused;
        int type;
        float *value;
        float lo;
        float hi;
        float step;
    };
    int row;
    struct Entry *entry;
    if (isTuneDashIntroActive() != 0) {
        if (key == 0x127)
            goto edit_record;
        if (key >= 0x127)
            goto above_127;
        if (key == 0x125)
            goto edit_record;
        if (key < 0x125)
            goto return_zero;
        goto decrement;
    above_127:
        if (key < 0x129)
            goto increment;
        goto return_zero;
    decrement:
        row = sGuiSelection - 1;
        sGuiSelection = row & ~(row >> 31);
        goto update;
    increment: {
        int maxRow = sGuiRowCount - 1;
        row = sGuiSelection + 1;
        if (maxRow >= row)
            goto increment_store;
        row = maxRow;
    increment_store:
        sGuiSelection = row;
        goto update;
    }
    edit_record:
        row = sGuiSelection;
        if (row < 0 || row >= sGuiRowCount)
            goto update;
        entry = (struct Entry *)lbl_80488BD0 + row;
        switch (entry->type) {
        case 1:
            if ((unsigned int)key == 0x127u) {
                float candidate = *entry->value + entry->step;
                *entry->value = (entry->hi < candidate) ? entry->hi : candidate;
            } else {
                float candidate = *entry->value - entry->step;
                *entry->value = (entry->lo > candidate) ? entry->lo : candidate;
            }
            goto update;
        case 0:
            *(signed char *)entry->value = !*(unsigned char *)entry->value;
            goto update;
        default:
            goto update;
        }
    return_zero:
        return 0;
    update:
        stampGuiTimestamp();
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Appends a float slider row (label, value pointer, min, max, step) to the GUI settings menu table. */
/* Append a float slider row (type 1) to the Tune Dash GUI entry table: label, value pointer, lo, hi, step; capped at 64 rows. */ void addFloatSliderRow(int label, int valuePtr, float min, float max, float step) {
#define sGuiEntryCount sGuiRowCount
#define sGuiEntries lbl_80488BD0
    int index;
    char *entry;
    int newCount;
    index = sGuiEntryCount;
    if (index >= 0x40) {
        return;
    }
    index = index;
    entry = sGuiEntries + (index * 0x18);
    newCount = index + 1;
    *((int *)(entry + 0)) = label;
    *((int *)(entry + 4)) = 1;
    *((int *)(entry + 8)) = valuePtr;
    *((float *)(entry + 0xC)) = min;
    *((float *)(entry + 0x10)) = max;
    sGuiEntryCount = newCount;
    *((float *)(entry + 0x14)) = step;
#undef sGuiEntryCount
#undef sGuiEntries
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
void fn_80204A1C(int label, int valuePtr)
{
  /* Append a byte/toggle GUI row: label, value pointer, type flag 0. */
  int index;
  char *entry;
  index = sGuiRowCount;
  if (index >= 0x40)
  {
    return;
  }
  index = index;
  entry = lbl_80488BD0 + (index * 0x18);
  *((int *) (entry + 0)) = label;
  sGuiRowCount = index + 1;
  *((int *) (entry + 4)) = 0;
  *((int *) (entry + 8)) = valuePtr;
}
#pragma pop
/* Restart the Tune Dash tuning screen's timer: this is the module's outside
 * entry point for it, and it only tail-calls the timestamp stamper
 * stampGuiTimestamp, which stores the current time (KERNEL_GetTimeMs, milliseconds) in
 * the screen's timestamp; getGuiElapsedMs then counts up from 0 again. */
void fn_80204A50(void) {
#define StampGuiTimestamp stampGuiTimestamp
    StampGuiTimestamp();
#undef StampGuiTimestamp
}
