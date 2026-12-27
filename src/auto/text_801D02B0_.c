// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

  extern char sSurfaceRecInitFlag;
      extern char sSurfaceRecTable[];
  extern char lbl_802F9940[];
#define sSurfaceTypeTable lbl_802F9940 /* 13 {name,value} surface-type pairs */
  extern char lbl_8033819C[];
#define sInvalidSurfaceTypeMsg lbl_8033819C /* "surftype: invalid surface type '%s'" */
      extern int stricmp(const char *, const char *);
    extern int Abend_Panic(const char *, ...);
    typedef struct SurfObj SurfObj;
typedef struct {
    int pad0, pad1;
    SurfObj *(*get)(SurfObj *, char *);
    int pad3;
    int (*has)(SurfObj *, char *);
    int pad5, pad6, pad7;
    int (*getInt)(SurfObj *, const char *, int);
    int pad9;
    float (*getFloat)(SurfObj *, const char *, float);
} SurfVT;
struct SurfObj { SurfVT *vt; };
extern SurfObj *getValueFile(char *);
extern SurfObj *getQuietValueFile(char *);
extern void releaseValueFile(SurfObj *);
extern int sprintf(char *, const char *, ...);
extern char s_key_grip, s_key_slip, s_key_drag, s_key_sound, s_key_effect;
/* One surface record: grip/slip/drag friction floats, sound/effect bytes,
   padding, and the sound_surftype value (read at +0x10 by roadsnd.c). */
typedef struct { float grip, slip, drag; signed char sound; unsigned char effect; short pad; int soundSurftype; } SurfRec;
static SurfRec s_surfaceRecs[8] = {
    { 1.0f, 1.0f, 0.0f, 1, 0, 0, 0 },
    { 1.0f, 1.0f, 0.0f, 0, 0, 0, 0 },
    { 1.0f, 1.0f, 0.0f, 1, 0, 0, 0 },
    { 1.0f, 1.0f, 0.0f, 1, 0, 0, 0 },
    { 1.0f, 1.0f, 0.0f, 1, 0, 0, 0 },
    { 0.5f, 0.5f, 0.0f, 1, 0, 0, 0 },
    { 1.0f, 1.0f, 1.0f, 1, 0, 0, 0 },
    { 1.0f, 1.0f, 1.0f, 1, 0, 0, 0 },
};
static char s_surftype_val[] = "surftype.val";
static char s_trksurf_val[] = "trksurf.val";
static char s_surface_fmt[] = "surface_%d";
static char s_sound_surftype[] = "sound_surftype";
#pragma cplusplus on
#pragma opt_propagation off
#pragma scheduling invalid_target
/* Build the 8-entry surface record table s_surfaceRecs: for each name
   surface_0..surface_7, prefer the track override in trksurf.val (loaded
   quietly) and fall back to surftype.val; when found, read the grip/slip/
   drag floats, sound/effect bytes and sound_surftype int into the record.
   Sets sSurfaceRecInitFlag so lazy re-init (clearSurfaceRecInitFlag) works. */
extern "C" void initSurfaceRecTable(void) {
    class SurfObjV {
    public:
        virtual SurfObjV *get(char *);
        virtual void unusedSlot1();
        virtual int has(char *);
        virtual void unusedSlot2(); virtual void unusedSlot3(); virtual void unusedSlot4();
        virtual int getInt(const char *, int);
        virtual void unusedSlot5();
        virtual float getFloat(const char *, float);
    };
    char entryName[0x40];
    SurfRec *rec;
    SurfObjV *surftypeFile;
    SurfObjV *trksurfFile;
    int slotIndex;
    SurfObjV *surfaceObj;
    sSurfaceRecInitFlag = 1;
    surftypeFile = (SurfObjV *)getValueFile((char *)s_surftype_val);
    trksurfFile = (SurfObjV *)getQuietValueFile((char *)s_trksurf_val);
    rec = s_surfaceRecs;
    slotIndex = 0;
    do {
        sprintf(entryName, s_surface_fmt, slotIndex);
        surfaceObj = 0;
        if (trksurfFile != 0 && trksurfFile->has(entryName)) {
            surfaceObj = trksurfFile->get(entryName);
        } else if (surftypeFile->has(entryName)) {
            surfaceObj = surftypeFile->get(entryName);
        }
        if (surfaceObj != 0) {
            rec->grip = surfaceObj->getFloat(&s_key_grip, rec->grip);
            rec->slip = surfaceObj->getFloat(&s_key_slip, rec->slip);
            rec->drag = surfaceObj->getFloat(&s_key_drag, rec->drag);
            rec->sound = surfaceObj->getInt(&s_key_sound, rec->sound);
            rec->effect = surfaceObj->getInt(&s_key_effect, rec->effect);
            rec->soundSurftype = surfaceObj->getInt(s_sound_surftype, slotIndex);
        }
        slotIndex++;
        rec++;
    } while (slotIndex < 8);
    releaseValueFile((SurfObj *)surftypeFile);
    if (trksurfFile != 0)
        releaseValueFile((SurfObj *)trksurfFile);
}
#pragma scheduling on
#pragma opt_propagation reset
#pragma cplusplus off

/* Ground shutdown: clear sSurfaceRecInitFlag so the surface-record table is
   re-initialized from the value files on next use. */
void clearSurfaceRecInitFlag(void) {
    sSurfaceRecInitFlag = 0;
}
  
/* Return surface record `recIndex` from the 8-entry table, clamping out-of-range indices to 0. */
SurfRec *surfaceRecAt(int recIndex) {
    if (recIndex < 0 || recIndex >= 8)
        recIndex = 0;
    return &((SurfRec *)sSurfaceRecTable)[recIndex];
}
  
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Look up a surface type name in the 13-entry table sSurfaceTypeTable
   ({name,value}: default->100, concrete->101, metal->105, plastic->106,
   rubber->107, wood->108, hay->110, water->111, powerup/glass?->1000,
   magic_concrete/dirt?->114, tree/grass?->115, tree_fragile/mud?->116,
   spring/sand?->1002). Copies the table to the stack, returns the matching
   value on a case-insensitive match, or panics with sInvalidSurfaceTypeMsg
   "surftype: invalid surface type '%s'" and returns 100. */
int surfaceTypeFromName(const char *surfaceName) {
    struct SurfaceTypeEntry {
        const char *name;
        int value;
    };
    struct SurfaceTypeEntry surfaceTable[13];
    unsigned int index;
    int *dst = (int *)surfaceTable - 1;
    int *src = (int *)sSurfaceTypeTable - 1;
    index = 13;
    while (index) {
        index--;
        *++dst = *++src;
        *++dst = *++src;
    }
    for (index = 0; index < 13; index++) {
        if (stricmp(surfaceName, surfaceTable[index].name) == 0)
            return surfaceTable[index].value;
    }
    Abend_Panic(sInvalidSurfaceTypeMsg, surfaceName);
    return 100;
}
#pragma pop
