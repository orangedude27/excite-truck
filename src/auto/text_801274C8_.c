// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
/* Header of the profiler's index list: data points just past this struct,
   capacity is the room in words, count is how many words are in use. */
struct State { s32 *data; s32 capacity; s32 count; };
extern struct State gProfilerIndexList;

struct Channel {
    u8 pad0[0x10];
    u32 words[10];
    u8 pad38[9];
    u8 flag;
    u8 pad42[6];
};

struct Player {
    struct Channel channels[8];
};

struct SoundSub {
    u8 flag;
    u8 pad1[0x23];
    u32 *ptr;
    u8 pad2[4];
};

struct SoundGroup {
    struct SoundSub subs[7];
    struct SoundSub master;
};

struct SoundSystem {
    struct Player players[2];
    void (*callbacks[4])(s32);
    struct SoundGroup groups[2];
};
extern u8 gProfilerChannels[];
extern void Profiler_Update(void);
extern void *memset(void*, int, unsigned long);
extern u32 lbl_8055DF1C;
extern s32 gProfilerTraceCount;
extern const char gProfilerTaskName[];
extern const char lbl_80329E30[];
extern u8 gProfilerChannels[];
extern u8 lbl_8041DC10[];
extern s32 lbl_8041DF30[];
extern void addBgCallback(void (*)(void), const char*);
extern void removeBgCallback(void (*)(void));
extern void Abend_Log(const char*, ...);
extern s32 KERNEL_GetTimeMs(void);
extern u64 lbl_8055DF28;
extern s32 lbl_8055DF28_unused;
extern s32 lbl_8055DF2C;
extern s32 soundFrameCounter;
extern s32 Profiler_MarkActiveChannels(void);
extern void fn_8012766C(void);
extern u32 gProfilerFrameCount;
extern u64 lbl_8055DF38;
extern s32 lbl_8055DF3C;
extern s32 lbl_8055DF40;
extern u64 gProfilerTotalUs;
extern u64 gProfilerLastSampleUs;
extern u64 KERNEL_GetTimeUs(void);

#pragma push
#pragma scheduling 603
#pragma dont_inline on
/* Set the active flag on each channel named by the profiler's index list, from newest entry down. */ s32 Profiler_MarkActiveChannels(void) {
    s32 *listEnd = gProfilerIndexList.data + gProfilerIndexList.count;
    s32 i;
    s32 *entry;
    for (i = 0; (entry = (gProfilerIndexList.count - i - 1 >= 0) ? (listEnd - i - 1) : NULL) != NULL; i++) {
        gProfilerChannels[*entry * 0x48 + 0x42] = 1;
    }
    return (s32)entry;
}
#pragma pop
#pragma push
#pragma scheduling 603
/* Initializes the profiler: clears the channel table and index buffer, takes the first time
 * sample and registers Profiler_Update as the periodic "ProfUpdate" background task. */
/* Initializes the profiler: clears the channel table and index buffer, takes the first time sample, registers Profiler_Update as the periodic "ProfUpdate" background task and zeroes the counters. */ s32 profilerInit(void) {
    memset(gProfilerChannels, 0, 0x480);
    memset(lbl_8041DC10, 0, 0x10);
    Profiler_Update();
    addBgCallback(Profiler_Update, gProfilerTaskName);
    lbl_8055DF1C = 0;
    *(u32 *)&gProfilerTotalUs = 0;
    soundFrameCounter = 0;
    gProfilerFrameCount = 0;
    return 1;
}
#pragma pop

#pragma scheduling invalid_target
/* Stop the profiler's elapsed-time callback and print the accumulated profiler counters report,
 * or return immediately if none were recorded. */
/* Stop the profiler's elapsed-time callback and print the accumulated profiler counters report, or return immediately if none were recorded. */ void Profiler_PrintCountersReport(void) {
    const char *messages = lbl_80329E30;
    s32 *counter;
    s32 index;

    removeBgCallback(Profiler_Update);
    if (gProfilerTraceCount == 0)
        return;
    Abend_Log(messages + 0xD0);
    Abend_Log(messages + 0x108, gProfilerTraceCount);
    counter = lbl_8041DF30;
    index = 0;
    while (index < gProfilerTraceCount) {
        s32 startTime = counter[2];
        Abend_Log(messages + 0x11C, startTime, counter[5] - startTime, counter[0], counter[1]);
        counter += 3;
        index++;
    }
    Abend_Log(messages + 0xD0);
}

#pragma push
#pragma pool_data on
void fn_8012766C(void) {
    u8 *base = gProfilerChannels;
    u8 *r3 = base + 0;
    u8 *r5;
    s32 i;
    s32 idx;
    void (**cb)(s32);
    struct CB { void (**p)(s32); int n; } c;

    for (i = 0; i < 2; i++) {
        r3[0x41] = 0;
        *(u32*)(r3 + 0x34) = 0; *(u32*)(r3 + 0x30) = 0;
        *(u32*)(r3 + 0x2C) = 0; *(u32*)(r3 + 0x28) = 0;
        *(u32*)(r3 + 0x24) = 0; *(u32*)(r3 + 0x20) = 0;
        *(u32*)(r3 + 0x1C) = 0; *(u32*)(r3 + 0x18) = 0;
        *(u32*)(r3 + 0x14) = 0; *(u32*)(r3 + 0x10) = 0;
        r3[0x89] = 0;
        *(u32*)(r3 + 0x7C) = 0; *(u32*)(r3 + 0x78) = 0;
        *(u32*)(r3 + 0x74) = 0; *(u32*)(r3 + 0x70) = 0;
        *(u32*)(r3 + 0x6C) = 0; *(u32*)(r3 + 0x68) = 0;
        *(u32*)(r3 + 0x64) = 0; *(u32*)(r3 + 0x60) = 0;
        *(u32*)(r3 + 0x5C) = 0; *(u32*)(r3 + 0x58) = 0;
        r3[0xD1] = 0;
        *(u32*)(r3 + 0xC4) = 0; *(u32*)(r3 + 0xC0) = 0;
        *(u32*)(r3 + 0xBC) = 0; *(u32*)(r3 + 0xB8) = 0;
        *(u32*)(r3 + 0xB4) = 0; *(u32*)(r3 + 0xB0) = 0;
        *(u32*)(r3 + 0xAC) = 0; *(u32*)(r3 + 0xA8) = 0;
        *(u32*)(r3 + 0xA4) = 0; *(u32*)(r3 + 0xA0) = 0;
        r3[0x119] = 0;
        *(u32*)(r3 + 0x10C) = 0; *(u32*)(r3 + 0x108) = 0;
        *(u32*)(r3 + 0x104) = 0; *(u32*)(r3 + 0x100) = 0;
        *(u32*)(r3 + 0xFC) = 0; *(u32*)(r3 + 0xF8) = 0;
        *(u32*)(r3 + 0xF4) = 0; *(u32*)(r3 + 0xF0) = 0;
        *(u32*)(r3 + 0xEC) = 0; *(u32*)(r3 + 0xE8) = 0;
        r3[0x161] = 0;
        *(u32*)(r3 + 0x154) = 0; *(u32*)(r3 + 0x150) = 0;
        *(u32*)(r3 + 0x14C) = 0; *(u32*)(r3 + 0x148) = 0;
        *(u32*)(r3 + 0x144) = 0; *(u32*)(r3 + 0x140) = 0;
        *(u32*)(r3 + 0x13C) = 0; *(u32*)(r3 + 0x138) = 0;
        *(u32*)(r3 + 0x134) = 0; *(u32*)(r3 + 0x130) = 0;
        r3[0x1A9] = 0;
        *(u32*)(r3 + 0x19C) = 0; *(u32*)(r3 + 0x198) = 0;
        *(u32*)(r3 + 0x194) = 0; *(u32*)(r3 + 0x190) = 0;
        *(u32*)(r3 + 0x18C) = 0; *(u32*)(r3 + 0x188) = 0;
        *(u32*)(r3 + 0x184) = 0; *(u32*)(r3 + 0x180) = 0;
        *(u32*)(r3 + 0x17C) = 0; *(u32*)(r3 + 0x178) = 0;
        r3[0x1F1] = 0;
        *(u32*)(r3 + 0x1E4) = 0; *(u32*)(r3 + 0x1E0) = 0;
        *(u32*)(r3 + 0x1DC) = 0; *(u32*)(r3 + 0x1D8) = 0;
        *(u32*)(r3 + 0x1D4) = 0; *(u32*)(r3 + 0x1D0) = 0;
        *(u32*)(r3 + 0x1CC) = 0; *(u32*)(r3 + 0x1C8) = 0;
        *(u32*)(r3 + 0x1C4) = 0; *(u32*)(r3 + 0x1C0) = 0;
        r3[0x239] = 0;
        *(u32*)(r3 + 0x22C) = 0; *(u32*)(r3 + 0x228) = 0;
        *(u32*)(r3 + 0x224) = 0; *(u32*)(r3 + 0x220) = 0;
        *(u32*)(r3 + 0x21C) = 0; *(u32*)(r3 + 0x218) = 0;
        *(u32*)(r3 + 0x214) = 0; *(u32*)(r3 + 0x210) = 0;
        *(u32*)(r3 + 0x20C) = 0; *(u32*)(r3 + 0x208) = 0;
        r3 += 0x240;
    }

    gProfilerTotalUs = 0;
    r5 = base + 0x490;
    soundFrameCounter = 0;
    gProfilerFrameCount = 0;
    lbl_8055DF28 = 0;
    lbl_8055DF38 = 0;

    idx = 0;
    for (i = 0; i < 2; i++, idx += 7) {
        if (r5[0x00] != 0) **(u32**)(r5 + 0x24) = 0;
        if (r5[0x2C] != 0) **(u32**)(r5 + 0x50) = 0;
        if (r5[0x58] != 0) **(u32**)(r5 + 0x7C) = 0;
        if (r5[0x84] != 0) **(u32**)(r5 + 0xA8) = 0;
        if (r5[0xB0] != 0) **(u32**)(r5 + 0xD4) = 0;
        if (r5[0xDC] != 0) **(u32**)(r5 + 0x100) = 0;
        if (r5[0x108] != 0) **(u32**)(r5 + 0x12C) = 0;
        if (r5[0x134] != 0) **(u32**)(r5 + 0x158) = 0;
        r5 += 0x160;
    }

    lbl_8055DF40 = KERNEL_GetTimeMs();

    c.p = (void (**)(s32))(base + 0x480);
    c.n = 0;
    for (; c.n < 4; c.n++, c.p++) {
        if (*c.p != NULL) (*c.p)(0);
    }
}
#pragma pop

#pragma scheduling on
/* Reset the sound system: clear all channel/group state, then mark the active channels and groups. */ void resetSoundSystem(void* alarm) {
#define clearSoundSystem fn_8012766C
#define markActiveSoundChannels Profiler_MarkActiveChannels
    /* Reset the sound system: clear all channel/group state, then mark the active channels and groups. */
    clearSoundSystem();
    markActiveSoundChannels();
#undef markActiveSoundChannels
#undef clearSoundSystem
}

// Profiler's periodic elapsed-time refresh callback: samples the millisecond clock, discarding the result.
void refreshProfilerTime(void) {
    KERNEL_GetTimeMs();
}

/* No-op callback in the profiler/sound hook group: intentionally does nothing. */
/* No-op callback: returns immediately. */ void noopCallback(void) {

}

/* No-op status callback of the sound system: reports 0 (nothing pending). */
s32 soundSystemNoopStatusCallback(void) {
    return 0;
}

/* No-op entry hook run at the top of the debug-heap allocator (MemAllocRing) and
 * deallocator (MemFreeRing): a lock/profiling hook that does nothing in this
 * build. */
/* No-op hook called at the top of the debug-heap allocator (MemAllocRing) and deallocator (MemFreeRing): the lock/profiling hook does nothing in this build. */ void heapNoopHook(void) {

}

/* Accumulates elapsed time into the running total and updates the last-sampled timestamp. */
/* Adds the elapsed time since the last sample to the profiler's running total and records the new sample time. */ void Profiler_Update(void) {
    u64 currentTime = KERNEL_GetTimeUs();
    gProfilerTotalUs += currentTime - gProfilerLastSampleUs;
    gProfilerLastSampleUs = currentTime;
}

/* Increment the persistent call counter; on wraparound to zero, invoke refreshProfilerTime (the elapsed-time refresh callback). */
/* Increment the profiler frame counter; on wraparound to zero, refresh the elapsed-time sample. */ void tickFrameCounter(void) {
    if (++gProfilerFrameCount != 0) {
        return;
    }
    refreshProfilerTime();
}

/* Increment the global sound-system counter soundFrameCounter. */
/* Increment the sound-system frame counter once per frame. */ void tickSoundFrameCounter(void) {
    soundFrameCounter += 1;
}
extern u32 lbl_8055DF1C;
extern s32 gProfilerTraceCount;
extern void addBgCallback(void (*)(void), const char*);
extern void removeBgCallback(void (*)(void));
extern void Abend_Log(const char*, ...);
extern const char gProfilerTaskName[];
extern const char lbl_80329E30[];
extern u8 gProfilerChannels[];
extern u8 lbl_8041DC10[];
extern s32 lbl_8041DF30[];

