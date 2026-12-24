// Code of main that had no source file yet: decomp.wtf gave it this one.
extern char lbl_8055EA21;
extern float sCurrentGameTime;
__declspec(section ".data") extern float s_floatEpsilon;
extern float lbl_80562CB0, lbl_80562CB4, lbl_80562CB8, lbl_80562CBC, lbl_80562CC0, lbl_80562CC4;
extern int randomInt(int, int);
extern float randFloatInRange(int, float, float);
static inline float WeatherAbs(float x) { return (float)__fabs(x); }
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EA20;
extern char lbl_804874D4[];
extern char lbl_804874B8[];
extern unsigned char lbl_8055EA22;
                                  
extern const float lbl_80562CAC;  /* 0.0f */
extern float lbl_80562CC8;
extern const float lbl_80562CCC;  /* 0.25f: rain-spell scale on the rain volume */
extern const float lbl_80562CD0;  /* 0.1f: rain-spell scale on the rain volume */
extern const float lbl_80562CD4;  /* 0.15f: thunder scale on the rain volume */
void stepWeatherSounds(void);
extern const char gRainSfxName[];
extern const char gThunderSfxName[];
int *getWeatherState(void);
void *createSoundObject(const char *, int);

/* WeatherState::precipType, from the "precip" text. */
#define PRECIP_NONE 0
#define PRECIP_RAIN 1
#define PRECIP_SNOW 2

/* Weather state block: cleared by clearWeatherState, filled by loadWeatherState and handed
 * out by getWeatherState. */
typedef struct WeatherState {
    int precipType;               /* 0x00: PRECIP_* */
    unsigned char isNight;        /* 0x04: the "is_night" value */
    int fogColor;                 /* 0x08: 0xFFRRGGBB */
    float fogStart;               /* 0x0C: "start" */
    float fogStop;                /* 0x10: "stop" */
    float fogDensity;             /* 0x14: "density" */
    unsigned char fogActive;      /* 0x18: the object had a "fog" group */
} WeatherState;

#define gWeatherState  lbl_804874D4 /* the WeatherState above */
#define gWeatherLoaded lbl_8055EA20 /* 0: reload the parameters next time */
#define gLightningOn   lbl_8055EA22 /* lightning flashes with this weather */
#define gForceWeather  lbl_8055EA21 /* set to force an immediate weather change */

#pragma scheduling invalid_target
/* Clear the level's weather state and the lightning flag: no precipitation, not night, no fog. */
/* Clear the level's weather state and the lightning flag: no precipitation, not night, no fog. */ void clearWeatherState(void) {
    *(volatile int *)gWeatherState = PRECIP_NONE;
    *((volatile char *)gWeatherState + 0x18) = 0;
    *((volatile char *)gWeatherState + 4) = 0;
    gLightningOn = 0;
}
#pragma scheduling on
extern void *findParamObject(const char *);
extern int stricmp(const char *, const char *);
extern unsigned char lbl_8055AE60, lbl_8055AE68, lbl_8055AE6C, lbl_8055AE74, lbl_8055AE7C, lbl_8055AE84, lbl_8055AE8C, lbl_8055AE94, lbl_8055AE9C, lbl_8055AEA8;
extern unsigned char lbl_80339860[], lbl_8033986C[];
extern float lbl_80562CA8;

/* Keys of the level's weather parameters, read out of the parameter archive by
 * loadWeatherState (pooled string literals). */
#define KEY_WEATHER     lbl_8055AE60 /* "weather": the archive object */
#define KEY_FOG         lbl_8055AE68 /* "fog": its value group */
#define KEY_PRECIP      lbl_8055AE6C /* "precip" */
#define VAL_PRECIP_NONE lbl_8055AE74 /* "none" */
#define VAL_PRECIP_RAIN lbl_8055AE7C /* "rain" */
#define VAL_PRECIP_SNOW lbl_8055AE84 /* "snow" */
#define KEY_COLOR       lbl_8055AE8C /* "color" */
#define KEY_START       lbl_8055AE94 /* "start" */
#define KEY_STOP        lbl_8055AE9C /* "stop" */
#define KEY_DENSITY     lbl_8055AEA8 /* "density" */
#define KEY_LIGHTNING   lbl_80339860 /* "lightning" */
#define KEY_IS_NIGHT    lbl_8033986C /* "is_night" */

/* A sound the game plays through the sound manager: the "Sound" pool class of
 * text_802062E8.cpp, which createSoundObject makes.  The flags at +0x48 are requests
 * the manager carries out on the sound it holds on the next pass -- the same
 * ones the Sound3D class beside it has. */
typedef struct Sound {
    void *vtable;                 /* 0x00 */
    char pad04[0x48 - 0x04];
    unsigned char muted;          /* 0x48: keep it silent */
    unsigned char playPending;    /* 0x49: start it on the next pass */
    unsigned char releasePending; /* 0x4A: give its voices back */
    unsigned char loop;           /* 0x4B: play it looping rather than once */
    unsigned char releaseOnce;    /* 0x4C: give its voices back once */
} Sound;

/* The level's rain-and-thunder sound state.  startWeatherSounds starts it from the
 * weather's lightning flag, loadWeatherSounds loads the two sounds and releaseWeatherSounds
 * hands them back; stepWeatherSounds steps it once a frame while `mode` is up, and
 * applyWeatherCarFloats hands the rained-off loudness at +0x04 to the tracks. */
typedef struct WeatherSound {
    int mode;             /* 0x00: 0 off, 1 quiet, 2 rain spell, 3 a clap is due */
    float volume;         /* 0x04: eased toward `targetVolume` every frame */
    float targetVolume;   /* 0x08: the loudness the rain is being brought to */
    float strikeAt;       /* 0x0C: time the thunderclap is due, -1.0f for none */
    float spellTime;      /* 0x10: how long the current rain spell lasts */
    Sound *rain;          /* 0x14: the "rain.sfx" loop, on a raining level only */
    Sound *thunder;       /* 0x18: the "thunder.sfx" one-shot */
} WeatherSound;

#define gWeatherSound lbl_804874B8 /* the WeatherSound above */
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma inline_depth(0)
/* Reads the level's "weather" object out of the parameter archive and fills the
 * weather state block with it: what precipitation falls, whether lightning
 * flashes with it, whether it is night, and the "fog" group's colour, start,
 * stop and density.  getWeatherState calls it the first time the weather is asked
 * for, and invalidateWeatherParameters/markWeatherParametersStale clear gWeatherLoaded to make it run again. */
extern "C" int loadWeatherState(void) {
 struct Vec3 { float x,y,z; };
 /* A named group of values inside the parameter object.  This ABI keeps the
  * two destructor slots first, so the first method declared here is the one at
  * vtable+0x8. */
 struct ParamGroup {
 virtual void method_0x8(); virtual void method_0xC(); virtual void method_0x10(); virtual void method_0x14(); virtual void method_0x18(); virtual void method_0x1C(); virtual void method_0x20();
 virtual float get(const char *key); virtual void method_0x28(); virtual void method_0x2C(); virtual void method_0x30();
 virtual Vec3 vector(const char *key); /* returns the three floats in a hidden buffer */
 };
 /* The archive object itself, found by name; hands out its groups and values. */
 struct ParamObject {
 virtual void method_0x8(); virtual int has(const char *key); virtual void method_0x10(); virtual void method_0x14();
 virtual char *text(const char *key, const char *fallback);
 virtual void method_0x1C(); virtual void method_0x20(); virtual void method_0x24(); virtual void method_0x28();
 virtual int flag(const char *key); virtual int val(const char *key, int fallback);
 virtual void method_0x34(); virtual void method_0x38(); virtual void method_0x3C(); virtual void method_0x40(); virtual void method_0x44(); virtual void method_0x48(); virtual void method_0x4C(); virtual void method_0x50(); virtual void method_0x54(); virtual void method_0x58();
 virtual ParamGroup *child(const char *name);
 };
 ParamObject *weather; ParamGroup *fog; char *precip; int r,g,b, clamped, scaled;
 clearWeatherState();
 if (findParamObject((const char *)&KEY_WEATHER) != 0) {
  weather=(ParamObject *)findParamObject((const char *)&KEY_WEATHER);
  fog=weather->child((const char *)&KEY_FOG);
  precip=weather->text((const char *)&KEY_PRECIP,(const char *)&VAL_PRECIP_NONE);
  if(stricmp(precip,(const char *)&VAL_PRECIP_RAIN)==0) ((WeatherState *)gWeatherState)->precipType=PRECIP_RAIN;
  else if(stricmp(precip,(const char *)&VAL_PRECIP_SNOW)==0) ((WeatherState *)gWeatherState)->precipType=PRECIP_SNOW;
  { int lightning;
  if(weather->has((const char *)KEY_LIGHTNING)!=0)
   lightning=weather->flag((const char *)KEY_LIGHTNING);
  else lightning=(((WeatherState *)gWeatherState)->precipType==PRECIP_RAIN);
  gLightningOn=lightning;
  }
  ((WeatherState *)gWeatherState)->isNight=weather->val((const char *)KEY_IS_NIGHT,0);
  if(fog) {
   const Vec3 &color = fog->vector((const char *)&KEY_COLOR);
   /* Each channel is 255.0f * the colour, clamped to 0..255; x & ((-x & ~x) >>
    * 31) is the branchless max(x, 0). */
   scaled=(int)(lbl_80562CA8*color.x); clamped=scaled&((-scaled&~scaled)>>31); r = clamped < 255 ? clamped : 255;
   scaled=(int)(lbl_80562CA8*color.y); clamped=scaled&((-scaled&~scaled)>>31); g = clamped < 255 ? clamped : 255;
   scaled=(int)(lbl_80562CA8*color.z); clamped=scaled&((-scaled&~scaled)>>31); b = clamped < 255 ? clamped : 255;
   ((WeatherState *)gWeatherState)->fogColor=((r & 255)<<16)|0xff000000|((g & 255)<<8)|(b & 255);
   ((WeatherState *)gWeatherState)->fogStart=fog->get((const char *)&KEY_START);
   ((WeatherState *)gWeatherState)->fogStop=fog->get((const char *)&KEY_STOP);
   ((WeatherState *)gWeatherState)->fogDensity=fog->get((const char *)&KEY_DENSITY);
   ((WeatherState *)gWeatherState)->fogActive=1;
  }
 }
 gWeatherLoaded=1;
}
#pragma pop
extern float __fabsf(float);
extern double __fabs(double);
#pragma scheduling invalid_target
#pragma push
#pragma processor 750
/* Steps the rain/thunder sound state each frame: picks a new rain spell or thunderclap
 * time, eases the volume toward its target, and asks the thunder sound to play at the
 * scheduled instant. The force flag makes the change happen immediately. */
/* Steps the rain/thunder sound state each frame, easing rain volume and triggering thunder at its scheduled time. */ void stepWeatherSounds(void) {
    float currentTime = sCurrentGameTime;
    char *sound = gWeatherSound;
    int zero = 0;

    if (randomInt(4, 0x12C) == 0 || (unsigned char)gForceWeather != 0) {
        if (*(int *)sound == 1 || (unsigned char)gForceWeather != 0) {
            if (randomInt(4, 0xA) < 6 || (unsigned char)gForceWeather != 0) {
                *(int *)sound = 2;
                *(float *)(sound + 0x10) = randFloatInRange(4, lbl_80562CAC, lbl_80562CB0);
            } else {
                *(int *)sound = 3;
                *(float *)(sound + 0xC) = currentTime + randFloatInRange(4, lbl_80562CB4, lbl_80562CB8);
            }
            *(float *)(sound + 8) = randFloatInRange(4, lbl_80562CB8, lbl_80562CBC);
        } else if (*(float *)(sound + 4) > *(float *)(sound + 8)) {
            *(float *)(sound + 8) = randFloatInRange(4, *(float *)(sound + 4), lbl_80562CC0);
        }
    }

    gForceWeather = zero;
    if (*(int *)sound != 1) {
        if (WeatherAbs(*(float *)(sound + 4) - *(float *)(sound + 8)) < lbl_80562CC4) {
            if (WeatherAbs(*(float *)(sound + 8)) <= s_floatEpsilon) {
                goto set_mode;
            }
            *(float *)(sound + 8) = lbl_80562CAC;
            goto after_mode;
        set_mode:
            *(int *)sound = 1;
        after_mode:
            ;
        }
        *(float *)(sound + 4) =
            *(float *)(sound + 4) +
            lbl_80562CB4 * (*(float *)(sound + 8) - *(float *)(sound + 4));
    }

    if (*(void **)(gWeatherSound + 0x18) != 0 &&
        *(float *)(sound + 0xC) > lbl_80562CAC &&
        currentTime > *(float *)(sound + 0xC)) {
        unsigned char *thunder = *(unsigned char **)(gWeatherSound + 0x18);
        if (thunder[0x19] != 0) {
            thunder[0x4C] = 1;
            thunder[0x4A] = 0;
        } else {
            thunder[0x49] = 1;
            thunder[0x4B] = 0;
            thunder[0x4A] = 0;
        }
        *(float *)(sound + 0xC) = lbl_80562CC8;
    }
}
#pragma pop
#pragma scheduling on
/* Mark the weather parameters stale: clear gWeatherLoaded so loadWeatherState re-reads the level's weather on the next update (called from the physics module init). */ void invalidateWeatherParameters(void) {
    /* Mark the weather parameters as stale so they get reloaded next time. */
    gWeatherLoaded = 0;
}

void markWeatherParametersStale(void) {
    /* Clear gWeatherLoaded so the level's weather parameters are reloaded
       on the next weather update (called when the physics module shuts down). */
    gWeatherLoaded = 0;
}

/* If the level's weather is rain, load the rain loop and the thunder one-shot
 * into the level's weather-sound block. */
void loadWeatherSounds(void) {
    if (((WeatherState *)getWeatherState())->precipType == PRECIP_RAIN) {
        ((WeatherSound *)gWeatherSound)->rain = createSoundObject(gRainSfxName, 2);
        ((WeatherSound *)gWeatherSound)->thunder = createSoundObject(gThunderSfxName, 2);
    }
}

#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void releaseWeatherSounds(void) {
    /* Hand the level's rain and thunder sounds back to the sound manager:
     * destroy each through its deleting virtual destructor, then clear its
     * WeatherSound slot so it cannot be released twice. */
    struct DeletableSound {
        virtual ~DeletableSound();
    };
    DeletableSound *soundToRelease;

    soundToRelease = (DeletableSound *)((WeatherSound *)&gWeatherSound)->thunder;
    if (soundToRelease != 0) {
        delete soundToRelease;
        ((WeatherSound *)&gWeatherSound)->thunder = 0;
    }

    soundToRelease = (DeletableSound *)((WeatherSound *)&gWeatherSound)->rain;
    if (soundToRelease != 0) {
        delete soundToRelease;
        ((WeatherSound *)&gWeatherSound)->rain = 0;
    }
}
#pragma pop
/* Start the rain/thunder sound state from the level's lightning flag: quiet mode
 * when lightning is on, zeroed rain volume/target and no thunderclap due. */
void startWeatherSounds(void) {
    int lightningFlag = gLightningOn;
    ((WeatherSound *)gWeatherSound)->volume = lbl_80562CAC;
    ((WeatherSound *)gWeatherSound)->mode = (-lightningFlag | lightningFlag) >> 31 & 1;
    ((WeatherSound *)gWeatherSound)->targetVolume = lbl_80562CAC;
    ((WeatherSound *)gWeatherSound)->strikeAt = lbl_80562CC8;
}

extern int loadWeatherState(void);
extern void stepWeatherSounds(void);
/* Once per frame of play: ask the level's rain loop to keep running (the
 * weather's own loudness is applied to it elsewhere), and, on a level whose
 * weather has lightning, step the rain/thunder volume machine. */
/* Each frame: keep the rain loop playing, and step the weather sound machine when weather is on. */ void advanceWeatherSounds(void) {
    Sound *rainSound = *(Sound **)(gWeatherSound + 0x14);
    if (rainSound != 0) {
        rainSound->releasePending = 0;
        rainSound->loop = 1;
        rainSound->playPending = 1;
    }
    if (((WeatherSound *)gWeatherSound)->mode != 0)
        stepWeatherSounds();
}

#pragma push
#pragma cplusplus on
/* Copy the weather-driven floats into every active car slot of the race-state
 * buffer: slots are 0xE0 bytes each starting at +0x04 and the active count sits
 * at +0x394.  In a rain spell (+0xD4/+0xD8 scale the rain volume, +0xDC gets the
 * spell's duration), with a clap due (+0xD8 scales the rain volume), and zero
 * otherwise.  updateRaceStateBuffer calls it once per frame. */
extern "C" void applyWeatherCarFloats(void *raceState) {
    char *car = (char *)raceState + 4;
    int i;
    for (i = 0; i < *(int *)((char *)raceState + 0x394); car += 0xE0, i++) {
        switch (*(int *)&lbl_804874B8) {
        case 2:
            *(float *)(car + 0xD4) = lbl_80562CCC * *(float *)((char *)&lbl_804874B8 + 4);
            *(float *)(car + 0xD8) = lbl_80562CD0 * *(float *)((char *)&lbl_804874B8 + 4);
            *(float *)(car + 0xDC) = *(float *)((char *)&lbl_804874B8 + 0x10);
            break;
        case 3:
            *(float *)(car + 0xD4) = lbl_80562CAC;
            *(float *)(car + 0xD8) = lbl_80562CD4 * *(float *)((char *)&lbl_804874B8 + 4);
            *(float *)(car + 0xDC) = lbl_80562CAC;
            break;
        default:
            *(float *)(car + 0xD4) = lbl_80562CAC;
            *(float *)(car + 0xD8) = lbl_80562CAC;
            *(float *)(car + 0xDC) = lbl_80562CAC;
            break;
        }
    }
}
#pragma pop
/* Return the weather state block, loading the level's weather parameters on first use. */ int *getWeatherState(void) {
    /* Return the weather state, loading the level's weather parameters on first use. */
    if ((unsigned char)gWeatherLoaded == 0)
        loadWeatherState();
    return (int *)&gWeatherState;
}

extern char lbl_8055EA21;
extern float sCurrentGameTime;
extern float s_floatEpsilon;
extern float lbl_80562CB0, lbl_80562CB4, lbl_80562CB8, lbl_80562CBC, lbl_80562CC0, lbl_80562CC4;
extern int randomInt(int, int);
extern float randFloatInRange(int, float, float);
/* Ask for an immediate weather change: the weather step clears gForceWeather on its
   next update and picks a new weather mode without waiting for the usual conditions. */
void forceWeatherRefresh(void) {
    gForceWeather = 1;
}
typedef struct { int pad0; float x; float y; float z; char pad10[4]; void *p14; void *p18; } Obj;
