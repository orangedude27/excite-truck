// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern s32 copyPadStateRecord(f32 *, s32);
extern s32 getActivePhysicsMode(void);
extern s32 getRealCarRecordCount(void);
extern u8 lbl_8034EE84[];
extern void mslSqrt();
extern void queueColoredQuad(s32, f32, f32, f32, f32);
extern f32 lbl_80560110;
extern f32 lbl_80560114;
extern f32 lbl_80560118;
#define kMarkSize lbl_80560110
#define kMarkScaleX lbl_80560114
#define kMarkScaleY lbl_80560118
extern u32 gOverlayManager[];
extern f32 constFloatZero;
extern u8 sFrameTimeStats[];
extern u8 *sRaceState;
extern void *getSceneState(void);
extern s32 getPlayerConfigLong(s32);
extern void *getCarMgrEntry(void); /* called with the car index already in r3 (returned there by getPlayerConfigLong) */
extern s32 isArenaSlotAvailable(s32);       /* arena master: nonzero when the car's slot is accepted */
extern s32 KERNEL_GetTimeMs(void);
extern s32 isPlayerOutOfRace(s32);

// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* If player-0 pad state is available, compute the squared stick magnitude, take its square root, and queue a small blue debug marker quad at the scaled stick position. */ void drawPadDebugMarker(void) {
    /* If a player-0 state record is available, compute the squared magnitude of
       its first two floats and queue a small blue debug marker at (300*x, 200*y). */
    float padState[25];
    if (copyPadStateRecord(padState, 0) != 0) {
        float xSquared = padState[0] * padState[0];
        float ySquared = padState[1] * padState[1];
        float sumSquares = xSquared + ySquared;
        float markSize = kMarkSize;
        float markLeft = kMarkScaleX * padState[0];
        float markTop = kMarkScaleY * padState[1];
        mslSqrt(sumSquares, kMarkScaleY, padState[0], kMarkScaleX, xSquared);
        queueColoredQuad(0x800000FF, markLeft, markTop, markSize, markSize);
    }
}
#pragma pop
/* Reserved no-op slot: empty so call sites and vtable indices stay stable. */
void reservedNoOp0(void) {
    return;
}

/* Reserved no-op slot: intentionally does nothing in this build. */
void reservedNoOp1(void) {
    return;
}

extern s32 getActivePhysicsMode(void);
extern s32 getRealCarRecordCount(void);
extern u8 lbl_8034EE84[];
#pragma scheduling invalid_target
/* Reset the session mode flags in lbl_8034EE84 from the current game mode. */
void resetSessionModeFlags(void) {
    s32 mode = getActivePhysicsMode();
    s32 *w = (s32 *)lbl_8034EE84;
    w[1] = mode;
    lbl_8034EE84[0] = 0;
    if (mode == 2 && getRealCarRecordCount() > 1) {
        lbl_8034EE84[0] = 1;
    }
    lbl_8034EE84[1] = 1;
    if (((s32 *)lbl_8034EE84)[1] == 0) {
        lbl_8034EE84[1] = 0;
    }
}
#pragma opt_unroll_loops off
#pragma ctrloop on
/* Reset the frame-time statistics block: clear the 128 recorded frame times, then zero
 * the sample index word (+0x200), restart the start time (+0x204) at the current
 * millisecond clock and clear the frame counter (+0x208).
 * Called once at boot from startupGameManagers. */
void resetFrameTimeStats(void) {
    /* +0x000: 128 f32 frame-time samples; +0x200/+0x204/+0x208: index, start ms, count. */
    f32 *p = (f32 *)sFrameTimeStats;
    s32 i;
    for (i = 0; i < 128; i++) {
        p[i] = 0.0f;
    }
    *(s32 *)(sFrameTimeStats + 0x200) = 0;
    *(s32 *)(sFrameTimeStats + 0x204) = KERNEL_GetTimeMs();
    *(s32 *)(sFrameTimeStats + 0x208) = 0;
}
/* Nonzero while the arena overlay is active (state flag at offset 0x50). */
s32 hasArenaOverlay(void) {
    return gOverlayManager[0x50 / 4] != 0;
}

#pragma dont_inline on
/* Returns nonzero when the player's car is out of the race: the arena master does not accept its slot (isArenaSlotAvailable == 0), or mode flag 0x100 is set and the car's live state (+0x30) is 3 or its +0x34 flag is set. */ s32 isPlayerOutOfRace(s32 playerIndex) {
    s32 modeFlags = ((s32 *)getSceneState())[1];
    s32 carIndex = getPlayerConfigLong(playerIndex);
    u8 *car = (u8 *)getCarMgrEntry();

    if (isArenaSlotAvailable(carIndex) == 0) {
        return 1;
    }
    if (modeFlags & 0x100) {
        s32 outOfRace = 0;
        if (*(s32 *)(car + 0x30) == 3 || car[0x34] != 0) {
            outOfRace = 1;
        }
        return outOfRace;
    }
    return 0;
}

extern u32 gOverlayManager[];
extern void *getSceneState(void);
extern s32 getPlayerConfigLong(s32);
extern void *getCarMgrEntry(void);
extern s32 isArenaSlotAvailable(s32);
extern f32 constFloatZero;
extern u8 sFrameTimeStats[];
extern s32 KERNEL_GetTimeMs(void);
extern s32 isPlayerOutOfRace(s32);
extern u8 *sRaceState;
/* Returns 1 when every player passes the per-player gate, 0 if any fails. */
s32 allPlayersPassGate(void) {
    s32 i = 0;
    while (i < *(s32 *)(sRaceState + 0x14)) {
        if (isPlayerOutOfRace(i) == 0) {
            return 0;
        }
        i++;
    }
    return 1;
}

#pragma cplusplus on
extern "C" void isClosureOverlayDone(void) {
    /* Tail-call slot 0x38 (isDone) of the vtable of the closure overlay interface held at +0x58 of the overlay manager global. */
    struct TargetIface {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void call();
    };
    struct Container {
        char pad[0x58];
        TargetIface *obj;
    };
    ((Container *)gOverlayManager)->obj->call();
}
#pragma cplusplus reset
