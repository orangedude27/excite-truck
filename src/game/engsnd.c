// engsnd — engine sound ("engsnd: skipping %s", rpm_factor).
// Recovered TU window 0x80209448..0x80209D04+thunk (see docs/attribution_analysis.md).
// Static-init thunk initModuleStateDefaults (+ .ctors slot 0x802ED384) remains in
// auto/text_80209D04_.c pending a promotion pass.
#include <types.h>

#define M2C_UNK s32
#define M2C_FIELD(expr, type, offset) (*(type)((u8 *)(expr) + (offset)))
#define M2C_VFUNC(obj, slot, type) ((type)(*(void ***)(obj))[slot])
typedef void *(*M2CPtr0)(void *);
typedef void *(*M2CPtr1)(void *, const char *);
typedef void *(*M2CPtrIndex)(void *, s32);
typedef s32 (*M2CS32_1)(void *, const char *);
typedef f32 (*M2CF32_2)(void *, const char *, f32);
typedef f32 (*M2CF32_1)(void *, const char *);
typedef f32 (*M2CF32_0)(void *);
typedef void *(*M2CPtr2)(void *, const char *, s32);

extern const f32 lbl_8056323C;
extern int strcmp(const char *, const char *);
extern void *memset(void *, int, unsigned int);
extern void addBgCallback(void *, const char *);
extern void *operatorNew(s32, const char *);
extern void *getValueFile(void);
extern void releaseValueFile(void *);
extern s32 getPlayerEntryCount(void);
extern void *createSound3D(void *, s32, void *, void *);
extern void *createSoundObject(void *, s32);
extern void Abend_Log(const char *, ...);
extern void updateEngineSoundLevel(void);
extern u8 lbl_8033C1E0[], lbl_8033C1F0[], lbl_8033C1FC[], lbl_8033C208[];
extern u8 lbl_8033C21C[], lbl_8033C22C[], lbl_8033C238[], lbl_8033C248[];
extern s32 lbl_8055B4F8, lbl_8055EDBC;
extern u8 lbl_8055B500, lbl_8055B508, lbl_8055B510, lbl_8055B514;
extern u8 lbl_8055B518, lbl_8055B51C, lbl_8055B520, lbl_8055B528;
extern u8 lbl_8055B52C, lbl_8055B534, lbl_8055B53C;
extern f32 sEngineSoundLevel;
extern f32 sZeroFloatConst, lbl_80563240, lbl_80563244;
extern f32 lbl_80563248, lbl_8056324C, lbl_80563250, lbl_80563254;
#pragma cplusplus on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_loop_invariants off
#pragma scheduling invalid_target
/* Build an engine-sound collection for car object `car`: allocate 0x158 bytes, install the
 * collection vtable (lbl_8033C1E0), register updateEngineSoundLevel once (refcount
 * lbl_8055EDBC), then walk the "engine" value-file section creating one sound entry per
 * matching item with its speed/rpm window and volume-fade config. Returns 0 on OOM. */
extern "C" void *createEngineSoundCollection(void *car) {
    extern void *createSound3D(void *, s32, void *, void *);
    extern void *createSoundObject(void *, s32);
    struct M2CKeyObject { virtual void *f2(const char *); virtual void *f3(); virtual void *f4(); virtual void *f5(); virtual void *f6(const char *, s32); };
    struct M2CManager { virtual void *f2(const char *); virtual void *f3(s32); };
    struct M2CItem { virtual const char *f2(); virtual void *f3(); virtual void *f4(); virtual void *f5(const char *); virtual void *f6(); virtual void *f7(); virtual void *f8(); virtual f32 f9(const char *); virtual void *f10(); virtual void *f11(); virtual void *f12(); virtual void *f13(); virtual void *f14(); virtual void *f15(); virtual void *f16(); virtual void *f17(); virtual void *f18(); virtual void *f19(); virtual void *f20(); virtual void *f21(); virtual void *f22(); virtual void *f23(const char *); };
    struct M2CValues { virtual void *f2(); virtual void *f3(); virtual void *f4(); virtual void *f5(); virtual void *f6(); virtual void *f7(); virtual void *f8(); virtual f64 f9(const char *); virtual f32 f10(const char *, f32); };
    struct Block {
        void *entry; f32 f04,f08,f0c,f10,f14,f18,f1c,f20,f24,f28,f2c,f30;
        inline void init(void *item, void *owner, void *car, void *&text) {
            void *e; void *obj; f32 v0, v1, v2, v3, v4, d;
            memset(this, 0, 0x34);
            text = ((M2CItem *)item)->f5((const char *)&lbl_8055B52C);
            obj = M2C_FIELD(owner, void **, 0x140);
            if (M2C_FIELD(obj, s32 *, 0x1F0) != 0x50) { e = createSound3D(text, 3, (u8 *)obj + 0x118, (u8 *)car + 0x60); entry = e; }
            else {
                e = createSoundObject(text, 2);
                if (e != 0) {
                    if (getPlayerEntryCount() == 2) {
                        if ((M2C_FIELD(M2C_FIELD(owner, void **, 0x140), u8 *, 0x260) & 3) == 0) {
                            if (-1.0f != M2C_FIELD(e, f32 *, 0x64)) { M2C_FIELD(e, u8 *, 0x6C) = 1; M2C_FIELD(e, f32 *, 0x64) = -1.0f; }
                        } else if (1.0f != M2C_FIELD(e, f32 *, 0x64)) { M2C_FIELD(e, u8 *, 0x6C) = 1; M2C_FIELD(e, f32 *, 0x64) = 1.0f; }
                    }
                    if (0.0f != M2C_FIELD(e, f32 *, 0x68)) { M2C_FIELD(e, u8 *, 0x6D) = 1; M2C_FIELD(e, f32 *, 0x68) = 0.0f; }
                }
                entry = e;
            }
            f30 = 0.0f;
            e = entry;
            if (e == 0) { Abend_Log((const char *)&lbl_8033C208, text); M2C_FIELD(owner, s32 *, 0x13C)--; }
            else {
                M2C_FIELD(e, s32 *, 0x10) = M2C_FIELD(car, s32 *, 0x1EC);
                text = ((M2CItem *)item)->f23((const char *)&lbl_8033C1FC);
                v0 = ((M2CValues *)text)->f10((const char *)&lbl_8055B508, lbl_8056323C);
                v1 = ((M2CValues *)text)->f10((const char *)&lbl_8055B510, lbl_80563248);
                v2 = ((M2CValues *)text)->f10((const char *)&lbl_8055B514, lbl_8056324C);
                v3 = ((M2CValues *)text)->f10((const char *)&lbl_8055B518, lbl_80563250);
                v4 = ((M2CValues *)text)->f10((const char *)&lbl_8055B51C, lbl_80563254);
                f1c = v3; f20 = v2;
                d = 1.0f / (v3 - v4); f24 = d; f28 = 1.0f / (v1 - v2); f2c = v0;
                text = ((M2CItem *)item)->f23((const char *)&lbl_8055B528);
                v0 = ((M2CValues *)text)->f10((const char *)&lbl_8055B508, lbl_8056323C);
                v1 = ((M2CValues *)text)->f10((const char *)&lbl_8055B510, lbl_80563248);
                v2 = ((M2CValues *)text)->f10((const char *)&lbl_8055B514, lbl_8056324C);
                v3 = ((M2CValues *)text)->f10((const char *)&lbl_8055B518, lbl_80563250);
                v4 = ((M2CValues *)text)->f10((const char *)&lbl_8055B51C, lbl_80563254);
                f08 = v3; f0c = v2;
                d = 1.0f / (v3 - v4); f10 = d; f14 = 1.0f / (v1 - v2); f18 = v0;
                f04 = 1.0f / ((M2CItem *)item)->f9((const char *)&lbl_8033C1F0);
            }
        }
    };
    struct MyClass {
        void *vtable; Block blocks[6]; s32 count; void *car; f32 f144,f148,f14c,f150,f154;
        inline void addBlock(void *item, void *car) {
            void *text;
            blocks[count++].init(item, this, car, text);
        }
    };
    MyClass *result; s32 index; void *manager; void *item; void *vals; void *object; f64 temp_f1;
    result = (MyClass *)operatorNew(0x158, (const char *)&lbl_8055B500);
    if (result != 0) {
        result->vtable = (void *)&lbl_8033C1E0;
        if (lbl_8055EDBC == 0) { sEngineSoundLevel = sZeroFloatConst; addBgCallback((void *)updateEngineSoundLevel, (const char *)&lbl_8055B520); }
        lbl_8055EDBC++;
        result->car = car; result->count = 0;
        object = M2C_FIELD(M2C_FIELD(car, void **, 0x26C), void **, 0x2134);
        object = ((M2CKeyObject *)object)->f2((const char *)&lbl_8033C248);
        ((M2CKeyObject *)object)->f6((const char *)&lbl_8033C238, lbl_8055B4F8);
        manager = getValueFile();
        vals = ((M2CManager *)manager)->f2((const char *)&lbl_8055B53C);
        result->f14c = ((M2CValues *)vals)->f10((const char *)&lbl_8033C22C, lbl_8056323C);
        temp_f1 = ((M2CValues *)vals)->f9((const char *)&lbl_8033C21C);
        result->f144 = temp_f1;
        result->f148 = 0.9f * (f32)temp_f1;
        index = 0;
        goto loop_test;
loop_body:
        if (strcmp(((M2CItem *)item)->f2(), (const char *)&lbl_8055B534) == 0) {
            result->addBlock(item, car);
        }
        index++;
loop_test:
        item = ((M2CManager *)manager)->f3(index);
        if (item != 0) goto loop_body;
        releaseValueFile(manager);
        result->f150 = 0.0f; result->f154 = 0.0f;
    }
    return result;
}

extern s32 isTipsOverlayShown(void);
extern s32 modeTimerPastIntro(void);
extern f32 sZeroFloatConst;
extern f32 sEngineSoundRampStep;
extern f32 sEngineSoundMaxLevel;
/* Per-frame ramp of the engine-sound level: step it down toward 0 when the tips/results
 * overlay is shown or the intro timer has expired, else up toward sEngineSoundMaxLevel. */
void updateEngineSoundLevel(void) {
    f32 decreasedLevel;
    f32 increasedLevel;
    f32 clampedDown;
    f32 clampedUp;
    s32 shouldDecrease;

    shouldDecrease = 0;
    if ((isTipsOverlayShown() != 0) || (modeTimerPastIntro() != 0)) {
        shouldDecrease = 1;
    }
    if (shouldDecrease != 0) {
        decreasedLevel = sEngineSoundLevel - sEngineSoundRampStep;
        clampedDown = sZeroFloatConst > decreasedLevel ? sZeroFloatConst : decreasedLevel;
        sEngineSoundLevel = clampedDown;
    } else {
        increasedLevel = sEngineSoundRampStep + sEngineSoundLevel;
        clampedUp = sEngineSoundMaxLevel < increasedLevel ? sEngineSoundMaxLevel : increasedLevel;
        sEngineSoundLevel = clampedUp;
    }
}

extern "C" void updateEngineSoundLevel(void);
extern "C" void removeBgCallback(void *);
extern "C" void fn_80128668(void *);
extern "C" s32 lbl_8055EDBC;
extern "C" u8 lbl_8033C1E0[];
/* Destroy this sound-object collection, deleting owned items and freeing when requested. */
/* Destroy an engine-sound collection: reset its vtable, destroy each owned sound entry, decrement the global collection count (unregistering the update alarm when the last collection goes), and optionally free the object; returns collection. */ extern "C" void *destroyEngineSoundCollection(void *collection, s32 shouldFree) {
    struct ItemDummy {
        virtual void m0(s32) = 0;
    };
    u8 *soundBlock;
    void *soundEntry;
    s32 soundIndex;

    /* Destroy an engine-sound collection: reset its vtable, destroy each owned sound entry (m0(1)), decrement the global collection count (unregistering the update alarm when the last collection goes), and optionally free the object; returns collection. */
    if (collection != 0) {
        *(s32 *)collection = (s32)&lbl_8033C1E0[0];
        soundBlock = (u8 *)collection;
        soundIndex = 0;
        goto check;
    loop:
        soundEntry = *(void **)(soundBlock + 4);
        if (soundEntry != 0)
            ((ItemDummy *)soundEntry)->m0(1);
        soundBlock += 0x34;
        soundIndex += 1;
    check:
        if (soundIndex < *(s32 *)((u8 *)collection + 0x13C))
            goto loop;
        if (--lbl_8055EDBC == 0)
            removeBgCallback((void *)updateEngineSoundLevel);
        if (shouldFree > 0)
            fn_80128668(collection);
    }
    return collection;
}

#pragma pop

extern "C" s32 getActiveRacerCount(void);
extern "C" s32 getCameraSubject(s32);
extern const f32 lbl_8056325C, lbl_80563260, lbl_80563264, lbl_80563268, lbl_8056326C, lbl_80563270;
extern "C" s32 getActiveRacerCount(void);
extern "C" s32 getCameraSubject(s32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Per-frame engine-sound mix for one collection: ramp the level toward 1.0, compute the
 * car's speed and rpm, pick the focus factor (camera-subject vs others), then for each
 * entry smoothstep the speed/rpm window weights, clamp-ramp the entry volume and push
 * playback rate and volume to the sound object (muted zeroes the factor). */
extern "C" void updateEngineSoundCollection(void *obj, s32 muted) {
#pragma scheduling 603
    void *cfg = M2C_FIELD(obj, void **, 0x140);
    f32 old = M2C_FIELD(obj, f32 *, 0x154);
    f32 spdFactor = M2C_FIELD(cfg, f32 *, 0x25d0);
    f32 rpm;
    f32 speed = M2C_FIELD(obj, f32 *, 0x14c) * spdFactor;
    f32 value, factor, weight;
    s32 id, found = 0, i, count;
    u8 *entry;
    M2C_FIELD(obj, f32 *, 0x154) = old + lbl_8056325C * (lbl_8056323C - old);
    M2C_FIELD(obj, f32 *, 0x150) = speed;
    rpm = M2C_FIELD(cfg, f32 *, 0x25fc);
    count = getActiveRacerCount();
    for (i = 0; i < count; i++) {
        s32 match;
        id = M2C_FIELD(M2C_FIELD(obj, void **, 0x140), s32 *, 0x1ec);
        match = getCameraSubject(i);
        if (match == id) { found = 1; break; }
    }
    factor = found ? M2C_FIELD(obj, f32 *, 0x144) : M2C_FIELD(obj, f32 *, 0x148);
    if (muted) factor = sZeroFloatConst;
    entry = (u8 *)obj + 4;
    {
    f32 one = lbl_8056323C, two = lbl_80563264, smooth = lbl_80563260, hi = lbl_80563268, lo = lbl_8056326C, gain = lbl_80563270;
    for (s32 j = 0; j < M2C_FIELD(obj, s32 *, 0x13c); entry += 0x34, j++) {
        f32 a = lbl_8056323C, temp, x, out;
        void *sound;
        if (speed < M2C_FIELD(entry, f32 *, 8)) {
            temp = M2C_FIELD(entry, f32 *, 0x10) * (M2C_FIELD(entry, f32 *, 8) - speed);
            a = a < temp ? a : temp;
            a = one - a;
        } else if (speed > M2C_FIELD(entry, f32 *, 0xc)) {
            temp = M2C_FIELD(entry, f32 *, 0x14) * (speed - M2C_FIELD(entry, f32 *, 0xc));
            a = a < temp ? a : temp;
            a = one - a;
        }
        x = (smooth - two * a) * (a * a) * M2C_FIELD(entry, f32 *, 0x18);
        f32 b = lbl_8056323C;
        if (rpm < M2C_FIELD(entry, f32 *, 0x1c)) {
            temp = M2C_FIELD(entry, f32 *, 0x24) * (M2C_FIELD(entry, f32 *, 0x1c) - rpm);
            b = b < temp ? b : temp;
            b = one - b;
        } else if (rpm > M2C_FIELD(entry, f32 *, 0x20)) {
            temp = M2C_FIELD(entry, f32 *, 0x28) * (rpm - M2C_FIELD(entry, f32 *, 0x20));
            b = b < temp ? b : temp;
            b = one - b;
        }
        weight = (smooth - two * b) * (b * b) * M2C_FIELD(entry, f32 *, 0x2c);
        f32 targetVol = sEngineSoundLevel * x * weight;
        sound = M2C_FIELD(entry, void **, 0);
        M2C_FIELD(sound, u8 *, 0x4a) = 0;
        M2C_FIELD(sound, u8 *, 0x4b) = 1;
        M2C_FIELD(sound, u8 *, 0x49) = 1;
        value = speed * M2C_FIELD(entry, f32 *, 4);
        sound = M2C_FIELD(entry, void **, 0);
        if (value != M2C_FIELD(sound, f32 *, 4)) {
            M2C_FIELD(sound, u8 *, 0x4e) = 1;
            M2C_FIELD(sound, f32 *, 4) = value;
        }
        temp = targetVol - M2C_FIELD(entry, f32 *, 0x30);
        if (hi < temp) temp = hi;
        temp = temp > lo ? temp : lo;
        out = M2C_FIELD(entry, f32 *, 0x30) + temp;
        M2C_FIELD(entry, f32 *, 0x30) = out;
        value = (gain + gain * M2C_FIELD(obj, f32 *, 0x154)) * (out * factor);
        void *sound2 = M2C_FIELD(entry, void **, 0);
        if (value != M2C_FIELD(sound2, f32 *, 8)) {
            M2C_FIELD(sound2, u8 *, 0x4d) = 1;
            M2C_FIELD(sound2, f32 *, 8) = value;
        }
    }
    }
}
#pragma pop

#pragma scheduling on
#pragma cplusplus reset
