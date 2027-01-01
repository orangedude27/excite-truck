// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
static inline s32 F2I_80159708(f32 f) { return (s32)f; }
extern "C" void getSlipAngle(void*);
extern "C" s32 isNearlyZero(f32);
extern "C" s32 getBonusTrackerRecordCount(void*);
extern "C" void stepBonusTrackerAward(void*);
extern "C" f32 emitBonusTrackerValue(void*, void*);
extern "C" void clearBonusListenerPending(void*);
extern "C" f32 getFramePlayerSpeed(void*);
extern f32 lbl_802F9478[];
extern "C" f32 floatMax(f32, f32);
extern "C" f64 lbl_80561780;
extern "C" char lbl_8032F39C[];
extern "C" f32 lbl_8042FD08[];
extern "C" f32 s_floatEpsilon[];
extern "C" f32 PSVECDotProduct(const void *, const void *);
extern "C" f32 F32_ONE, F32_ZERO, lbl_8056177C, lbl_80561788, lbl_8056178C, lbl_80561790, lbl_80561794, lbl_80561798;
// The bonus trackers' shared multipliers, used from the first reset below.
#define BONUS_FULL  F32_ONE // .sdata2: 1.0f, the multiplier an event starts at
#define BONUS_NONE  F32_ZERO // .sdata2: 0.0f
#define BONUS_DOUBLE lbl_80561758 // .sdata2: 2.0f, the doubled-record multiplier
 #define FRAME_TIME  lbl_8056177C // .sdata2: 0.0166834f, one 60 Hz frame
 #define BONUS_MIN_TIME  lbl_8056179C // .sdata2: 0.0333667f, two frames, the least combo window left at rest
 #define BONUS_AWARD_TIME lbl_805617A8 // .sdata2: 0.8f, accrued combo time that awards the pending jump count
#define TREE_RUN_STOP_LIMIT lbl_805617A0 // .sdata2: 10.0f, a started tree-run latch older than this is cleared
#define TREE_RUN_MIN_AGE lbl_805617A4 // .sdata2: 0.1f, an event must be this old before it can be scored
 // Constants of the drift test, shared with updateDriftSound.
 #define DRIFT_EPSILON     s_floatEpsilon[0] // .sdata: 2^-23, the "is zero" tolerance
 #define DRIFT_MIN_SPEED   lbl_80561788    // .sdata2: 5.0f, least speed a drift counts at
 #define DRIFT_MAX_TIME    F32_HALF    // .sdata2: 0.5f, most the ground timer may read
 #define DRIFT_KEEP_SLIP   lbl_8056178C    // .sdata2: 0.15f, sideways share of speed that keeps a drift going
 #define DRIFT_START_SLIP  lbl_80561790    // .sdata2: 0.35f, sideways share of speed that starts one
 #define DRIFT_TIME_DECAY  lbl_80561794    // .sdata2: 8.0f, fades the drift level as ground time grows
 #define DRIFT_VOLUME_SCALE lbl_80561798   // .sdata2: 0.4f, scales drift level into the drift sound's volume
 class Fn8015B404Obj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual f32 v18(s32); virtual void v19();
    virtual void v20(); virtual s32 v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(f32*);
};

extern "C" f32 F32_HALF;
extern "C" s32 lbl_8055A058[1];
extern "C" f32 lbl_8056179C;
extern "C" f32 lbl_805617C4;
extern "C" f32 readFrameTime(void);
extern "C" f32 getDifficultySettingFloat(const char*);
extern "C" void* formatScoreWithCommas(void*,s32,u32);
extern "C" void* getRegisteredObject(s32);
struct Item38 { u8 pad[0x14]; s32 val; u8 pad2[0x20]; };
struct Word4 { s32 v; };

struct JumpComboTracker {
    void* vtable;
    s32 courseIndex;      /* 0x04 */
    u8* records;          /* 0x08: recordCount records, 0x38 bytes each */
    s32 padC;
    s32 recordCount;      /* 0x10: number of records */
    u8 recordsData[0x230];
    s32 config;           /* 0x244 */
    s32 pad248;
    f32 level24C;         /* progress the counters have to pass */
    f32 valueGain;        /* 0x250: scales the value read for the current record */
    f32 pad254;
    s32 time258;          /* seconds since the last reset */
    s32 pad25C;
    s32 pad260;
    s32 pad264;
    s32 instance268;      /* 0x268: instance whose progress is counted, 0 for none */
};

// Frame-driven player over a list of 0x38-byte records (mRecords / mCount).
// BonusTracker_updateFromPlayer and BonusTracker_updateFromInput advance the progress counters by
// (speed * lbl_8056177C) each frame, lbl_8056177C being one 60 Hz frame
// (0.0166834 s); emitBonusTrackerValue, BonusTracker_updateStandalone and finalizeBonusIfPending
// emit the current record's value and reset the counters.
class BonusTrackerObj {
public:
 virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual f32 v20(s32); virtual void v21(); virtual void v22(); virtual s32 v23();
 virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
 virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
 virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(f32*);
 virtual void v36(); virtual s32 v37(); virtual void v38(f32); virtual s32 v39();

  s32 m4;
  u8* mRecords;      // 0x08: mCount records, 0x38 bytes each
  s32 mCount;        // 0x0C: number of records
  u8 mPad10[0x238];
      s32 mStepFlag248;  // 0x248: nonzero enables the per-step instance clear
    f32 mLevel24C;     // 0x24C: progress the counters have to pass
    f32 mGain250;      // 0x250: scales the value read for the current record
    f32 m254;          // 0x254: hold/combo window timer: decays one frame per update, reloaded from mGain250 on a combo step
    f32 mTime258;      // 0x258: seconds since the last reset (one frame per update)
    f32 mProgress25C;  // 0x25C: main progress counter
    f32 mProgress260;  // 0x260: progress of the instance held at 0x268
    f32 mProgress264;  // 0x264: second progress counter
    s32 mInstance268;  // 0x268: the instance whose progress 0x260 counts, 0 for none
    u8 mJumpFlag26C;   // 0x26C: a jump was registered; cleared after the combo loop
    u8 mPad26D[3];
    f32 mAccruedTime270; // 0x270: combo time accrued since the last award (seconds)
    s32 mComboLevel274;  // 0x274: current jump-combo level
    s32 mPendingJumps278;// 0x278: jumps waiting to be awarded
 };




typedef void (*vfn0_t)(void*);
class JStudio_JAudio {
public:
    class TAdaptor_sound {
    public:
        void endSound_fadeOut_(u32 arg0);
    };
};
namespace JStudio {
class JAudio {
public:
    class TAdaptor_sound {
    public:
        void endSound_fadeOut_(u32 arg0);
    };
};
}

extern "C" s32 gCarTable[];
extern "C" char s_bonusTrackerBaseVtable[];
extern "C" char lbl_8032EBF8[];
extern "C" char s_jumpComboTrackerVtable[];
extern "C" f32 lbl_8056175C;
extern "C" void* memset(void*, s32, u32);
class Item8015E338 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual f32 v3(void*);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual s32 v34();
};

class Fn80159C34Obj {
public:
 virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
 virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17();
 virtual f32 v18(s32); virtual void a19(); virtual void a20(); virtual s32 v21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void v31(); virtual void v32(); virtual void v33(f32*); virtual void a34(); virtual void a35(); virtual void a36(); virtual s32 v37();
   s32 m4; u8 pad[0x24c]; f32 m254; /* hold timer: decays one frame per update */ s32 m258; f32 m25c; s32 m260; s32 m264;
};
// A frame-driven "player" over a list of records: mData (0x08) holds mCount
// (0x0C) records of 0x38 bytes, starting 0x14 into the object (10 at most;
// RingTracker_create builds one).  Each record starts with three s32 counters
// (+0x00, +0x04, +0x08), an f32 at +0x0C and the f32 value getScaledRecordValue reads
// at +0x10.  The tail holds the progress a record must pass to play (0x24C),
// the gain applied to its value (0x250), seconds since the last reset (0x258),
// the three progress counters advanced by speed * one frame (0x25C, 0x260,
// 0x264), the instance 0x260 counts for (0x268), an object to stop (0x26C)
// and the flags set by setBonusGainValue / BonusTracker_updateFromPlayer (0x270..0x273).
class Unk801577F0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual f32 v18(s32);
    virtual f32 v19(s32);
    virtual void v20();
    virtual s32 v21();
    virtual void v22();
    virtual s32 v23();
    virtual void v24();
    virtual void v25();
    virtual const char *GetCategoryName();  /* 0x70: the bonus-category name, the key into stunts.val */
    virtual void v27();
    virtual void v28();
    virtual s32 GetType();
    virtual void v30();
    virtual s32 v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
          virtual s32 v35();
      s32 m4;
      u8* mData;
      s32 mCount;
      u8 m54;
      u8 pad_55[0x23C];
              f32 m250;
        f32 m254;      // hold timer: decays one frame per update
      s32 m258;
    f32 m25c;
          s32 m260;
      s32 m264;
      s32 m268;
      s32 m26c;
      s32 m270;
            f32 m274;
      f32 m278;
      f32 m27c;
      virtual void v36();
      virtual s32 v37();
    };

class Unk8015A368C {
public:
    virtual void v0();
    virtual void v1(s32 arg = 0);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual f32 v18(s32);
    virtual void v19();
    virtual void v20();
    virtual s32 v21();
    virtual void v22();
    virtual s32 v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual s32 GetType();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(f32*);
    s32 m4;
    u8 pad_4[0x250];
    s32 m258;
    f32 m25c;
    s32 m260;
    s32 m264;
};

class Unk8015E910V {
public:
    virtual void v0(s32);
    virtual void v1(s32);
    virtual void v2(s32);
    virtual void v3(s32);
    virtual void v4(s32);
    virtual void v5(s32);
    virtual void v6(s32);
    virtual void v7(s32);
    virtual s32 v8(s32);
};

  class ContainerEntryV {
  public:
      virtual void v0(s32);
      virtual void v1(s32);
      virtual void v2(s32);
      virtual void v3(s32);
      virtual void v4(s32);
      virtual void v5(s32);
      virtual void v7(s32);
      virtual void v8(s32);
      virtual void v9(s32);
      virtual void v10(s32);
      virtual void v11(s32);
      virtual void v6(s32);
  };
  
  class Unk8015E9A4Base {
  public:
      virtual void b0(s32);
      virtual void b1(s32);
      virtual void b2(s32);
      virtual void b3(s32);
      virtual void b4(s32);
      virtual void b5(s32);
      virtual void b6(s32);
      virtual void b7(s32);
      virtual void b8(s32);
      virtual void b9(s32);
      virtual void b10(s32);
      virtual void b11(s32);
      virtual void b12(s32);
      virtual void b13(s32);
      virtual void b14(s32);
      virtual void b15(s32);
      virtual void b16(s32);
      virtual void b17(s32);
      virtual void b18(s32);
      virtual void b19(s32);
      virtual void b20(s32);
      virtual void b21(s32);
      virtual void b22(s32);
      virtual void b23(s32);
      virtual void b24(s32);
      virtual void b25(s32);
      virtual void b26(s32);
      virtual void b27(s32);
      virtual void b28(s32);
      virtual void b29(s32);
      virtual void b30(s32);
      virtual void b31(s32);
      virtual void b32(s32);
      virtual void b33(s32);
      virtual void b34(s32);
      virtual void b35(s32);
      virtual void b36(s32);
      virtual void b37(s32);
      virtual void b38(s32);
      virtual void b39(s32);
      virtual void b40(s32);
  };
  class Unk8015E9A4V : public Unk8015E9A4Base {
  public:
      virtual void v15(s32);
  };

class Unk801584D4 {
public:
    virtual void v0();
    virtual void call(s32, s32, s32);
};

extern "C" s32 bonusListenerList[];

struct BonusListenerVector {
    s32* items;
    s32 count;
};
typedef struct BonusListenerVector UnkFD34;

class UnkVt34 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual s32 v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(s32, s32, s32);
    virtual void v17();
    virtual void v18(s32);
    virtual void v19();
    virtual void v20(s32, f32);
};

class Unk801577F0V {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual s32 v21();
    virtual void v22();
    virtual s32 v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual s32 GetType();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(f32*);
    s32 m4;
    u8* mData;
    s32 mCount;
    u8 pad_10[0x40];
          s32 m50;
      u8 m54;
      u8 pad_55[0x1F3];
      s32 m248;
  };

class UnkVt33 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
};

extern "C" s32 fn_80128668(void*);
extern "C" s32 stricmp(const char *, const char *);
extern "C" void pushAwardsStat(s32, s32);
extern "C" s32 getRecordPlayerCount();
extern "C" s32 isReplayPlayback();
extern "C" void addPendingCounterValue(s32, s32);
extern "C" void getLocalizedText(void*);
extern "C" void pushAwardStatEvent(void*, s32);
extern void* stuntTypeTextKeys[];
extern "C" void *createSoundDash(void *, s32, s32, s32);
extern "C" f32 lbl_80561768;
#pragma push
#pragma small_data off
extern char s_bonusTrackerBaseVtable[];
extern "C" char sMissFlagSfx[];
extern char sCloseCallTrackerVTable[];
#pragma pop
extern char lbl_8032F0E8[];
extern f32 F32_ONE;
extern f32 F32_ZERO;
extern f32 lbl_8056177C;
extern f32 gNoGainValue;
extern f32 s_floatEpsilon[];
extern f32 sCurrentGameTime;
extern "C" void Abend_Log(const char *, ...);
extern "C" __declspec(section ".data") char lbl_8032E4E0[];
extern "C" void *lbl_8055A064;
extern "C" void *operatorNew(u32, void *);

extern "C" s32 sBonusCategoryNames[];
// 15 bonus-category name strings ("air", "nice_landing", ...), indexed by
// BonusTracker::GetType(); getBonusCategoryIndex looks names up in it.
#pragma scheduling invalid_target
/* Returns nonzero when the car entry at carIndex carries the 'ACAR' tag at offset 0x10. */ extern "C" s32 hasAcarTag(s32 carIndex) {
    /* Return nonzero if the car entry at carIndex in gCarTable has the 'ACAR' tag at offset 0x10. */
    s32 *carEntry = (s32 *)gCarTable[carIndex];
    s32 tag = carEntry[4];
    return tag == 0x41434152;
}
#pragma scheduling on
struct VObj;
extern "C" void loadBonusStuntTable(VObj*);
extern "C" s32 getTrackerArrayCount(void*);
extern "C" s32 trackerArrayElementAddr(s32*, s32);
extern "C" void* RingTracker_create(void*, s32, s32);
extern "C" void* CrashTracker_create(void*, s32, s32);
extern "C" void* CarHitTracker_create(void*, s32, s32);
extern "C" void* JumpComboTracker_create(void*, s32, s32);
extern "C" void* ThrowTracker_create(void*, s32, s32);
extern "C" void* SpinTracker_create(void*, s32, s32);
extern "C" void* CloseCallTracker_create(void*, s32, s32, void*);
extern "C" void* DriftTracker_create(void*, s32, s32, void*);
extern "C" void* AirTracker_create(void*, s32, s32, void*);
extern "C" void* TrackerArray_push(void*, s32*);
extern "C" void* createCounterSoundHolder(void*, s32, s32, s32);
extern "C" void bonusGroupNoopResetHook(void*);
extern "C" void initTrackerArray(void*);
extern "C" void setBonusGroupVTable(void**);
extern "C" void* operatorNew(u32, void*);
extern "C" char sArrayTrackerVTable[];
extern "C" void* BonusGroup_create(s32 configPtr, s32 courseIndex, s32 initValue) {
    #pragma scheduling invalid_target
    /* Build the per-course group of bonus trackers (ArrayTracker): reset this
       course's score multiplier, allocate the group, attach the counter-sound
       holder, then create and register its nine category trackers. */
    s32 initValueCopy;
    lbl_8042FD08[courseIndex] = F32_ONE;
    u8* group = (u8*)operatorNew(0x5C, (void*)(lbl_8032E4E0 + 0x53C));
    if (group != 0) {
        initValueCopy = initValue;
        char* allocLabels = lbl_8032E4E0;
        setBonusGroupVTable((void**)group);
        *(void**)group = (void*)sArrayTrackerVTable;
        initTrackerArray(group + 4);
        bonusGroupNoopResetHook(&initValueCopy);
        void* counterSoundHolder = operatorNew(0x10, (void*)(allocLabels + 0x54C));
        if (counterSoundHolder != 0) {
            counterSoundHolder = createCounterSoundHolder(counterSoundHolder, (s32)(allocLabels + 0x558), (s32)(allocLabels + 0x564), courseIndex);
        }
        *(void**)(group + 0x50) = counterSoundHolder;
        void *ringTracker, *crashTracker, *carHitTracker, *jumpComboTracker, *throwTracker, *spinTracker, *closeCallTracker, *driftTracker, *airTracker;
        void* tracker;
        tracker = operatorNew(0x27C, (void*)(allocLabels + 0x570));
        if (tracker != 0) {
            tracker = AirTracker_create(tracker, configPtr, courseIndex, *(void**)(group + 0x50));
        }
        airTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&airTracker);
        tracker = operatorNew(0x27C, (void*)(allocLabels + 0x57C));
        if (tracker != 0) {
            tracker = DriftTracker_create(tracker, configPtr, courseIndex, *(void**)(group + 0x50));
        }
        driftTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&driftTracker);
        tracker = operatorNew(0x2DC, (void*)(allocLabels + 0x58C));
        if (tracker != 0) {
            tracker = CloseCallTracker_create(tracker, configPtr, courseIndex, *(void**)(group + 0x50));
        }
        closeCallTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&closeCallTracker);
        tracker = operatorNew(0x280, (void*)(allocLabels + 0x59C));
        if (tracker != 0) {
            tracker = SpinTracker_create(tracker, configPtr, courseIndex);
        }
        spinTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&spinTracker);
        tracker = operatorNew(0x2F4, (void*)(allocLabels + 0x5A8));
        if (tracker != 0) {
            tracker = ThrowTracker_create(tracker, configPtr, courseIndex);
        }
        throwTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&throwTracker);
        tracker = operatorNew(0x27C, (void*)(allocLabels + 0x5B8));
        if (tracker != 0) {
            tracker = JumpComboTracker_create(tracker, configPtr, courseIndex);
        }
        jumpComboTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&jumpComboTracker);
        tracker = operatorNew(0x29C, (void*)(allocLabels + 0x5C8));
        if (tracker != 0) {
            tracker = CarHitTracker_create(tracker, configPtr, courseIndex);
        }
        carHitTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&carHitTracker);
        tracker = operatorNew(0x254, (void*)(allocLabels + 0x5D8));
        if (tracker != 0) {
            tracker = CrashTracker_create(tracker, configPtr, courseIndex);
        }
        crashTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&crashTracker);
        tracker = operatorNew(0x27C, (void*)(allocLabels + 0x5E8));
        if (tracker != 0) {
            tracker = RingTracker_create(tracker, configPtr, courseIndex);
        }
        ringTracker = tracker;
        TrackerArray_push(group + 4, (s32*)&ringTracker);
        s32 index = 0;
        while (index < getTrackerArrayCount(group + 4)) {
            loadBonusStuntTable(*(VObj**)(u32)trackerArrayElementAddr((s32*)(group + 4), index));  /* its stunt table */
            index++;
        }
        *(u8*)(group + 0x54) = 1;
        *(s32*)(group + 0x58) = courseIndex;
    }
    return group;
}

/* The list of a course group's bonus trackers (initTrackerArray sets it up,
   TrackerArray_push appends to it): the items pointer at +0x00 starts out aimed at
   the inline storage at +0x0C, the element count is at +0x04 and the capacity
   (0x10 items at first) at +0x08. */
struct TrackerArray {
    void **items;
    s32 count;
    s32 capacity;
    void *inlineItems[0x10];
};

/* Get the element count stored at +4 in an array holder. */
/* Return the number of elements currently held by a TrackerArray (its +4 count field). */ extern "C" s32 getTrackerArrayCount(void* arrayHolder) {
    return ((TrackerArray*)arrayHolder)->count;
}

extern "C" void* getQuietValueFile(void*);
extern "C" void* getValueFile(void*);
extern "C" void releaseValueFile(void*);
extern "C" void fn_801345D8(void*, s32, void*, ...);
/* loadBonusStuntTable is handed one of the group's bonus trackers (an Unk801577F0) as
   this opaque object pointer; it casts it where it reads the tracker's fields. */
/* The two stunt value files loadBonusStuntTable reads a tracker's table from, and the
   .sdata strings naming the values a stunt entry holds.  The keys are declared
   as scalars and used through &label, which keeps their addresses sda21
   relocations the way the original's do. */
extern "C" char lbl_8032EAD4[]; /* "stunts.val": the per-course stunt values */
extern "C" char lbl_8032EAE0[]; /* "stuntdef.val": the default stunt values */
extern "C" char lbl_8055A030;   /* "default" */
extern "C" char lbl_8055A038;   /* "rank" */
extern "C" char lbl_8055A040;   /* "adj" */
extern "C" char lbl_8055A044;   /* "" */
extern "C" char lbl_8055A048;   /* "thresh" */
extern "C" char lbl_8055A050;   /* "pts" */
extern "C" char lbl_8055A054;   /* "%s " */
#define STUNTS_VAL          lbl_8032EAD4
#define STUNTDEF_VAL        lbl_8032EAE0
#define STUNT_GROUP_DEFAULT (&lbl_8055A030) /* the group an unknown category falls back to */
#define STUNT_KEY_RANK      (&lbl_8055A038) /* "rank": the record the entry fills */
#define STUNT_KEY_ADJ       (&lbl_8055A040) /* "adj": the entry's adjustment name */
#define STUNT_ADJ_NONE      (&lbl_8055A044) /* "": what an entry without one reads */
#define STUNT_KEY_THRESH    (&lbl_8055A048) /* "thresh": progress the record needs */
#define STUNT_KEY_PTS       (&lbl_8055A050) /* "pts": the points the record is worth */
#define STUNT_FMT_ADJ       (&lbl_8055A054) /* "%s ": the adjustment name in the record */

/* One object of a parsed "*.val" value file: getQuietValueFile / getValueFile open one
   by name and releaseValueFile closes it again.  Its values are looked up by the key
   string they are stored under, and a group hands out its entries by index
   until one comes back null. */
struct ValueObject {
    virtual ValueObject *getGroup(const char *key);                   /* 0x08 */
    virtual void m0C();
    virtual s32 hasKey(const char *key);                              /* 0x10 */
    virtual void m14();
    virtual const char *getString(const char *key, const char *def);  /* 0x18 */
    virtual s32 getInt(const char *key);                              /* 0x1C */
    virtual s32 getIntDefault(const char *key, s32 def);              /* 0x20 */
    virtual f32 getFloat(const char *key);                            /* 0x24 */
    virtual f32 getFloatDefault(const char *key, f32 def);            /* 0x28 */
    virtual void m2C(); virtual void m30(); virtual void m34(); virtual void m38();
    virtual void m3C(); virtual void m40(); virtual void m44(); virtual void m48();
    virtual void m4C(); virtual void m50(); virtual void m54(); virtual void m58();
    virtual void m5C();
    virtual ValueObject *getEntry(s32 index);                         /* 0x60 */
};

/* One 0x38-byte stunt record of a bonus tracker's table: loadBonusStuntTable loads it
   from a stunt value entry, resetBonusTrackerPlayer / resetTracker clear it again, and
   getScaledRecordValue reads the points back out of it. */
struct StuntRecord {
    s32 counter0;    /* 0x00: the three counters a played record keeps */
    s32 counter4;    /* 0x04 */
    s32 counter8;    /* 0x08 */
    f32 reached;     /* 0x0C: 0.0f while the record has not played */
    f32 points;      /* 0x10: the entry's "pts" value */
    s32 thresh;      /* 0x14: the entry's "thresh" value */
    char name[0x20]; /* 0x18: the entry's "adj" text, written as "%s " */
};
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void loadBonusStuntTable(VObj *tracker) {
    /* Fill one bonus tracker's stunt table from the game's stunt value files.
       "stunts.val" (the per-course values) is opened first and "stuntdef.val"
       (the defaults) next; the tracker's own category name picks the group of
       entries to read, falling back to the default file and finally to its
       "default" group.  Every entry of that group becomes one 0x38-byte record
       at the rank it names: its "thresh" value, its "pts" value (the matching
       "default" entry's when it comes out negative) and its "adj" text written
       into the record's name.  Both files are closed again on the way out, the
       per-course one only when it is not the default file as well. */
    ValueObject *stunts = (ValueObject *)getQuietValueFile(STUNTS_VAL);
    ValueObject *stuntDef = (ValueObject *)getValueFile(STUNTDEF_VAL);
    ValueObject *group;
    if (stunts == 0) {
        stunts = stuntDef;
    }
    const char *category = ((Unk801577F0 *)tracker)->GetCategoryName();
    if (stunts->hasKey(category) != 0) {
        group = stunts->getGroup(category);
    } else if (stuntDef->hasKey(category) != 0) {
        group = stuntDef->getGroup(category);
    } else {
        group = stuntDef->getGroup(STUNT_GROUP_DEFAULT);
    }
    if (group != 0) {
        ValueObject *entry = group->getEntry(0);
        f32 zero = F32_ZERO; // 0.0f, the value every record starts at
        s32 index = 0;
        while (entry != 0) {
            s32 rank = entry->getInt(STUNT_KEY_RANK);
            const char *adj = entry->getString(STUNT_KEY_ADJ, STUNT_ADJ_NONE);
            s32 thresh = entry->getIntDefault(STUNT_KEY_THRESH, 0);
            f32 pts = entry->getFloatDefault(STUNT_KEY_PTS, F32_ZERO);
            if (pts < zero) {
                pts = stuntDef->getGroup(STUNT_GROUP_DEFAULT)->getEntry(index)->getFloat(STUNT_KEY_PTS);
            }
            s32 offset = rank * 0x38;
            ((Unk801577F0 *)tracker)->mCount++;
            char *records = (char *)((Unk801577F0 *)tracker)->mData;
            *(s32 *)(records + offset) = 0;
            char *rec = records + offset;
            *(s32 *)(rec + 4) = 0;
            *(s32 *)(rec + 8) = 0;
            *(f32 *)(rec + 12) = zero;
            *(f32 *)(rec + 16) = pts;
            *(s32 *)(rec + 20) = thresh;
            fn_801345D8(rec + 24, 0x20, STUNT_FMT_ADJ, adj);
            index++;
            entry = group->getEntry(index);
        }
    }
    if (stunts != stuntDef) {
        releaseValueFile(stunts);
    }
    releaseValueFile(stuntDef);
}
// Return the bonus-category name string for a tracker, indexed by its GetType() category.
/* Return the bonus-category name string for a tracker, indexed by its GetType() category. */ extern "C" s32 getBonusCategoryName(Unk801577F0* tracker) {
    return sBonusCategoryNames[tracker->GetType()];
}

/* Byte address of the index-th 4-byte element of the array whose base pointer is stored at arrayBase. */ extern "C" s32 trackerArrayElementAddr(s32* arrayBase, s32 index) {
    /* Byte address of element `index` (4-byte stride) in the array whose base
     * pointer is stored at `arrayBase`. */
    return *arrayBase + index * 4;
}

#pragma auto_inline off
#pragma dont_inline on
extern "C" char lbl_8032EB58[];
extern "C" char lbl_8032EAF0[];
extern "C" void* createSoundDash(void*, s32, s32, s32);
extern "C" s32 hasAcarTag(s32);
#pragma auto_inline off
#pragma dont_inline on
#pragma small_data off
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
extern "C" void* RingTracker_create(void* self, s32 config, s32 courseIndex) {
    /* Constructor for the 0x27C-byte ring tracker (built as ringTracker by
     * BonusGroup_create): install the base vtable, zero the 0x38-byte record array,
     * store the config/course values and the final vtable, then create the
     * "ringhit.sfx" sound unless the course is the player's own car. */
    struct Tail {
        u8 pad[0x244];
        s32 config;       /* 0x244 */
        unsigned unused00;/* 0x248 */
        f32 unused04;     /* 0x24C */
        f32 gain;         /* 0x250 */
        f32 unused08;     /* 0x254 */
        s32 unused0C;     /* 0x258 */
        long unused10;    /* 0x25C */
        long unused14;    /* 0x260 */
        s32 unused18;     /* 0x264 */
        s32 unused1C;     /* 0x268 */
        s32 unused20;     /* 0x26C */
        s32 unused24;     /* 0x270 */
        s32 courseIndex2; /* 0x274 */
        void* ringSound;  /* 0x278 */
    };
    register u8* record = (u8*)self + 0x14;
    *(void**)((u8*)self + 8) = record;
    *(void**)self = &s_bonusTrackerBaseVtable;
    *(s32*)((u8*)self + 0x10) = 10;
    *(s32*)((u8*)self + 0xC) = 0;
    do {
        memset(record, 0, 4);
        record += 0x38;
    } while (record < (u8*)self + 0x244);

    f32 ringGain = 2.0f;
    u32 zero = 0;
    *(s32*)((u8*)self + 0xC) = zero;
    *(s32*)((u8*)self + 4) = courseIndex;
    ((Tail*)self)->config = config;
    ((Tail*)self)->unused0C = zero;
    ((Tail*)self)->gain = ringGain;
    ((Tail*)self)->unused1C = zero;
    ((Tail*)self)->unused00 = zero;
    *(void**)self = &lbl_8032EB58;
    ((Tail*)self)->courseIndex2 = courseIndex;

    bool createRingSound = !hasAcarTag(courseIndex);
    if (createRingSound) {
        ((Tail*)self)->ringSound = createSoundDash(lbl_8032EAF0, 1, courseIndex, 2);
    } else {
        ((Tail*)self)->ringSound = (void*)zero;
    }
    return self;
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma small_data reset
#pragma dont_inline reset
#pragma auto_inline reset
/* Conditional destructor/cleanup helper: clears embedded fields and optionally frees the object. */
/* Clear embedded fields at 0x8/0xC/0x10, then free the ring-heap object when shouldDelete > 0. */ extern "C" void* freeRingObject(void* self, s32 shouldDelete) {
 if (self != 0) {
 if (self != 0) {
 if ((u32)self + 8 != 0) {
 if ((u32)self + 8 != 0) {
 if ((u32)self + 8 != 0) {
 *(u32*)((char*)self + 8) = 0;
 *(u32*)((char*)self + 0xC) = 0;
 *(u32*)((char*)self + 0x10) = 0;
 }}}
 }
 if (shouldDelete > 0) fn_80128668(self);
 }
 return self;
}

/* Destroy/clear embedded fields at offsets 0x08, 0x0C, 0x10 when present, then optionally free the object. */
/* Bonus-tracker destructor: clear the record fields at +8/+C/+10, then delete the tracker when shouldFree > 0. */ extern "C" void* clearAndFreeBonusTracker(void* tracker, s32 shouldFree) {
 if (tracker != 0) {
 
 if ((u32)tracker + 8 != 0) {
 if ((u32)tracker + 8 != 0) {
 if ((u32)tracker + 8 != 0) {
 *(u32*)((char*)tracker + 8) = 0;
 *(u32*)((char*)tracker + 0xC) = 0;
 *(u32*)((char*)tracker + 0x10) = 0;
 }}}
 
 if (shouldFree > 0) fn_80128668(tracker);
 }
 return tracker;
}

#pragma small_data off
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
extern "C" void* CrashTracker_create(void* self, s32 config, s32 courseIndex) {
    /* Constructor for the 0x254-byte crash tracker (built as crashTracker by
       BonusGroup_create): install the base vtable, zero the ten 0x38-byte record
       slots, store the config/courseIndex fields and the final vtable. */
    struct Tail {
        u8 pad[0x244];
        s32 config;        /* 0x244 */
        s32 unused00;      /* 0x248 */
        s32 courseIndex2;  /* 0x24C */
    };
    u8* record = (u8*)self + 0x14;
    *(void**)((u8*)self + 8) = record;
    *(void**)self = &s_bonusTrackerBaseVtable;
    *(s32*)((u8*)self + 0x10) = 10;
    *(s32*)((u8*)self + 0xC) = 0;
    do {
        memset(record, 0, 4);
        record += 0x38;
    } while (record < (u8*)self + 0x244);
    *(s32*)((u8*)self + 4) = courseIndex;
    *(s32*)((u8*)self + 0xC) = 0;
    ((Tail*)self)->config = config;
    ((Tail*)self)->unused00 = 0;
    ((Tail*)self)->courseIndex2 = courseIndex;
    *(void**)self = &lbl_8032EBF8;
    return self;
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma small_data reset
/* Clears three fields at +8/+C/+10 and optionally frees the object (arg1 > 0). */
/* Bonus-tracker destructor: clears the record fields at +8/+C/+10, then deletes the object via the C++ free path when shouldFree > 0. */ extern "C" void* destroyBonusTracker(void* object, s32 shouldFree) {
 if (object != 0) {
 if (object != 0) {
 if ((u32)object + 8 != 0) {
 if ((u32)object + 8 != 0) {
 if ((u32)object + 8 != 0) {
 *(u32*)((char*)object + 8) = 0;
 *(u32*)((char*)object + 0xC) = 0;
 *(u32*)((char*)object + 0x10) = 0;
 }}}
 }
 if (shouldFree > 0) fn_80128668(object);
 }
 return object;
}

#pragma push
#pragma small_data off
extern "C" void* CarHitTracker_create(void* arg0, s32 arg1, s32 arg2) {
    extern char lbl_8032EDD4[];
    u8* ptr = (u8*)arg0 + 0x14;
    u8 *temp;
    u8 *temp2;
    *(void**)((u8*)arg0 + 8) = ptr;
    *(void**)arg0 = &s_bonusTrackerBaseVtable;
    *(s32*)((u8*)arg0 + 0x10) = 10;
    *(s32*)((u8*)arg0 + 0xC) = 0;
    do {
        memset(ptr, 0, 4);
        ptr += 0x38;
    } while (ptr < (u8*)arg0 + 0x244);
    temp = (u8*)arg0;
    *(s32*)(temp + 4) = arg2;
    *(s32*)(temp + 0xC) = 0;
    *(s32*)(temp + 0x244) = arg1;
    *(s32*)(temp + 0x248) = 0;
    *(void**)arg0 = &lbl_8032EDD4[0];
    struct Elem { f32 x; f32 y; };
    Elem* q = (Elem*)((u8*)arg0 + 0x24C);
    do {
        q->x = 0.0f;
        q++;
    } while (q < (Elem*)((u8*)arg0 + 0x28C));
    temp2 = (u8*)arg0;
    *(s32*)(temp2 + 0x298) = arg2;
    *(f32*)(temp2 + 0x290) = 0.0f;
    *(f32*)(temp2 + 0x28C) = 0.0f;
    *(u8*)(temp2 + 0x294) = 0;
    for (int i = 0; i < 8; i++) {
        ((Elem*)((u8*)arg0 + 0x24C))[i].x = 0.0f;
    }
    return arg0;
}
extern "C" void* JumpComboTracker_create(void* arg0, s32 arg1, s32 arg2);
#pragma opt_peephole off
extern "C" void* JumpComboTracker_create(void* self, s32 config, s32 courseIndex) {
    /* Constructor for the 0x27C-byte jump-combo tracker (built as jumpComboTracker
       by BonusGroup_create): install the base tracker vtable, zero the ten
       0x38-byte records, store the config/course values, set the value gain to
       999.0 and install the jump-combo vtable. */
    u8* record = (u8*)self + 0x14;
    *(void**)((u8*)self + 8) = record;
    *(void**)self = s_bonusTrackerBaseVtable;
    *(s32*)((u8*)self + 0x10) = 10;
    *(s32*)((u8*)self + 0xC) = 0;
    do {
        memset(record, 0, 4);
        record += 0x38;
    } while (record < (u8*)self + 0x244);
    f32 valueGain = 999.0f;
    *(s32*)((u8*)self + 0xC) = 0;
    *(s32*)((u8*)self + 4) = courseIndex;
    ((JumpComboTracker*)self)->config = config;
    *(s32*)((u8*)self + 0x258) = 0;
    *(f32*)((u8*)self + 0x250) = valueGain;
    *(s32*)((u8*)self + 0x268) = 0;
    *(s32*)((u8*)self + 0x248) = 0;
    *(void**)self = s_jumpComboTrackerVtable;
    return self;
}
#pragma push
#pragma opt_propagation off
extern "C" void *ThrowTracker_create(void *self, s32 arg1, s32 arg2)
{
    extern char lbl_8032EF08[];
    extern char s_bonusTrackerBaseVtable[];
    char *base = (char *)self;
    char *p;
    char *q;
    char *end;

    p = base + 0x14;
    *(void **)(base + 0x8) = p;
    *(void **)base = s_bonusTrackerBaseVtable;
    *(s32 *)(base + 0x10) = 10;
    *(s32 *)(base + 0xc) = 0;
    do {
        memset(p, 0, 4);
        p += 0x38;
    } while (p < base + 0x244);

    *(s32 *)(base + 0x4) = arg2;
    *(s32 *)(base + 0xc) = 0;
    *(s32 *)(base + 0x244) = arg1;
    *(s32 *)(base + 0x258) = 0;
    *(f32 *)(base + 0x250) = 0.5f;
    *(s32 *)(base + 0x268) = 0;
    *(s32 *)(base + 0x248) = 0;
    *(void **)base = lbl_8032EF08;
    q = base + 0x270;
    end = base + 0x2f0;
    do {
        *(s32 *)(q + 0x0) = 0;
        *(s32 *)(q + 0x4) = 0;
        q += 0x10;
    } while (q < end);

    *(s32 *)(base + 0x26c) = 0;
    *(u8 *)(base + 0x2f0) = 0;
    return self;
}
#pragma pop
extern "C" f32 F32_ONE;
extern "C" f32 lbl_80561758;
extern "C" void* getRaceStateBlock(void);
extern "C" f32 lbl_80561764;
extern "C" char lbl_8032EC98[];
#pragma small_data off
#pragma scheduling invalid_target
/* Constructor for the 0x27C-byte spin tracker (built as spinTracker by BonusGroup_create): install the base vtable, zero the 0x38-byte record array, store the config/course values, a 999.0f limit and the final vtable. */ extern "C" void* SpinTracker_create(void* self, s32 config, s32 courseIndex) {
    /* Constructor for a 10-record track object: install the base vtable, zero the
     * 0x38-byte records, then store the owner/initial values and final vtable. */
    u8* record = (u8*)self + 0x14;
    *(void**)((u8*)self + 8) = record;
    *(void**)self = s_bonusTrackerBaseVtable;
    *(s32*)((u8*)self + 0x10) = 10;
    *(s32*)((u8*)self + 0xC) = 0;
    do {
        memset(record, 0, 4);
        record += 0x38;
    } while (record < (u8*)self + 0x244);
    f32 zero;
    f32 initialLimit = 999.0f;
    zero = 0.0f;
    *(s32*)((u8*)self + 0xC) = 0;
    *(s32*)((u8*)self + 4) = courseIndex;
    ((JumpComboTracker*)self)->config = config;
    *(s32*)((u8*)self + 0x258) = 0;
    *(f32*)((u8*)self + 0x250) = initialLimit;
    *(s32*)((u8*)self + 0x268) = 0;
    *(s32*)((u8*)self + 0x248) = 0;
    *(void**)self = lbl_8032EC98;
    *(s32*)((u8*)self + 0x270) = courseIndex;
    *(f32*)((u8*)self + 0x27C) = zero;
    return self;
}
#pragma push
#pragma opt_propagation off
/* Construct a 0x2DC-byte CloseCallTracker: base vtable then the close-call vtable, zero the sub-entries, store config/course and the 2.5 gain, and attach a missflag.sfx SoundDash. */ extern "C" void *CloseCallTracker_create(void *arg0, s32 arg1, s32 arg2, void *arg3)
{
  struct Tail
  {
    u8 pad[0x244];
    s32 arg1;
  };
  register u8 *ptr = ((u8 *) arg0) + 0x14;
  *((void **) arg0) = s_bonusTrackerBaseVtable;
  *((void **) (((u8 *) arg0) + 8)) = ptr;
  *((s32 *) (((u8 *) arg0) + 0x10)) = 10;
  *((s32 *) (((u8 *) arg0) + 0x0C)) = 0;
  do
  {
    memset(ptr, 0, 4);
    ptr += 0x38;
  }
  while (ptr < ((u8 *) arg0) + 0x244);
  f32 gain = 2.5f;
  *((s32 *) (((u8 *) arg0) + 4)) = arg2;
  *((s32 *) (((u8 *) arg0) + 0x0C)) = 0;
  ((Tail *) arg0)->arg1 = arg1;
  *((s32 *) (((u8 *) arg0) + 0x258)) = 0x41206;
  *((f32 *) (((u8 *) arg0) + 0x250)) = gain;
  *((s32 *) (((u8 *) arg0) + 0x268)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x248)) = 0;
  *((void **) arg0) = sCloseCallTrackerVTable;
  *((void **) (((u8 *) arg0) + 0x2D8)) = createSoundDash(&sMissFlagSfx, 1, arg2, 0);
  *((s32 *) (((u8 *) arg0) + 0x2CC)) = 0;
  return arg0;
}
#pragma pop
extern "C" f32 lbl_8056176C;
#pragma push
#pragma scheduling 603
extern "C" void* DriftTracker_create(void* arg0, s32 arg1, s32 arg2, void* arg3) {
#pragma scheduling reset
    struct Tail {
        u8 pad244[0x244];
        u32 field244;
        s32 field248;
        f32 field24C;
        f32 field250;
        f32 field254;
        s32 field258;
        s32 field25C;
        s32 field260;
        s32 field264;
        s32 field268;
        s32 field26C;
        u8 pad270[8];
        s32 field278;
    };
    u8 *end = (u8 *)arg0 + 0x244;
    u8 *ptr = (u8 *)arg0 + 0x14;
    s32 zero = 0;
    *(void **)((u8 *)arg0 + 8) = ptr;
    *(void **)arg0 = &s_bonusTrackerBaseVtable;
    *(s32 *)((u8 *)arg0 + 0x10) = 10;
    *(s32 *)((u8 *)arg0 + 0x0C) = 0;
    do {
        memset(ptr, 0, 4);
        ptr += 0x38;
    } while (ptr < end);
    ((Tail *)arg0)->field248 = zero;
    *(s32 *)((u8 *)arg0 + 0x0C) = zero;
    ((Tail *)arg0)->field244 = arg1;
    *(s32 *)((u8 *)arg0 + 4) = arg2;
    ((Tail *)arg0)->field24C = 15.0f;
    ((Tail *)arg0)->field268 = 0x40902;
    ((Tail *)arg0)->field250 = 1.0f;
    ((Tail *)arg0)->field254 = 305.0f;
    ((Tail *)arg0)->field248 = zero;
    ((Tail *)arg0)->field26C = zero;
    *(void **)arg0 = &lbl_8032F0E8;
    ((Tail *)arg0)->field278 = zero;
    if (((Tail *)arg0)->field26C != 0) {
        u8 *zeroPtr = (u8 *)((Tail *)arg0)->field26C;
        if (zeroPtr != 0) {
            zeroPtr[0x4D] = 1;
            *(f32 *)(zeroPtr + 8) = 305.0f;
        }
    }
    ((Tail *)arg0)->field26C = 0;
    return arg0;
}
#pragma pop
/* Bonus-tracker destructor variant: clear the embedded record-list fields (+8/+C/+10), then free the tracker via the C++ free path when shouldDelete > 0; returns the object. */ extern "C" void* clearRecordsAndFreeTracker(void* tracker, s32 shouldDelete) {
    // Destroy/clear an embedded object: zero its pointer/count fields, then optionally free it.
    if (tracker != 0) {
        if (tracker != 0) {
            if ((u32)tracker + 8 != 0) {
                if ((u32)tracker + 8 != 0) {
                    if ((u32)tracker + 8 != 0) {
                        *(u32*)((char*)tracker + 8) = 0;
                        *(u32*)((char*)tracker + 0xC) = 0;
                        *(u32*)((char*)tracker + 0x10) = 0;
                    }
                }
            }
        }
        if (shouldDelete > 0) fn_80128668(tracker);
    }
    return tracker;
}

/* Append *pValue to the integer vector's data array, advance its count, and
 * return the address of the newly filled slot. */
/* Append *pValue to the integer vector's data array, advance its count, and return the address of the newly filled slot. */ extern "C" void *TrackerArray_push(void *vec, s32 *__restrict pValue) {
    s32 newIndex;
    s32 index = ((s32 *)vec)[1];
    s32 *data = *(s32 **)vec;
    newIndex = index + 1;
    ((s32 *)vec)[1] = newIndex;
    data[index] = *pValue;
    return &data[index];
}

extern "C" char lbl_8032F184[];
extern "C" f32 lbl_80561774;
extern "C" f32 lbl_80561770;
extern "C" void* AirTracker_create(void* self, s32 arg1, s32 arg2, void* arg3) {
    struct Tail {
        u8 pad244[0x244];
        s32 field244;
    };
    u8* p = (u8*)self + 0x14;
    *(void**)((u8*)self + 8) = p;
    *(void**)self = &s_bonusTrackerBaseVtable;
    *(s32*)((u8*)self + 0x10) = 10;
    *(s32*)((u8*)self + 0xC) = 0;
    loop_goto_1:
    {
        memset(p, 0, 4);
        p += 0x38;
    }
    if (p < (u8*)self + 0x244)
    {
        goto loop_goto_1;
    *(s32*)((u8*)self + 4) = arg2;
    }
    *(s32*)((u8*)self + 0x248) = 0;
    *(s32*)((u8*)self + 0xC) = 0;
    ((Tail*)self)->field244 = arg1;
    *(s32*)((u8*)self + 0x268) = 0x40901;
    *(f32*)((u8*)self + 0x24C) = 30.5f;
    *(f32*)((u8*)self + 0x250) = 1.0f;
    *(f32*)((u8*)self + 0x254) = 305.0f;
    *(s32*)((u8*)self + 0x248) = 0;
    *(s32*)((u8*)self + 0x26C) = 0;
    *(void**)self = &lbl_8032F184;
    *(s32*)((u8*)self + 0x278) = arg2;
    return self;
}

extern "C" void *createSoundDash(void *, s32, s32, s32);
extern "C" f32 lbl_80561778;
/* createCounterSoundHolder - initializes the two-slot counter-sound holder at
 * "holder": clears both slots, and unless the car at carIndex carries the 'ACAR'
 * tag (hasAcarTag), creates one SoundDash object per sfx name via createSoundDash
 * (first at holder+0, second at holder+4). Each new sound gets the default scale
 * 1.2f (lbl_80561778) at +4 and speed 1.0f (F32_ONE) at +8, raising the
 * sound's dirty flags (+0x4E scale, +0x4D speed) when the value differs. Finally
 * marks the holder active (holder+8 = 1) and returns it. */
extern "C" void *createCounterSoundHolder(void *holder, s32 firstSfx, s32 secondSfx, s32 carIndex) {
    s32 shouldAllocate = (hasAcarTag(carIndex) == 0);
    void *firstSound;
    void *secondSound;

    *(void **)((u8 *)holder + 4) = 0;
    *(void **)holder = 0;
    if (shouldAllocate) {
        firstSound = createSoundDash((void *)(u32)firstSfx, 1, carIndex, 0);
        *(void **)holder = firstSound;
        if (firstSound != 0) {
            f32 value = lbl_80561778;
            if (value != *(f32 *)((u8 *)firstSound + 4)) {
                *((u8 *)firstSound + 0x4e) = 1;
                *(f32 *)((u8 *)firstSound + 4) = value;
            }
            firstSound = *(void **)holder;
            value = F32_ONE;
            if (value != *(f32 *)((u8 *)firstSound + 8)) {
                *((u8 *)firstSound + 0x4d) = 1;
                *(f32 *)((u8 *)firstSound + 8) = value;
            }
        }
        secondSound = createSoundDash((void *)(u32)secondSfx, 1, carIndex, 0);
        *(void **)((u8 *)holder + 4) = secondSound;
        if (secondSound != 0) {
            f32 value = lbl_80561778;
            if (value != *(f32 *)((u8 *)secondSound + 4)) {
                *((u8 *)secondSound + 0x4e) = 1;
                *(f32 *)((u8 *)secondSound + 4) = value;
            }
            secondSound = *(void **)((u8 *)holder + 4);
            value = F32_ONE;
            if (value != *(f32 *)((u8 *)secondSound + 8)) {
                *((u8 *)secondSound + 0x4d) = 1;
                *(f32 *)((u8 *)secondSound + 8) = value;
            }
        }
    }
    *(s32 *)((u8 *)holder + 8) = 1;
    return holder;
}

/* No-op reset hook: BonusGroup_create passes the initial score-multiplier
 * pointer here while building a per-course bonus-tracker group, but this
 * base implementation ignores it (compiles to a bare 'blr'). */
extern "C" void bonusGroupNoopResetHook(void* initValue) {
}

extern "C" void initTrackerArray(void* array) {
    /* Initialize a bonus-tracker array: aim its items pointer at the inline
       storage at +0xC, then set the count to 0 and the capacity to 0x10. */
    TrackerArray* trackerArray = (TrackerArray*)array;
    trackerArray->items = trackerArray->inlineItems;
    trackerArray->capacity = 0x10;
    trackerArray->count = 0;
}

extern void lbl_8032F350(void);
/* Store a pointer to the default function-pointer table lbl_8032F350 through outTable. */
/* Stores a pointer to the default function-pointer table lbl_8032F350 through outTable. */ extern "C" void setBonusGroupVTable(void **outTable) {
    *outTable = (void *)&lbl_8032F350;
}

#pragma use_lmw_stmw off
/* Notify every registered listener in bonusListenerList by calling vtable slot 0 (+0x8). */
/* Dispatch a bonus event (type, category, record index) to every registered listener via vtable slot 0. */ extern "C" void notifyBonusListeners(s32 bonusType, s32 bonusCategory, s32 recordIndex) {
    struct Dummy {
        virtual void f0(s32, s32, s32);
    };
    int itemOffset;
    int index;
    index = 0;
    itemOffset = 0;
    while (index < ((BonusListenerVector*)bonusListenerList)->count) {
        void *listener = *(void **)((char *)((BonusListenerVector*)bonusListenerList)->items + itemOffset);
        ((Dummy *)listener)->f0(bonusType, bonusCategory, recordIndex);
        itemOffset += 4;
        index++;
    }
}
#pragma use_lmw_stmw reset
/* Append a listener object to the global bonusListenerList vector, which the notification loop later calls through vtable slot 0. */ extern "C" void addBonusListener(s32 listener) {
    /* Append a listener to the notification list at bonusListenerList. */
    s32* list = bonusListenerList;
    s32* items = (s32*)list[0];
    s32 count = list[1]++;
    items[count] = listener;
}
#pragma always_inline on
/* Index of obj in the bonusListenerList vector, or -1 if not present. */
static inline int findBonusListenerIndex(void *obj) {
    BonusListenerVector *l = (BonusListenerVector *)bonusListenerList;
    void **p = (void **)((volatile BonusListenerVector *)bonusListenerList)->items;
    int n = ((volatile BonusListenerVector *)l)->count;
    int i = 0;
    for (; i < n; i++) {
        if (*p == obj) return i;
        p++;
    }
    return -1;
}

/* Remove the listener at index: swap in the last item, then decrement count. */
static inline void removeBonusListenerAt(int index) {
    BonusListenerVector *l;
    int last;
    if (index < 0) return;
    l = (BonusListenerVector *)bonusListenerList;
    if (index >= l->count) return;
    last = l->count - 1;
    if (index != last) {
        void **items = (void **)((BonusListenerVector *)bonusListenerList)[0].items;
        items[index] = items[last];
    }
    ((volatile BonusListenerVector *)bonusListenerList)->count = ((volatile BonusListenerVector *)bonusListenerList)->count - 1;
}
#pragma push
#pragma inline_depth(8)
#pragma auto_inline on
#pragma dont_inline off
#pragma always_inline on
/* Remove listener from the bonus notification list if present (no-op otherwise). */
extern "C" void removeBonusListener(void *listener) {
    int index = findBonusListenerIndex(listener);
    if (index == -1) return;
    removeBonusListenerAt(index);
}
#pragma pop
/* Index of a bonus event name in sBonusCategoryNames (15 entries) via stricmp, or -1 if absent. */ extern "C" s32 getBonusCategoryIndex(const char* name) {
    const char** entry = (const char**)sBonusCategoryNames;
    u32 index = 0;
    for (;;) {
        if (stricmp(*entry, name) == 0) return index;
        entry++;
        index += 1;
        if (index >= 0xF) return -1;
    }
}

/* Destructor-like cleanup: clear the tracker's u32 fields at +0x8/+0xC/+0x10, then delete the object when shouldDelete > 0. */ extern "C" void* destroyEmbeddedTracker(void* self, s32 shouldDelete) {
    // Destroy/clear an embedded object: zero its pointer/count fields, then optionally free it.
    if (self != 0) {
        if (self != 0) {
            if ((u32)self + 8 != 0) {
                if ((u32)self + 8 != 0) {
                    if ((u32)self + 8 != 0) {
                        *(u32*)((char*)self + 8) = 0;
                        *(u32*)((char*)self + 0xC) = 0;
                        *(u32*)((char*)self + 0x10) = 0;
                    }
                }
            }
        }
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

extern "C" s32 stricmp(const char *, const char *);
/* Destructor-like cleanup: clear the object's three u32 fields at +0x8/+0xC/+0x10, then free the object (ring alloc source 3) when shouldDelete > 0. */ extern "C" void* destroyEmbeddedObject(void* object, s32 shouldDelete) {
    /* Destructor-like cleanup: clear three u32 fields at +0x8/+0xC/+0x10
       when present, then optionally free the object (delete flag > 0). */
    if (object != 0) {
        if (object != 0) {
            if (object != 0) {
                if ((u32)object + 8 != 0) {
                    if ((u32)object + 8 != 0) {
                        if ((u32)object + 8 != 0) {
                            *(u32*)((u8*)object + 8) = 0;
                            *(u32*)((u8*)object + 0xC) = 0;
                            *(u32*)((u8*)object + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (shouldDelete > 0) fn_80128668(object);
    }
    return object;
}

/* Destructor-like cleanup for an object with three u32 fields at offsets 0x8, 0xC, 0x10: clears them if present, and frees the object when shouldDelete > 0. */
/* Clears the entry-list fields at +0x8/+0xC/+0x10, then frees the object through the ring allocator when deleteFlag > 0. */ extern "C" void* destroyEntryList(void* self, s32 deleteFlag) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                if ((u32)self + 8 != 0) {
                    if ((u32)self + 8 != 0) {
                        if ((u32)self + 8 != 0) {
                            *(u32*)((u8*)self + 8) = 0;
                            *(u32*)((u8*)self + 0xC) = 0;
                            *(u32*)((u8*)self + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}

/* Zeroes the three counters and the float field at the head of each 0x38-byte record of the container (records @0x08, count @0x0C). */ extern "C" void resetRecordCounters(void *container) {
    /* Clear the first four fields of each 0x38-byte record in the container's data array. */
    f32 zeroFloat = F32_ZERO;
    s32 index = 0;
    s32 offset = 0;
    s32 zeroInt = 0;
    for (; index < *(s32 *)((u8 *)container + 0xC); ++index) {
        u8 *base = (u8 *)*(u32 *)((u8 *)container + 8);
        *(s32 *)(base + offset) = zeroInt;
        s32 *record = (s32 *)*(u32 *)((u8 *)container + 8);
        *(s32 *)((u8 *)record + offset + 4) = zeroInt;
        record = (s32 *)*(u32 *)((u8 *)container + 8);
        *(s32 *)((u8 *)record + offset + 8) = zeroInt;
        record = (s32 *)*(u32 *)((u8 *)container + 8);
        *(f32 *)((u8 *)record + offset + 0xC) = zeroFloat;
        offset += 0x38;
    }
}

/* Reset the frame-driven player (a BonusTrackerObj): clears the head of each of its
 * mCount 0x38-byte records -- the three counters at +0x0/+0x4/+0x8 and the
 * value at +0xC -- then drops the three progress counters and the elapsed-time
 * counter and lets the player refresh itself through vtable slot 0x84. */
/* Reset the bonus tracker: zero every record's counters, clear the progress/time counters, then call the player's vtable slot 0x84 refresh hook. */ extern "C" void resetBonusTrackerPlayer(Unk801577F0* player) {
    f32 fzero = F32_ZERO; // 0.0f
    s32 i = 0;
    s32 offset = 0;
    s32 zero = 0;
    for (; i < player->mCount; i++) {
        *(s32*)(player->mData + offset) = zero;
        *(s32*)(player->mData + offset + 4) = zero;
        *(s32*)(player->mData + offset + 8) = zero;
        *(f32*)(player->mData + offset + 0xC) = fzero;
        offset += 0x38;
    }
    f32 reset = F32_ZERO; // reloaded: the four counters below are floats
    BonusTrackerObj* self = (BonusTrackerObj*)player;
    self->mProgress25C = reset; // main progress counter
    self->mProgress260 = reset; // progress of the instance at 0x268
    self->mTime258 = reset;     // seconds since the last reset
    self->mProgress264 = reset; // second progress counter
    player->v31();              // slot 0x84, the player's own refresh hook
}

extern "C" f32 lbl_8056177C;
extern "C" s32 isNearlyZero(f32);
/* Guarded per-frame flush of a bonus tracker: if the main progress counter is above
   zero, emit the record being scored (through v35/v33), notify v38 when that value
   is real, then zero the progress counters and advance the elapsed time by one
   60 Hz frame. */
extern "C" void flushBonusTrackerIfProgress(void* player) {
    BonusTrackerObj* self = (BonusTrackerObj*)player;
    if (self->mProgress25C > 0.0f) {
        f32 emittedValue = 0.0f;
        if (self->mProgress25C > self->mLevel24C) {
            if (self->v23() > 0) {
                emittedValue = self->mGain250 * self->v20(self->v23());
                self->v35(&emittedValue); self->v33();
            }
        }
        if (isNearlyZero(emittedValue) == 0) self->v38(self->mProgress25C);
        f32 frameTime;
        f32 elapsed;
        f32 zero;
        elapsed = self->mTime258;
        frameTime = lbl_8056177C;
        zero = F32_ZERO;
        self->mProgress25C = zero;
        self->mProgress264 = zero;
        self->mTime258 = elapsed + frameTime;
    }
}

#pragma push
#pragma processor 750
extern "C" f32 getScaledRecordValue(Unk801577F0* player, s32 recordIndex) {
    /* Returns the f32 value (+0x10) of record `recordIndex`, or BONUS_NONE (0.0f) when the
       index is out of range.  When the shared AXFX state word carries flag 0x200000, the
       value is scaled by BONUS_DOUBLE (2.0x) while the mode-1 enable flag (0x270) is set,
       by BONUS_FULL (1.0x) while the mode-0 flag (0x271) is set, and forced to BONUS_NONE
       (0.0f) when neither is set. */
    struct RecordVtable {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual s32 GetRecordCount(s32);  /* vtable slot 0x4c: records held by the player */
    };
    f32 recordValue;
    f32 scale;
    if (recordIndex >= ((RecordVtable*)player)->GetRecordCount(recordIndex))
        recordValue = *(f32*)(player->mData + recordIndex * 0x38 + 0x10);
    else
        recordValue = BONUS_NONE; /* 0.0f */
    if ((*((u32*)getRaceStateBlock() + 1) & 0x200000) != 0) {
        if (*((u8*)player + 0x271) != 0) {  /* mode-0 enable flag */
            if (*((u8*)player + 0x270) != 0) scale = BONUS_DOUBLE; /* 2.0f, mode-1 flag */
            else scale = BONUS_FULL; /* 1.0f */
            return recordValue * scale;
        }
        return BONUS_NONE; /* 0.0f */
    }
    return recordValue;
}
#pragma pop
/* Return nonzero when the car's +0x2620 state flag is 0 (car idle/stopped). */
/* Callback predicate: nonzero when the car's +0x2620 state flag is clear (car idle/stopped). */ extern "C" s32 isCarIdle(void *self, s32 *car) { return *(s32 *)((u8 *)car + 0x2620) == 0; }

/* Always-false predicate stub of the frame-driven player module, reached only
   through a callback table; the neighbouring isCarIdle is the one real test
   (car flag 0x2620 clear), this one answers "no" for every caller. */
/* Always-false predicate stub of the frame-driven player module, reached only through a callback table; returns 0 for every caller. */ extern "C" s32 alwaysFalsePlayerModuleStub(void) { return 0; }

/* Set the frame-driven player's extra gain value (m274) and raise its enable flag byte at 0x272. */
/* Set the frame-driven player's extra gain value (m274) and raise its enable flag byte at 0x272. */ extern "C" void setBonusGainValue(Unk801577F0 *player, f32 value) {
    player->m274 = value;
    *((u8 *)player + 0x272) = 1;
}

extern "C" f32 F32_ZERO;
#pragma scheduling on
/* Reset the frame-driven player: clear its four flag bytes at 0x270..0x273,
   zero the head of each 0x38-byte record, reset the progress/time counters to
   0.0f, then refresh the player through vtable slot 0x84. */
/* Common tracker reset (vtable slot 0xC): clears the four flag bytes at 0x270, zeroes every record's three counters and value, resets the progress counters and time-since-reset to 0.0f, then refreshes through slot 0x84. */ extern "C" void resetTracker(Unk801577F0 *player) {
    s32 zero = 0;
    *((u8 *)player + 0x273) = (u8)zero;
    f32 zeroValue = 0.0f;
    s32 index = 0;
    s32 recordOffset = 0;
    *((u8 *)player + 0x270) = (u8)zero;
    *((u8 *)player + 0x271) = (u8)zero;
    *((u8 *)player + 0x272) = (u8)zero;
    for (; index < player->mCount; index++) {
        *(s32 *)(player->mData + recordOffset) = zero;
        *(s32 *)(player->mData + recordOffset + 4) = zero;
        *(s32 *)(player->mData + recordOffset + 8) = zero;
        *(f32 *)(player->mData + recordOffset + 0xC) = zeroValue;
        recordOffset += 0x38;
    }
    f32 resetValue = F32_ZERO;
    *(f32 *)((u8 *)player + 0x25C) = resetValue;
    *(f32 *)((u8 *)player + 0x260) = resetValue;
    *(f32 *)((u8 *)player + 0x258) = resetValue;
    *(f32 *)((u8 *)player + 0x264) = resetValue;
    player->v31();
}

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
extern "C" f32 BonusTracker_updateFromPlayer(void* tracker, void* player) {
#define playerProgress   (*(f32*)((u8*)tracker + 0x25C))
#define playerProgressY  (*(f32*)((u8*)tracker + 0x260))
#define playerProgressZ  (*(f32*)((u8*)tracker + 0x264))
#define playerLevel      (*(f32*)((u8*)tracker + 0x24C))
#define playerTime       (*(f32*)((u8*)tracker + 0x258))
#define playerObject     (*(void**)((u8*)tracker + 0x26C))
#define flag272          (*((u8*)tracker + 0x272))
#define flag273          (*((u8*)tracker + 0x273))
#define flag270          (*((u8*)tracker + 0x270))
#define flag271          (*((u8*)tracker + 0x271))
    /* Advance a bonus tracker's three progress counters by the player's speed for one frame,
     * using its virtual hooks for level/idle/advance events, and emit the current record's
     * value when the tracker reaches its last record. */
    f32 emitted = 0.0f;
    class BonusTrackerVtbl {
    public:
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual s32 recordIndex();
        virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27();
        virtual void m28(); virtual void m29(); virtual void m30(); virtual void m31();
        virtual void onLevelReached(); virtual void onIdleFrame(); virtual void onProgressUpdated(); virtual void m35();
        virtual void m36(); virtual s32 canTrackPlayer(void*);
    };
    BonusTrackerVtbl* self = (BonusTrackerVtbl*)tracker;
    flag272 = 0;
    getSlipAngle(player);
    if (((s32 (*)(void))isNearlyZero)() != 0 && self->canTrackPlayer(player) != 0) {
        if (playerProgress > playerLevel) self->onLevelReached();
        f32 speed = getFramePlayerSpeed(player);
        f32 scale = lbl_8056177C;
        f32 delta = scale * speed;
        f32 newProgress = playerProgress + delta;
        f32 newProgressY = playerProgressY + delta;
        f32 newProgressZ = playerProgressZ + delta;
        playerProgress = newProgress;
        playerProgressY = newProgressY;
        playerProgressZ = newProgressZ;
        self->onProgressUpdated();
        if (playerProgress > playerLevel && self->recordIndex() > 0) {
            playerTime = 0.0f;
            void* listener = playerObject;
            if (listener != 0) clearBonusListenerPending(listener);
        }
        emitted = 0.0f;
    } else if (((s32 (*)(f32))isNearlyZero)(playerTime) != 0) {
        emitted = emitBonusTrackerValue(tracker, player);
    } else {
        self->onIdleFrame();
        f32 previousTime = playerTime;
        playerTime = previousTime + lbl_8056177C;
        stepBonusTrackerAward(tracker);
    }
    if (self->recordIndex() == getBonusTrackerRecordCount(tracker) - 1) {
        emitted = emitBonusTrackerValue(tracker, player);
    }
    flag273 = (flag272 != 0 && flag271 != 0);
    flag270 = 0;
    flag271 = 0;
    return emitted;
#undef playerProgress
#undef playerProgressY
#undef playerProgressZ
#undef playerLevel
#undef playerTime
#undef playerObject
#undef flag272
#undef flag273
#undef flag270
#undef flag271
}
#pragma pop
extern "C" s32 getBonusTrackerRecordCount(void* tracker) {
    // Returns how many 0x38-byte records the bonus tracker's list holds (field 0x0C);
    // callers use count - 1 as the index of the last record.
    return ((BonusTrackerObj*)tracker)->mCount;
}

/* One step of a bonus tracker on a frame that emits nothing: once the progress
 * counted for the award type at 0x268 (held in 0x260) has passed the level at
 * 0x24C, that award is given to this tracker's player through pushAwardsStat and
 * the progress is cleared.  tickBonusTrackerIdle takes the same step at a frame end. */
extern "C" void stepBonusTrackerAward(void* tracker) {
    if (((BonusTrackerObj*)tracker)->mProgress260 > ((BonusTrackerObj*)tracker)->mLevel24C) {
        s32 instance = ((BonusTrackerObj*)tracker)->mInstance268;
        if (instance != 0) {
            pushAwardsStat(instance, ((BonusTrackerObj*)tracker)->m4);
        }
        ((BonusTrackerObj*)tracker)->mProgress260 = BONUS_NONE;
    }
}

#pragma push
#pragma processor gekko
#pragma dont_inline on
extern "C" f32 emitBonusTrackerValue(void* tracker, void*) {
    /* Emit the current record's scaled value for this frame player and reset its
     * progress/time counters, returning the emitted value (or 0 when nothing is emitted). */
    BonusTrackerObj* self = (BonusTrackerObj*)tracker;
    f32 value = 0.0f;
    if (self->mProgress25C > self->mLevel24C && self->v23() > 0) {
        value = self->mGain250 * self->v20(self->v23());
        self->v35(&value);   /* scale the emitted value */
        self->v33();         /* consume the pending record */
    }
    if (!((f32)__fabs(value) <= DRIFT_EPSILON))
        self->v38(self->mProgress25C);
    f32 time = self->mTime258 + FRAME_TIME;
    f32 zero = BONUS_NONE;
    self->mProgress25C = zero;
    self->mProgress264 = zero;
    self->mTime258 = time;
    return value;
}
#pragma pop

// Clear the pending-event counter at +8 of a bonus listener, marking it as having nothing pending.
/* Zero the pending-event counter at +8 of a bonus listener, marking it as having nothing pending. */ extern "C" void clearBonusListenerPending(void* listener) {
    *(s32*)((u8*)listener + 8) = 0;
}

/* Read the frame-driven player's speed (f32 at +0x25D4); callers scale it by one
 * 60 Hz frame delta (lbl_8056177C) to advance that player's progress counters. */
extern "C" f32 getFramePlayerSpeed(void* player) {
    return *(f32*)((u8*)player + 0x25D4);
}

extern "C" void noopTrackerPreHook(void**);
extern "C" f32 emitBonusTrackerValue(void*, void*);
/* Run a per-frame update for this object: apply a pre-hook, emit its current value when active,
 * and trigger an event for the selected entry under specific game-state conditions. */
/* End the air bonus tracker's frame update: pre-hook, emit when active, and event for the selected entry under replay/single-player conditions. */ extern "C" void endAirBonus(void* self, void* context) {
    void* savedContext = context;
    s32 selectedValue;
    noopTrackerPreHook(&savedContext);
    if (*(f32*)((u8*)self + 0x25C) > F32_ZERO) {
        emitBonusTrackerValue(self, savedContext);
    }
    selectedValue = *(s32*)((u8*)(*(u32*)((u8*)self + 8) +
        (*(s32*)((u8*)self + 0xC) - 1) * 0x38) + 4);
    if (selectedValue > 0 && getRecordPlayerCount() == 1 &&
        *(s32*)((u8*)context + 0x1F0) == 0x50 && isReplayPlayback() == 0) {
        addPendingCounterValue(3, selectedValue);
    }
}

#pragma dont_inline on
/* Default empty per-frame pre-hook for the bonus/ring tracker system (used by endAirBonus/endTreeRunBonus/endRingsBonus); leaves the caller's context pointer untouched. */ void noopTrackerPreHook(void** contextPtr) {
    /* Default empty per-frame pre-hook: leaves the caller's context pointer untouched. */
}

/* Set the record player's enable flags: mode 1 sets flag 0x270, mode 0 sets flag 0x271. */
/* Set the record player's enable flags: mode 1 sets flag +0x270, mode 0 sets flag +0x271. */ extern "C" void recordPlayerSetFlag(void* player, s32 unused, s32 mode) {
    if (mode == 1) {
        *((u8*)player + 0x270) = 1;
    } else if (mode == 0) {
        *((u8*)player + 0x271) = 1;
    }
}

/* Empty stub (no name in the symbol table): endTreeRunBonus calls this when the
 * tracker has an active banked count, in place of emitBonusTrackerValue. */
void fn_80158F34b(void* arg0, void* arg1) {
}
#pragma dont_inline off

/* Returns whether the bonus tracker's current record index (virtual v21) is positive. */ extern "C" s32 hasBonusRecord(Unk8015A368C* bonus) {
    /* Returns whether the bonus tracker's current record index (v21) is positive. */
    return bonus->v21() > 0;
}

#pragma scheduling on
extern "C" s32 getNormalizedTrackerGain(const void *tracker, f32 *gain) {
    /* A bonus tracker: virtual slots 27/28 answer the low/high bounds its raw
       value is normalized between; the raw value itself sits at +0x274. */
    struct TrackerRange {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26();
        virtual s32 getMin();
        virtual s32 getMax();
    };
    /* If the tracker's normalize flag at +0x273 is set, map its raw value at
       +0x274 from [getMin(), getMax()] into [0,1] and store it to *gain;
       return 1 when the flag is set, 0 otherwise. */
    if (*(u8 *)((u8 *)tracker + 0x273) != 0) {
        if (gain != 0) {
            f32 upper, rawValue, lower;
            rawValue = *(f32 *)((u8 *)tracker + 0x274);
            upper = (f32)((TrackerRange *)tracker)->getMax();
            lower = (f32)((TrackerRange *)tracker)->getMin();
            f32 t = (rawValue - lower) / (upper - lower);
            t = (BONUS_FULL < t) ? BONUS_FULL : t;
            t = (t > BONUS_NONE) ? t : BONUS_NONE;
            *gain = BONUS_NONE + t * BONUS_FULL;
        }
        return 1;
    }
    return 0;
}
/* One frame of a bonus tracker, with nothing emitted: it runs the update at
   vtable+0x84, clears the main progress (0x25C) and the second counter (0x264)
   and moves the time (0x258) on by one frame.  Once the progress counted for
   the instance at 0x268 (0x260) has passed the level at 0x24C, that instance is
   told about this tracker through pushAwardsStat and its progress is cleared -
   the step stepBonusTrackerAward takes on its own, plus the counters emitBonusTrackerValue would
   have reset after emitting. */
/* Idle frame of a bonus tracker: run the update at vtable+0x84, clear the main progress (0x25C) and second counter (0x264), advance time (0x258) by one frame, and award the instance at 0x268 via pushAwardsStat once its progress (0x260) passes mLevel24C. */ extern "C" void tickBonusTrackerIdle(void* self) {
    f32 frameTime;
    f32 zero;
    ((Unk801577F0*)self)->v31();
    ((BonusTrackerObj*)self)->mProgress25C = BONUS_NONE;
    if (((BonusTrackerObj*)self)->mProgress260 > ((BonusTrackerObj*)self)->mLevel24C) {
        s32 instance = ((BonusTrackerObj*)self)->mInstance268;
        if (instance != 0) {
            pushAwardsStat(instance, ((BonusTrackerObj*)self)->m4);
        }
        ((BonusTrackerObj*)self)->mProgress260 = BONUS_NONE;
    }
    zero = BONUS_NONE;
    frameTime = FRAME_TIME;
    ((BonusTrackerObj*)self)->mProgress264 = zero;
    ((BonusTrackerObj*)self)->mTime258 = frameTime;
}

#pragma push
#pragma processor 750
// One frame of the drift tracker: advances the ground-state timer (or clears
// it when the truck is airborne), decides from the truck's spin, speed and
// sideways velocity whether it is drifting, and turns the resulting level
// into the drift sound's volume and play/stop flags (+0x4A stop, +0x4B/0x49
// play, +0x4D volume-changed).  Returns the new drifting flag.
/* One frame of the drift tracker: advance the ground timer, detect drifting from speed and sideways slip, and drive the drift sound's volume/play flags. */ extern "C" u8 updateDriftTracker(void* tracker, const void* truck) {
    if (*(const s32*)((const u8*)truck + 0x2620) == 0) {
        *(f32*)((u8*)tracker + 0x270) = *(f32*)((u8*)tracker + 0x270) + FRAME_TIME;
    } else {
        *(f32*)((u8*)tracker + 0x270) = BONUS_NONE;
    }
    u8* self = (u8*)tracker;
    const u8* other = (const u8*)truck;
    f32 speed;
    f32 intensity;
    u8 wasDrifting;
    intensity = BONUS_NONE;
    wasDrifting = *(u8*)(self + 0x274);
    speed = *(const f32*)(other + 0x25D4);
    s32 drifting;
    if ((f32)__fabs(*(const f32*)(other + 0x2690)) <= DRIFT_EPSILON && speed > DRIFT_MIN_SPEED && *(f32*)(self + 0x270) < DRIFT_MAX_TIME) {
        f64 dtmp = __fabs((f64)PSVECDotProduct((void*)(other + 0x118), (void*)(other + 0x3C)));
        f32 sideways = (f32)dtmp;
        f32 slip;
        if (wasDrifting != 0) slip = DRIFT_KEEP_SLIP; else slip = DRIFT_START_SLIP;
        drifting = sideways > speed * slip;
    } else {
        drifting = 0;
    }
    *(u8*)(self + 0x274) = drifting;
    if ((u8)drifting != 0) {
        speed = *(const f32*)(other + 0x25D4);
        f64 dtmp = __fabs((f64)PSVECDotProduct((void*)(other + 0x118), (void*)(other + 0x3C)));
        f32 sideways = (f32)dtmp;
        f32 slip;
        if (wasDrifting != 0) slip = DRIFT_KEEP_SLIP; else slip = DRIFT_START_SLIP;
        f32 fade = BONUS_FULL - DRIFT_TIME_DECAY * *(f32*)(self + 0x270);
        fade = (fade > BONUS_NONE) ? fade : BONUS_NONE;
        f32 level = BONUS_FULL;
        f32 target = DRIFT_MIN_SPEED * (sideways / (speed * slip) - level);
        level = (level < target) ? level : target;
        level = (level > BONUS_NONE) ? level : BONUS_NONE;
        intensity = level * fade;
    }
    u8* sound = *(u8**)(self + 0x278);
    if (sound != 0) {
        if ((f32)__fabs(intensity) <= DRIFT_EPSILON) goto small;
        f32 volume = DRIFT_VOLUME_SCALE * intensity;
        if (volume != *(f32*)(sound + 8)) {
            sound[0x4D] = 1;
            *(f32*)(sound + 8) = volume;
        }
        sound = *(u8**)(self + 0x278);
        sound[0x4A] = 0;
        sound[0x4B] = 1;
        sound[0x49] = 1;
        goto done_sound;
    small:
        sound[0x4A] = 1;
        sound[0x4C] = 0;
    done_sound: ;
    }
    return *(u8*)(self + 0x274);
}
#pragma pop
/* Intentionally empty no-op method in this object's callback group; does nothing. */
/* Empty no-op stub kept from the bonus-tracker unit; no vtable or code in this unit references it, so it is dead code. */ extern "C" void unusedBonusNoopHook(void) {
}

#pragma processor 750
#pragma scheduling reset
/* One frame of the record-list bonus tracker driven by an external frame player.
   While that player's input at +0x2690 is quiet, advance all three progress
   counters by (its speed * one 60 Hz frame).  Otherwise, or on the final record,
   emit the current record's scaled value and reset the counters.  Returns the
   value emitted, or zero while still accumulating. */
extern "C" f32 BonusTracker_updateFromInput(void* arg0, void *__restrict arg1) {
   BonusTrackerObj* self = (BonusTrackerObj*)arg0;
 u8* bytes = (u8*)arg0;
 f32 result = 0.0f;
 if ((f32)__fabs(*(f32*)((u8*)arg1+0x2690)) <= s_floatEpsilon[0] && self->v37()) {
  if (*(f32*)(bytes+0x25c) > *(f32*)(bytes+0x24c)) self->v32();
  f32 speed = *(f32*)((u8*)arg1+0x25d4);
  f32 delta = lbl_8056177C * speed;
  *(f32*)(bytes+0x25c) += delta;
  *(f32*)(bytes+0x260) += delta;
  *(f32*)(bytes+0x264) += delta;
  self->v34();
  if (*(f32*)(bytes+0x25c) > *(f32*)(bytes+0x24c) && self->v23()>0) {
   *(f32*)(bytes+0x258) = 0.0f;
   if (*(u8**)(bytes+0x26c)) *(s32*)(*(u8**)(bytes+0x26c)+8)=0;
  }
  result = 0.0f;
 } else if ((f32)__fabs(*(f32*)(bytes+0x258)) <= s_floatEpsilon[0]) {
  f32 value = 0.0f;
  if (*(f32*)(bytes+0x25c) > *(f32*)(bytes+0x24c) && self->v23()>0) {
   value = *(f32*)(bytes+0x250) * self->v20(self->v23());
   self->v35(&value);
   self->v33();
  }
  if (!isNearlyZero(value)) self->v38(*(f32*)(bytes+0x25c));
  f32 newTime=*(f32*)(bytes+0x258)+lbl_8056177C, zero=0.0f;
  *(f32*)(bytes+0x25c)=zero; *(f32*)(bytes+0x264)=zero; *(f32*)(bytes+0x258)=newTime;
  result=value;
 } else {
  self->v33();
  *(f32*)(bytes+0x258) += lbl_8056177C;
  if (*(f32*)(bytes+0x260) > *(f32*)(bytes+0x24c)) {
   if (*(s32*)(bytes+0x268)) pushAwardsStat(*(s32*)(bytes+0x268),*(s32*)(bytes+4));
   *(f32*)(bytes+0x260)=0.0f;
  }
 }
 s32 recordCount = *(s32*)(bytes+0xc);
 s32 recordIndex = self->v23();
 if (recordIndex == recordCount-1) {
  f32 value = 0.0f;
  if (*(f32*)(bytes+0x25c) > *(f32*)(bytes+0x24c) && self->v23()>0) {
   value = *(f32*)(bytes+0x250)*self->v20(self->v23());
   self->v35(&value); self->v33();
  }
  if (!isNearlyZero(value)) self->v38(*(f32*)(bytes+0x25c));
  f32 newTime=*(f32*)(bytes+0x258)+lbl_8056177C, zero=0.0f;
  *(f32*)(bytes+0x25c)=zero; *(f32*)(bytes+0x264)=zero; *(f32*)(bytes+0x258)=newTime;
  result=value;
 }
 return result;
}
#pragma scheduling reset
// One frame of the record-list player while it runs on its own: while the main
// progress counter has passed the level, hand the current record's value to
// v35 and let v33 emit it, notify v38 when that value is not zero, then clear
// the progress counters and advance the elapsed time by one 60 Hz frame.
extern "C" void BonusTracker_updateStandalone(void* tracker) {
    BonusTrackerObj* self = (BonusTrackerObj*)tracker;
    volatile f32 recordValue = 0.0f;
    if (self->mProgress25C > self->mLevel24C) {
        if (self->v23() > 0) {
            recordValue = self->mGain250 * self->v20(self->v23());
            self->v35((f32*)&recordValue); self->v33();
        }
    }
    if (isNearlyZero(recordValue) == 0) self->v38(self->mProgress25C);
    f32 frameDelta;
    f32 elapsedTime;
    f32 zeroValue;
    elapsedTime = self->mTime258;
    frameDelta = lbl_8056177C;
    zeroValue = F32_ZERO;
    self->mProgress25C = zeroValue;
    self->mProgress264 = zeroValue;
    self->mTime258 = elapsedTime + frameDelta;
}

/* Reset a bonus tracker: clear the head of every record (its three counters and the value at +0xC), drop both event counts and the bonus timer, put the multiplier back at full and let the tracker refresh itself. */ extern "C" void BonusTracker_reset(Unk801577F0* self) {
    // Reset a bonus tracker: clear the head of every record (its three counters
    // and the value at +0xC), drop both event counts and the bonus timer, put
    // the multiplier back at full and let the tracker refresh itself.
    f32 value = F32_ZERO; // 0.0f
    s32 i = 0;
    s32 offset = 0;
    s32 zero = 0;
    for (; i < self->mCount; i++) {
        *(s32*)(self->mData + offset) = zero;
        *(s32*)(self->mData + offset + 4) = zero;
        *(s32*)(self->mData + offset + 8) = zero;
        *(f32*)(self->mData + offset + 0xC) = value;
        offset += 0x38;
    }
    f32 none = BONUS_NONE;
    value = BONUS_FULL; // the loop's float now carries the multiplier
    self->m264 = 0;     // events scored since the bonus started
    self->m260 = 0;     // events scored since the last reset
    self->m254 = none;  // bonus timer
    self->m25c = value; // multiplier
    self->v31();        // slot 0x84, the tracker's own refresh hook
}

extern f32 lbl_8056179C;
#pragma push
#pragma processor 750
/* One frame of a countdown bonus tracker: decay the hold timer (m254) by one 60 Hz
   frame, held at its minimum while the car is idle and the record is still running.
   When the timer expires or the last record is reached, score the accrued multiplier,
   refresh the tracker and push the pending award-stat events; otherwise cancel a
   pending bonus. Returns the value scored, or 0. */
extern "C" f32 BonusTracker_updateCountdown(Fn80159C34Obj* tracker, const void* player) {
 s32 recordCount; f32 timer = tracker->m254 - 0.016683306f, score = 0.0f; s32 atLastRecord; s32 vehicleState;
 timer = (score > timer) ? score : timer;
 vehicleState = *(s32*)((u8*)player + 0x2620);
 *(f32*)((u8*)tracker + 0x254) = timer;
 if (vehicleState == 0 && ((Unk801577F0*)tracker)->v35() == 0) {
  f32 held = tracker->m254;
  held = (held > lbl_8056179C) ? held : lbl_8056179C;
  tracker->m254 = held;
  timer = held;
 }
 score = F32_ZERO; atLastRecord = 0;
 if (tracker->v37() != 0) { recordCount = *(s32*)((u8*)tracker + 0xc); s32 current = tracker->v21(); if (current == recordCount - 1) atLastRecord = 1; }
 if ((f32)__fabs(tracker->m254) <= s_floatEpsilon[0] || atLastRecord) {
  if (tracker->m264 > 0) { f32 temp = tracker->m25c * tracker->v18(tracker->v21()); tracker->v33(&temp); tracker->v31(); f32 full = F32_ONE; tracker->m264 = 0; tracker->m25c = full; score = temp; }
  if (!atLastRecord) { s32 count = tracker->m260; if (count > 0) { if (tracker->m258 != 0) ((void (*)(void*, s32, s32))pushAwardStatEvent)((void*)tracker->m258, *(s32*)((u8*)tracker + 4), count); tracker->m260 = 0; } }
 } else if (tracker->m264 > 0) tracker->v32();
 return score;
}
#pragma pop
extern "C" void displayStuntTypeText(Unk8015A368C* object) {
    /* Localize this object's stunt-type name: look up the per-type key in stuntTypeTextKeys by GetType(). */
    getLocalizedText(stuntTypeTextKeys[object->GetType()]);
}

/* Bonus-tracker type getter: returns category index 4 ("close_call"), the
 * value a tracker's GetType() uses to index the bonus-category name tables. */
/* Close-call tracker's virtual GetType(): returns bonus category index 4. */ extern "C" s32 closeCallTrackerGetType(void) {
    return 4;
}

extern "C" void* closeCallTracker_destroy(void* tracker, s32 shouldFree) {
    /* Close-call bonus-tracker destructor: restores the vtable (sCloseCallTrackerVTable), destroys
     * the owned subobject at +0x2D8, clears the embedded list header at +8..0x10, and
     * frees the tracker through the ring heap when shouldFree > 0. */
    if (tracker != 0) {
        void* owned = *(void**)((char*)tracker + 0x2D8);
        *(void**)tracker = sCloseCallTrackerVTable;
        if (owned != 0) {
            if (owned != 0) {
                struct SubObjectVTable {
                    virtual void destroy(s32);
                };
                ((SubObjectVTable*)owned)->destroy(1);
            }
        }
        if (tracker != 0) {
            if (tracker != 0) {
                if ((u32)tracker + 8 != 0) {
                    if ((u32)tracker + 8 != 0) {
                        if ((u32)tracker + 8 != 0) {
                            *(u32*)((char*)tracker + 8) = 0;
                            *(u32*)((char*)tracker + 0xC) = 0;
                            *(u32*)((char*)tracker + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (shouldFree > 0) {
            fn_80128668(tracker);
        }
    }
    return tracker;
}

extern "C" u8 isTreeRunBonusTrackerStarted(void* tracker) {
    /* Whether the tree-run bonus tracker's latched "started" flag (tracker+0x2D1, set by startTreeRunBonusTracker) is up. */
    return ((u8*)tracker)[0x2D1];
}

extern "C" f32 sCurrentGameTime;
extern "C" void flushPendingBonusEvent(Unk8015A368C*);
extern "C" f32 finalizeBonusAccumulator(void*);
extern "C" s32 getCarStateCounter(void*);
extern "C" f32 lbl_805617A0, lbl_805617A4, lbl_805617A8;
#pragma scheduling invalid_target
/* One frame of the tree-run bonus tracker. It clears the started latch (+0x2D1, set by
   startTreeRunBonusTracker) once the player has stopped for more than 10 s, then scores at
   most one recorded tree-run event per frame: of the eight {id, time, flag} entries at
   +0x26C, the oldest entry whose flag is clear and which was recorded more than 0.1 s ago
   is marked handled, the tracker's display object (+0x2D8) is told to show 0.8 and one
   bonus is scored through the usual counters/window/v32() hooks. The +0x2CC status bits are
   maintained from the player's speed and car state counter, and the frame ends by decaying
   the hold timer and finalizing or parking the accumulator like the other trackers.
   Returns the value scored this frame. */
extern "C" f32 updateTreeRunBonusTracker(void* tracker, void* car, void* unused) {
    u8* player = (u8*)car;
    u8* base = (u8*)tracker;
    s32 runEnded, recordBound;
    f32 oneValue, comboAwardTime, eventMinAge, gameTime;
    gameTime = sCurrentGameTime;
    if (base[0x2d1]) {
        f32 stopLimit = TREE_RUN_STOP_LIMIT;
        f32 stoppedFor = gameTime - *(f32*)(base+0x2d4);
        if (!(stoppedFor > stopLimit)) {
            bool isMoving = *(f32*)(player+0x25bc) > s_floatEpsilon[0];
            if (isMoving) goto skip_reset;
        }
        base[0x2d1] = 0;
    }
skip_reset:
    if (*(s32*)(base+0x264) == 0) {
        f32 speed = *(f32*)(player+0x258c);
        *(s32*)(base+0x2cc) = 0;
        base[0x2d0] = 1;
        s32 allowed = 1;
        bool running = speed > 0.001f;
        if (!running) { if (!player[0x259c]) allowed = 0; }
        if (allowed || *(s32*)(player+0x2620) == 0) *(s32*)(base+0x2cc) |= 2;
        else *(s32*)(base+0x2cc) &= ~2;
    } else if (*(s32*)(player+0x2620) > 0) {
        u8* recordBase = ((u8*)car);
        for (s32 j = 0; j < 4; j++, recordBase += 0x74) {
            if (*(s32*)(recordBase+0x2410) == 0) {
                base[0x2d0] = 0;
                break;
            }
        }
    }
    comboAwardTime = BONUS_AWARD_TIME;
    oneValue = F32_ONE;
    eventMinAge = TREE_RUN_MIN_AGE;
    u8* event = base+0x26c;
    s32 markedCount = 0;
    s32 scored = 0;
    for (s32 i = 0; i < 8; i++, event += 0xc) {
        if (!event[8] && gameTime - *(f32*)(event+4) > eventMinAge) {
            event[8] = 1;
            if (!scored) {
                u8* displayObj = *(u8**)(base+0x2d8);
                if (displayObj) {
                    if (comboAwardTime != *(f32*)(displayObj+8)) {
                        displayObj[0x4d] = 1;
                        *(f32*)(displayObj+8) = comboAwardTime;
                    }
                    displayObj = *(u8**)(base+0x2d8);
                    displayObj[0x49] = 1;
                    displayObj[0x4b] = 0;
                    displayObj[0x4a] = 0;
                }
                ++*(s32*)(base+0x264);
                ++*(s32*)(base+0x260);
                *(f32*)(base+0x254) = *(f32*)(base+0x250);
                *(f32*)(base+0x25c) = oneValue;
                ((BonusTrackerObj*)tracker)->v32();
                if (*(s32*)(base+0x248) && *(void**)(base+0x268))
                    *(s32*)((u8*)*(void**)(base+0x268)+8) = 0;
            }
            scored = 1;
            markedCount++;
        }
    }
    if (markedCount > 0) {
        s32 allowed = 1;
        bool running = *(f32*)(player+0x258c) > 0.001f;
        if (!running) { if (!player[0x259c]) allowed = 0; }
        if (!allowed && *(s32*)(player+0x2620) > 0) *(s32*)(base+0x2cc) &= ~2;
    }
    if (*(s32*)(base+0x264) > 0 && ((BonusTrackerObj*)tracker)->v23() > 0)
        *(s32*)(base+0x2cc) |= 1;
    *(f32*)(base+0x254) = floatMax(F32_ZERO, *(f32*)(base+0x254)-FRAME_TIME);
    if (!getCarStateCounter(car) && !((BonusTrackerObj*)tracker)->v37())
        *(f32*)(base+0x254) = floatMax(*(f32*)(base+0x254), BONUS_MIN_TIME);
    f32 result = F32_ZERO;
    runEnded = 0;
    if (((BonusTrackerObj*)tracker)->v39()) {
        recordBound = getBonusTrackerRecordCount(tracker)-1;
        s32 currentRecord = ((BonusTrackerObj*)tracker)->v23();
        if (currentRecord == recordBound) runEnded = 1;
    }
    if (isNearlyZero(*(f32*)(base+0x254)) || runEnded) {
        if (*(s32*)(base+0x264) > 0) result = ((f32 (*)(void*, void*))finalizeBonusAccumulator)(tracker,car);
        if (!runEnded) flushPendingBonusEvent((Unk8015A368C*)tracker);
    } else if (*(s32*)(base+0x264) > 0) {
        ((BonusTrackerObj*)tracker)->v34();
    }
    recordBound = *(s32*)(base+0xc);
    s32 currentRecord = ((BonusTrackerObj*)tracker)->v23();
    if (currentRecord == recordBound-1) *(s32*)(base+0x2cc) = 0;
    return result;
}
#pragma scheduling on

#pragma opt_propagation off
/* If the bonus tracker has a pending event count, forward its event id, context
 * and count to the event dispatcher, then clear the pending count. */
extern "C" void flushPendingBonusEvent(Unk8015A368C* bonus) {
    s32 eventCount = bonus->m260;
    if (eventCount > 0) {
        s32 eventId = bonus->m258;
        if (eventId != 0) {
            void pushAwardStatEvent(s32, s32, s32);
            pushAwardStatEvent(eventId, *(s32*)&bonus->m4, eventCount);
        }
        bonus->m260 = 0;
    }
}
#pragma opt_propagation reset
/* Finalize the bonus accumulator: multiply the pending multiplier (m25c) by the current record's value (v18(v21())), apply it via the subclass hooks v33/v31, clear the pending count (m264), reset the multiplier to 1.0f and return the applied value. */ extern "C" f32 finalizeBonusAccumulator(void* bonusTracker) {
    /* Finalize and return the bonus accumulator: compute (m25c * v18(v21())),
     * apply it via v33/v31, clear the pending count, and reset m25c to 1.0f. */
    f32 bonusValue;
    Unk8015A368C* bonus = (Unk8015A368C*)bonusTracker;
    s32 currentIndex = bonus->v21();
    bonusValue = bonus->m25c * bonus->v18(currentIndex);
    bonus->v33(&bonusValue);
    bonus->v31();
    f32 oneValue = F32_ONE;
    bonus->m264 = 0;
    bonus->m25c = oneValue;
    return bonusValue;
}
#pragma dont_inline off

/* Return the car's +0x2620 state counter (0 = idle/stopped, >0 = running); bonus trackers gate on it. */ extern "C" s32 getCarStateCounter(void *car) {
    /* Return the car/player's +0x2620 state counter (0 = idle/stopped, >0 = running). */
    return *(s32 *)((u8 *)car + 0x2620);
}

#pragma scheduling invalid_target
extern "C" void resetBonusTrackerState(void *arg0) {
    /* Resets a bonus tracker: clears every 0x38-byte pending record in the
       tracker's record table, restores the 0/1 accumulator fields, runs the
       subclass reset hook (v31), then re-arms the eight score-slots at +0x26C
       (score 0, target -1000.0f, active) and the -100.0f tail value. */
    extern f32 F32_ONE, F32_ZERO, lbl_805617AC, lbl_805617B0;
    struct TrackerIf { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual f32 v18(s32); virtual f32 v19(s32); virtual void v20(); virtual s32 v21(); virtual void v22(); virtual s32 v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual s32 v29(); virtual void v30(); virtual s32 v31(); };
    f32 zeroFloat;
    int recordIndex=0, recordOffset=0;
    int zeroWord=0;
    zeroFloat=0.0f;
    goto check;
loop:
    recordIndex++;
    *(int *)(*(volatile char **)((char *)arg0+8)+recordOffset)=zeroWord;
    *(int *)(*(volatile char **)((char *)arg0+8)+recordOffset+4)=zeroWord;
    *(int *)(*(volatile char **)((char *)arg0+8)+recordOffset+8)=zeroWord;
    *(f32 *)(*(volatile char **)((char *)arg0+8)+recordOffset+0xc)=zeroFloat;
    recordOffset+=0x38;
check:
    if(recordIndex<*(int *)((char *)arg0+0xc)) goto loop;
    f32 oneValue, zeroValue;
    zeroValue=F32_ZERO;
    oneValue=F32_ONE;
    *(int *)((char *)arg0+0x264)=zeroWord; *(int *)((char *)arg0+0x260)=zeroWord;
    *(f32 *)((char *)arg0+0x254)=zeroValue; *(f32 *)((char *)arg0+0x25c)=oneValue;
    ((TrackerIf *)arg0)->v31();
    f32 tailValue, rampValue;
    rampValue=lbl_805617AC;
    tailValue=lbl_805617B0;
    *(int *)((char *)arg0+0x26c)=zeroWord;
    *(f32 *)((char *)arg0+0x270)=rampValue; *(char *)((char *)arg0+0x274)=1;
    *(int *)((char *)arg0+0x278)=zeroWord; *(f32 *)((char *)arg0+0x27c)=rampValue; *(char *)((char *)arg0+0x280)=1;
    *(int *)((char *)arg0+0x284)=zeroWord; *(f32 *)((char *)arg0+0x288)=rampValue; *(char *)((char *)arg0+0x28c)=1;
    *(int *)((char *)arg0+0x290)=zeroWord; *(f32 *)((char *)arg0+0x294)=rampValue; *(char *)((char *)arg0+0x298)=1;
    *(int *)((char *)arg0+0x29c)=zeroWord; *(f32 *)((char *)arg0+0x2a0)=rampValue; *(char *)((char *)arg0+0x2a4)=1;
    *(int *)((char *)arg0+0x2a8)=zeroWord; *(f32 *)((char *)arg0+0x2ac)=rampValue; *(char *)((char *)arg0+0x2b0)=1;
    *(int *)((char *)arg0+0x2b4)=zeroWord; *(f32 *)((char *)arg0+0x2b8)=rampValue; *(char *)((char *)arg0+0x2bc)=1;
    *(int *)((char *)arg0+0x2c0)=zeroWord; *(f32 *)((char *)arg0+0x2c4)=rampValue; *(char *)((char *)arg0+0x2c8)=1;
    *(int *)((char *)arg0+0x2cc)=zeroWord; *(char *)((char *)arg0+0x2d1)=0; *(f32 *)((char *)arg0+0x2d4)=tailValue;
}
#pragma scheduling on
// End of this tree-run bonus tracker, called with the tracker and the player
// whose bonus ended. It runs the pre-hook, and if the tracker has an active
// banked count (tracker + 0x264 > 0) hands the hooked context to fn_80158F34b;
// then banks the last record's scored count in the "tree_run" lifetime counter
// -- only for a single player run (getRecordPlayerCount() == 1) in the ordinary truck
// (player + 0x1F0 == 0x50) that is not a replay playback (isReplayPlayback()).
/* End the tree-run bonus: run the pre-hook, emit via the stub when a banked count is active, and bank the last record's scored count into the "tree_run" lifetime counter for single-player truck runs that are not replay playback. */ extern "C" void endTreeRunBonus(void* tracker, void* player) {
    void* hookedPlayer = player;
    noopTrackerPreHook(&hookedPlayer);
    if (*(s32*)((char*)tracker + 0x264) > 0) {
        fn_80158F34b((void*)tracker, *(void**)((char*)&hookedPlayer));
    }
    void* records = *(void**)((char*)tracker + 8);
    void* lastRecord = (void*)((s32)records + (*(s32*)((char*)tracker + 0xC) - 1) * 0x38);
    s32 scoredCount = *(s32*)((char*)lastRecord + 4);
    if (scoredCount > 0 && getRecordPlayerCount() == 1 && *(s32*)((char*)player + 0x1F0) == 0x50 && isReplayPlayback() == 0) {
        addPendingCounterValue(4, scoredCount);
    }
}

extern f32 lbl_8055A02C;
extern f32 lbl_80561788;
extern f32 lbl_805617B4;
#pragma scheduling invalid_target
/* Records an incoming bonus event of the tree-run tracker in its 8-slot recent-event
   table (tracker + 0x26C: id, time, armed flag): ignore the event while the tracker has
   not started or the player is below 4/9 of full speed, ignore it when the same event id
   was already recorded in the last 5 s, otherwise overwrite the oldest slot with the id,
   the current game time and whether another slot already carries this frame's time. */
extern "C" void recordTreeRunBonusEvent(void *tracker, void *player, s32 eventType, u32 eventId) {
#define sFullSpeed lbl_8055A02C /* .sdata: 100 */
#define sMinSpeedFraction lbl_805617B4 /* .sdata2: 4/9 of full speed */
#define sRepeatWindow lbl_80561788 /* .sdata2: 5 s, how long a repeat id is ignored */
#define sSameFrameEps s_floatEpsilon /* .sdata2: 2^-23, "same frame" tolerance */
    if (!(*(f32*)((u8*)player + 0x25d4) > (sMinSpeedFraction * sFullSpeed))) {
        return;
    }
    if (eventType != 0x3eb) {
        return;
    }
    if (*((u8*)tracker + 0x2d1)) {
        return;
    }
    f32 now = sCurrentGameTime;
    struct Slot {
        u32 id;    /* bonus event id recorded here */
        f32 time;  /* game time it was recorded at */
        u8 flag;   /* 0: just recorded, 1: already re-armed for scoring */
    };
    Slot* slots = (Slot*)((u8*)tracker + 0x26c);
    s32 recordedThisFrame = 0;
    for (s32 i = 0; i < 8; i++) {
        if ((f32)__fabs(slots[i].time - now) <= sSameFrameEps[0]) {
            recordedThisFrame = 1;
        }
        u32 id = slots[i].id;
        if (id == eventId && (now - slots[i].time) < sRepeatWindow) {
            return;
        }
    }
    Slot* oldest = 0;
    for (s32 i = 0; i < 8; i++) {
        if (oldest == 0 || slots[i].time < oldest->time) {
            oldest = &slots[i];
        }
    }
    oldest->time = now;
    oldest->flag = recordedThisFrame;
    oldest->id = eventId;
}
// s_floatEpsilon is the "has this float moved at all" tolerance; sCurrentGameTime is
// the running game clock, saved here as the tracker's start time.
#define MOVE_SPEED_EPS  s_floatEpsilon  // .sdata: 2^-23, "is the player moving" tolerance
#define GAME_TIME       sCurrentGameTime  // .sbss: current game time, advanced every frame
// Latch a tree-run bonus tracker's "started" flag and save the current time as its
// start time the first frame the player's speed rises above the movement tolerance.
/* Latch a tree-run bonus tracker's "started" flag and save the current time as its start time the first frame the player's speed rises above the movement tolerance. */ extern "C" void startTreeRunBonusTracker(void* tracker, void* player) {
    s32 moving;
    if (((u8*)tracker)[0x2D1] != 0) {
        return;
    }
    moving = (*(f32*)((u8*)player + 0x25BC) > MOVE_SPEED_EPS[0]);
    if (moving) {
        ((u8*)tracker)[0x2D1] = 1;
        *(f32*)((u8*)tracker + 0x2D4) = GAME_TIME;
    }
}

// GetType() override for the car_throw bonus tracker: returns its bonus-category index 9,
// which selects "car_throw" in the sBonusCategoryNames name table.
extern "C" s32 getCarThrowBonusType(void) {
    return 9;
}

#pragma scheduling invalid_target
/* Reset the car_throw bonus tracker: clear every entry record's counters and value, zero the progress counters, re-arm the gain counter at 1.0, notify the tracker (v31), then clear the active object slot and the "any slot active" flag. */
extern "C" void resetCarThrowBonusTracker(Unk801577F0* tracker) {
    f32 value = 0.0f;
    s32 index = 0;
    s32 offset = 0;
    s32 zero = 0;
    for (; index < tracker->mCount; index++) {
        *(s32*)(tracker->mData + offset) = zero;
        *(s32*)(tracker->mData + offset + 4) = zero;
        *(s32*)(tracker->mData + offset + 8) = zero;
        *(f32*)(tracker->mData + offset + 0xC) = value;
        offset += 0x38;
    }
    f32 resetValue = 0.0f;
    value = 1.0f;
    tracker->m264 = zero;
    tracker->m260 = zero;
    tracker->m254 = resetValue;
    tracker->m25c = value;
    tracker->v31();
    *(s32*)((u8*)tracker + 0x26c) = zero;
    *(u8*)((u8*)tracker + 0x2f0) = (u8)zero;
}
extern "C" s32 playActionSequence(s32);
extern "C" s32 testRegisteredActionSequenceThunk(s32, void*, s32);
extern "C" s32 collectGroundLayersAboveHeight(void*, void*, s32, f32, f32, f32);
extern "C" f32 getGroundHeight(void*, f32, f32);
extern "C" void invalidateIndex(void*);
extern "C" void spinSlotDriverAlias(s32);
extern "C" f32 lbl_805617B4, lbl_805617B8, lbl_805617BC;
#pragma scheduling on
/* Advance the bonus tracker for one frame: step each player's 6-state slot machine, update progress counters, and finalize or accumulate the bonus value. */ extern "C" f32 updateBonusTracker(void* tracker, void* playerCar) {
    /* Frame-driven player update.  When the player's "any slot active" flag
     * (+0x2F0) is set, step each of the eight 0x10-byte slots through a
     * 6-state machine (idle -> queued -> running -> armed -> playing -> done)
     * keyed off the player's car, and count slot completions.  Then advance the
     * shared progress counters and either finalize the bonus accumulator or
     * park it for the next frame, returning the accumulated bonus value. */
    u8* p = (u8*)tracker;
    s32 end;
    if (p[0x2f0]) {
        s32 active = playActionSequence(*(s32*)(p+0x26c));
        p[0x2f0] = active;
        f32 zero = F32_ZERO, step = 0.016683351f, full = 1.0f;
        f32 margin = lbl_805617B4, minimum = lbl_805617B8;
        register s32 owner;
        register u8* slot = p;
        register s32 i;
        i = 0;
        for (; i < 8; i++, slot += 0x10) {
            owner = *(s32*)(p+0x26c);
            s32 enabled;
            *(s32*)(slot+0x274) = *(s32*)(slot+0x270);
            if (!*(s32*)(slot+0x270)) { enabled = 0; } else {
                u8* car = (u8*)getRegisteredObject(*(s32*)(slot+0x278));
                if (!car) { enabled = 0; } else {
                    s32 running = *(s32*)(car+0x2620) > 0;
                    switch (*(s32*)(slot+0x270)) {
                    case 1:
                        if (car) { s32 next = 2; if (running) next = 3; *(s32*)(slot+0x270) = next; }
                        else *(s32*)(slot+0x270) = 0;
                        break;
                    case 2:
                        if (running) *(s32*)(slot+0x270) = 3;
                        break;
                    case 3:
                        if (!running) {
                            *(s32*)(slot+0x270) = 2;
                            u8 query[8];
                            u8 points[40];
                            invalidateIndex(query);
                            f32 dist = getGroundHeight(query, *(f32*)(car+0x60), *(f32*)(car+0x68));
                            if (dist > minimum && *(f32*)(car+0x11c) - dist > margin) {
                                invalidateIndex(query);
                                s32 n = collectGroundLayersAboveHeight(query, points, 10, *(f32*)(car+0x60), *(f32*)(car+0x68), lbl_805617BC);
                                if (testRegisteredActionSequenceThunk(owner, points, n)) {
                                    *(s32*)(slot+0x270) = 4;
                                    *(f32*)(slot+0x27c) = full;
                                }
                            }
                        }
                        break;
                    case 5:
                        break;
                    case 4:
                        *(f32*)(slot+0x27c) -= step;
                        if (*(f32*)(slot+0x27c) < zero) *(s32*)(slot+0x270) = 5;
                        else if (running) *(s32*)(slot+0x270) = 3;
                        break;
                    }
                    enabled = (active || *(s32*)(slot+0x270) == 4);
                }
            }
            p[0x2f0] = (p[0x2f0] | enabled) != 0;
            s32 changed = 0;
            if (*(s32*)(slot+0x270) == 5 && *(s32*)(slot+0x274) != 5) changed = 1;
            if (changed) {
                ++*(s32*)(p+0x264);
                ++*(s32*)(p+0x260);
                *(f32*)(p+0x254) = *(f32*)(p+0x250);
                *(f32*)(p+0x25c) = full;
                ((BonusTrackerObj*)tracker)->v32();
                if (*(s32*)(p+0x248) && *(void**)(p+0x268))
                    *(s32*)((u8*)*(void**)(p+0x268)+8) = 0;
                spinSlotDriverAlias(i);
            }
        }
        if (!p[0x2f0]) *(s32*)(p+0x26c) = 0;
    }
    *(f32*)(p+0x254) = floatMax(F32_ZERO, *(f32*)(p+0x254)-lbl_8056177C);
    if (!getCarStateCounter(playerCar) && !((BonusTrackerObj*)tracker)->v37())
        *(f32*)(p+0x254) = floatMax(*(f32*)(p+0x254), lbl_8056179C);
    f32 result = F32_ZERO;
    end = 0;
    if (((BonusTrackerObj*)tracker)->v39()) {
        s32 last = getBonusTrackerRecordCount(tracker)-1;
        s32 current = ((BonusTrackerObj*)tracker)->v23();
        if (current == last) end = 1;
    }
    if (isNearlyZero(*(f32*)(p+0x254)) || end) {
        if (*(s32*)(p+0x264) > 0) result = ((f32 (*)(void*, void*))finalizeBonusAccumulator)(tracker,playerCar);
        if (!end) flushPendingBonusEvent((Unk8015A368C*)tracker);
    } else if (*(s32*)(p+0x264) > 0) {
        ((BonusTrackerObj*)tracker)->v34();
    }
    return result;
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
extern "C" void initBonusTrackerSlots(void *tracker, void *countSource, s32 mode, f32 slotValue) {
    /* When mode==3, mark the bonus tracker active (+0x2F0), store slotValue's bits at
       +0x26C, and fill its eight 0x10-byte slots (two 4-slot blocks, 0x270..0x2E8) with
       {state=1, prev=1, id=index}; the slot whose index equals the limit read from
       countSource+0x1EC instead gets {0, 0, -1}. */
    if (mode != 3) return;
    volatile f32 savedValue = slotValue;
    register s32 one = 1;
    s32 emptySlotIndex;
    u8 *trackerBytes = (u8 *)tracker;
    s32 slotIndex = 0;
    *(u8 *)(trackerBytes + 0x2F0) = one;
    *(u32 *)(trackerBytes + 0x26C) = *(volatile u32 *)&savedValue;
    for (s32 block = 0; block < 2; block++) {
#define SET_SLOT(off) \
        emptySlotIndex = *(s32 *)((u8 *)countSource + 0x1EC); \
        if (slotIndex == emptySlotIndex) { \
            *(s32 *)(trackerBytes + (off) + 8) = -1; \
            *(s32 *)(trackerBytes + (off)) = 0; \
            *(s32 *)(trackerBytes + (off) + 4) = 0; \
        } else { \
            *(s32 *)(trackerBytes + (off) + 8) = slotIndex; \
            *(s32 *)(trackerBytes + (off)) = one; \
            *(s32 *)(trackerBytes + (off) + 4) = one; \
        }
        SET_SLOT(0x270)
        slotIndex++;
        SET_SLOT(0x280)
        slotIndex++;
        SET_SLOT(0x290)
        slotIndex++;
        SET_SLOT(0x2A0)
        trackerBytes += 0x40;
        slotIndex++;
    }
#undef SET_SLOT
}
#pragma pop
/* Capacity of a bonus tracker's record table: the 10 fixed 0x38-byte records every tracker constructor zeroes and stores at +0x10. */ extern "C" s32 getBonusTrackerRecordCapacity(void) {
    /* Fixed-count accessor: reports 10 (e.g. the item/slot limit used by callers). */
    return 10;
}

/* CodeWarrior's deleting destructor idiom: zero the object's three 32-bit fields at +0x8/+0xC/+0x10, then hand it to operator delete (fn_80128668) when shouldFree > 0; the object pointer is returned for `delete` chaining. */ extern "C" void* clearObjectFieldsAndFree(void* object, s32 shouldFree) {
    /* Clear the object's fields at +8/+C/+10 and, when requested, free it. */
    if (object != 0) {
        if (object != 0) {
            if (object != 0) {
                if ((u32)object + 8 != 0) {
                    if ((u32)object + 8 != 0) {
                        if ((u32)object + 8 != 0) {
                            *(u32*)((u8*)object + 8) = 0;
                            *(u32*)((u8*)object + 0xC) = 0;
                            *(u32*)((u8*)object + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (shouldFree > 0) fn_80128668(object);
    }
    return object;
}

extern f32 lbl_805617A8;
#pragma scheduling on
s32 fn_80158D04(void *);
#pragma push
#pragma scheduling 603
#pragma processor 750
/* One frame of the jump-combo bonus tracker (JumpComboTracker_create). While the car's
   +0x2620 state counter is positive the tracker accrues one frame into mAccruedTime270;
   when a jump has been registered (mJumpFlag26C) it bumps the combo level (mComboLevel274)
   and the pending jump count (mPendingJumps278) and replays the record once per combo step,
   restarting the combo window (m254, reloaded from mGain250) and the progress value
   (mProgress25C). Once the accrued time passes 0.8 s the pending count is awarded as stat
   0x50204. The frame ends by decaying m254 by one frame and scoring the accrued multiplier
   (returned, else 0) when the window runs out or the tracker has reached its last record. */
extern "C" f32 updateJumpComboTracker(void *comboTracker, const void *carObj) {
    u8 *trackerBytes = (u8 *)comboTracker;
    BonusTrackerObj *self = (BonusTrackerObj *)comboTracker;
    f32 scoredValue;
    s32 lastRecord;
    s32 atLastRecord;
    s32 recordCount;
    s32 currentRecord;
    s32 zero = 0;
    s32 step;
    f32 windowTimer;
    s32 carState = *(const s32 *)((const u8 *)carObj + 0x2620);
    if (carState > 0) {
        self->mAccruedTime270 = self->mAccruedTime270 + FRAME_TIME;
    } else {
        self->mAccruedTime270 = F32_ZERO;
    }
    if (self->mJumpFlag26C != 0) {
        self->mComboLevel274 = self->mComboLevel274 + 1;
        self->mPendingJumps278 = self->mPendingJumps278 + 1;
        register f32 resetMultiplier = 1.0f;
        self->mJumpFlag26C = zero;
        for (step = 0; step < self->mComboLevel274; step++) {
            *(s32 *)(trackerBytes + 0x264) = *(s32 *)(trackerBytes + 0x264) + 1;
            *(s32 *)(trackerBytes + 0x260) = *(s32 *)(trackerBytes + 0x260) + 1;
            self->m254 = self->mGain250;
            self->mProgress25C = resetMultiplier;
            self->v32();
            if (self->mStepFlag248 != 0 && self->mInstance268 != 0) {
                *(s32 *)((u8 *)self->mInstance268 + 8) = zero;
            }
        }
    }
    recordCount = self->mCount;
    currentRecord = self->v23();
    if (currentRecord == recordCount - 1) {
        self->mComboLevel274 = 1;
    }
    if (self->mAccruedTime270 > BONUS_AWARD_TIME) {
        register s32 pendingCount = self->mPendingJumps278;
        self->mComboLevel274 = zero;
        if (pendingCount > 0) {
            ((void (*)(void *, s32, s32))pushAwardStatEvent)((void *)0x50204, self->m4, pendingCount);
            self->mPendingJumps278 = zero;
        }
    }
    windowTimer = self->m254 - 0.0166834f;
    self->mJumpFlag26C = 0;
    self->m254 = floatMax(0.0f, windowTimer);
    if (getCarStateCounter((void *)carObj) == 0 && self->v37() == 0) {
        self->m254 = floatMax(self->m254, BONUS_MIN_TIME);
    }
    scoredValue = F32_ZERO;
    atLastRecord = 0;
    if (self->v39()) {
        lastRecord = getBonusTrackerRecordCount(comboTracker) - 1;
        currentRecord = self->v23();
        if (currentRecord == lastRecord) atLastRecord = 1;
    }
    if (isNearlyZero(self->m254) || atLastRecord) {
        if (*(s32 *)(trackerBytes + 0x264) > 0) scoredValue = ((f32 (*)(void *, void *))finalizeBonusAccumulator)(comboTracker, (void *)carObj);
        if (!atLastRecord) flushPendingBonusEvent((Unk8015A368C *)comboTracker);
    } else if (*(s32 *)(trackerBytes + 0x264) > 0) {
        self->v34();
    }
    return scoredValue;
}
/* Settle the jump-combo bonus tracker: push the pending award event (event id +0x258, count
   +0x260) and the pending jump-combo count (+0x278) as stat 0x50204, then zero the combo
   state -- flag +0x26C, accrued time +0x270 and combo level +0x274 -- and put the hold
   timer (+0x254) and the multiplier (+0x25C) back to 0 / 1.0. */
extern "C" void JumpComboTracker_settle(Unk801577F0* tracker) {
    f32 f;
    s32 count = tracker->m260;
    tracker->m264 = 0;
    if (count > 0) {
        void* eventId = *(void**)((u8*)tracker + 0x258);
        if (eventId != 0) {
            ((void (*)(void*, s32, s32))pushAwardStatEvent)(eventId, tracker->m4, count);
        }
        tracker->m260 = 0;
        Unk801577F0* self = tracker;
        f32 none = F32_ZERO;
        f = F32_ONE;
        self->m254 = none;
        self->m25c = f;
        self->v31();
    }
    s32 zero = 0;
    count = *(s32*)((u8*)tracker + 0x278);
    f = F32_ZERO;
    *(u8*)((u8*)tracker + 0x26C) = zero;
    *(f32*)((u8*)tracker + 0x270) = f;
    *(s32*)((u8*)tracker + 0x274) = zero;
    if (count > 0) {
        ((void (*)(void*, s32, s32))pushAwardStatEvent)((void*)0x50204, tracker->m4, count);
        *(s32*)((u8*)tracker + 0x278) = zero;
    }
}
#pragma pop
/* Resets per-entry state for this object and clears its aggregate/tail fields. */
extern "C" void RingTracker_reset(Unk801577F0* tracker) {
    /* Reset the ring tracker: zero each record's three counters and value field,
       clear the aggregate/tail progress fields, run the per-object reset hook
       (v31), then set the stop flag and clear the trailing counters. */
    f32 zero = 0.0f;
    s32 recordIndex = 0;
    s32 recordOffset = 0;
    s32 zeroCount = 0;
    for (; recordIndex < tracker->mCount; ++recordIndex) {
        u8* base = (u8*)tracker->mData;
        *(s32*)(base + recordOffset) = zeroCount;
        s32* p = (s32*)tracker->mData;
        *(s32*)((u8*)p + recordOffset + 4) = zeroCount;
        p = (s32*)tracker->mData;
        *(s32*)((u8*)p + recordOffset + 8) = zeroCount;
        p = (s32*)tracker->mData;
        *(f32*)((u8*)p + recordOffset + 0xC) = zero;
        recordOffset += 0x38;
    }
    f32 oneValue;
    f32 zeroValue;
    zeroValue = 0.0f;
    oneValue = 1.0f;
    *(s32*)((u8*)tracker + 0x264) = 0;
    *(s32*)((u8*)tracker + 0x260) = 0;
    *(f32*)((u8*)tracker + 0x254) = zeroValue;
    *(f32*)((u8*)tracker + 0x25C) = oneValue;
    tracker->v31();
    f32 zeroFlag = 0.0f;
    *(u8*)((u8*)tracker + 0x26C) = 1;
    *(f32*)((u8*)tracker + 0x270) = zeroFlag;
    *(s32*)((u8*)tracker + 0x274) = 0;
    *(s32*)((u8*)tracker + 0x278) = 0;
}
/* Bonus-tracker event hook: on event parameter 6, raise the stop flag byte at +0x26C (same flag RingTracker_reset sets). */ extern "C" void setStopFlagOnEvent6(void *tracker, s32 unusedParam, s32 eventParam) {
    /* On event 6, set the flag byte at +0x26C. */
    if (eventParam == 6) *(u8 *)((char *)tracker + 0x26C) = 1;
}

extern "C" void finalizeBonusIfPending(Unk8015A368C* bonus) {
    /* Finalize a pending bonus: while the pending count (+0x264) is > 0, scale the
     * current record's value v18(v21()) by m25c, apply it via v33, run the reset hook
     * v31, then clear the pending count and reset the scale to 1.0. */
    if (bonus->m264 > 0) {
        f32 bonusValue;
        s32 currentIndex = bonus->v21();
        bonusValue = bonus->m25c * bonus->v18(currentIndex);
        bonus->v33(&bonusValue);
        bonus->v31();
        f32 one = F32_ONE;
        bonus->m264 = 0;
        bonus->m25c = one;
    }
}

#pragma scheduling invalid_target
/* Return the tracker's result: max int once a slot has finished (+0x294), else
   the best finished value (+0x290) if above zero, else the best active value (+0x28C). */
/* Returns the car-hit bonus tracker's result: INT_MAX once the finished flag (+0x294) is set, else the best finished value (+0x290) if above zero, else the best active value (+0x28C). */ extern "C" s32 getCarHitBonusResult(void* __restrict tracker) {
#define kZeroEpsilon s_floatEpsilon[0]
    if (*(u8*)((char*)tracker + 0x294)) return 0x7fffffff;
    f32 best = *(f32*)((char*)tracker + 0x290);
    if (best > kZeroEpsilon) return (s32)best;
    return (s32)*(f32*)((char*)tracker + 0x28c);
#undef kZeroEpsilon
}
#pragma scheduling on
/* Return the fixed constant 12 (0xC) used by this subsystem. */
/* Return the fixed constant 12 (0xC) used by this subsystem. */ extern "C" s32 getFixedConstant12(void) { return 0xC; }

extern "C" void resetCarHitBonusTracker(Unk801577F0* tracker) {
    /* Reset the car-hit bonus tracker: clear the three counters and value float of every
     * 0x38-byte record slot, call v31(), then zero the eight per-truck hold-window slots
     * (0x24C..0x284), the best-active/best-finished aggregates (0x28C, 0x290) and the
     * finished flag (0x294). */
    f32 zeroFloat = 0.0f;
    s32 recordIndex = 0;
    s32 byteOffset = 0;
    s32 zeroInt = 0;
    for (; recordIndex < tracker->mCount; recordIndex++) {
        *(s32*)(tracker->mData + byteOffset) = zeroInt;
        *(s32*)(tracker->mData + byteOffset + 4) = zeroInt;
        *(s32*)(tracker->mData + byteOffset + 8) = zeroInt;
        *(f32*)(tracker->mData + byteOffset + 0xC) = zeroFloat;
        byteOffset += 0x38;
    }
    tracker->v31();
    f32 zeroTail = 0.0f;
    *(u8*)((u8*)tracker + 0x294) = 0;
    *(f32*)((u8*)tracker + 0x290) = zeroTail;
    *(f32*)((u8*)tracker + 0x28C) = zeroTail;
    *(f32*)((u8*)tracker + 0x24C) = zeroTail;
    *(f32*)((u8*)tracker + 0x254) = zeroTail;
    *(f32*)((u8*)tracker + 0x25C) = zeroTail;
    *(f32*)((u8*)tracker + 0x264) = zeroTail;
    *(f32*)((u8*)tracker + 0x26C) = zeroTail;
    *(f32*)((u8*)tracker + 0x274) = zeroTail;
    *(f32*)((u8*)tracker + 0x27C) = zeroTail;
    *(f32*)((u8*)tracker + 0x284) = zeroTail;
}

#pragma push
#pragma processor 750
static inline BOOL isSlotMoving_8015B404(s32 i) {
    BOOL moving;
    u8* o = (u8*)getRegisteredObject(i);
    if (o != 0) {
        moving = !((f32)__fabs(*(f32*)(o + 0x2690)) <= s_floatEpsilon[0]);
    } else {
        moving = FALSE;
    }
    return moving;
}

static inline BOOL isSlotActive_8015B404(u8* p) {
    return *(f32*)(p + 0x24C) > s_floatEpsilon[0];
}

extern "C" f32 fn_8015B404(void* arg0) {
    Fn8015B404Obj* self = (Fn8015B404Obj*)arg0;
    u8* base = (u8*)arg0;
    f32 one = 0.016683314f;
    f32 zero = 0.0f;
    u8* p = base;
    s32 i;
    *(u8*)(base + 0x294) = 0;
    *(f32*)(base + 0x290) = zero;
    *(f32*)(base + 0x28C) = zero;
    for (i = 0; i < 8; i++, p += 8) {
        s32 active = *(f32*)(p + 0x24C) > s_floatEpsilon[0];
        if (active) {
            f32 a = *(f32*)(p + 0x250);
            f32 b = *(f32*)(base + 0x28C);
            b = (b > a) ? b : a;
            *(f32*)(base + 0x28C) = b;
            s32 still = *(f32*)(p + 0x24C) > s_floatEpsilon[0];
            if (still) {
                f32 t = *(volatile f32*)(p + 0x24C);
                *(f32*)(p + 0x24C) = t - one;
            }
            u8* o = (u8*)getRegisteredObject(i);
            bool flag;
            if (o != 0) {
                flag = !((f32)__fabs(*(f32*)(o + 0x2690)) <= s_floatEpsilon[0]);
            } else {
                flag = false;
            }
            if (!flag) {
                if (isSlotActive_8015B404(p)) {
                    continue;
                }
            }
            *(f32*)(p + 0x24C) = zero;
            *(u8*)(base + 0x294) = flag;
            f32 d = *(f32*)(p + 0x250);
            f32 c = *(f32*)(base + 0x290);
            c = (c > d) ? c : d;
            *(f32*)(base + 0x290) = c;
        }
    }
    f32 result = 0.0f;
    if (*(f32*)(base + 0x28C) > s_floatEpsilon[0]) {
        self->v30();
        self->v32();
        if (*(f32*)(base + 0x290) > s_floatEpsilon[0]) {
            f32 sp8 = self->v18(self->v21());
            self->v33(&sp8);
            self->v31();
            result = sp8;
        }
    }
    return result;
}
#pragma pop
extern "C" void endCrashBonusTracker(void *tracker, void *player) {
    f32 selectedValue;
    s32 selectedIndex;
    s32 scoredCount;

    /* If the crash tracker is active, emit its current selection through the
       vtable hooks; then bank the last record's scored count in the "crash"
       lifetime counter for a single-player run in the ordinary truck, outside
       replay playback. */
    if (*(f32*)((u8*)tracker + 0x28C) > s_floatEpsilon[0]) {
        selectedIndex = ((Fn8015B404Obj*)tracker)->v21();
        selectedValue = ((Fn8015B404Obj*)tracker)->v18(selectedIndex);
        ((Fn8015B404Obj*)tracker)->v33(&selectedValue);
        ((Fn8015B404Obj*)tracker)->v31();
    }
    scoredCount = *(s32*)(*(u8**)((u8*)tracker + 8) +
                          (*(s32*)((u8*)tracker + 0xC) - 1) * 0x38 + 4);
    if (scoredCount > 0 && getRecordPlayerCount() == 1 &&
        *(s32*)((u8*)player + 0x1F0) == 0x50 &&
        isReplayPlayback() == 0) {
        addPendingCounterValue(7, scoredCount);
    }
}

/* Apply the value of the tracker's currently selected record: take the record
 * index from v21(), read its value with v18(index), hand that value to the
 * subclass "apply" hook v33 and finish with the v31 refresh hook. */
extern "C" void applyCurrentRecordValue(Unk801577F0* tracker) {
    class LocalVtable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(f32*);
    };
    f32 value;
    s32 index = tracker->v21();

    value = tracker->v18(index);
    ((LocalVtable*)tracker)->v33(&value);
    ((LocalVtable*)tracker)->v31();
}

extern "C" void* getRegisteredObject(s32);
extern "C" f32 bonusHoldWindow;
#pragma push
#pragma processor 750
/* Updates a per-slot timer/value pair for arg1, tracking the max value while the source object remains valid. */
extern "C" void updateBonusSlotValue(void* tracker, s32 slot, f32 value) {
    /* Record value in bonus-tracker slot[slot]'s hold window: if the slot's timer
     * (+0x24C, re-armed to bonusHoldWindow seconds here and ticked down per frame
     * by fn_8015B404) has run out, the window's best (+0x250) becomes value;
     * otherwise it keeps the larger of the two.  Nothing is recorded while the
     * slot's truck is spinning (truck+0x2690). */
    void* truck = getRegisteredObject(slot);
    BOOL spinning;

    if (truck != 0) {
        spinning = !((f32)__fabs(*(f32*)((u8*)truck + 0x2690)) <= s_floatEpsilon[0]);
    } else {
        spinning = FALSE;
    }
    if (spinning) {
        return;
    }

    u8* record = (u8*)tracker + slot * 8;
    if ((f32)__fabs(*(f32*)(record + 0x24C)) <= s_floatEpsilon[0]) {
        *(f32*)(record + 0x250) = value;
    } else {
        f32 cur = *(f32*)(record + 0x250);
        *(f32*)(record + 0x250) = (value > cur) ? value : cur;
    }
    *(f32*)(record + 0x24C) = bonusHoldWindow;
}
#pragma pop
/* Redraws the tracker's bonus popup (tracker+0x248): prints the count, sets the progress bar from the bonus type, refreshes and commits, and marks the popup complete once the scored index reaches the record count. */ extern "C" void updateBonusTrackerPopup(void *tracker) {
    // Tracker virtual interface; only the slots used here are named, the rest keep their positions.
    struct Tracker {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual s32 getRecordCount();
        virtual void v18(); virtual void v19(); virtual void v20(); virtual s32 getIndex();
        virtual void refresh(); virtual s32 getCount();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
        virtual s32 GetType();
    };
    // Bonus popup interface at tracker+0x248; print* take the "%s" format plus the value, update() commits.
    struct Popup {
        virtual void v0();
        virtual void v1();
        virtual void printCount(s32 fmt, ...);
        virtual void v3();
        virtual void update();
        virtual void v5();
        virtual void setProgress(s32 type);
        virtual void v7();
        virtual void setState(s32 state);
    };
    Tracker *obj = (Tracker *)tracker;
    s32 recordCount, index;
    if (*(void **)((char *)tracker + 0x248) != 0) {
        (*(Popup **)((char *)tracker + 0x248))->printCount((int)&lbl_8055A058[0], obj->getCount());
        (*(Popup **)((char *)tracker + 0x248))->setProgress(obj->GetType());
        obj->refresh();
        (*(Popup **)((char *)tracker + 0x248))->update();
        recordCount = obj->getRecordCount();
        index = obj->getIndex();
        if (index >= recordCount) {
            (*(Popup **)((char *)tracker + 0x248))->setState(1);
        }
    }
    if (*(void **)((char *)tracker + 0x248) != 0) {
        (*(Popup **)((char *)tracker + 0x248))->printCount((int)&lbl_8055A058[0], obj->getCount());
    }
}

// ---------------------------------------------------------------------------
// Bonus (trick) scoring.  One tracker object exists per bonus category; the
// category names ("air", "nice_landing", "offroad", "drift", "close_call",
// "turbo_close_call", "high_speed", "360", "roll", "car_throw", "jump_combo",
// "car_hit_car", "crash", "ring") are in the table at sBonusCategoryNames, indexed by
// the tracker's GetType().  A tracker owns mCount (tracker+0xC) records of
// 0x38 bytes at tracker+0x8, filled in by BonusGroup_create from the bonus config
// ("rank", "adj", "thresh" and a value):
//
//     s32 count;        // 0x00 times a value was scored here
//     s32 scoredCount;  // 0x04 ... with a value that was not zero
//     s32 sameCount;    // 0x08 ... with the value expected at +0x10
//     f32 total;        // 0x0C sum of the scored values
//     f32 expected;     // 0x10 the value the config table asked for
//     s32 thresh;       // 0x14 the config table's "thresh"
//     char name[0x20];  // 0x18 label built from the config key
//
// The layout is documented here only: the matched code below keeps the raw
// byte offsets, which is what the original compiler emitted.
struct BonusRecord {
    s32 count;
    s32 scoredCount;
    s32 sameCount;
    f32 total;
    f32 expected;
    s32 thresh;
    char name[0x20];
};

// The tracker's virtual interface, as far as this file's methods use it.
// GetType() is Unk801577F0::GetType(), the index into the category names.
// These game vtables start with two destructor slots, so v0 is the slot at 0x8.
struct BonusTracker {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32);   // 0x30 what the group forwards (broadcastValueToTrackers); the trackers seen here leave it empty (bonusTrackerNoopSlot0x30)
    virtual void v11();
    virtual void v12();
    virtual void v13(s32);   // 0x3C what the group forwards (broadcastEventToTrackers); the air tracker flushes its progress here
    virtual void v14();
    virtual void v15();
    virtual void drawToDisplay(void* display);  // 0x48 write this tracker's line into the bonus popup (drawBonusTrackerLine)
    virtual s32 getRecordCount();  // 0x4C records this tracker holds
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual s32 getIndex();        // 0x5C record being scored
    virtual void refresh();        // 0x60 hook while the popup is being filled
    virtual s32 getCount();        // 0x64 shown by BonusDisplay::printCount
    virtual s32 getExtra();        // 0x68 shown by BonusDisplay::printExtra
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual s32 GetType();         // 0x7C bonus category
    // Past the category getters, the trackers that run on a timer (updateDashBonusTracker,
    // updateTimedBonusTracker and updateTreeRunBonusTracker) use these:
    virtual void scoreEvent();      // 0x80 score one queued event
    virtual void v30();             // 0x84
    virtual void refreshDisplay();  // 0x88 redraw the popup with what has been scored
    virtual void v32();             // 0x8C
    virtual void v33();             // 0x90
    virtual s32 mayTimeOut();       // 0x94 non-zero lets the bonus timer reach zero
    virtual void v35();             // 0x98
    virtual s32 hasRecords();       // 0x9C non-zero while the record table can end the bonus
};

// The bonus popup a tracker drives (tracker+0x248; NULL while none is up).
// Each print* takes a printf-style format ("%s") plus the value to show;
// update() commits what was printed.
struct BonusDisplay {
    virtual void v0();
    virtual void printExtra(s32 fmt, ...);  // 0x0C
    virtual void printCount(s32 fmt, ...);  // 0x10
    virtual void printScore(s32 fmt, ...);  // 0x14
    virtual void update();                  // 0x18
    virtual void setScore(s32 score);       // 0x1C
    virtual void setProgress(s32 type);     // 0x20
    virtual void v7();                      // 0x24
    virtual void setState(s32 state);       // 0x28
};

// The per-course group of bonus trackers (allocation tag "arraytracker", built by
// BonusGroup_create and kept at contest-entry+0x9F4).  It owns one tracker per bonus
// category -- "air", "drift", "ccall", "360", "throw", "jmpcmb", "carhit",
// "crash" and "ring" -- and implements the tracker interface itself by handing
// every call to the trackers in its array (broadcastResetToTrackers, BonusGroup_updateSlotValue, broadcastEventToChildren,
// broadcastEventToTrackers, broadcastEventWithCounterSound, broadcastToChildren, broadcastValueToTrackers, broadcastEventToEntries, broadcastLogRecordsToTrackers).
struct ArrayTracker {
    void* mVtable;                        // 0x00 vtable of the group (sArrayTrackerVTable variant)
    BonusTracker** mTrackers;             // 0x04 array; == &mInlineTrackers while it fits
    s32 mCount;                           // 0x08 trackers held
    s32 mCapacity;                        // 0x0C 16 slots
    BonusTracker* mInlineTrackers[0x10];  // 0x10 storage the array starts in
    void* mCounterSound;                  // 0x50 "cntsound" holder: the counter.sfx / fcount.sfx sounds
    u8 mActive;                           // 0x54 non-zero while the group takes part in scoring
    s32 mCourse;                          // 0x58 course index, the row of BONUS_TYPE_SCALE it resets
};

// Globals the bonus trackers share.
#define CFG_SCORE_SCALE  lbl_8032F39C  // .data: "score_scale", config key of the global score multiplier
#define BONUS_TYPE_SCALE lbl_8042FD08  // .bss: score multiplier per bonus category, indexed by tracker+0x4
#define BONUS_EPSILON    s_floatEpsilon  // .sdata: 2^-23; |value| <= this means nothing was scored
#define BONUS_TEXT_FMT   lbl_8055A058  // .sdata: "%s", format of the popup's print* setters
#define BONUS_TEXT2_FMT  lbl_8055A05C  // .sdata: "%s %d", the same line with a second value after it
#define BONUS_QUEUED_STEP 0x168        // 360, taken per event queued since the last frame
                                       // (tracker+0x26C) and shown after count/extra

#pragma push
#pragma processor 750
/* Score one bonus value into the current record and popup, refreshing the popup's count line exactly once at the end. */ extern "C" void scoreBonusValueOnce(Unk801577F0* arg0, f32* arg1) {
    // Scores one bonus value for this tracker's category: scale it by the
    // "score_scale" config value and by this category's multiplier, show it on
    // the bonus popup while one is up, add it to the record being filled and
    // tell the bonus listeners.  scoreBonusValue is the same scoring pass for
    // another category; this one refreshes the popup's count only once.
    char text[16];
    f32 scale = getDifficultySettingFloat(CFG_SCORE_SCALE);
    BonusTracker* tracker = (BonusTracker*)arg0;
    *arg1 *= scale;
    *arg1 *= BONUS_TYPE_SCALE[arg0->m4];
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*arg1)<=BONUS_EPSILON[0])) {
        // the popup shows "<score>" (formatScoreWithCommas writes the digits with thousands
        // separators), the category as a progress bar, the raw score, the count
        // and the extra value, all through the "%s" format.
        (*(BonusDisplay**)((u8*)arg0+0x248))->printScore((s32)BONUS_TEXT_FMT, formatScoreWithCommas(text,16,(u32)*arg1));
        (*(BonusDisplay**)((u8*)arg0+0x248))->setProgress(tracker->GetType());
        (*(BonusDisplay**)((u8*)arg0+0x248))->setScore((s32)*arg1);
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
        (*(BonusDisplay**)((u8*)arg0+0x248))->printExtra((s32)BONUS_TEXT_FMT,tracker->getExtra());
        tracker->refresh();
        (*(BonusDisplay**)((u8*)arg0+0x248))->update();
        s32 recordCount=tracker->getRecordCount();
        if(tracker->getIndex()>=recordCount) (*(BonusDisplay**)((u8*)arg0+0x248))->setState(1);
    }
    f32 value=*arg1;
    s32 offset=tracker->getIndex()*0x38;
    ++*(s32*)(arg0->mData+offset);                                  // record.count
    if (!((f32)__fabs(value)<=BONUS_EPSILON[0])) {
        ++*(s32*)(arg0->mData+offset+4);                            // record.scoredCount
        if ((f32)__fabs(value-*(f32*)(arg0->mData+offset+16))<=BONUS_EPSILON[0])
            ++*(s32*)(arg0->mData+offset+8);                        // record.sameCount
    }
    *(f32*)(arg0->mData+offset+12)+=value;                          // record.total
    s32 index=tracker->getIndex();
    ((void(*)(s32,s32,s32))notifyBonusListeners)(tracker->GetType(),arg0->m4,index);  // (category, type, record) to each listener
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*arg1)<=BONUS_EPSILON[0]))
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
}
#pragma pop
/* Trivial constant stub in the bonus scoring code: returns the fixed value 7
 * (a bonus category/type identifier); takes no arguments and has no C callers. */
extern "C" s32 alwaysReturnsSevenStub(void) { return 7; }

extern "C" s32 lbl_8055A05C[];
extern "C" s32 lbl_8055A05C[1];
#pragma push
#pragma processor 750
/* Score one bonus value into the current record and popup; the trailing count/extra lines include the scaled number of events queued since the last frame. */ extern "C" void scoreBonusValueQueued(Unk801577F0* arg0, f32* arg1) {
    // Scores one bonus value for this tracker's category: scale it by the
    // "score_scale" config value and by this category's multiplier, show it on
    // the bonus popup while one is up, add it to the record being filled and
    // tell the bonus listeners.  scoreBonusValueOnce and scoreBonusValue are the same
    // scoring pass; this one ends by re-showing count and extra through the
    // "%s %d" format, with 0x168 per event queued since the last frame after
    // them.
    char text[16];
    f32 scale = getDifficultySettingFloat(CFG_SCORE_SCALE);
    BonusTracker* tracker = (BonusTracker*)arg0;
    f32 value;
    *arg1 *= scale;
    *arg1 *= BONUS_TYPE_SCALE[arg0->m4];
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*arg1)<=BONUS_EPSILON[0])) {
        // the popup shows "<score>" (formatScoreWithCommas writes the digits with thousands
        // separators), the category as a progress bar, the raw score, the count
        // and the extra value, all through the "%s" format.
        (*(BonusDisplay**)((u8*)arg0+0x248))->printScore((s32)BONUS_TEXT_FMT, formatScoreWithCommas(text,16,(u32)*arg1));
        (*(BonusDisplay**)((u8*)arg0+0x248))->setProgress(tracker->GetType());
        (*(BonusDisplay**)((u8*)arg0+0x248))->setScore((s32)*arg1);
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
        (*(BonusDisplay**)((u8*)arg0+0x248))->printExtra((s32)BONUS_TEXT_FMT,tracker->getExtra());
        tracker->refresh();
        (*(BonusDisplay**)((u8*)arg0+0x248))->update();
        s32 recordCount=tracker->getRecordCount();
        if(tracker->getIndex()>=recordCount) (*(BonusDisplay**)((u8*)arg0+0x248))->setState(1);
    }
    value=*arg1;
    s32 offset=tracker->getIndex()*0x38;
    ++*(s32*)(arg0->mData+offset);                                  // record.count
    if (!((f32)__fabs(value)<=BONUS_EPSILON[0])) {
        ++*(s32*)(arg0->mData+offset+4);                            // record.scoredCount
        if ((f32)__fabs(value-*(f32*)(arg0->mData+offset+16))<=BONUS_EPSILON[0])
            ++*(s32*)(arg0->mData+offset+8);                        // record.sameCount
    }
    *(f32*)(arg0->mData+offset+12)+=value;                          // record.total
    s32 index=tracker->getIndex();
    ((void(*)(s32,s32,s32))notifyBonusListeners)(tracker->GetType(),arg0->m4,index);  // (category, type, record) to each listener
    s32 queued=*(s32*)((u8*)arg0+0x26c)*BONUS_QUEUED_STEP;          // events queued since the last frame
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*arg1)<=BONUS_EPSILON[0])) {
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT2_FMT,tracker->getCount(),queued);
        (*(BonusDisplay**)((u8*)arg0+0x248))->printExtra((s32)BONUS_TEXT2_FMT,tracker->getExtra(),queued);
    }
}
#pragma pop

/* Stub callback that always reports a zero value. */
/* Air tracker's virtual GetType(): bonus category index 0 ("air"). */ extern "C" s32 airTrackerGetType(void) { return 0; }

/* Destroys an object: clears its embedded list header fields and optionally frees it (operator delete). */
/* Clears the embedded list header fields (+0x8/0xC/0x10), then frees the object through the ring allocator when deleteFlag > 0. */ extern "C" void* destroyListHolder(void* obj, s32 deleteFlag) {
    if (obj != 0) {
        if (obj != 0) {
            if (obj != 0) {
                if ((u32)obj + 8 != 0) {
                    if ((u32)obj + 8 != 0) {
                        if ((u32)obj + 8 != 0) {
                            *(u32*)((u8*)obj + 8) = 0;
                            *(u32*)((u8*)obj + 0xC) = 0;
                            *(u32*)((u8*)obj + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(obj);
    }
    return obj;
}

#pragma scheduling on
/* Reset a timed bonus tracker: clear the counters and value of every 0x38-byte score
 * record, zero the pending/hold state (keeping the 1.0 multiplier step), run the
 * tracker's v31 refresh hook, then clear the pending bonus and the per-frame
 * accumulation tail (0x26C, 0x274, 0x278, 0x27C) that updateTimedBonusTracker uses. */
extern "C" void resetTimedBonusTracker(Unk801577F0* tracker) {
    f32 value = 0.0f;
    s32 index = 0;
    s32 offset = 0;
    s32 zero = 0;
    for (; index < tracker->mCount; index++) {
        *(s32*)(tracker->mData + offset) = zero;
        *(s32*)(tracker->mData + offset + 4) = zero;
        *(s32*)(tracker->mData + offset + 8) = zero;
        *(f32*)(tracker->mData + offset + 0xC) = value;
        offset += 0x38;
    }
    tracker->m264 = 0;
    tracker->m260 = 0;
    tracker->m254 = 0.0f;
    tracker->m25c = 1.0f;
    tracker->v31();
    tracker->m26c = 0;
    *(s32*)((u8*)tracker + 0x274) = 0;
    *(f32*)((u8*)tracker + 0x278) = 0.0f;
    *(f32*)((u8*)tracker + 0x27C) = 0.0f;
}
#pragma push
#pragma scheduling on
extern "C" void fn_8015C1B0(Unk801577F0* arg0) {
    f32 f;
    s32 count = arg0->m260;
    arg0->m264 = 0;
    if (count > 0) {
        void* r3 = *(void**)((u8*)arg0 + 0x258);
        if (r3 != 0) {
            ((void (*)(void*, s32, s32))pushAwardStatEvent)(r3, arg0->m4, count);
        }
        arg0->m260 = 0;
        f32 a = F32_ZERO;
        f = F32_ONE;
        arg0->m254 = a;
        arg0->m25c = f;
        arg0->v31();
    }
    s32 count2 = *(s32*)((u8*)arg0 + 0x26C);
    if (count2 > 0) {
        ((void (*)(void*, s32, s32))pushAwardStatEvent)((void*)0x48203, arg0->m4, count2);
        *(s32*)((u8*)arg0 + 0x26C) = 0;
    }
    f = F32_ZERO;
    *(s32*)((u8*)arg0 + 0x274) = 0;
    *(f32*)((u8*)arg0 + 0x278) = f;
    *(f32*)((u8*)arg0 + 0x27C) = f;
}
#pragma pop
/* Per-frame update of a timed bonus tracker: book the value collected since the last frame
 * into the pending count (m26c), run the hold timer (m254) down, then either finalize the
 * pending bonus or refresh its popup, and clear the accumulated value.  Returns the score of
 * the finalized bonus, or 0 if none was scored. */
extern "C" f32 updateTimedBonusTracker(Unk801577F0 *tracker, void *player) {
    // tracker: the bonus tracker below; player: the car/player object whose state at +0x2620
    // tells whether the play is still running.
    f32 score = F32_ZERO;
    s32 atLastRecord = 0;
    s32 pendingTotal;
    s32 vehicleState;
    f32 accumulated = tracker->m278;
    f32 magnitude = (f32)__fabs(accumulated);
    struct V13 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(void*); };

    if (!(magnitude <= s_floatEpsilon[0])) {
        f32 zero = F32_ZERO;
        s32 pending = tracker->m26c;
        s32 events = *(s32*)((char*)tracker + 0x274);      // bonus events counted since the last frame
        tracker->m26c = pending + events;
        {
            // round the accumulated value away from zero
            f32 rounded = (accumulated < zero) ? accumulated - F32_HALF : F32_HALF + accumulated;
            if ((s32)rounded > 0) {
                s32 extra;
                if (*(s32*)((char*)tracker + 0x274) != 0) {
                    extra = 0;                          // this frame's events were already added above
                } else {
                    f32 value = tracker->m278;
                    f32 roundedBack = (value < F32_ZERO) ? value - F32_HALF : F32_HALF + value;
                    extra = (s32)roundedBack;
                }
                {
                    f32 one;
                    f32 gain = tracker->m250;
                    pendingTotal = tracker->m26c + extra;
                    one = 1.0f;
                    tracker->m264 = pendingTotal;
                    tracker->m260 = pendingTotal;
                    tracker->m254 = gain;                  // restart the hold timer
                    tracker->m25c = one;
                }
                ((BonusTrackerObj*)tracker)->v32();                 // score the queued events
                if (*(s32*)((char*)tracker + 0x248) != 0) {
                    void *displayState = *(void**)((char*)tracker + 0x268);
                    if (displayState != 0) {
                        *(s32*)((char*)displayState + 8) = 0;
                    }
                }
            }
        }
    }

    // hold timer: one frame less, but never below zero (lbl_8056177C is one 60 Hz frame)
    tracker->m254 = floatMax(F32_ZERO, tracker->m254 - lbl_8056177C);
    if ((getCarStateCounter(player) == 0) && (((BonusTrackerObj*)tracker)->v37() == 0)) {
        // the car stands and this tracker may not time out: hold two frames of time left
        tracker->m254 = floatMax(tracker->m254, lbl_8056179C);
    }

    score = F32_ZERO;
    atLastRecord = 0;
    if (((BonusTrackerObj*)tracker)->v39() != 0) {
        pendingTotal = getBonusTrackerRecordCount(tracker) - 1;   // index of the last record
        {
            s32 recordIndex = ((BonusTrackerObj*)tracker)->v23();
            if (recordIndex == pendingTotal) {
                atLastRecord = 1;
            }
        }
    }

    if ((isNearlyZero(tracker->m254) != 0) || (atLastRecord != 0)) {   // hold timer expired
        if (tracker->m264 > 0) {
            score = ((f32 (*)(void*, void*))finalizeBonusAccumulator)(tracker, player);
        }
        if (atLastRecord == 0) {
            flushPendingBonusEvent((Unk8015A368C*)tracker);
        }
    } else if (tracker->m264 > 0) {
        ((BonusTrackerObj*)tracker)->v34();                     // refresh the popup while the bonus keeps scoring
    }

    if (*(s32*)((char*)tracker + 0x274) > 0) {
        ((V13*)tracker)->v13(player);
    }

    if ((*(s32*)((char*)tracker + 0x274) > 0) || ((vehicleState = *(s32*)((char*)player + 0x2620), vehicleState > 0) != 0)) {
        f32 lingerTime = tracker->m27c + readFrameTime();   // linger while events or the car keep it alive
        tracker->m27c = lingerTime;
        if ((*(s32*)((char*)tracker + 0x274) > 0) || (lingerTime > lbl_805617C4)) {
            s32 queued = tracker->m26c;
            if (queued > 0) {
                ((void (*)(void*, s32, s32))pushAwardStatEvent)((void*)0x48203, tracker->m4, queued);
                tracker->m26c = 0;
            }
            tracker->m278 = F32_ZERO;
        }
    } else if (vehicleState == 0) {
        tracker->m27c = F32_ZERO;
    }
    *(s32*)((char*)tracker + 0x274) = 0;
    return score;
}
#pragma pop

#pragma scheduling on
extern f32 F32_HALF;
extern "C" void forwardMatchedVehicleMessage(void* controller, void* vehicle, s32 messageId, f32 value) {
    /* If the controller's id (+0x270) matches the vehicle's id (+0x1ec), store the message value;
       type 7 also rounds the value into an integer offset at +0x274. */
    if (*(s32*)((u8*)controller + 0x270) == *(s32*)((u8*)vehicle + 0x1ec)) {
        if (messageId == 7 || messageId == 9) {
            *(f32*)((u8*)controller + 0x278) = value;
            if (messageId == 7) {
                f64 d = value;
                f32 truncated = (f32)d;
                f32 offset;
                if (truncated < F32_ZERO) offset = truncated - F32_HALF;
                else offset = F32_HALF + truncated;
                *(s32*)((u8*)controller + 0x274) = (s32)offset;
            }
        }
    }
}

/* Finalize the bonus accumulator (finalizeBonusAccumulator) when queued bonus events (+0x26C) remain. */
extern "C" void finalizeBonusIfQueued(void* bonusTracker) {
    if (*(s32*)((u8*)bonusTracker + 0x26c) > 0)
        finalizeBonusAccumulator(bonusTracker);
}

#pragma scheduling on
/* Bonus-tracker update: round the accumulated bonus value (+0x278) to a whole
 * number of bonuses - away from zero, so 2.7 becomes 3 and -2.7 becomes -3 -
 * into the pending counter (+0x26C), run the tracker's v13 hook, and if that
 * left anything pending tell this tracker's context (m4) about it with event
 * 0x48203 and the count, which clears the pending counter and restarts the
 * accumulated value from zero. */
extern "C" void flushRoundedBonusAccumulator(Unk801577F0* tracker) {
    f32 rounded;
    s32 count;
    if (tracker->m278 < 0.0f) {
        rounded = tracker->m278 - 0.5f;
    } else {
        rounded = 0.5f + tracker->m278;
    }
    tracker->m26c = (s32)rounded;
    tracker->v13();
    count = tracker->m26c;
    if (count > 0) {
        if (count > 0) {
            ((void (*)(void*, s32, s32))pushAwardStatEvent)((void*)0x48203, tracker->m4, count);
            tracker->m26c = 0;
        }
        tracker->m278 = F32_ZERO;
    }
}
/* Bonus-tracker category getter: returns index 4. */
/* Bonus-tracker virtual GetType(): returns bonus category index 4 (cf. closeCallTrackerGetType). */ extern "C" s32 trackerGetTypeCategory4(void) {
    /* Bonus-tracker category getter: returns index 4 (cf. closeCallTrackerGetType). */
    return 4;
}

/* Bonus-tracker type getter: returns category index 13 (0xD), the "Stunt:RING"
 * entry a tracker's GetType() uses to index the bonus-category name tables. */
/* Ring tracker's virtual GetType(): bonus category index 13, the sBonusCategoryNames entry holding "ring". */ extern "C" s32 ringTrackerGetType(void) { return 0xD; }

#pragma cplusplus on
/* Updates the attached adaptor at +0x248 with the object's progress/type; marks it complete when current >= limit. */ extern "C" void updateBonusTrackerDisplay(void *tracker) {
    struct Obj {
        virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
        virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
        virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14();
        virtual void p15(); virtual void p16(); virtual s32 lower();
        virtual void p18(); virtual void p19(); virtual void p20(); virtual s32 upper();
        virtual void noop(); virtual s32 progress();
        virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27(); virtual void p28();
        virtual s32 type(); virtual void p30(); virtual s32 p31();
    };
    struct Adaptor {
        virtual void a0(); virtual void a1(int, ...); virtual void format(int, ...);
        virtual void a3(int, ...); virtual void clear(); virtual void a5(int);
        virtual void setProgress(int); virtual void a7(); virtual void setState(int); virtual void a9();
    };
    Obj *obj = (Obj *)tracker;
    int limit, current;
    /* Refresh the bonus popup at +0x248 with the tracker's progress/type and mark it complete when current reaches the limit. */
    if (*(void **)((char *)tracker + 0x248) != 0) {
        (*(Adaptor **)((char *)tracker + 0x248))->format((int)&lbl_8055A058[0], obj->progress());
        (*(Adaptor **)((char *)tracker + 0x248))->setProgress(obj->type());
        obj->noop();
        (*(Adaptor **)((char *)tracker + 0x248))->clear();
        limit = obj->lower();
        current = obj->upper();
        if (current >= limit) (*(Adaptor **)((char *)tracker + 0x248))->setState(1);
    }
    if (*(void **)((char *)tracker + 0x248) != 0)
        (*(Adaptor **)((char *)tracker + 0x248))->format((int)&lbl_8055A058[0], obj->progress());
    if (*(void **)((char *)tracker + 0x248) != 0)
        (*(Adaptor **)((char *)tracker + 0x248))->format((int)&lbl_8055A058[0], obj->progress());
}
#pragma cplusplus reset

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void scoreBonusValue(Unk801577F0* arg0, f32* scoreVal) {
    // Scores one bonus value: scale it by the "score_scale" config value and by
    // this category's multiplier, show the result on the bonus popup when one is
    // up, add it to the current record and tell the bonus listeners about it.
    char text[16];
    f32 scale = getDifficultySettingFloat(CFG_SCORE_SCALE);
    BonusTracker* tracker = (BonusTracker*)arg0;
    *scoreVal *= scale;
    *scoreVal *= BONUS_TYPE_SCALE[arg0->m4];
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*scoreVal)<=BONUS_EPSILON[0])) {
        (*(BonusDisplay**)((u8*)arg0+0x248))->printScore((s32)BONUS_TEXT_FMT, formatScoreWithCommas(text,16,(u32)*scoreVal));
        (*(BonusDisplay**)((u8*)arg0+0x248))->setProgress(tracker->GetType());
        (*(BonusDisplay**)((u8*)arg0+0x248))->setScore((s32)*scoreVal);
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
        (*(BonusDisplay**)((u8*)arg0+0x248))->printExtra((s32)BONUS_TEXT_FMT,tracker->getExtra());
        tracker->refresh();
        (*(BonusDisplay**)((u8*)arg0+0x248))->update();
        s32 recordCount=tracker->getRecordCount();
        if(tracker->getIndex()>=recordCount) (*(BonusDisplay**)((u8*)arg0+0x248))->setState(1);
    }
    f32 value=*scoreVal;
    s32 offset=tracker->getIndex()*0x38;
    ++*(s32*)(arg0->mData+offset);                                  // record.count
    if (!((f32)__fabs(value)<=BONUS_EPSILON[0])) {
        ++*(s32*)(arg0->mData+offset+4);                            // record.scoredCount
        if ((f32)__fabs(value-*(f32*)(arg0->mData+offset+16))<=BONUS_EPSILON[0])
            ++*(s32*)(arg0->mData+offset+8);                        // record.sameCount
    }
    *(f32*)(arg0->mData+offset+12)+=value;                          // record.total
    s32 index=tracker->getIndex();
    ((void(*)(s32,s32,s32))notifyBonusListeners)(tracker->GetType(),arg0->m4,index);
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*scoreVal)<=BONUS_EPSILON[0]))
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
    if (*(BonusDisplay**)((u8*)arg0+0x248) && !((f32)__fabs(*scoreVal)<=BONUS_EPSILON[0]))
        (*(BonusDisplay**)((u8*)arg0+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
}
#pragma pop
/* Destructor-like cleanup for an object with three u32 fields at offsets 0x8, 0xC, 0x10: clears them if present, and frees the object when shouldDelete > 0. */
/* Clears the record player's list header fields (+0x8/0xC/0x10), then frees the object through the ring allocator when deleteFlag > 0; returns the object. */ extern "C" void* destroyRecordPlayer(void* obj, s32 deleteFlag) {
    if (obj != 0) {
        if (obj != 0) {
            if (obj != 0) {
                if ((u32)obj + 8 != 0) {
                    if ((u32)obj + 8 != 0) {
                        if ((u32)obj + 8 != 0) {
                            *(u32*)((u8*)obj + 8) = 0;
                            *(u32*)((u8*)obj + 0xC) = 0;
                            *(u32*)((u8*)obj + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(obj);
    }
    return obj;
}

// Trivial callback stub in this player's vtable group; always returns 1 (true) and takes no arguments.
extern "C" u32 alwaysTrueCallbackStub(void) { return 1; }

#pragma push
#pragma opt_peephole on
#pragma opt_propagation on
#pragma scheduling on
extern "C" s32 fn_8015CC30(void *arg0) {
    f32 value = *(f32*)((u8*)arg0 + 0x250);
    f32 roundedValue;
    if (value < F32_ZERO) {
        roundedValue = value - F32_HALF;
    } else {
        roundedValue = F32_HALF + value;
    }
    return (s32)roundedValue;
}
#pragma pop
/* Set the gain (field +0x250) applied to the current record's value; resetBonusTrackerRecords
 * clears it to the -999 sentinel and fn_8015CC30 uses it to round the scored value. */
extern "C" void setRecordValueGain(void* player, f32 gain) {
    *(f32*)((char*)player + 0x250) = gain;
}

extern "C" void resetBonusTrackerRecords(Unk801577F0* tracker) {
    f32 zeroValue = 0.0f;
    s32 index = 0;
    s32 offset = 0;
    s32 zeroWord = 0;
    /* Reset a bonus tracker: clear every 0x38-byte score record's three counters
     * and value, run the v31 refresh hook, and clear the pending gain (+0x250)
     * to the -999 sentinel (gNoGainValue). */
    for (; index < tracker->mCount; index++) {
        *(s32*)(tracker->mData + offset) = zeroWord;
        *(s32*)(tracker->mData + offset + 4) = zeroWord;
        *(s32*)(tracker->mData + offset + 8) = zeroWord;
        *(f32*)(tracker->mData + offset + 0xC) = zeroValue;
        offset += 0x38;
    }
    tracker->v31();
    *(f32*)((u8*)tracker + 0x250) = gNoGainValue;
}

/* Record-player module's empty hook: a standalone entry point (likely an
 * unimplemented virtual slot) that the shipped game leaves a no-op. */
extern "C" void recordPlayerNoopHook(void) {
}

extern "C" f32 gNoGainValue;
#pragma scheduling reset
/* If a bonus gain is pending on the record player (+0x250 > 0), score the current record and apply the gain, then clear the pending gain to the -999 sentinel; return the score (0 if none pending). */ extern "C" f32 applyPendingRecordGain(Unk801577F0* tracker) {
    class LocalVtable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual f32 v17(s32); virtual f32 v18(s32);
        virtual s32 v19(); virtual s32 v20(); virtual s32 v21(); virtual void v22();
        virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual s32 v31(); virtual void v32();
        virtual void v33(f32*);
    };

    /* If a gain is pending, score the current record and apply it, then clear the pending gain. */
    f32 score = 0.0f;
    if (*(f32*)((u8*)tracker + 0x250) > 0.0f) {
        ((LocalVtable*)tracker)->v30();
        ((LocalVtable*)tracker)->v32();
        s32 index = ((LocalVtable*)tracker)->v21();
        score = ((LocalVtable*)tracker)->v18(index);
        ((LocalVtable*)tracker)->v33(&score);
        ((LocalVtable*)tracker)->v31();
    }
    *(f32*)((u8*)tracker + 0x250) = gNoGainValue;
    return score;
}
/* Empty stub; does nothing. */
/* Empty no-op stub in the bonus-tracker unit (between applyPendingRecordGain and setPendingRecordGain); compiles to a bare blr. */ extern "C" void bonusTrackerNoopStub8015CDD8(void) {
}

#pragma scheduling invalid_target
/* Stage a bonus gain: if the player's pending record id (+0x24C) equals the context's id (+0x1EC) and id matches the tracker's own v35() state, store gain into the pending-gain slot (+0x250) for applyPendingRecordGain. */ extern "C" void setPendingRecordGain(Unk801577F0 *player, void *context, s32 id, f32 gain) {
    /* If this context's id matches the player's pending id (+0x24C) and the
       requested id matches the player's v35() state, store the gain at +0x250. */
    if (*(s32 *)((u8 *)player + 0x24C) == *(s32 *)((u8 *)context + 0x1EC) && id == player->v35()) {
        player->m250 = gain;
    }
}
#pragma scheduling on
/* Ring tracker's GetType(): bonus category index 14, the "ring" entry that
 * getBonusCategoryName uses to index sBonusCategoryNames. */
extern "C" s32 getRingTrackerCategory(void) {
    return 0xE;
}

extern "C" s32 isSceneActive(void);
extern "C" void Sound3D_setAuxGroup(void*, s32, s32);
extern "C" void resetBonusTracker(Unk801577F0* tracker) {
    /* Reset a bonus tracker: clear the counters and value of every 0x38-byte score
     * record, zero the timer/multiplier counters (keeping one multiplier step),
     * refresh the tracker through v31, flag its linked object, and re-select the
     * linked sound's aux group from whether a scene is running. */
    f32 value = 0.0f;
    s32 index = 0;
    s32 offset = 0;
    s32 zeroInt = 0;
    for (; index < tracker->mCount; index++) {
        *(s32*)(tracker->mData + offset) = zeroInt;
        *(s32*)(tracker->mData + offset + 4) = zeroInt;
        *(s32*)(tracker->mData + offset + 8) = zeroInt;
        *(f32*)(tracker->mData + offset + 0xC) = value;
        offset += 0x38;
    }
    f32 zeroTime = 0.0f;
    value = 1.0f;
    tracker->m264 = 0;
    tracker->m260 = 0;
    tracker->m254 = zeroTime;
    tracker->m25c = value;
    tracker->v31();
    void* linkedObject = *(void**)((u8*)tracker + 0x278);
    tracker->m26c = 0;
    *(s32*)((u8*)tracker + 0x270) = 0;
    if (linkedObject != 0) {
        *(u8*)((u8*)linkedObject + 0x4A) = 1;
        *(u8*)((u8*)linkedObject + 0x4C) = 0;
    }
    s32 sceneActive = isSceneActive();
    s32 auxGroup = 2;
    if (sceneActive != 0) auxGroup = 0;
    if (*(void**)((u8*)tracker + 0x278) != 0)
        Sound3D_setAuxGroup(*(void**)((u8*)tracker + 0x278), *(s32*)((u8*)tracker + 0x274), auxGroup);
}

// The dash bonus tracker.  Like the other bonus trackers it owns a table of
// mCount records of 0x38 bytes at +8 (see BonusRecord) and scores one of them
// per event, but it also drives the "SoundDash" sound createSoundDash() makes and
// runs on a timer:
//
//   +0x248 BonusDisplay*  the bonus popup, while one is up
//   +0x250 f32            the bonus time one event buys
//   +0x254 f32            bonus time left; the bonus ends when it reaches zero
//   +0x258 void*          the record buffer the scoring fills (flushPendingBonusEvent frees it)
//   +0x25C f32            multiplier of the event being scored
//   +0x260 s32            events scored since the last reset
//   +0x264 s32            events scored since the bonus started
//   +0x268 void*          bonus listener; its +8 is cleared with every event
//   +0x26C s32            events queued since the last frame
//   +0x270 s32            events the dash sound has been told about
//   +0x278 SoundDash*     the dash sound: +4 is the scale written for it (+0x4E
//                         marks it dirty), +0x19 is set while it is being kept
//                         going and +0x49/+0x4A/+0x4B are its stop requests
//
// Globals this tracker shares with the other bonus trackers.
#define DASH_SCALE       lbl_802F9478  // .rodata: {0.7932, 0.8904, 0.9433, 0.9994, 1.0},
                                       // the scale written to the dash sound, by the
                                       // number of events scored
#define DASH_SCALE_LAST  4             // last index of DASH_SCALE
                                       // (BONUS_FULL and BONUS_NONE are defined
                                       //  with the externs at the top of the file)
#define BONUS_FRAME      lbl_8056177C  // .sdata2: 1/59.94 s, taken off the timer per frame
//  (BONUS_MIN_TIME is defined with the externs at the top of the file)

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" f32 updateDashBonusTracker(void *tracker, void *truck) {
    // One frame of the dash bonus tracker: scores every event queued since the
    // last frame (each one restarts the bonus timer and sets the dash sound's
    // scale), counts this frame off the timer and returns the score banked when
    // the timer runs out or the tracker's last record is reached - 0.0f while
    // the bonus is still running.
    s32 lastRecord;
    s32 atLastRecord;
    u8 *p = (u8 *)tracker;
    s32 scaleSet = 0;
    f32 score;
    if (*(void **)(p + 0x278)) {
        s32 eventTotal = *(s32 *)(p + 0x270) + *(s32 *)(p + 0x26c);
        *(s32 *)(p + 0x270) = eventTotal;
        if (eventTotal > 0) {
            // the dash sound plays louder the more events this bonus scored
            s32 scored = *(s32 *)(p + 0x264);
            s32 positive = scored & ((-scored & ~scored) >> 31);  // max(scored, 0)
            s32 ix = (positive < DASH_SCALE_LAST) ? positive : DASH_SCALE_LAST;
            u8 *dash = (u8 *)*(void **)(p + 0x278);
            f32 scale = DASH_SCALE[ix];
            if (scale != *(f32 *)(dash + 4)) { dash[0x4e] = 1; *(f32 *)(dash + 4) = scale; }
            scaleSet = 1;
        }
    }
    score = BONUS_FULL;
    s32 i = 0;
    s32 zero = 0;
    while (i < *(s32 *)(p + 0x26c)) {          // one scoring pass per queued event
        ++*(s32 *)(p + 0x264);
        ++*(s32 *)(p + 0x260);
        *(f32 *)(p + 0x254) = *(f32 *)(p + 0x250);   // the event restarts the timer
        *(f32 *)(p + 0x25c) = score;                 // ... at the full multiplier
        ((BonusTracker *)tracker)->scoreEvent();
        if (*(s32 *)(p + 0x248) && *(void **)(p + 0x268))
            *(s32 *)(*(u8 **)(p + 0x268) + 8) = zero;  // the listener has nothing pending
        i++;
    }
    *(s32 *)(p + 0x26c) = 0;
    if (scaleSet && *((u8 *)*(void **)(p + 0x278) + 0x19) == 0) {
        // the sound is not playing: hand it back the event it was told about
        // and ask it to stop.
        (*(s32 *)(p + 0x270))--;
        u8 *dash = (u8 *)*(void **)(p + 0x278);
        dash[0x49] = 1; dash[0x4b] = 0; dash[0x4a] = 0;
    }
    *(f32 *)(p + 0x254) = floatMax(BONUS_NONE, *(f32 *)(p + 0x254) - BONUS_FRAME);
    if (getCarStateCounter(truck) == 0 && ((BonusTracker *)tracker)->mayTimeOut() == 0)
        *(f32 *)(p + 0x254) = floatMax(*(f32 *)(p + 0x254), BONUS_MIN_TIME);
    score = BONUS_NONE;
    atLastRecord = 0;
    if (((BonusTracker *)tracker)->hasRecords()) {
        lastRecord = getBonusTrackerRecordCount(tracker) - 1;
        s32 current = ((BonusTracker *)tracker)->getIndex();
        if (current == lastRecord) atLastRecord = 1;
    }
    if (isNearlyZero(*(f32 *)(p + 0x254)) || atLastRecord) {
        if (*(s32 *)(p + 0x264) > 0) score = ((f32 (*)(void *, void *))finalizeBonusAccumulator)(tracker, truck);
        if (!atLastRecord) flushPendingBonusEvent((Unk8015A368C *)tracker);
    } else if (*(s32 *)(p + 0x264) > 0) ((BonusTracker *)tracker)->refreshDisplay();
    return score;
}
#pragma pop
/* End the rings bonus: run the pre-hook, finalize the banked value when active, and bank the last record's scored count into the "rings" lifetime counter (event 6, ACH_COUNTER_RINGS) for single-player runs that are not replay playback. */
extern "C" void endRingsBonus(void* tracker, void* player) {
    void* hookedPlayer = player;
    s32 scoredCount;
    noopTrackerPreHook(&hookedPlayer);
    if (*(s32*)((u8*)tracker + 0x264) > 0) {
        ((f32 (*)(void*, void*))finalizeBonusAccumulator)(tracker, hookedPlayer);
    }
    scoredCount = ((BonusRecord *)*(u32 *)((u8 *)tracker + 8))[(s32)(*(s32 *)((u8 *)tracker + 0xC) - 1)].scoredCount;
    if (scoredCount > 0 && getRecordPlayerCount() == 1 && *(s32*)((u8*)player + 0x1F0) == 0x50 && isReplayPlayback() == 0) {
        addPendingCounterValue(6, scoredCount);
    }
}

/* If the event mode is 5, add the float value (rounded by +/-0.5) to the tracker's pending event count (m26c). */
extern "C" void accumulateFloatToPendingCount(Unk801577F0* tracker, f32 value, s32 unused, s32 mode) {
    if (mode == 5) {
        f32 roundedValue;
        if (value < F32_ZERO) roundedValue = value - F32_HALF;
        else roundedValue = F32_HALF + value;
        s32 delta = (s32)roundedValue;
        *(volatile s32*)&tracker->m26c += delta;
    }
}

// Trivial callback stub in this player's vtable group; always returns 1 (true).
/* Trivial callback stub in this vtable group; always returns 1 (true), like alwaysTrueStub. */ extern "C" u32 alwaysTrueStubB(void) { return 1; }

/* Returns the tracker's pending score count stored at offset 0x264 (the count of
 * bonus values awaiting scoring, checked with > 0 by the end-bonus paths). */
extern "C" s32 getPendingScoreCount(void* object) {
    return *(s32*)((u8*)object + 0x264);
}

/* Getter: return the m264 progress counter at +0x264 of the object (same field
 * as the adjacent getPendingScoreCount). */
/* Return the m264 pending-score count at +0x264 of the object (same field as getPendingScoreCount). */ extern "C" s32 getPendingScoreCountB(void* object) {
    return *(s32*)((u8*)object + 0x264);
}

// Trivial callback stub in this vtable group; always returns 1 (true), like alwaysTrueStubB.
extern "C" u32 alwaysTrueStubC(void) { return 1; }

#pragma push
#pragma opt_peephole on
#pragma opt_propagation on
#pragma scheduling on
extern "C" void fn_8015D384(Unk801577F0* arg0) {
    f32 f;
    s32 count = arg0->m260;
    arg0->m264 = 0;
    if (count > 0) {
        void* r3 = *(void**)((u8*)arg0 + 0x258);
        if (r3 != 0) {
            ((void (*)(void*, s32, s32))pushAwardStatEvent)(r3, arg0->m4, count);
        }
        arg0->m260 = 0;
        Unk801577F0* self = arg0;
        f32 a = F32_ZERO;
        f = F32_ONE;
        self->m254 = a;
        self->m25c = f;
        self->v31();
    }
}
#pragma pop
/* Void twin of finalizeBonusAccumulator: finalize the bonus accumulator
 * (m25c * v18(v21())) via the subclass hooks v33/v31, clear the pending count
 * (m264) and reset the multiplier m25c to 1.0f, without returning the applied value. */
extern "C" void finalizeBonusAccumulatorVoid(Unk801577F0* bonus) {
    class LocalVtable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(f32*);
    };
    f32 adjustedValue;
    s32 currentIndex = bonus->v21();
    adjustedValue = bonus->m25c * bonus->v18(currentIndex);
    ((LocalVtable*)bonus)->v33(&adjustedValue);
    ((LocalVtable*)bonus)->v31();
    f32 resetValue = F32_ONE;
    bonus->m264 = 0;
    bonus->m25c = resetValue;
}

// Trivial callback stub in this player's vtable group; always returns 1 (true).
/* Trivial callback stub in this vtable group; always returns 1 (true), like alwaysTrueStub. */ extern "C" u32 alwaysTrueStubD(void) { return 1; }

/* Returns the raw f32 value (+0x10) of record `recordIndex`, or F32_ZERO (0.0f)
   when the index is out of range.  The unscaled twin of getScaledRecordValue. */
extern "C" f32 getRecordValue(Unk801577F0* player, s32 recordIndex) {
    struct RecordVtable {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual s32 GetRecordCount(s32);  /* vtable slot 0x4c: records held by the player */
    };
    if (recordIndex >= ((RecordVtable*)player)->GetRecordCount(recordIndex))
        return *(f32*)(player->mData + recordIndex * 0x38 + 0x10);
    return F32_ZERO;
}

#pragma push
#pragma peephole off
extern "C" s32 fn_8015D504(Unk801577F0* arg0, s32 arg1) {
    s32 count = arg0->mCount;
    s32 i;
    s32 offset;
    i = 0;
    offset = 0;
    for (; i < count; i++) {
        s32 value = *(s32*)((u8*)arg0->mData + offset + 0x14);
        if (arg1 < value) goto out;
        if (value >= 0) {
            offset += 0x38;
        } else {
            goto out;
        }
    }
    i = 0;
out:
    return i;
}
#pragma pop
extern "C" void copyBonusTrackerValue(void *trackerAddress) {
    /* Read a bonus tracker's current value through vtable slot 0x58 and hand it
     * straight back to the tracker through its setter at slot 0x54. */
    class BonusTrackerValue {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18();
        virtual void setValue(void *value);  /* 0x54 */
        virtual void *getValue();            /* 0x58 */
    };
    BonusTrackerValue *tracker = (BonusTrackerValue *)trackerAddress;
    void *value = tracker->getValue();
    tracker->setValue(value);
}

#pragma push
#pragma processor 750
/* Returns the current timeline index plus progress toward the next key (time at +0x14, stride 0x38). */
/* Returns the bonus tracker's current record index plus fractional progress toward the next record, interpolated from the +0x14 time of the previous and current records. */ extern "C" f32 getBonusTrackerPosition(void *tracker) {
    struct V {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual int cur(); virtual int index();
    };
    int idx = ((V *)tracker)->index();
    int count = *(int *)((char *)tracker + 0xC);
    f32 fraction = F32_ZERO;
    int previous;
    if (idx < count - 1) {
        if (idx > 0)
            previous = *(int *)(*(char **)((char *)tracker + 8) + (idx - 1) * 0x38 + 0x14);
        else
            previous = 0;
        int now = ((V *)tracker)->cur();
        int current = *(int *)(*(char **)((char *)tracker + 8) + idx * 0x38 + 0x14);
        f32 num = (f32)(now - previous);
        f32 den = (f32)(current - previous);
        if (den > F32_ZERO)
            fraction = num / den;
    }
    return (f32)idx + fraction;
}
#pragma pop
/* Localize this object's stunt-type name: look up the "Stunt:..." key for GetType() in the stuntTypeTextKeys table and pass it to getLocalizedText. */ extern "C" void getStuntTypeText(Unk8015A368C* object) {
    /* Look up the per-type entry in stuntTypeTextKeys by GetType() and pass it to getLocalizedText. */
    getLocalizedText(stuntTypeTextKeys[object->GetType()]);
}

extern void* sSuperStuntTypeTextKeys[];
/* Looks up the stunt name for the object's type and passes it to the string/label handler. */
/* Localize this object's super-stunt name: pass the "Stunt:SUPER_*" key for GetType() from sSuperStuntTypeTextKeys to getLocalizedText. */ extern "C" void getSuperStuntTypeText(Unk8015A368C* object) {
    getLocalizedText(sSuperStuntTypeTextKeys[object->GetType()]);
}

extern void* stuntFinalStatsTextKeys[];
/* Looks up the stunt name for the object's type and passes it to the string/label handler. */
/* Localize this object's stunt final-stats name: look up the "Stunt:FINAL_STATS_*" key for GetType() in stuntFinalStatsTextKeys and pass it to getLocalizedText. */ extern "C" void getStuntFinalStatsText(Unk8015A368C* object) {
    getLocalizedText(stuntFinalStatsTextKeys[object->GetType()]);
}

extern "C" s32 getFirstValidTrackerTime(void* tracker) {
    /* Return the first entry's +0x14 value (0x38-byte stride, count at +0xC, base at +8)
     * whose +0x14 is non-negative; returns 0 if none found. */
#define ENTRY_STRIDE 0x38
#define ENTRY_VALUE_OFFSET 0x14
    s32 count = *(s32*)((unsigned char*)tracker + 0xC);
    unsigned char* base;
    s32 index = 0;
    s32 byteOffset = 0;

    for (; count > 0; count--) {
        base = *(unsigned char**)((unsigned char*)tracker + 8);
        if (*(s32*)(base + byteOffset + ENTRY_VALUE_OFFSET) >= 0)
            return *(s32*)(base + index * ENTRY_STRIDE + ENTRY_VALUE_OFFSET);
        byteOffset += ENTRY_STRIDE;
        index++;
    }
    return 0;
#undef ENTRY_STRIDE
#undef ENTRY_VALUE_OFFSET
}

/* Scan tracker entries (0x38-byte stride) backwards; return the last entry's +0x14 value if non-negative, else 0. */ extern "C" s32 getLastValidTrackerTime(void* tracker) {
    /* Scan a list of 0x38-byte entries backwards; return the +0x14 value of the
     * last entry whose +0x14 value is non-negative, or 0 if none qualifies. */
    struct { u8* v; } baseBox;
    u8*& base = baseBox.v;
    s32 count = *(s32*)((u8*)tracker + 0xC);
    while (count-- > 0) {
        base = *(u8**)((u8*)tracker + 8);
        if (*(s32*)(base + count * 0x38 + 0x14) >= 0)
            return *(s32*)(base + count * 0x38 + 0x14);
    }
    return 0;
}

/* Lazily cache a sound handle at +0x248 from the sound object at +0x244: if the cached handle is null, fetch it via virtual get() (vtable +0x0C). */ extern "C" void cacheSoundHandle(void* self) {
    /* Lazily cache a sound handle at +0x248 from the sound object at +0x244:
       if the cached handle is null, fetch it via virtual get() (vtable +0x0C). */
    if (*(s32*)((u8*)self + 0x248) == 0) {
        struct SoundSource {
            virtual s32 reserved0();
            virtual s32 getHandle();
        };
        SoundSource* soundSource = *(SoundSource**)((u8*)self + 0x244);
        *(s32*)((u8*)self + 0x248) = soundSource->getHandle();
    }
}

void JStudio_JAudio::TAdaptor_sound::endSound_fadeOut_(u32 arg0) {
    /* Stop the currently playing sound handle with a fade-out, if any, and clear the handle. */
    Unk801577F0V* self = (Unk801577F0V*)this;
    Unk801577F0V* sound = (Unk801577F0V*)self->m248;
    if (sound != 0) {
        sound->v7();
        self->m248 = 0;
    }
}

extern "C" s32 lbl_8055A058[1];
extern "C" void refreshBonusTrackerPopup(void *object) {
    // The tracker's virtual interface; only the slots used here are named.
    struct Tracker {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual s32 getRecordCount();
        virtual void v18(); virtual void v19(); virtual void v20(); virtual s32 getIndex();
        virtual void refresh(); virtual const char *getName();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
        virtual s32 GetType();
    };
    // The bonus popup this tracker drives (object+0x248; NULL while none is up).
    struct Popup {
        virtual void v0();
        virtual void v1();
        virtual void printCount(s32 fmt, ...);
        virtual void v3();
        virtual void update();
        virtual void v5();
        virtual void setProgress(s32 type);
        virtual void v7();
        virtual void setState(s32 state);
    };
    Tracker *tracker = (Tracker *)object;
    s32 recordCount, index;
    /* Redraws the bonus popup: prints the tracker's name, sets the progress bar from its
       category, refreshes and commits the popup, and marks it complete once every record
       has been scored. */
    if (*(Popup **)((char *)object + 0x248) != 0) {
        (*(Popup **)((char *)object + 0x248))->printCount((s32)BONUS_TEXT_FMT, tracker->getName());
        (*(Popup **)((char *)object + 0x248))->setProgress(tracker->GetType());
        tracker->refresh();
        (*(Popup **)((char *)object + 0x248))->update();
        recordCount = tracker->getRecordCount();
        index = tracker->getIndex();
        if (index >= recordCount) {
            (*(Popup **)((char *)object + 0x248))->setState(1);
        }
    }
}

extern "C" f32 getDifficultySettingFloat(const char*);
extern "C" void* formatScoreWithCommas(void*,s32,u32);
extern "C" char lbl_8032F39C[];
extern "C" f32 lbl_8042FD08[];
#pragma push
#pragma processor 750
extern "C" void scoreBonusValueBase(Unk801577F0* trackerObj, f32* scoreVal) {
    // Scores one bonus value for this tracker's category: scale it by the
    // "score_scale" config value and by this category's multiplier, show it on
    // the bonus popup while one is up, add it to the record being filled and
    // tell the bonus listeners.  scoreBonusValueOnce and scoreBonusValue are the same
    // scoring pass; this one never refreshes the popup's count afterwards.
    char text[16];
    f32 scale = getDifficultySettingFloat(CFG_SCORE_SCALE);
    BonusTracker* tracker = (BonusTracker*)trackerObj;
    *scoreVal *= scale;
    *scoreVal *= BONUS_TYPE_SCALE[trackerObj->m4];
    if (*(BonusDisplay**)((u8*)trackerObj+0x248) && !((f32)__fabs(*scoreVal)<=BONUS_EPSILON[0])) {
        // the popup shows "<score>" (formatScoreWithCommas writes the digits with thousands
        // separators), the category as a progress bar, the raw score, the count
        // and the extra value, all through the "%s" format.
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->printScore((s32)BONUS_TEXT_FMT, formatScoreWithCommas(text,16,(u32)*scoreVal));
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->setProgress(tracker->GetType());
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->setScore((s32)*scoreVal);
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->printCount((s32)BONUS_TEXT_FMT,tracker->getCount());
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->printExtra((s32)BONUS_TEXT_FMT,tracker->getExtra());
        tracker->refresh();
        (*(BonusDisplay**)((u8*)trackerObj+0x248))->update();
        s32 recordCount=tracker->getRecordCount();
        if(tracker->getIndex()>=recordCount) (*(BonusDisplay**)((u8*)trackerObj+0x248))->setState(1);
    }
    f32 value=*scoreVal;
    s32 offset=tracker->getIndex()*0x38;
    ++*(s32*)(trackerObj->mData+offset);                                  // record.count
    if (!((f32)__fabs(value)<=BONUS_EPSILON[0])) {
        ++*(s32*)(trackerObj->mData+offset+4);                            // record.scoredCount
        if ((f32)__fabs(value-*(f32*)(trackerObj->mData+offset+16))<=BONUS_EPSILON[0])
            ++*(s32*)(trackerObj->mData+offset+8);                        // record.sameCount
    }
    *(f32*)(trackerObj->mData+offset+12)+=value;                          // record.total
    s32 index=tracker->getIndex();
    ((void(*)(s32,s32,s32))notifyBonusListeners)(tracker->GetType(),trackerObj->m4,index);  // (category, type, record) to each listener
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
extern "C" void logBonusTrackerRecords(Unk801577F0* arg0) {
    /* Dump the tracker's per-record table (rank, name, count, unscored, natural,
       score) followed by the totals to the log. */
    struct Record {
        s32 count;         /* 0x00 */
        s32 scoredCount;   /* 0x04 */
        s32 naturalCount;  /* 0x08 */
        f32 total;         /* 0x0C */
        f32 points;        /* 0x10 */
        s32 threshold;     /* 0x14 */
        char name[0x20];   /* 0x18 */
    };
    const char *base = lbl_8032E4E0;

    Abend_Log((const char *)&lbl_8055A064, (const char *)arg0->v23());
    Abend_Log(base + 0xEC8);
    Abend_Log(base + 0xEFC);

    f32 totalScore = F32_ZERO;
    s32 rank;
    s32 sumScored;
    s32 sumCount;
    Record *record;
    s32 offset;
    sumCount = 0;
    sumScored = 0;
    rank = 0;
    offset = 0;
    while (rank < arg0->mCount) {
        record = (Record *)((u8 *)arg0->mData + offset);
        Abend_Log(base + 0xF30, rank, record->name, record->count,
                    record->count - record->scoredCount, record->naturalCount, record->total);
        offset += 0x38;
        rank += 1;
        totalScore += record->total;
        sumCount += record->count;
        sumScored += record->scoredCount;
    }
    Abend_Log(base + 0xF60, sumCount, sumCount - sumScored, totalScore);
}
#pragma pop
extern "C" s32 lbl_8055A06C[1];
#pragma push
#pragma inline_depth(8)
#pragma auto_inline on
#pragma dont_inline off
#pragma always_inline on
/* Sum of every record's total (+0x0C), the value drawBonusTrackerLine prints. */
static inline f32 sumRecordTotals(Unk801577F0* arg0) {
 f32 total=F32_ZERO;
 for(s32 i=0;i<arg0->mCount;i++) total+=*(f32*)(arg0->mData+i*0x38+12);
 return total;
}
/* Sum of every record's scoredCount (+0x04), the count drawBonusTrackerLine prints. */
static inline s32 sumScoredCounts(Unk801577F0* arg0) {
 s32 i=0;
 s32 sum=0;
 for(;i<arg0->mCount;i++) sum+=*(s32*)(arg0->mData+i*0x38+4);
 return sum;
}
/* Draw this bonus tracker's line into the popup its display hands out: the extra value, the scored count, the comma-formatted value total and the progress category; refresh/update commit the line, and the popup is marked complete once the scored index reaches the record count. */ extern "C" void drawBonusTrackerLine(const Unk801577F0* arg0, void* arg1) {
    /* Tracker virtual interface; the game vtables start with two destructor slots,
     * so v0 here is the slot at 0x8. Only the slots this line uses are named. */
    struct Tracker {
        virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); virtual s32 v5(); virtual s32 v6(); virtual s32 v7(); virtual s32 v8(); virtual s32 v9(); virtual s32 v10(); virtual s32 v11(); virtual s32 v12(); virtual s32 v13(); virtual s32 v14(); virtual s32 v15(); virtual s32 v16();
        virtual s32 getRecordCount();  /* 0x4C records this tracker holds */
        virtual s32 v18(); virtual s32 v19(); virtual s32 v20();
        virtual s32 getIndex();        /* 0x5C record being scored */
        virtual s32 refresh();         /* 0x60 hook while the popup is being filled */
        virtual s32 v23(); virtual s32 v24();
        virtual s32 v25();             /* 0x6C value shown by the extra line */
        virtual s32 v26(); virtual s32 v27(); virtual s32 v28();
        virtual s32 GetType();         /* 0x7C bonus category */
    };
    /* Bonus popup the display hands out; the print* setters take a printf-style
     * format plus the value (lbl_8055A058 is "%s", lbl_8055A06C is "%d") and
     * update() commits what was printed. */
    struct Adaptor {
        virtual void v0();
        virtual void printExtra(s32 fmt, ...);  /* 0x0C */
        virtual void printCount(s32 fmt, ...);  /* 0x10 */
        virtual void printScore(s32 fmt, ...);  /* 0x14 */
        virtual void update();                  /* 0x18 */
        virtual void setScore(s32 score);       /* 0x1C */
        virtual void setProgress(s32 type);     /* 0x20 */
        virtual void v7();                      /* 0x24 */
        virtual void setState(s32 state);       /* 0x28 */
    };
    /* The display the tracker's drawToDisplay slot is handed; its 0x0C slot is the popup. */
    struct Display { virtual void v0(); virtual Adaptor* getPopup(); };
    Unk801577F0* tracker = (Unk801577F0*)arg0;
    s32 scoredSum = sumScoredCounts(tracker);
    Tracker* obj = (Tracker*)arg0;
    Adaptor* popup = ((Display*)arg1)->getPopup();
    if (popup) {
        popup->printExtra((s32)lbl_8055A058, obj->v25());
        popup->printCount((s32)lbl_8055A06C, scoredSum);
        popup->setProgress(obj->GetType());
        s32 score = (s32)sumRecordTotals(tracker);
        char text[16];
        popup->printScore((s32)lbl_8055A058, formatScoreWithCommas(text, 16, score));
        popup->setScore(score);
        obj->refresh();
        popup->update();
        s32 recordCount = obj->getRecordCount();
        if (obj->getIndex() >= recordCount) popup->setState(1);
    }
}
#pragma pop
/* No-op stub used by bonus-tracker vtables. */
/* Empty virtual at slot 0x30 of the bonus-tracker vtable; broadcastValueToTrackers forwards its value here, where it is ignored. */ extern "C" void bonusTrackerNoopSlot0x30(void) {
}

/* Trivial bonus-tracker vtable override: always reports 0. Nothing in the decomp
 * calls it directly; it is reached through a vtable slot, like the sibling
 * no-op stubs bonusTrackerNoopSlot0x30 and alwaysZeroTrackerStub. */
extern "C" s32 alwaysFalseTrackerStub(void) {
    return 0;
}

/* Default stub that always reports a zero value. */
/* Trivial bonus-tracker vtable override: always reports 0, like alwaysFalseTrackerStub. */ extern "C" s32 alwaysZeroTrackerStub(void) {
    return 0;
}

extern "C" void *destroyArrayTracker(void *groupRef, s32 freeSelf) {
    /* ArrayTracker destructor: install the class vtable, destroy every owned bonus
       tracker, destroy and free the counter-sound holder at +0x50 (its two sounds
       at +0 and +4), clear the tracker array/count/capacity, and free the group
       itself when freeSelf > 0. */
    struct Item { virtual void destroy(s32); };
    extern char sArrayTrackerVTable[];
    void *group = groupRef;
    Item *slot;
    s32 index;
    if (group != 0) {
        *(void **)group = sArrayTrackerVTable;
        index = 0;
        slot = (Item *)0;
        goto loop_test;
loop_body:
        {
            Item **trackers = *(Item ***)((char *)group + 4);
            Item *tracker = *(Item **)((char *)trackers + (u32)slot);
            if (tracker != 0) tracker->destroy(1);
        }
        slot = (Item *)((u8 *)slot + 4);
        index += 1;
loop_test:
        if (index < *(s32 *)((char *)group + 8)) goto loop_body;
        slot = *(Item **)((char *)group + 0x50);
        if (slot != 0) {
            Item *secondChild = *(Item **)((char *)slot + 4);
            if (secondChild != 0) { if (secondChild != 0) secondChild->destroy(1); }
            {
                Item *firstChild = *(Item **)slot;
                if (firstChild != 0) { if (firstChild != 0) firstChild->destroy(1); }
            }
            fn_80128668(slot);
        }
        if ((u32)group + 4 != 0) {
            if ((u32)group + 4 != 0) {
                *(u32 *)((char *)group + 4) = 0;
                *(u32 *)((char *)group + 8) = 0;
                *(u32 *)((char *)group + 0xC) = 0;
            }
        }
        if (freeSelf > 0) fn_80128668(group);
    }
    return group;
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* ArrayTracker's slot-0xC tracker method (vtable sArrayTrackerVTable+0xC), the group's
 * "reset": take the group back part in scoring (mActive at +0x54), set this
 * course's row of the score-multiplier table back to 1.0, and call slot 0xC on
 * every tracker in the array, which zeroes its records and progress counters
 * (e.g. the air tracker's resetTracker). */
extern "C" void resetArrayTracker(ArrayTracker* group) {
    struct Tracker {
        virtual void v0();
        virtual void reset();
    };
    s32 offset;
    s32 i;
    volatile u8* self = (volatile u8*)group;
    offset = 0;
    i = 0;
    *(u8*)(self + 0x54) = 1;                    /* ArrayTracker::mActive */
    BONUS_TYPE_SCALE[*(s32*)(self + 0x58)] = 1.0f; /* this course's multiplier (mCourse) */
    while (i < *(volatile s32*)(self + 8)) {    /* ArrayTracker::mCount, re-read each pass */
        void* tracker = *(void**)((u8*)*(void* volatile*)(self + 4) + offset); /* mTrackers[i] */
        ((Tracker*)tracker)->reset();           /* tracker vtable slot 0xC */
        offset += 4;
        i++;
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset
/* ArrayTracker group method (vtable slot 0x10): call resetBonusTrackerProgress (tracker vtable slot 0x10) on every tracker in the group's array. */ extern "C" void broadcastResetToTrackers(ArrayTracker *group) {
    /* Forward the call to each tracker in the group's array (vtable slot 2). */
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
    };
    int index;
    for (index = 0; index < *(int *)((char *)group + 0x8); index++) {
        Entry *tracker = *(Entry **)((char *)*(void **)((char *)group + 0x4) + index * 0x4);
        tracker->v2();
    }
}

extern "C" s32 isDeitySlotFinished(s32);
extern "C" s32 isArenaSlotAvailable(s32);
extern "C" s32 isSubTaskChallengeOver(void);
extern "C" s32 isChallengeRunning(void);
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Sum the eligible bonus trackers' contributions for a racer while the group is active and the challenge is in progress, then advance the group's counter-sound indicator to its next state. */ extern "C" f32 BonusGroup_scoreRacer(void* manager, void* racer) {
    /* Sum the items' score contributions for a racer while its truck slot is eligible and the
     * challenge is active, then advance the manager's indicator subobject (+0x50) one state. */
    #define TRUCK_SLOT_DONE   isDeitySlotFinished
    #define TRUCK_SLOT_OK     isArenaSlotAvailable
    #define CHALLENGE_OVER    isSubTaskChallengeOver
    #define CHALLENGE_RUNNING isChallengeRunning
    #define SPEED_EPSILON     s_floatEpsilon[0]
    f32 total = F32_ZERO;
    s32 itemOffset = 0;
    s32 index = 0;
    void* state;
    void* current;
    if (*(u8*)((u8*)manager + 0x54) != 0 && TRUCK_SLOT_DONE(*(s32*)((u8*)racer + 0x1EC)) == 0 && TRUCK_SLOT_OK(*(s32*)((u8*)racer + 0x1EC)) != 0 && CHALLENGE_OVER() == 0 && CHALLENGE_RUNNING() != 0) {
        for (index = 0, itemOffset = 0; index < *(s32*)((u8*)manager + 8); itemOffset += 4, index++) {
            if ((f32)__fabs((f64)*(f32*)((u8*)racer + 0x2690)) <= SPEED_EPSILON ||
                (*(Item8015E338**)(*(s32*)((u8*)manager + 4) + itemOffset))->v34() != 0) {
                Item8015E338* item = *(Item8015E338**)(*(s32*)((u8*)manager + 4) + itemOffset);
                total += item->v3(racer);
            }
        }
    }
    state = *(void**)((u8*)manager + 0x50);
    current = *(void**)state;
    if (current != 0) {
        if (*(s32*)((u8*)state + 8) == 0) {
            *(u8*)((u8*)current + 0x4A) = 0;
            *(u8*)((u8*)current + 0x4B) = 1;
            *(u8*)((u8*)current + 0x49) = 1;
        } else {
            void* previous = *(void**)((u8*)state + 4);
            if (previous != 0 && *(s32*)((u8*)state + 0xC) == 0) {
                *(u8*)((u8*)previous + 0x49) = 1;
                *(u8*)((u8*)previous + 0x4B) = 0;
                *(u8*)((u8*)previous + 0x4A) = 0;
            }
            void *currentAgain = *(void**)state;
            *(u8*)((u8*)currentAgain + 0x4A) = 1;
            *(u8*)((u8*)currentAgain + 0x4C) = 0;
        }
    }
    *(s32*)((u8*)state + 0xC) = *(s32*)((u8*)state + 8);
    *(s32*)((u8*)state + 8) = 1;
    return total;
    #undef TRUCK_SLOT_DONE
    #undef TRUCK_SLOT_OK
    #undef CHALLENGE_OVER
    #undef CHALLENGE_RUNNING
    #undef SPEED_EPSILON
}
#pragma pop
extern "C" void setBonusGroupActive(Unk801577F0V* container, s8 active) {
    /* Set the container's active flag (m54, +0x54), which gates the child event dispatchers. */
    container->m54 = active;
}

extern "C" void BonusGroup_updateSlotValue(ArrayTracker *group, s32 slot, f32 value) {
    /* While the group takes part in scoring (mActive), forward tracker slot 0x20
       (updateBonusSlotValue: record value in slot[slot]'s hold window) to every
       tracker in the array. */
    // Note: six leading virtual entries place the call at the target's 0x20 slot.
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void updateBonusSlotValue(s32 slot, f32 value);  /* 0x20 */
    };
    if (group->mActive != 0) {
        s32 byteOffset;
        s32 index;
        index = 0;
        byteOffset = 0;
        while (index < group->mCount) {
            void* entry = *(void**)((u8*)group->mTrackers + byteOffset);
            ((Entry*)entry)->updateBonusSlotValue(slot, value);
            byteOffset += 4;
            index++;
        }
    }
}

#pragma use_lmw_stmw off
/* ArrayTracker's tracker-interface slot 0x24: while the group takes part in scoring, hand this three-integer bonus event to every tracker it owns through the same slot. */ extern "C" void broadcastEventToChildren(Unk801577F0V* container, s32 eventValue, s32 eventParam, s32 eventExtra) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void Call(s32, s32, s32);
    };
    if (container->m54 != 0) {
        s32 entryOffset;
        s32 index;
        index = 0;
        entryOffset = 0;
        while (index < *(s32*)((u8*)container + 8)) {
            void* tracker = *(void**)((u8*)*(void**)((u8*)container + 4) + entryOffset);
            ((Dummy*)tracker)->Call(eventValue, eventParam, eventExtra);
            entryOffset += 4;
            index++;
        }
    }
}
#pragma use_lmw_stmw reset
/* Hands the value to every bonus tracker this group owns: virtual slot 0x3C of the
 * "arraytracker" group forwards it to slot 0x3C of each tracker in its array (the
 * air tracker flushes the progress it built up there; most trackers ignore it). */
/* Forwards a value to every bonus tracker this group owns: calls virtual slot 0x3C on each tracker in the array. */ extern "C" void broadcastEventToTrackers(ArrayTracker* group, s32 eventValue) {
    s32 trackerOffset = 0;
    s32 trackerIndex = 0;
    while (trackerIndex < group->mCount) {
        BonusTracker* tracker = *(BonusTracker**)((u8*)group->mTrackers + trackerOffset);
        tracker->v13(eventValue);
        trackerOffset += 4;
        trackerIndex += 1;
    }
}
#pragma push
#pragma use_lmw_stmw off
/* Bonus group event: hand the value to every tracker in the group (virtual slot
 * 0x28), then advance the mCounterSound pair: the first event starts the
 * looping counter sound, a later event plays the one-shot fcount sound and
 * stops the loop. */
extern "C" void broadcastEventWithCounterSound(void *arg0, int arg1) {
    struct A {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void call(int);
    };
    int offset = 0;
    int i = 0;
    while (i < *(int *)((char *)arg0 + 8)) {
        A *item = *(A **)((char *)*(void **)((char *)arg0 + 4) + offset);
        item->call(arg1);
        offset += 4;
        i += 1;
    }
    void *state = *(void **)((char *)arg0 + 0x50);
    void *obj = *(void **)state;
    if (obj != 0) {
        if (*(int *)((char *)state + 8) == 0) {
            *(char *)((char *)obj + 0x4a) = 0;
            *(char *)((char *)obj + 0x4b) = 1;
            *(char *)((char *)obj + 0x49) = 1;
        } else {
            obj = *(void **)((char *)state + 4);
            if (obj != 0 && *(int *)((char *)state + 0xc) == 0) {
                *(char *)((char *)obj + 0x49) = 1;
                *(char *)((char *)obj + 0x4b) = 0;
                *(char *)((char *)obj + 0x4a) = 0;
            }
            void *cur = *(void **)state;
            *(char *)((char *)cur + 0x4a) = 1;
            *(char *)((char *)cur + 0x4c) = 0;
        }
    }
    *(int *)((char *)state + 0xc) = *(int *)((char *)state + 8);
    *(int *)((char *)state + 8) = 1;
}
#pragma pop
/* Broadcast a 3-argument (s32, s32, f32) call to each active child entry when this container is enabled. */
/* Broadcast a 3-argument (s32, s32, f32) call to each active child entry when this container is enabled. */ extern "C" void broadcastToChildren(Unk801577F0V* container, s32 arg1, s32 arg2, f32 arg3) {
    // Note: use_lmw_stmw off selects the target's save helpers; this interface selects slot 0x2c.
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void Call(s32, s32, f32);
    };
    if (container->m54 != 0) {
        s32 entryOffset;
        s32 index;
        index = 0;
        entryOffset = 0;
        while (index < *(s32*)((u8*)container + 8)) {
            void* entry = *(void**)((u8*)*(void**)((u8*)container + 4) + entryOffset);
            ((Entry*)entry)->Call(arg1, arg2, arg3);
            entryOffset += 4;
            index++;
        }
    }
}
#pragma use_lmw_stmw reset
/* Hands the value to every bonus tracker this group owns: virtual slot 0x30 of the
 * "arraytracker" group forwards it to slot 0x30 of each tracker in its array (the
 * trackers seen here implement that slot as the empty bonusTrackerNoopSlot0x30). */
extern "C" void broadcastValueToTrackers(ArrayTracker* group, s32 value) {
    s32 trackerOffset = 0;
    s32 trackerIndex = 0;
    while (trackerIndex < group->mCount) {
        BonusTracker* tracker = *(BonusTracker**)((u8*)group->mTrackers + trackerOffset);
        tracker->v10(value);
        trackerOffset += 4;
        trackerIndex += 1;
    }
}

#pragma scheduling invalid_target
/* Return 1 if any entry in the container reports true through vtable slot 0x44 (its "is active" predicate), otherwise 0. */ extern "C" s32 containerHasActiveEntry(void *container) {
    /* Return 1 if any entry in the container reports true via vtable slot 0x44. */
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual s32 v15();
    };
    s32 entryOffset = 0;
    s32 entryIndex = 0;
    while (entryIndex < *(s32 *)((char *)container + 8)) {
        Entry *entry = *(Entry **)((char *)*(void **)((char *)container + 4) + entryOffset);
        if (entry->v15() != 0) {
            return 1;
        }
        entryOffset += 4;
        entryIndex += 1;
    }
    return 0;
}
#pragma scheduling on

#pragma scheduling on
/* Return 1 if any object in the container's array handles `event` via its v14 virtual (vtable +0x40), else 0. */ extern "C" s32 anyChildHandles(void *container, s32 event) {
    /* Return 1 if any object in the container's array handles arg1 via slot v14 (vtable +0x40). */
    // Note: v14 selects the target's virtual slot at vtable offset 0x40.
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual s32 v14(s32);
    };
    s32 byteOffset = 0;
    s32 index = 0;

    while (index < *(s32 *)((char *)container + 8)) {
        Entry *obj = *(Entry **)((char *)*(void **)((char *)container + 4) + byteOffset);
        if (obj->v14(event) != 0) {
            return 1;
        }
        byteOffset += 4;
        index += 1;
    }
    return 0;
}

#pragma scheduling invalid_target
/* ArrayTracker's virtual drawToDisplay (slot 0x48): hands the bonus display to every tracker the group owns so each writes its own line into the popup. */ extern "C" void broadcastDrawToDisplay(ArrayTracker* group, void* display) {
    s32 offset = 0;
    s32 index = 0;
    while (index < group->mCount) {
        BonusTracker* tracker = *(BonusTracker**)((u8*)group->mTrackers + offset);
        tracker->drawToDisplay(display);
        offset += 4;
        index += 1;
    }
}
/* Hands one event value to every entry of a container's array (+4 array pointer, +8 count) through virtual slot v6. */ extern "C" void broadcastEventToEntries(void *entryList, s32 eventValue) {
    s32 entryOffset = 0;
    s32 entryIndex = 0;
    /* Dispatch virtual slot v6 to each entry in the container's array (+4 array ptr, +8 count). */
    while (entryIndex < *(s32 *)((char *)entryList + 8)) {
        ContainerEntryV *entry = *(ContainerEntryV **)((char *)*(void **)((char *)entryList + 4) + entryOffset);
        entry->v6(eventValue);
        entryOffset += 4;
        entryIndex += 1;
    }
}

#pragma scheduling invalid_target
extern "C" s32 anyChildReportsTrue(ArrayTracker* group) {
    /* Return 1 if any tracker this bonus group owns answers non-zero through its
       slot 0x38 virtual (v12), else 0. */
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual s32 v12();
    };
    s32 offset = 0;
    s32 index = 0;
    while (index < group->mCount) {
        Entry *tracker = *(Entry **)((u8 *)group->mTrackers + offset);
        if (tracker->v12() != 0) {
            return 1;
        }
        offset += 4;
        index += 1;
    }
    return 0;
}
#pragma scheduling on

#pragma scheduling on
/* Call each tracker's log-records hook (vtable slot 0x18) on every tracker in the group's array. */ extern "C" void broadcastLogRecordsToTrackers(void *group) {
    /* Calls dispatch() (vtable slot 4) on each entry in the container's
     * array (entries at arg0+0x4, count at arg0+0x8). */
    struct Entry {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void dispatch();
    };
    int i;
    for (i = 0; i < *(int *)((char *)group + 0x8); i++) {
        Entry *entry = *(Entry **)((char *)*(void **)((char *)group + 0x4) + i * 0x4);
        entry->dispatch();
    }
}

#pragma scheduling on
/* Return this class's constant type identifier (3). */ extern "C" s32 getTypeId3(void) {
    /* Return this class's constant type identifier (3). */
    return 3;
}

/* Drift bonus tracker destructor: reset the vtable, destroy the owned child at +0x278, clear the embedded list (+8/+C/+10), and free the tracker when deleteFlag > 0. */ extern "C" void *DriftTracker_destroy(void *tracker, s32 deleteFlag) {
    /* Destructor: reset vtable, destroy owned child at +0x278, clear embedded list (+8/+C/+10), and optionally free. */
    struct Child { virtual void destroy(s32); };
    if (tracker) {
        Child *child = *(Child **)((u8 *)tracker + 0x278);
        *(void **)tracker = lbl_8032F0E8;
        if (child) {
            if (child) child->destroy(1);
        }
        if (tracker) {
            if (tracker) {
                if ((u32)tracker + 8 != 0) {
                    if ((u32)tracker + 8 != 0) {
                        if ((u32)tracker + 8 != 0) {
                            *(u32 *)((u8 *)tracker + 8) = 0;
                            *(u32 *)((u8 *)tracker + 0xC) = 0;
                            *(u32 *)((u8 *)tracker + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(tracker);
    }
    return tracker;
}

/* Reset a bonus tracker's progress: run its own reset hook (v31), clear the
 * main progress counter, hand the progress counted for the instance at 0x268 to
 * pushAwardsStat once it has passed the level at 0x24C, restart the time and
 * second counter, then ask the tracker's sound (0x278) to stop.  tickBonusTrackerIdle
 * takes the same step without the sound. */
extern "C" void resetBonusTrackerProgress(Unk801577F0* self) {
    f32 frameTime;
    f32 zero;
    self->v31();
    *(f32*)((u8*)self + 0x25c) = BONUS_NONE;
    if (*(f32*)((u8*)self + 0x260) > *(f32*)((u8*)self + 0x24c)) {
        s32 instance = *(s32*)((u8*)self + 0x268);
        if (instance != 0) {
            pushAwardsStat(instance, self->m4);
        }
        *(f32*)((u8*)self + 0x260) = BONUS_NONE;
    }
    void* sound = *(void**)((u8*)self + 0x278);
    zero = BONUS_NONE;
    frameTime = FRAME_TIME;
    *(f32*)((u8*)self + 0x264) = zero;
    *(f32*)((u8*)self + 0x258) = frameTime;
    if (sound != 0) {
        *(u8*)((u8*)sound + 0x4A) = 1;
        *(u8*)((u8*)sound + 0x4C) = 0;
    }
}

#pragma scheduling invalid_target
extern "C" void stopBonusTracker(Unk801577F0* tracker) {
    f32 zeroValue = 0.0f;
    s32 recordIndex = 0;
    s32 recordOffset = 0;
    s32 zeroWord = 0;
    /* Stop the bonus tracker: clear every 0x38-byte score record's counters and value, zero the
       progress/timer counters at 0x258..0x264, run the subclass refresh hook (v31), clear the
       0x270 flag word, set the 0x274 stop flag, and ask the linked sound (0x278) to stop
       (its 0x4A = 1, 0x4C = 0) when one is attached. */
    for (; recordIndex < tracker->mCount; ++recordIndex) {
        u8* base = (u8*)tracker->mData;
        *(s32*)(base + recordOffset) = zeroWord;
        s32* record = (s32*)tracker->mData;
        *(s32*)((u8*)record + recordOffset + 4) = zeroWord;
        record = (s32*)tracker->mData;
        *(s32*)((u8*)record + recordOffset + 8) = zeroWord;
        record = (s32*)tracker->mData;
        *(f32*)((u8*)record + recordOffset + 0xC) = zeroValue;
        recordOffset += 0x38;
    }
    zeroValue = 0.0f;
    *(f32*)((u8*)tracker + 0x25C) = zeroValue;
    *(f32*)((u8*)tracker + 0x260) = zeroValue;
    *(f32*)((u8*)tracker + 0x258) = zeroValue;
    *(f32*)((u8*)tracker + 0x264) = zeroValue;
    tracker->v31();
    void* linkedSound = *(void**)((u8*)tracker + 0x278);
    s32 one = 1;
    f32 clearFlags = 0.0f;
    bool hasSound = linkedSound != 0;
    *(volatile u8*)((u8*)tracker + 0x274) = one;
    *(volatile f32*)((u8*)tracker + 0x270) = clearFlags;
    if (hasSound) {
        *(u8*)((u8*)linkedSound + 0x4A) = 1;
        *(u8*)((u8*)linkedSound + 0x4C) = 0;
    }
}
// The lifetime counters addPendingCounterValue(id, amount) adds to, by the key each one
// is looked up by in the table at sSrcCoefTable.  The bonus trackers bank their
// record's count here when their bonus ends: air, tree_run, drift, rings and
// crash are the categories endAirBonus, endTreeRunBonus, endDriftBonus, endRingsBonus
// and endCrashBonusTracker belong to.
#define ACH_COUNTER_SCORE    0  // "score"
#define ACH_COUNTER_WIN      1  // "win"
#define ACH_COUNTER_AAA      2  // "AAA"
#define ACH_COUNTER_AIR      3  // "air"
#define ACH_COUNTER_TREE_RUN 4  // "tree_run"
#define ACH_COUNTER_DRIFT    5  // "drift"
#define ACH_COUNTER_RINGS    6  // "rings"
#define ACH_COUNTER_CRASH    7  // "crash"

// End of this drift bonus tracker's bonus, called with the tracker and the
// player whose bonus ended.  It hands the value built up so far to emitBonusTrackerValue,
// which scores it into the record being filled and resets the progress
// counters; banks the last record's count of scored values in the "drift"
// lifetime counter -- only for a single player run (getRecordPlayerCount() == 1) in the
// ordinary truck (player + 0x1F0 == 0x50) that is not a replay playback
// (isReplayPlayback()); and asks the tracker's drift sound to stop, the way
// updateDriftSound does once the truck stops sliding.
/* End the drift bonus tracker's current bonus: hand the built-up value to emitBonusTrackerValue, bank the last record's scored count into the "drift" lifetime counter for single-player (getRecordPlayerCount()==1) truck runs that are not replay playback (isReplayPlayback()), and stop the tracker's drift sound. */ extern "C" void endDriftBonus(void *tracker, void *player) {
    void *playerArg = player;
    s32 scoredCount;
    noopTrackerPreHook(&playerArg);
    if (*(f32 *)((u8 *)tracker + 0x25C) > 0.0f) {
        emitBonusTrackerValue(tracker, playerArg);
    }
    scoredCount = ((BonusRecord *)*(u32 *)((u8 *)tracker + 8))[(s32)(*(s32 *)((u8 *)tracker + 0xC) - 1)].scoredCount;
    if (scoredCount > 0 && getRecordPlayerCount() == 1 && *(s32 *)((u8 *)player + 0x1F0) == 0x50 && isReplayPlayback() == 0) {
        addPendingCounterValue(ACH_COUNTER_DRIFT, scoredCount);
    }
    u8 *sound = *(u8 **)((u8 *)tracker + 0x278);
    if (sound != 0) {
        *(u8 *)(sound + 0x4A) = 1;
        *(u8 *)(sound + 0x4C) = 0;
    }
}

extern "C" f32 fabs(f32);
extern "C" f32 PSVECDotProduct(const void *, const void *);
extern "C" f32 F32_HALF;
extern "C" f32 lbl_80561788;
extern "C" f32 lbl_8056178C;
extern "C" f32 lbl_80561790;

// The drift tracker, one of the bonus trackers above.  Besides the record
// table and the counters they all share it keeps, on the tracker:
//
//   +0x270 f32    seconds the truck has spent in its current ground state
//                 (updateDriftTracker adds one frame to it, or clears it)
//   +0x274 u8     set while the truck is sliding sideways (updateDriftTracker)
//   +0x278 void*  the drift sound; 1 at its +0x4A is the stop request the
//                 trackers write, +0x4C is cleared with it
//
// and reads, on the truck:
//
//   +0x003C Vec   the sideways axis of the truck's body
//   +0x0118 Vec   its velocity
//   +0x25D4 f32   the speed, |velocity|
//   +0x2690 f32   its spin, which has to be still for a drift to count
//
// The globals the drift test compares those against.
#define DRIFT_EPSILON    s_floatEpsilon[0]  // .sdata: 2^-23, the "is zero" tolerance
#define DRIFT_MIN_SPEED  lbl_80561788     // .sdata2: 5.0f, the least speed a drift counts at
#define DRIFT_MAX_TIME   F32_HALF     // .sdata2: 0.5f, the most the ground timer may read
#define DRIFT_KEEP_SLIP  lbl_8056178C     // .sdata2: 0.15f, sideways share of the speed that
                                          // keeps a drift going ...
#define DRIFT_START_SLIP lbl_80561790     // .sdata2: 0.35f, ... and the share that starts one

#pragma push
#pragma processor 750
/* One frame of the drift tracker's sound switch: while the truck still slides sideways at speed the drift sound keeps playing; otherwise the tracker asks that sound to stop. */ extern "C" void updateDriftSound(void *tracker, void *truck) {
    // One frame of the drift tracker's sound switch: while the truck is still
    // sliding sideways at speed its drift sound keeps playing, and as soon as
    // it is not, the tracker asks that sound to stop.  A drift counts when the
    // truck is neither spinning nor crawling, has been in its current ground
    // state under half a second, and enough of its velocity runs along the
    // sideways axis -- more to start a drift (0.35 of the speed) than to keep
    // one going (0.15), which is what the previous frame's flag selects.
    if (*(void **)((u8 *)tracker + 0x278) != 0) {
        u32 drifting;
        f32 spin = (f32)__fabs((f64)*(f32 *)((u8 *)truck + 0x2690));
        u8 wasDrifting = *(u8 *)((u8 *)tracker + 0x274);
        f32 speed = *(f32 *)((u8 *)truck + 0x25D4);
        if (spin <= DRIFT_EPSILON && speed > DRIFT_MIN_SPEED && *(f32 *)((u8 *)tracker + 0x270) < DRIFT_MAX_TIME) {
            f64 dtmp = __fabs((f64)PSVECDotProduct((const void *)((u8 *)truck + 0x118), (const void *)((u8 *)truck + 0x3C)));
            f32 sideways = (f32)dtmp;
            f32 slip = wasDrifting != 0 ? DRIFT_KEEP_SLIP : DRIFT_START_SLIP;
            drifting = sideways > speed * slip;
        } else {
            drifting = 0;
        }
        if (drifting != 0)
            return;
        u8 *sound = *(u8 **)((u8 *)tracker + 0x278);
        sound[0x4A] = 1;
        sound[0x4C] = 0;
    }
}
#pragma scheduling on
/* Return the integer part of the tracker's main progress counter (+0x25C),
 * the multiplier of the event being scored. */
/* Return the integer part of the tracker's main progress counter (+0x25C), the multiplier of the event being scored. */ extern "C" int getTrackerScoreMultiplier(const void *tracker) {
    float progress = *(const float *)((const char *)tracker + 0x25C);
    return (int)progress;
}
#pragma scheduling off
class Fn8015E338Item {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual f32 v3(void*);
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
 virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
 virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
 virtual void v32(); virtual void v33(); virtual void v34(); virtual s32 v35();
};

/* Destroy the owned +0x278 child, clear the embedded list and optionally free. */
#pragma push
#pragma scheduling on
extern "C" void *RingTracker_destroy(void *self, s32 deleteFlag) {
    /* Ring tracker deleting destructor: restores the final vtable lbl_8032EB58,
     * destroys the owned ring sound at +0x278 via virtual destroy(1), clears the
     * embedded list fields (+8/+0xC/+0x10), and frees the object when requested. */
    struct RingSound { virtual void destroy(s32); };
    if (self) {
        RingSound *ringSound = *(RingSound **)((u8 *)self + 0x278);
        *(void **)self = lbl_8032EB58;
        if (ringSound) {
            if (ringSound) ringSound->destroy(1);
        }
        if (self) {
            if (self) {
                if ((u32)self + 8 != 0) {
                    if ((u32)self + 8 != 0) {
                        if ((u32)self + 8 != 0) {
                            *(u32 *)((u8 *)self + 8) = 0;
                            *(u32 *)((u8 *)self + 0xC) = 0;
                            *(u32 *)((u8 *)self + 0x10) = 0;
                        }
                    }
                }
            }
        }
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}
#pragma pop
