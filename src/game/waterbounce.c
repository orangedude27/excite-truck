// waterbounce — water bounce sfx ("waterbounce.sfx").
// Recovered TU window 0x8020DE74..0x8020F3AC+thunk (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord55EEA8 (+ .ctors slot 0x802ED3A4) remains in
// auto/text_8020F3AC_.c pending a promotion pass.
#include "types.h"

// One truck's sound effects. CarSound_create() creates the sounds named below --
// createSound3D() makes the 3D ones, createSoundDash() the dashboard ones -- and
// its destructor releases them again. The race-only sounds stay null in
// the other modes.
typedef struct CarSound {
    void *vtable;         // at 0x0, this class's vtable, carSoundVtable:
                          // +0x8 destructor CarSound_destroy, +0xC per-frame update
                          // fn_8020E598, then one handler per sound -- +0x10..+0x30
                          // and +0x30 re-arm or set the volume of a sound, +0x34
                          // CarSound_ResetEmpty is empty and +0x38 CarSound_RequestInvulnerable raises flag72
    void *owner;          // at 0x4, the object this sound set was made for
    void *backfire;       // at 0x8, "backfire.sfx"
    void *lastBoost;      // at 0xC, the boost sound created last
    void *boosts[2];      // at 0x10, "boost1.sfx" and "boost2.sfx"
    void *boostManual;    // at 0x18, "boost_manual.sfx"
    void *carGnd1;        // at 0x1C, "car_gnd1.sfx"
    void *badland;        // at 0x20, "badland.sfx"
    void *niceLand;       // at 0x24, "niceland.sfx"
    void *waterBounce;    // at 0x28, "waterbounce.sfx"
    void *boostTurboTap;  // at 0x2C, "boost_turbotap.sfx"
    void *airtime;        // at 0x30, "airtime.sfx"
    void *waterDrive;     // at 0x34, "waterdrive.sfx"
    void *waterIn;        // at 0x38, "water_in.sfx"
    void *waterOut;       // at 0x3C, "water_out.sfx"
    void *dirtSkid;       // at 0x40, "dirtskid.sfx"
    void *waterSink;      // at 0x44, "watersink.sfx"
    void *heatBeep;       // at 0x48, "heatbeep.sfx"
    void *overheat;       // at 0x4C, "overheat.sfx"
    void *overheatStart;  // at 0x50, "overheat_start.sfx"
    void *invulnerable;   // at 0x54, "invulnerable.sfx"
    u8 flags58;
    u8 pad59[3];
    u32 boostCount;       // at 0x5C, how many of boosts[] were created
    float value60;
    float value64;
    float value68;
    float value6c;
    u8 flag70;
    u8 flag71;
    u8 flag72;
    u8 pad73;
} CarSound;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80563368;
extern float lbl_80563370;
extern float lbl_805633DC;
extern float lbl_805633F4;
extern float lbl_805633F8;
extern float lbl_805633FC;

#pragma scheduling invalid_target
#pragma cplusplus on
// A sound the car owns: createSound3D() makes the "Sound3D" ones and
// createSoundDash() the "SoundDash" ones. Their first virtual -- the destructor
// slot of the vtable -- tears the sound down, and a flag of one frees it.
struct Sound {
    virtual void release(s32 deleteSound);
    virtual void v1();
    virtual void v2();
};
extern void *carSoundVtable[];
extern "C" void fn_80128668(void *);
extern "C" void *operatorNew(int, const char *);
extern "C" void *createSound3D(const char *, int, void *, void *);
extern "C" void *createSoundDash(const char *, int, void *, int);
extern "C" int boundedSprintf(char *, int, const char *, ...);
extern "C" void *getVehicleByNumber(s32);
extern "C" void *memset(void *, int, unsigned int);
extern const char lbl_8033C7A0[];
extern const char carSoundTag;
extern float lbl_8056336C;
extern "C" void *CarSound_create(void *arg0);
#pragma push
#pragma processor 750
#pragma cplusplus reset
#pragma use_lmw_stmw off
#pragma optimize_for_size off
#pragma opt_strength_reduction off
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Build a car's sound set: allocate a CarSound (tag "carsnd"), install its
 * vtable, then create the 3D effect sounds positioned between the car's left
 * (+0x118) and right (+0x60) emitters, the two boost sounds picked by
 * lastBoost/boostCount, and -- in race mode (the car's mode tag at +0x10 is
 * 'PCAR') -- the extra landing/manual-boost sounds and the dashboard warning
 * sounds.  Every created sound gets the car's sound group at +0x10 and, where a
 * minimum volume applies, has its volume raised.  Returns the new sound set. */
void *CarSound_create(void *car) {
    char soundName[0x20];
    CarSound *sound;
    void *posRight;
    s32 isRace;
    void *posLeft;
    void *busGroup;
    u32 i;
    u32 slotOffset;
    CarSound *boostSlot;
    void *handle;
    u32 raceVehicleFlag;

    sound = (CarSound *)operatorNew(0x74, (const char *)&carSoundTag);
    if (sound != 0) {
        sound->vtable = carSoundVtable;
        sound->owner = car;
        posLeft = (u8 *)car + 0x118;
        posRight = (u8 *)car + 0x60;
        busGroup = *(void **)((u8 *)car + 0x1ec);
        isRace = *(u32 *)((u8 *)car + 0x10) == 0x50434152; /* 'PCAR': race mode */

        if (isRace != 0) {
            sound->waterBounce = createSound3D("waterbounce.sfx", 5, posLeft, posRight);
            sound->airtime = createSound3D("airtime.sfx", 8, posLeft, posRight);
        } else {
            sound->waterBounce = 0;
            sound->airtime = 0;
        }
        sound->backfire = createSound3D("backfire.sfx", 5, posLeft, posRight);
        sound->boostCount = 0;
        memset(sound->boosts, 0, 8);
        sound->lastBoost = 0;

        for (i = 0, slotOffset = 0; i < 2; i++, slotOffset += 4) {
            boundedSprintf(soundName, 0x20, "boost%d.sfx", i + 1);
            boostSlot = (CarSound *)((u8 *)sound + slotOffset);
            boostSlot->boosts[0] = createSound3D(soundName, 5, posLeft, posRight);
            if (boostSlot->boosts[0] == 0) break;
            *(void **)((u8 *)boostSlot->boosts[0] + 0x10) = busGroup;
            handle = boostSlot->boosts[0];
            if (1.0f != *(float *)((u8 *)handle + 4)) {
                *(u8 *)((u8 *)handle + 0x4e) = 1;
                *(float *)((u8 *)handle + 4) = 1.0f;
            }
            sound->lastBoost = boostSlot->boosts[0];
            sound->boostCount += 1;
        }

        if (isRace != 0) sound->boostManual = createSound3D("boost_manual.sfx", 5, posLeft, posRight);
        else sound->boostManual = 0;
        handle = sound->backfire;
        if (handle != 0) {
            *(void **)((u8 *)handle + 0x10) = busGroup;
            handle = sound->backfire;
            if (2.0f != *(float *)((u8 *)handle + 4)) {
                *(u8 *)((u8 *)handle + 0x4e) = 1;
                *(float *)((u8 *)handle + 4) = 2.0f;
            }
        }
        handle = sound->waterBounce;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;
        handle = sound->airtime;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;

        if (isRace != 0) sound->carGnd1 = createSound3D("car_gnd1.sfx", 5, posLeft, posRight);
        else sound->carGnd1 = 0;
        sound->badland = createSound3D("badland.sfx", 5, posLeft, posRight);
        sound->waterDrive = createSound3D("waterdrive.sfx", 5, posLeft, posRight);
        if (isRace != 0) {
            sound->waterIn = createSound3D("water_in.sfx", 5, posLeft, posRight);
            sound->waterOut = createSound3D("water_out.sfx", 5, posLeft, posRight);
        } else {
            sound->waterIn = 0;
            sound->waterOut = 0;
        }
        handle = sound->waterDrive;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;
        handle = sound->waterIn;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;
        handle = sound->waterOut;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;
        handle = createSound3D("dirtskid.sfx", 5, posLeft, posRight);
        sound->dirtSkid = handle;
        if (handle != 0) *(void **)((u8 *)handle + 0x10) = busGroup;

        if (isRace != 0) {
            sound->niceLand = createSound3D("niceland.sfx", 5, posLeft, posRight);
            sound->boostTurboTap = createSound3D("boost_turbotap.sfx", 5, posLeft, posRight);
            sound->heatBeep = createSoundDash("heatbeep.sfx", 1, busGroup, 2);
            sound->overheat = createSoundDash("overheat.sfx", 1, busGroup, 2);
            sound->overheatStart = createSoundDash("overheat_start.sfx", 1, busGroup, 2);
            sound->waterSink = createSoundDash("watersink.sfx", 1, busGroup, 0);
            sound->invulnerable = createSoundDash("invulnerable.sfx", 1, busGroup, 0);
        } else {
            sound->niceLand = 0;
            sound->boostTurboTap = 0;
            sound->heatBeep = 0;
            sound->overheat = 0;
            sound->overheatStart = 0;
            sound->waterSink = 0;
            sound->invulnerable = 0;
        }
        sound->value60 = 0.0f;
        sound->flag70 = 0;
        sound->value64 = 0.0f;
        sound->value68 = 0.0f;
        sound->value6c = 0.0f;
        sound->flags58 = 0;
        sound->flag72 = 0;
        handle = getVehicleByNumber(*(s32 *)((u8 *)car + 0x25c));
        raceVehicleFlag = (*(u32 *)((u8 *)handle + 0xa0) >> 2) & 1;
        sound->flag71 = raceVehicleFlag;
    }
    return sound;
}
#pragma pop
// The "carsnd" object's deleting destructor: releases every sound
// CarSound_create() created for the truck and, when deleteMemory is positive,
// frees the object itself. The vtable goes back first, so a sound torn down
// from here sees the object as dead.
/* Deleting destructor: install the vtable, release all sounds created by CarSound_create, then free the object when deleteMemory > 0. */ extern "C" void *CarSound_destroy(CarSound *snd, s32 deleteFlag) {
    void *sound;
    u8 *boostSlot;
    u32 i;
    if (snd != 0) {
        sound = snd->backfire;
        snd->vtable = carSoundVtable;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        boostSlot = (u8 *)snd;
        i = 0;
        do {                        // the two boost sounds
            sound = *(void **)(boostSlot + 0x10);
            if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
            boostSlot += 4;
            i++;
        } while (i < 2);
        sound = snd->boostManual;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->waterBounce;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->airtime;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->carGnd1;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->badland;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->niceLand;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->boostTurboTap;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->heatBeep;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->overheat;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->overheatStart;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->waterSink;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->waterDrive;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->waterIn;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->waterOut;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->dirtSkid;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        sound = snd->invulnerable;
        if (sound != 0) { if (sound != 0) ((Sound *)sound)->release(1); }
        if (deleteFlag > 0) fn_80128668(snd);
    }
    return snd;
}

extern float s_floatEpsilon;
extern float sCurrentGameTime;
extern float lbl_80563374;
extern float lbl_80563378;
extern float lbl_8056337C;
extern float lbl_80563380;
extern float lbl_80563384;
extern float lbl_80563388;
extern float lbl_8056338C;
extern float lbl_80563390;
extern float lbl_80563394;
extern float lbl_80563398;
extern float lbl_8056339C;
extern float lbl_805633A0;
extern float lbl_805633A4;
extern float lbl_805633A8;
extern float lbl_805633AC;
extern float lbl_805633B0;
extern float lbl_805633B4;
extern float lbl_805633B8;
extern float lbl_805633BC;
extern float lbl_805633C0;
extern float lbl_805633C4;
extern float lbl_805633C8;
extern float lbl_805633CC;
extern float lbl_805633D0;
extern float lbl_805633D4;
extern float lbl_805633D8;
extern float lbl_805633E0;
extern float lbl_805633E4;
extern float lbl_805633E8;
extern float lbl_805633EC;
extern float lbl_805633F0;
extern int randomInt(int);
extern float QueryGroundHeightAtXZ(void *, float, float);
extern int getActiveRacerCount(void);
extern int getMenuHoldsGamePrevFrame(void);
extern int hasSelectedTrackMusicSong(void);
extern int hasNoSelectedTrackMusicSong(void);
extern void setMusicFadeTarget(float);
extern int isSplashSystemActive(void);
extern float getWaterSurfaceY(float, float);
extern float PSVECMag(void *);
extern float PSVECDotProduct(void *, void *);
extern double fabs(double);
#pragma push
#pragma small_data off
extern "C" float s_floatEpsilon;
#pragma pop
extern "C" float sCurrentGameTime;
extern "C" float lbl_80563368;
extern "C" float lbl_80563370;
extern "C" float lbl_80563374;
extern "C" float lbl_80563378;
extern "C" float lbl_8056337C;
extern "C" float lbl_80563380;
extern "C" float lbl_80563384;
extern "C" float lbl_80563388;
extern "C" float lbl_8056338C;
extern "C" float lbl_80563390;
extern "C" float lbl_80563394;
extern "C" float lbl_80563398;
extern "C" float lbl_8056339C;
extern "C" float lbl_805633A0;
extern "C" float lbl_805633A4;
extern "C" float lbl_805633A8;
extern "C" float lbl_805633AC;
extern "C" float lbl_805633B0;
extern "C" float lbl_805633B4;
extern "C" float lbl_805633B8;
extern "C" float lbl_805633BC;
extern "C" float lbl_805633C0;
extern "C" float lbl_805633C4;
extern "C" float lbl_805633C8;
extern "C" float lbl_805633CC;
extern "C" float lbl_805633D0;
extern "C" float lbl_805633D4;
extern "C" float lbl_805633D8;
extern "C" float lbl_805633DC;
extern "C" float lbl_805633E0;
extern "C" float lbl_805633E4;
extern "C" float lbl_805633E8;
extern "C" float lbl_805633EC;
extern "C" float lbl_805633F0;
extern "C" int randomInt(int);
extern "C" float QueryGroundHeightAtXZ(void *, float, float);
extern "C" int getActiveRacerCount(void);
extern "C" int getMenuHoldsGamePrevFrame(void);
extern "C" int hasSelectedTrackMusicSong(void);
extern "C" int hasNoSelectedTrackMusicSong(void);
extern "C" void setMusicFadeTarget(float);
extern "C" int isSplashSystemActive(void);
extern "C" float getWaterSurfaceY(float, float);
extern "C" float PSVECMag(void *);
extern "C" float PSVECDotProduct(void *, void *);
extern "C" double fabs(double);
#pragma processor 750
extern "C" void fn_8020E598(void *arg0) {
    void *truck;
void *__repair_phase_truck;
    void *s54;
    void *s48;
    void *s0c;
    void *s18;
    void *s30;
    void *s4c;
    void *s34;
    void *s38;
    void *s3c;
    void *s40;
    float f31;
    float f30;
    float v;
    float t;
    float t2;
    float nvx, nvy, nvz, mag, inv;
    float outx, outy;
    int eq;
    int r28flag;
    int want;
    
    char *p;
    truck = *(void **)((char *)arg0 + 4);
    s54 = *(void **)((char *)arg0 + 0x54);
    if (s54 != 0) {
        int isSet = 0;
        if (*(unsigned char *)((char *)arg0 + 0x71) == 0 && *(unsigned char *)((char *)arg0 + 0x72) != 0)
            isSet = 1;
        if (isSet != 0) {
            if (*(unsigned char *)((char *)arg0 + 0x58) != 0) {
                *(unsigned char *)((char *)s54 + 0x4A) = 1;
                *(unsigned char *)((char *)s54 + 0x4C) = 0;
                *(unsigned char *)((char *)arg0 + 0x58) = 0;
            } else {
                *(unsigned char *)((char *)s54 + 0x49) = 1;
                *(unsigned char *)((char *)s54 + 0x4B) = 0;
                *(unsigned char *)((char *)s54 + 0x4A) = 0;
                *(unsigned char *)((char *)arg0 + 0x58) = 1;
                *(unsigned char *)((char *)arg0 + 0x72) = 0;
            }
        } else {
            int eq0 = (*(float *)((char *)truck + 0x25BC) > s_floatEpsilon);
            if (eq0 == 0) {
                *(unsigned char *)((char *)arg0 + 0x58) = 0;
                s54 = *(void **)((char *)arg0 + 0x54);
                *(unsigned char *)((char *)s54 + 0x4A) = 1;
                *(unsigned char *)((char *)s54 + 0x4C) = 0;
            }
        }
    }
    s48 = *(void **)((char *)arg0 + 0x48);
    if (s48 != 0) {
        float base;
        if (*(unsigned char *)((char *)truck + 0x259C) == 0)
            base = lbl_80563374;
        else
            base = lbl_80563378;
        t = (*(float *)((char *)truck + 0x25A0) - base) / ((lbl_8056337C + base) - base);
        v = lbl_80563368;
        v = (v < t) ? v : t;
        v = (v > lbl_80563370) ? v : lbl_80563370;
        t2 = lbl_80563380;
        t = (lbl_80563370 + (v * lbl_80563368)) - *(float *)((char *)arg0 + 0x6C);
        t2 = (t2 < t) ? t2 : t;
        t2 = (t2 > lbl_80563384) ? t2 : lbl_80563384;
        t = *(float *)((char *)arg0 + 0x6C) + t2;
        *(float *)((char *)arg0 + 0x6C) = t;
        if (t > lbl_80563388) {
            if (t != *(float *)((char *)s48 + 8)) {
                *(unsigned char *)((char *)s48 + 0x4D) = 1;
                *(float *)((char *)s48 + 8) = t;
            }
            s48 = *(void **)((char *)arg0 + 0x48);
            *(unsigned char *)((char *)s48 + 0x4A) = 0;
            *(unsigned char *)((char *)s48 + 0x4B) = 1;
            *(unsigned char *)((char *)s48 + 0x49) = 1;
        } else {
            s48 = *(void **)((char *)arg0 + 0x48);
            *(unsigned char *)((char *)s48 + 0x4A) = 1;
            *(unsigned char *)((char *)s48 + 0x4C) = 0;
        }
    }
    s0c = *(void **)((char *)arg0 + 0x0C);
    if (s0c != 0) {
        eq = (*(float *)((char *)truck + 0x258C) == lbl_8056338C);
        if (eq != 0) {
            *(float *)((char *)arg0 + 0x64) = lbl_80563368;
        } else {
            float t_a1;
            float v_a1;
            v_a1 = lbl_80563370;
            t_a1 = *(float *)((char *)arg0 + 0x64) - lbl_80563390;
            v_a1 = (v_a1 > t_a1) ? v : t_a1;
            *(float *)((char *)arg0 + 0x64) = v_a1;
        }
        if ((eq != 0) || (*(float *)((char *)arg0 + 0x64) > lbl_8056338C)) {
            if (*(unsigned char *)((char *)s0c + 0x19) == 0) {
                char *rr = (char *)arg0;
                int jj = 0;
                void *tt;
                while (jj < *(int *)((char *)arg0 + 0x5C)) {
                    tt = *(void **)(rr + 0x10);
                    rr += 4;
                    jj++;
                    *(unsigned char *)((char *)tt + 0x4A) = 1;
                    *(unsigned char *)((char *)tt + 0x4C) = 0;
                }
                *(void **)((char *)arg0 + 0x0C) = *(void **)((char *)arg0 + (randomInt(6) * 4) + 0x10);
            }
            s0c = *(void **)((char *)arg0 + 0x0C);
            t = *(float *)((char *)arg0 + 0x64);
            if (t != *(float *)((char *)s0c + 8)) {
                *(unsigned char *)((char *)s0c + 0x4D) = 1;
                *(float *)((char *)s0c + 8) = t;
            }
            if (lbl_80563368 != *(float *)((char *)s0c + 4)) {
                *(unsigned char *)((char *)s0c + 0x4E) = 1;
                *(float *)((char *)s0c + 4) = lbl_80563368;
            }
            s0c = *(void **)((char *)arg0 + 0x0C);
            *(unsigned char *)((char *)s0c + 0x4A) = 0;
            *(unsigned char *)((char *)s0c + 0x4B) = 1;
            *(unsigned char *)((char *)s0c + 0x49) = 1;
        } else {
            s0c = *(void **)((char *)arg0 + 0x0C);
            *(unsigned char *)((char *)s0c + 0x4A) = 1;
            *(unsigned char *)((char *)s0c + 0x4C) = 0;
        }
    }
    s18 = *(void **)((char *)arg0 + 0x18);
    if (s18 != 0) {
        truck = *(void **)((char *)arg0 + 4);
        *(float *)((char *)arg0 + 0x68) = lbl_80563368;
        if (*(unsigned char *)((char *)truck + 0x259C) != 0) {
            float sq = *(float *)((char *)truck + 0x25A0);
            s18 = *(void **)((char *)arg0 + 0x18);
            *(unsigned char *)((char *)s18 + 0x4A) = 0;
            t = lbl_80563374 + (lbl_80563374 * (sq * sq));
            *(unsigned char *)((char *)s18 + 0x4B) = 1;
            *(unsigned char *)((char *)s18 + 0x49) = 1;
            v = *(float *)((char *)arg0 + 0x68);
            if (v != *(float *)((char *)s18 + 8)) {
                *(unsigned char *)((char *)s18 + 0x4D) = 1;
                *(float *)((char *)s18 + 8) = v;
            }
            s18 = *(void **)((char *)arg0 + 0x18);
            if (t != *(float *)((char *)s18 + 4)) {
                *(unsigned char *)((char *)s18 + 0x4E) = 1;
                *(float *)((char *)s18 + 4) = t;
            }
        } else {
            *(unsigned char *)((char *)s18 + 0x4A) = 1;
            *(unsigned char *)((char *)s18 + 0x4C) = 0;
        }
    }
    s30 = *(void **)((char *)arg0 + 0x30);
    truck = *(void **)((char *)arg0 + 4);
    if (s30 != 0) {
        f31 = *(float *)((char *)truck + 0x2618);
        if (f31 > lbl_80563394) {
            float a, b;
            v = lbl_80563368;
            t = (*(float *)((char *)truck + 0x25D4) - lbl_80563398) / lbl_8056339C;
            v = (v < t) ? v : t;
            v = (v > lbl_80563370) ? v : lbl_80563370;
            a = lbl_80563368;
            b = lbl_80563370 + (v * a);
            t = (f31 - lbl_80563394) / lbl_805633A0;
            a = (a < t) ? a : t;
            a = (a > lbl_80563370) ? a : lbl_80563370;
            t = (lbl_80563370 + (a * lbl_80563368)) * b;
            if (t != *(float *)((char *)s30 + 8)) {
                *(unsigned char *)((char *)s30 + 0x4D) = 1;
                *(float *)((char *)s30 + 8) = t;
            }
            s30 = *(void **)((char *)arg0 + 0x30);
            *(unsigned char *)((char *)s30 + 0x4A) = 0;
            *(unsigned char *)((char *)s30 + 0x4B) = 1;
            *(unsigned char *)((char *)s30 + 0x49) = 1;
        } else {
            *(unsigned char *)((char *)s30 + 0x4A) = 1;
            *(unsigned char *)((char *)s30 + 0x4C) = 0;
        }
        f30 = QueryGroundHeightAtXZ((void *)((char *)truck + 0x6C), *(float *)((char *)truck + 0x60), *(float *)((char *)truck + 0x68));
        {
            float tmp[3];
            float *vp = (float *)((char *)truck + 0x118);
            tmp[0] = vp[0]; tmp[1] = vp[1]; tmp[2] = vp[2];
            mag = PSVECMag((void *)tmp);
            if (mag <= lbl_80563388)
                mag = lbl_80563388;
            inv = lbl_80563368 / mag;
            nvx = tmp[0] * inv;
            nvy = tmp[1] * inv;
            nvz = tmp[2] * inv;
            tmp[0] = nvx; tmp[1] = nvy; tmp[2] = nvz;
            r28flag = (getActiveRacerCount() == 1);
            want = 0;
            if ((getMenuHoldsGamePrevFrame() == 0) && (r28flag != 0) && ((*(float *)((char *)truck + 0x64) - f30) > lbl_805633A4) && (f31 > lbl_805633A8) && (nvy > lbl_805633AC)) {
                if (hasSelectedTrackMusicSong() == 0)
                    want = 1;
                else if (hasNoSelectedTrackMusicSong() != 0)
                    want = 1;
            }
            if (want != 0) {
                v = lbl_80563368;
                t = (f31 - lbl_805633B0) / lbl_805633B4;
                v = (v < t) ? v : t;
                v = (v > lbl_80563370) ? v : lbl_80563370;
                setMusicFadeTarget(lbl_80563368 + (v * lbl_805633B8));
            } else if (f31 < lbl_80563394) {
                setMusicFadeTarget(lbl_80563368);
            }
        }
    }
    s4c = *(void **)((char *)arg0 + 0x4C);
    if (s4c != 0) {
        truck = *(void **)((char *)arg0 + 4);
        eq = (*(float *)((char *)truck + 0x2588) == lbl_80563370);
        if (eq == 0) {
            t = *(float *)((char *)truck + 0x2588);
            if (t > lbl_805633BC) {
                if (lbl_80563368 != *(float *)((char *)s4c + 8)) {
                    *(unsigned char *)((char *)s4c + 0x4D) = 1;
                    *(float *)((char *)s4c + 8) = lbl_80563368;
                }
            } else {
                v = lbl_80563368;
                t = (t - lbl_805633BC) / lbl_805633C0;
                v = (v < t) ? v : t;
                v = (v > lbl_80563370) ? v : lbl_80563370;
                t = lbl_80563368 + (v * lbl_805633C4);
                if (t != *(float *)((char *)s4c + 8)) {
                    *(unsigned char *)((char *)s4c + 0x4D) = 1;
                    *(float *)((char *)s4c + 8) = t;
                }
            }
            s4c = *(void **)((char *)arg0 + 0x4C);
            *(unsigned char *)((char *)s4c + 0x4A) = 0;
            *(unsigned char *)((char *)s4c + 0x4B) = 1;
            *(unsigned char *)((char *)s4c + 0x49) = 1;
        } else {
            *(unsigned char *)((char *)s4c + 0x4A) = 1;
            *(unsigned char *)((char *)s4c + 0x4C) = 0;
        }
    }
    {
        float sp8, spC, sp10;
        int isHit = 0;
        float *fin;
        p = (char *)truck + 0x23AC;
        eq = 0;
        do {
            fin = (float *)(p + 0x30);
            truck = *(void **)((char *)arg0 + 4);
            outx = (fin[2] * *(float *)((char *)truck + 0x54)) + ((*(float *)p * *(float *)((char *)truck + 0x3C)) + (fin[1] * *(float *)((char *)truck + 0x48)));
            outy = (*(float *)((char *)truck + 0x58) * fin[2]) + ((*(float *)p * *(float *)((char *)truck + 0x40)) + (fin[1] * *(float *)((char *)truck + 0x4C)));
            sp8 = outx;
            spC = outy;
            sp10 = ((fin[2] * *(float *)((char *)truck + 0x5C)) + ((*(float *)p * *(float *)((char *)truck + 0x44)) + (fin[1] * *(float *)((char *)truck + 0x50))));
            sp8 += *(volatile float *)((char *)truck + 0x60);
            spC += *(volatile float *)((char *)truck + 0x64);
            sp10 += *(float *)((char *)truck + 0x68);
            if (spC < getWaterSurfaceY(sp10, spC)) {
                isHit = 1;
                break;
            }
            eq++;
            p += 0x74;
        } while (eq < 4);
        s34 = *(void **)((char *)arg0 + 0x34);
        if (s34 != 0 && isSplashSystemActive() != 0) {
            if (isHit != 0) {
                truck = *(void **)((char *)arg0 + 4);
                t = lbl_805633C8 * *(float *)((char *)truck + 0x25D4);
                v = lbl_80563368;
                t2 = (t - lbl_80563370) / lbl_805633CC;
                v = (v < t2) ? v : t2;
                v = (v > lbl_80563370) ? v : lbl_80563370;
                t2 = lbl_80563370 + (v * lbl_805633D0);
                if (t2 != *(float *)((char *)s34 + 8)) {
                    *(unsigned char *)((char *)s34 + 0x4D) = 1;
                    *(float *)((char *)s34 + 8) = t2;
                }
                v = lbl_80563368;
                t2 = (t - lbl_80563370) / lbl_805633D4;
                v = (v < t2) ? v : t2;
                v = (v > lbl_80563370) ? v : lbl_80563370;
                t2 = lbl_80563368 + (v * lbl_805633D8);
                if (t2 != *(float *)((char *)s34 + 4)) {
                    *(unsigned char *)((char *)s34 + 0x4E) = 1;
                    *(float *)((char *)s34 + 4) = t2;
                }
                s34 = *(void **)((char *)arg0 + 0x34);
                *(unsigned char *)((char *)s34 + 0x4A) = 0;
                *(unsigned char *)((char *)s34 + 0x4B) = 1;
                *(unsigned char *)((char *)s34 + 0x49) = 1;
            } else {
                *(unsigned char *)((char *)s34 + 0x4A) = 1;
                *(unsigned char *)((char *)s34 + 0x4C) = 0;
            }
        }
        s38 = *(void **)((char *)arg0 + 0x38);
        if (s38 != 0 && isSplashSystemActive() != 0 && isHit != 0 && *(unsigned char *)((char *)arg0 + 0x70) == 0) {
            *(unsigned char *)((char *)s38 + 0x49) = 1;
            *(unsigned char *)((char *)s38 + 0x4B) = 0;
            *(unsigned char *)((char *)s38 + 0x4A) = 0;
        }
        s3c = *(void **)((char *)arg0 + 0x3C);
        if (s3c != 0 && isSplashSystemActive() != 0 && *(unsigned char *)((char *)arg0 + 0x70) != 0 && isHit == 0 && sCurrentGameTime > lbl_80563380) {
            *(unsigned char *)((char *)s3c + 0x49) = 1;
            *(unsigned char *)((char *)s3c + 0x4B) = 0;
            *(unsigned char *)((char *)s3c + 0x4A) = 0;
        }
        *(unsigned char *)((char *)arg0 + 0x70) = (unsigned char)isHit;
        s40 = *(void **)((char *)arg0 + 0x40);
        if (s40 != 0) {
            int ok = 0;
            float speed;
            __repair_phase_truck = *(void **)((char *)arg0 + 4);
            speed = *(float *)((char *)__repair_phase_truck + 0x25D4);
            if ((float)fabs(*(float *)((char *)__repair_phase_truck + 0x2690)) == s_floatEpsilon && speed > lbl_805633DC && *(int *)((char *)__repair_phase_truck + 0x2620) > 1 && isHit == 0) {
                float dot = (float)fabs(PSVECDotProduct((void *)((char *)__repair_phase_truck + 0x118), (void *)((char *)__repair_phase_truck + 0x3C)));
                float base;
                if ((float)fabs(*(float *)((char *)arg0 + 0x60)) == s_floatEpsilon)
                    base = lbl_805633E0;
                else
                    base = lbl_805633E4;
                ok = (dot == speed * base);
                if (ok != 0) {
                    float cl, vv;
                    cl = lbl_80563368;
                    t = lbl_805633DC * ((dot / (speed * base)) - cl);
                    cl = (cl < t) ? cl : t;
                    cl = (cl > lbl_80563370) ? cl : lbl_80563370;
                    vv = lbl_805633E8 * *(float *)((char *)arg0 + 0x60);
                    if (vv >= lbl_80563368)
                        vv = lbl_80563368;
                    t = lbl_805633EC * (cl * vv);
                    if (t != *(float *)((char *)s40 + 8)) {
                        *(unsigned char *)((char *)s40 + 0x4D) = 1;
                        *(float *)((char *)s40 + 8) = t;
                    }
                    s40 = *(void **)((char *)arg0 + 0x40);
                    *(unsigned char *)((char *)s40 + 0x4A) = 0;
                    *(unsigned char *)((char *)s40 + 0x4B) = 1;
                    *(unsigned char *)((char *)s40 + 0x49) = 1;
                    *(float *)((char *)arg0 + 0x60) += lbl_805633F0;
                }
            }
            if (ok == 0) {
                s40 = *(void **)((char *)arg0 + 0x40);
                *(unsigned char *)((char *)s40 + 0x4A) = 1;
                *(unsigned char *)((char *)s40 + 0x4C) = 0;
                *(float *)((char *)arg0 + 0x60) = lbl_80563370;
            }
        }
    }
}
extern "C" s32 isSceneActive();
extern "C" void Sound3D_setAuxGroup(s32, s32, s32);
/* Forward the scene's aux-group index (scene +0x1EC) to the car's heatbeep,
 * overheat and overheat_start sounds, using aux mode 0 while a scene runs
 * and 2 during teardown. */
extern "C" void updateCarSoundAuxGroups(CarSound *carSound) {
    void *scene = carSound->owner;
    int auxIndex = *(int *)((char *)scene + 0x1EC);
    int auxMode;
    int sceneActive = isSceneActive();
    auxMode = 2;
    if (sceneActive != 0)
        auxMode = 0;
    if (carSound->heatBeep != 0)
        Sound3D_setAuxGroup((s32)carSound->heatBeep, auxIndex, auxMode);
    if (carSound->overheat != 0)
        Sound3D_setAuxGroup((s32)carSound->overheat, auxIndex, auxMode);
    if (carSound->overheatStart != 0)
        Sound3D_setAuxGroup((s32)carSound->overheatStart, auxIndex, auxMode);
}

#pragma scheduling on
#pragma scheduling off
#pragma cplusplus reset

/* CarSound vtable slot +0x14: re-arm the overheat_start.sfx held at +0x50 of
 * the car's sound set if present, setting its +0x49 flag and clearing +0x4A/+0x4B. */
void CarSound_ResetOverheatStart(void *carSound) {
    void *sound;
    sound = *(void **)((char *)carSound + 0x50);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}

/* Reset the state flags (+0x49 set, +0x4A/+0x4B clear) of the water-bounce
 * sound stored at +0x28 of the car's sound set. */
/* CarSound vtable slot: re-arm the water-bounce sound at +0x28 by setting its +0x49 flag and clearing +0x4A/+0x4B, if that sound exists. */ void CarSound_ResetWaterBounce(void *carSound) {
    void *sound;
    sound = *(void **)((char *)carSound + 0x28);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}

#pragma scheduling on
/* CarSound vtable slot +0x1C: re-arm the backfire sound held at +0x8. If its +0x8 value differs from 1.0, raise the +0x4D update flag and set it to 1.0, then set +0x49 and clear +0x4A/+0x4B. */ void CarSound_ResetBackfire(void *carSound) {
    void *backfire = *(void **)((char *)carSound + 8);
    f32 one;

    if (backfire != 0) {
        one = lbl_80563368;
        if (one != *(f32 *)((char *)backfire + 8)) {
            *(signed char *)((char *)backfire + 0x4D) = 1;
            *(f32 *)((char *)backfire + 8) = one;
        }

        backfire = *(void **)((char *)carSound + 8);
        *(signed char *)((char *)backfire + 0x49) = 1;
        *(signed char *)((char *)backfire + 0x4B) = 0;
        *(signed char *)((char *)backfire + 0x4A) = 0;
    }
}
#pragma scheduling off
void CarSound_SetCarGnd1Volume(void *carSound, float impactSpeed) {
#pragma scheduling 603
    /* Map the impact value from [5,20] to [0,1], scale it to [0.2,0.8] and
     * write it as the car_gnd1.sfx volume at +8, raising +0x4D on a change,
     * then re-arm that sound's +0x49/+0x4A/+0x4B flags. */
    float clamped01;
    float impact01;
    float volume;
    void *groundSound;
    groundSound = *(void **)((char *)carSound + 0x1C);
    if (groundSound != 0) {
        clamped01 = lbl_80563368;
        impact01 = (impactSpeed - lbl_805633DC) / lbl_805633F4;
        clamped01 = (clamped01 < impact01) ? clamped01 : impact01;
        clamped01 = (clamped01 > lbl_80563370) ? clamped01 : lbl_80563370;
        volume = lbl_805633F8 + clamped01 * lbl_805633FC;
        if (volume != *(float *)((char *)groundSound + 8)) {
            *(signed char *)((char *)groundSound + 0x4D) = 1;
            *(float *)((char *)groundSound + 8) = volume;
        }
        groundSound = *(void **)((char *)carSound + 0x1C);
        *(signed char *)((char *)groundSound + 0x49) = 1;
        *(signed char *)((char *)groundSound + 0x4B) = 0;
        *(signed char *)((char *)groundSound + 0x4A) = 0;
    }
}

/* CarSound vtable slot +0x20: re-arm the niceland.sfx handle stored at +0x24
 * by setting its +0x49 flag and clearing its +0x4A/+0x4B requests. */
void CarSound_ResetNiceLand(void *carSound) {
    void *sound;
    sound = *(void **)((char *)carSound + 0x24);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}

/* CarSound vtable slot: re-arm the badland.sfx sound at +0x20 by setting its +0x49 flag and clearing +0x4A/+0x4B, if that sound exists. */ void CarSound_ResetBadland(void *carSound) {
    /* Reset the state flags (+0x49 set, +0x4A/+0x4B clear) of the badland
     * sound stored at +0x20 of the car's sound set. */
    void *sound;
    sound = *(void **)((char *)carSound + 0x20);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}
#pragma scheduling off
/* CarSound vtable slot: re-arm the boost-turbo-tap sound at +0x2C by setting its +0x49 flag and clearing +0x4A/+0x4B, if present. */ void CarSound_ResetBoostTurboTap(void *carSound) {
    /* Reset the state flags (+0x49 set, +0x4A/+0x4B clear) of the boostTurboTap
     * sound stored at +0x2C of the car's sound set. */
    void *sound;
    sound = *(void **)((char *)carSound + 0x2C);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}
/* CarSound vtable slot: re-arm the watersink.sfx sound at +0x44 by setting its +0x49 flag and clearing +0x4A/+0x4B, if that sound exists. */ void CarSound_ResetWaterSink(void *carSound) {
    /* Reset the state flags (+0x49 set, +0x4A/+0x4B clear) of the waterSink
     * sound stored at +0x44 of the car's sound set. */
    void *sound;
    sound = *(void **)((char *)carSound + 0x44);
    if (sound != 0) {
        *(signed char *)((char *)sound + 0x49) = 1;
        *(signed char *)((char *)sound + 0x4B) = 0;
        *(signed char *)((char *)sound + 0x4A) = 0;
    }
}
/* CarSound vtable slot 0x34 (vtable carSoundVtable): does nothing.  Its siblings in
 * that table -- CarSound_ResetOverheatStart, CarSound_ResetWaterBounce, CarSound_ResetNiceLand, CarSound_ResetBadland, CarSound_ResetBoostTurboTap
 * and CarSound_ResetWaterSink -- each re-arm one of the car's sounds by raising the sound's
 * +0x49 update flag and clearing its +0x4A/+0x4B stop/play requests; the sound
 * behind this slot is driven entirely by the per-frame update fn_8020E598 and
 * has nothing to re-arm, so its handler is empty. */
/* CarSound vtable slot 0x34: empty reset handler; the sound behind this slot is re-armed entirely by the per-frame update fn_8020E598, so there is nothing to re-arm here. */ void CarSound_ResetEmpty(void) {

}

/* Request invulnerable.sfx after a hit: raise flag72 so the per-frame update re-arms the sound and clears the flag. */ /* Request invulnerable.sfx after a hit: raise flag72 so the per-frame update re-arms the sound and clears the flag. */ void CarSound_RequestInvulnerable(void *carSound) {
    /* Request invulnerable.sfx after a hit: raise flag72 so the per-frame update re-arms the sound and clears the flag. */
    ((CarSound *)carSound)->flag72 = 1;
}
extern float lbl_80563368;
extern float lbl_80563370;
extern float lbl_805633DC;
extern float lbl_805633F4;
extern float lbl_805633F8;
extern float lbl_805633FC;
