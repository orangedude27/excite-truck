// roadsnd — road surface sound (roadsnd.val, "roadsnd: can't find %s").
// Recovered TU window 0x8020CA30..0x8020CF60+thunk (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord55EE60 (+ .ctors slot 0x802ED39C) remains in
// auto/text_8020CF60_.c pending a promotion pass.
// Roadsnd data: lbl_8033C650 is the container vtable {destroy, update};
// lbl_8033C660 "roadsnd.val" names the parameter file, lbl_8033C66C "surftype" the
// surface-type key and lbl_8033C678 "roadsnd: can't find %s" the missing-sound warning.
// lbl_8055B5E0 "roadsnd" is the allocator tag; lbl_8055B5E8/lbl_8055B628 "sound" name
// the item type and sound-id key; lbl_8055B5F0/B5F8/B600/B608/B610/B618/B620 are the
// pitch3/pitch1/vol3/vol2/speed3/speed2/speed1 keys; lbl_80563300 is a ~4/9 speed scale.
extern char lbl_8033C650[];
typedef float f32;
extern f32 lbl_80563304;
extern f32 lbl_80563308;
extern f32 lbl_8056330C;
extern void* surfaceRecAt(int);
extern char lbl_8033C660[];
extern char lbl_8033C66C[];
extern char lbl_8033C678[];
extern const char lbl_8055B5E0[4];
extern const char lbl_8055B5E8[4];
extern const char lbl_8055B5F0[4];
extern const char lbl_8055B5F8[4];
extern const char lbl_8055B600[4];
extern const char lbl_8055B608[4];
extern const char lbl_8055B610[4];
extern const char lbl_8055B618[4];
extern const char lbl_8055B620[4];
extern const char lbl_8055B628[4];
extern f32 lbl_80563300;
extern void* operatorNew(int, const char*);
extern void* getValueFile(const char*);
  extern void releaseValueFile(void*);
  extern void fn_80128668(void*);
extern void* createSound3D(int, int, void*, void*);
extern int Abend_Log(const char*, ...);
extern int strcmp(const char*, const char*);
#pragma cplusplus on
// One "sound" entry from the roadsnd.val parameter file: typed accessors for
// the sound id and the per-surface speed / volume / pitch parameters.
struct RoadSndParamItem {
    virtual const char* getName();  // item type name ("sound")
    virtual void slot1();
    virtual void slot2();
    virtual int getA(const char*);  // sound id for a named key
    virtual void slot4();
    virtual int getB(const char*);  // integer value for a named key (e.g. "surftype")
    virtual void slot6();
    virtual f32 getF(const char*);  // float value for a named key
};
// Directory of parameter items opened from "roadsnd.val".
struct RoadSndParamDir {
    virtual void slot0();
    virtual RoadSndParamItem* getAt(int);
};
typedef struct RoadSndParamItem Item_8020CA3C;
typedef struct RoadSndParamDir Dir_8020CA3C;
#pragma cplusplus reset

/* Road-sound module start-up hook, empty in this build.  The bootstrap init
 * InitGameMenuSubsystems calls it once among the other subsystem starts (just after
 * noopGameMenuInitHook), and its teardown ShutdownGameMenuSubsystems calls the matching empty
 * shutdown hook roadSoundTeardownStub; the third empty hook shutdownRoadSounds is called by
 * teardownTrackResources when it releases the sound/UI state.  Nothing to do here: the
 * road-sound container is built per owner by RoadSnd_createContainer and released by
 * RoadSnd_destroyContainer, so the module keeps no global state to start up. */
/* Road-sound module release hook: empty in this build; containers free themselves via RoadSnd_destroyContainer. */ void roadSoundStartupStub(void) {

}

/* Road-sound module shutdown hook, empty in this build.  It is the twin of
 * the start-up hook roadSoundStartupStub: the bootstrap teardown ShutdownGameMenuSubsystems calls it
 * among the other subsystem stops (between shutdownTipsOverlay and menuShutdownEmptyHook).
 * Nothing to release here -- every road-sound container is destroyed by
 * RoadSnd_destroyContainer through its own vtable, so the module holds no global state. */
/* Road-sound module shutdown hook: empty in this build; containers free themselves via RoadSnd_destroyContainer. */ void roadSoundTeardownStub(void) {

}

/* Road-sound module release hook, empty in this build.  The third of this TU's
 * lifecycle stubs after the start-up hook roadSoundStartupStub and the shutdown hook
 * roadSoundTeardownStub: teardownTrackResources calls it while tearing the sound/UI state down
 * (after releasing the sound block through unloadStreamBank and resetting the
 * mixer through resetSelectedMixer).  Nothing to give back: each road-sound
 * container is destroyed by RoadSnd_destroyContainer through its own vtable, so the
 * module holds no global state to release. */
/* Road-sound module release hook: empty in this build; containers free themselves via RoadSnd_destroyContainer. */ void shutdownRoadSounds(void) {

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma scheduling invalid_target
/* Build the per-owner road-sound container from roadsnd.val: one 0x24-byte entry per "sound" item holds its Sound3D handle, surface type, and surface-scaled speed/volume/pitch values. */ extern "C" void* RoadSnd_createContainer(void* ownerCtx) {
    /* Builds a road-sound container from "roadsnd.val": one 0x24-byte entry per
     * "sound" param item holds its Sound3D handle, surface type and scaled
     * speed/volume/pitch values; the owner context is stored at +4. */
    char* entry;
    char* container;
    int itemIndex;
    RoadSndParamItem* item;
    RoadSndParamDir* paramDir;
    char* owner;
    f32 speedScale;
    int soundId;
    void* sound3d;
    int count;

    container = (char*)operatorNew(0x12C, lbl_8055B5E0);
    if (container != 0) {
        *(char**)container = lbl_8033C650;
        *(void**)(container + 4) = ownerCtx;
        *(int*)(container + 8) = 0;
        paramDir = (RoadSndParamDir*)getValueFile(lbl_8033C660);
        speedScale = lbl_80563300;
        itemIndex = 0;
        while ((item = paramDir->getAt(itemIndex)) != 0) {
            if (strcmp(item->getName(), lbl_8055B5E8) == 0) {
                count = *(int*)(container + 8);
                owner = *(char**)(container + 4);
                *(int*)(container + 8) = count + 1;
                entry = container + count * 0x24;
                soundId = item->getA(lbl_8055B628);
                sound3d = createSound3D(soundId, 4, owner + 0x118, owner + 0x60);
                *(void**)(entry + 0xC) = sound3d;
                if (sound3d == 0 && *(int*)(owner + 0x1EC) == 0) {
                    Abend_Log(lbl_8033C678, soundId);
                }
                *(int*)(entry + 0x10) = item->getB(lbl_8033C66C);
                *(f32*)(entry + 0x14) = speedScale * item->getF(lbl_8055B620);
                *(f32*)(entry + 0x18) = speedScale * item->getF(lbl_8055B618);
                *(f32*)(entry + 0x1C) = speedScale * item->getF(lbl_8055B610);
                *(f32*)(entry + 0x20) = item->getF(lbl_8055B608);
                *(f32*)(entry + 0x24) = item->getF(lbl_8055B600);
                *(f32*)(entry + 0x28) = item->getF(lbl_8055B5F8);
                *(f32*)(entry + 0x2C) = item->getF(lbl_8055B5F0);
            }
            itemIndex++;
        }
        releaseValueFile(paramDir);
    }
    return container;
}
#pragma pop

#pragma cplusplus on
struct Sound3DObj { virtual void release(int); };
static inline void sound3dRelease(void *p, int v) { ((Sound3DObj *)p)->release(v); }
#pragma cplusplus reset
#pragma scheduling invalid_target
/* Road-sound container destructor: install its vtable, release the Sound3D object held by each active 0x24-byte entry, and optionally free the container. */ void *RoadSnd_destroyContainer(void *container, int shouldFree) {
    void *entryPtr;
    int entryIndex;
    if (container != 0) {
        *(void **)container = lbl_8033C650;
        entryPtr = container;
        entryIndex = 0;
        while (entryIndex < *(int *)((char *)container + 8)) {
            void *soundObject = *(void **)((char *)entryPtr + 0xC);
            if (soundObject == 0) {
                goto next;
            }
            if (soundObject == 0) {
                goto next;
            }
            sound3dRelease(soundObject, 1);
        next:
            entryPtr = (char *)entryPtr + 0x24;
            entryIndex++;
        }
        if (shouldFree > 0) {
            fn_80128668(container);
        }
    }
    return container;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Per-frame road-sound update (the container vtable's update slot): walk the container's
 * 0x24-byte entries; for the entry whose surface type matches the surface the truck is
 * currently on (max of the four wheel-surface indices at owner+0x2410, i*0x74 stride),
 * interpolate its volume over the speed window speed1..speed2..speed3 (clamped by the
 * module's hi/lo constants) and its pitch over speed1..speed3, then push volume (x4) to
 * the Sound3D object's +8 and pitch to +4, marking the +0x4D/+0x4E changed flags.
 * Entries on a non-matching surface get stop flags (+0x4A=1, +0x4C=0) instead. */
void RoadSnd_updateContainer(char *container)
{
  char *e;
  int max = 0;
  char *owner = *((char **) (container + 4));
  int i;
  int j;
  int v;
  f32 hi;
  f32 cur;
  f32 scale;
  f32 lo;
    f32 d2;
    f32 d3;
    f32 d2_hi;
    f32 d;
  for (i = 0; i < 4; i++)
  {
    v = *((int *) (owner + 0x2410 + i * 0x74));
    max = (v > max) ? v : max;
  }
  e = container;
  hi = lbl_80563308;
  lo = lbl_8056330C;
  cur = *((f32 *) (owner + 0x25D4));
  scale = lbl_80563304 * ((f32) (*((int *) (owner + 0x2620))));
  for (j = 0; j < (*((int *) (container + 8))); e += 0x24, j++)
  {
    int surf = *((int *) (((char *) surfaceRecAt(max)) + 0x10));
    if (surf == (*((int *) (e + 0x10))))
    {
      char *obj = *((char **) (e + 0xC));
      if (obj != 0)
      {
        f32 a;
        f32 b;
        f32 t;
        f32 t2;
        f32 s = *((f32 *) (e + 0x18));
        if (cur < s)
        {
          f32 base = *((f32 *) (e + 0x14));
          d = *((f32 *) (e + 0x20));
          t = (cur - base) / (s - base);
          t = (hi < t) ? (hi) : (t);
          t = (t > lo) ? (t) : (lo);
          a = lo + (t * (d - lo));
        }
        else
        {
          d = *((f32 *) (e + 0x18));
          d2_hi = *((f32 *) (e + 0x24));
          d2 = *((f32 *) (e + 0x20));
          t = (cur - d) / ((*((f32 *) (e + 0x1C))) - d);
          t = (hi < t) ? (hi) : (t);
          t = (t > lo) ? (t) : (lo);
          a = d2 + (t * (d2_hi - d2));
        }
        {
          d2_hi = *((f32 *) (e + 0x2C));
          d3 = *((f32 *) (e + 0x28));
          t2 = (cur - (*((f32 *) (e + 0x14)))) / ((*((f32 *) (e + 0x1C))) - (*((f32 *) (e + 0x14))));
          t2 = (hi < t2) ? (hi) : (t2);
          t2 = (t2 > lo) ? (t2) : (lo);
          b = d3 + (t2 * (d2_hi - d3));
        }
        *((char *) (obj + 0x4A)) = max * 0;
        *((char *) (obj + 0x4B)) = 1;
        *((char *) (obj + 0x49)) = 1;
        {
          d3 = scale * a;
          obj = *((char **) (e + 0xC));
          if (d3 != (*((f32 *) (obj + 8))))
          {
            *((char *) (obj + 0x4D)) = 1;
            *((f32 *) (obj + 8)) = d3;
          }
          obj = *((char **) (e + 0xC));
          if (b != (*((f32 *) (obj + 4))))
          {
            *((char *) (obj + 0x4E)) = 1;
            *((f32 *) (obj + 4)) = b;
          }
        }
      }
    }
    else
    {
      char *obj = *((char **) (e + 0xC));
      if (obj != 0)
      {
        *((char *) (obj + 0x4A)) = 1;
        *((char *) (obj + 0x4C)) = 0;
      }
    }
  }

}
#pragma pop


