// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma small_data off
__declspec(section ".data") extern int lbl_80335DCC;
#pragma pop
extern char gReplayModeFlag;
extern int memset(void *, int, unsigned int);
extern int lbl_8055E6D4;
extern void freeNewArrayBlock(int);
extern void fn_80128668(void *);
#pragma cplusplus on
extern "C" {
/* The VirtualMemory object (game/vmem.c, vtable VirtualMemory_vtable) at the top of the
 * replay frame pool: its first virtual slot (0x8) is the destroying destructor, which
 * destroyFramePool calls with delete flag 1 to free the pool's backing buffer. */
struct FramePoolVmem {
    virtual void f2(int deleteFlag) = 0;
};
typedef struct FramePoolVmem F801B4610;
struct F801B4720 {
    virtual void f0(void) = 0;
    virtual void f1(void) = 0;
    virtual void f2(void) = 0;
    virtual void f3(void) = 0;
    virtual void f4(void) = 0;
    virtual void f5(void) = 0;
    virtual void f6(void) = 0;
};
/* The VirtualMemory object (game/vmem.c, vtable VirtualMemory_vtable) a replay queue
 * keeps at its head to hold the recorded packet data. Slot 0xC hands out a
 * pointer into its buffer for a data offset, 0x14 and 0x18 are empty stubs
 * (virtualMemorySlot14Stub / VirtualMemory_slot18Noop) and 0x1C always answers yes (VirtualMemory_returnsTrue). */
struct F801B4AC4 {
    virtual void f0() = 0;      /* 0x8: destructor */
    virtual void f1() = 0;      /* 0xC: data offset -> pointer in the buffer */
    virtual void f2() = 0;      /* 0x10: buffer + data offset */
    virtual void f3(int) = 0;   /* 0x14: stub */
    virtual void f4() = 0;      /* 0x18: stub */
    virtual void f5(int) = 0;   /* 0x1C: always 1 */
};
struct F801B49D4 {
    virtual void f0() = 0;      /* 0x8 */
    virtual int f1(int, int) = 0; /* 0xC: data offset -> pointer in the buffer */
};
/* One of the sound objects of the global registered-object list (registeredElements,
 * count registeredElementCount; addRegisteredObject appends to it).  While a replay is playing,
 * updateReplayAudio drives every entry through its last two slots each frame: 0x40,
 * the isValid() that addRegisteredObject calls too, says whether the object has
 * something to write, and 0x30 writes its audio for the frame from the current
 * and the next replay frame's recorded data, reporting through its two int*
 * arguments how many bytes of each stream it used. */
struct ReplaySoundObject {
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void writeAudio(unsigned char *, int, int *, int *, float) = 0; /* 0x30 */
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual int isValid() = 0; /* 0x40 */
};
}
#pragma cplusplus off
#pragma push
#pragma small_data off
extern char replayCommandBlock[];
#pragma pop
extern char lbl_80335E48[];
extern int gFrameCount;
extern char *lbl_8055E6DC;
/* Replay playback, the globals the per-frame driver updateReplayAudio works on: the
 * packet queue being played (created by initReplayRecording, dropped by resetReplayState),
 * the rate index its command handlers are given (3 by default), the recorded
 * data of the replay frame whose commands were parsed last, and the tick the
 * audio is currently built for. */
#define gReplayPacketQueue lbl_8055E6D8
#define gReplayRate        lbl_8055E6D4
#define gReplayParsedData  lbl_8055E6DC
#define gCurrentTick       gFrameCount
/* The replay command block at replayCommandBlock: two header words at +0x200/+0x204
 * and, from +0x208, the 16 command handlers indexed by the opcode byte. */
#define REPLAY_CMD_HANDLERS 0x208
extern void __AXDSPInitCallback_801769E0(void);
extern void Abend_Panic(const char *, ...);
extern int __dt__15shdStateMachineFv_801B496C();
extern void *lbl_8055E6D8;
extern int *getReplayFrameSlot();
extern int getNextRingIndex();
extern int getReplayQueueFrameTick(int);
extern int getReplayRingIndex(int);
extern int Abend_Log(int *, ...);
extern int operatorNew(int, int *);
extern int constructReplayStateMachine();
#pragma push
#pragma small_data off
extern int lbl_80335E10[];
extern int lbl_80335E28[];
#pragma pop
/* Zero all ten int fields (0x00..0x24) of the replay frame pool, leaving its frame-record array and backing buffer untouched. */ void clearFramePool(void *framePool) {
    /* Reset a frame/resource object to a blank state by zeroing all ten of its
     * int fields (0x00..0x24), in the same order as destroyFramePool's teardown. */
    *(int *)((char *)framePool + 0x00) = 0;
    *(int *)((char *)framePool + 0x14) = 0;
    *(int *)((char *)framePool + 0x10) = 0;
    *(int *)((char *)framePool + 0x0C) = 0;
    *(int *)((char *)framePool + 0x08) = 0;
    *(int *)((char *)framePool + 0x04) = 0;
    *(int *)((char *)framePool + 0x18) = 0;
    *(int *)((char *)framePool + 0x24) = 0;
    *(int *)((char *)framePool + 0x20) = 0;
    *(int *)((char *)framePool + 0x1C) = 0;
}

#pragma push
#pragma cplusplus on
/* Deleting destructor for the replay frame pool: run the vmem object's destroying
 * destructor (delete flag 1) to free the backing buffer, free the frame record array
 * at +0x18, clear all ten int fields (0x00..0x24) in clearFramePool's reset order, and
 * free the pool itself via fn_80128668 when shouldDelete is set. Returns self. */
extern "C" void *destroyFramePool(void *self, int shouldDelete) {
    int zero;
    if (self != 0) {
        FramePoolVmem *vmem = *(FramePoolVmem **)self;
        if (vmem != 0) {
            vmem->f2(1);
        }
        zero = 0;
        *(int *)((char *)self + 0x00) = zero;
        *(int *)((char *)self + 0x14) = zero;
        *(int *)((char *)self + 0x10) = zero;
        *(int *)((char *)self + 0x0C) = zero;
        *(int *)((char *)self + 0x08) = zero;
        *(int *)((char *)self + 0x04) = zero;
        freeNewArrayBlock(*(int *)((char *)self + 0x18));
        *(int *)((char *)self + 0x18) = zero;
        *(int *)((char *)self + 0x24) = zero;
        *(int *)((char *)self + 0x20) = zero;
        *(int *)((char *)self + 0x1C) = zero;
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}
#pragma cplusplus off
#pragma pop
#pragma push
#pragma small_data off
__declspec(section ".data") extern int lbl_80335DB8;
#pragma pop
extern int operatorNewArray(int, int *);
extern int allocVirtualMemory(int);
extern void resetFramePool(int);
#pragma push
#pragma small_data off
/* Initialize a FramePool: set frame count, allocate its frame records and backing buffer, then reset state. */
/* Initialize a replay FramePool: store the frame count (+0x1C), allocate the frame records (+0x18, 12 bytes each), keep the backing buffer size (+4), allocate the vmem buffer object at +0, then reset the pool. */ void initFramePool(void *framePool, int frameCount, int bufferSize) {
    *(int *)((char *)framePool + 0x1C) = frameCount;
    *(int *)((char *)framePool + 0x18) = operatorNewArray(frameCount * 0xC, &lbl_80335DB8);
    *(int *)((char *)framePool + 4) = bufferSize;
    *(int *)framePool = allocVirtualMemory(bufferSize);
    resetFramePool((int)framePool);
}
#pragma pop
#pragma push
#pragma cplusplus on
extern "C" void resetFramePool(int arg0) {
#pragma scheduling 603
    unsigned int offset;
    unsigned int i;
    int minusOne;
    int zero;

    i = 0;
    offset = 0;
    minusOne = -1;
    zero = 0;
    while (i < *(unsigned int *)(arg0 + 0x1C)) {
        int *entries = *(int **)(arg0 + 0x18);
        i++;
        *(int *)((char *)entries + offset) = minusOne;
        *(int *)((char *)*(int **)(arg0 + 0x18) + offset + 4) = zero;
        *(int *)((char *)*(int **)(arg0 + 0x18) + offset + 8) = zero;
        offset += 12;
    }
    *(int *)(arg0 + 0x10) = *(int *)(arg0 + 0xC) = *(int *)(arg0 + 0x4);
    *(int *)(arg0 + 8) = 0;
    *(int *)(arg0 + 0x14) = 0;
    *(int *)(arg0 + 0x20) = 0;
    *(int *)(arg0 + 0x24) = 0;
    ((F801B4720 *)*(void **)arg0)->f4();
}
#pragma cplusplus off
#pragma pop

#pragma dont_inline on
/* Return the 12-byte ReplayFrame at index in the FramePool's mFrames array,
 * whose base pointer lives at +0x18 of the pool object. */
/* Return the 12-byte ReplayFrame at frameIndex in the pool's frame array (base pointer at pool+0x18). */ int *getReplayFrameSlot(int framePool, int frameIndex) {
    return (int *)(*(int *)(framePool + 0x18) + frameIndex * 12);
}
#pragma dont_inline reset

#pragma dont_inline on
/* Returns the replay ring's current frame index (at +0x20 of the queue state). */ int getReplayRingIndex(int ring) {
    /* Return the replay ring's start/current index, stored at +0x20 of the
     * queue state subobject (used as QueueStart when walking the frame pool). */
    return *(int *)(ring + 0x20);
}
#pragma dont_inline off

#pragma dont_inline on
// Return the index preceding this replay ring's current index (+0x24), wrapping to count-1 at 0.
/* Returns the replay ring's previous frame index (current index at +0x24), wrapping 0 to count-1. */ int getPrevRingIndex(void *queueState) {
    return getPrevRingIndexAt(queueState, *(int *)((char *)queueState + 0x24));
}

/* Advance an index by one within the ring of count entries at +0x1C, wrapping to 0. */
/* Advances an index by one within the ring of count entries at ring+0x1C, wrapping to 0. */ int getNextRingIndex(int ring, int index) {
    int next = index + 1;
    if ((unsigned int)next < *(unsigned int *)(ring + 0x1C)) {
        return next;
    }
    return 0;
}

#pragma dont_inline off

/* Return the previous index in a ring buffer of count entries (at +0x1C), wrapping from 0 to count-1. */
/* Return the index before `index` in a ring of count entries (at +0x1C), wrapping 0 to count-1. */ int getPrevRingIndexAt(int ring, int index) {
    if (index != 0) return index - 1;
    return *(int *)(ring + 0x1C) - 1;
}

#pragma dont_inline on
/* Number of used frames in the ring buffer: read-index (+0x20) to write-index (+0x24) distance, wrapping the frame count (+0x1C). */ int countUsedFrames(int ring) {
    /* Used frames in the ring buffer: distance from the read index (+0x20) to
       the write index (+0x24), wrapping around the frame count (+0x1C). */
    unsigned int readIndex;
    unsigned int writeIndex;

    writeIndex = *(unsigned int *)(ring + 0x24);
    readIndex = *(unsigned int *)(ring + 0x20);
    if (readIndex < writeIndex) {
        return writeIndex - readIndex;
    }
    return writeIndex + (*(int *)(ring + 0x1C) - readIndex);
}
#pragma dont_inline off

/* Report the 1 MiB replay/recording buffer size passed to the frame-pool memory manager. */
int getReplayBufferSize(void) { return 0x100000; }

#pragma scheduling 603
/* Computes the replay frame count from an allocation size (clamped to 0x7E90), stores fixed base/offset stats, and logs the replay allocation via Abend_Log. */ void logReplayAllocation(int unused, int *base, unsigned int *offset, unsigned int size) {
    unsigned int value;
    int limit;
    int secs;

    value = size / ((getDeitySlotCount() + 1) * 0x44 + 0xC);
    if ((int)value >= 0x7E90) {
        limit = 0x7E90;
    } else {
        limit = value;
    }
    *base = 0x5000;
    *offset = 0x32;
    secs = limit / 9;
    Abend_Log(&lbl_80335DCC, secs / 60, secs % 60,
                (*offset * 0xC) >> 10, *base / 1024, size >> 10);
}

#pragma push
#pragma scheduling invalid_target
/* Construct the replay state machine at self: reset the embedded frame pool at +4, take the 1 MiB record size, derive base/offset via logReplayAllocation, init the frame pool, clear the state byte, and return self. */ int constructReplayStateMachine(int self) {
    int base;
    int offset;
    int size;
    ((void (*)(void *))clearFramePool)((void *)(self + 4));
    size = ((int (*)(int))getReplayBufferSize)(self);
    ((void (*)(int, int *, int *, int))logReplayAllocation)(self, &base, &offset, size);
    ((void (*)(void *, int, int))initFramePool)((void *)(self + 4), offset, base);
    *(char *)self = 0;
    return self;
}
#pragma pop
int __dt__15shdStateMachineFv_801B496C(int arg0, int arg1) {
    /* shdStateMachine destructor (clone): destroy the embedded subobject at +4 via destroyFramePool(-1),
     * and if arg1 > 0 free the object with fn_80128668 (mode 3). Returns arg0. */
    if (arg0 != 0) {
        destroyFramePool((void *)(arg0 + 4), -1);
        if (arg1 > 0) {
            fn_80128668((void *)arg0);
        }
    }
    return arg0;
}

#pragma dont_inline on
/* Set the replay state machine's byte-0 active/step flag to 1 (the flag resetReplayState clears). */
void markReplayStateMachineActive(void *stateMachine) {
    *(unsigned char *)stateMachine = 1;
}
#pragma dont_inline reset

extern int hasReplayFrames(char *);
extern void findReplayFrameIndex(int, int);
extern void getReplayFrameAt();
extern void getNextReplayFrame();
extern float replayFrameFraction(int, int);

/* One slot of the FramePool ring the replay queue records into (the
 * "FramePool::mFrames" array, getReplayFrameSlot gives the slot of an index): the
 * tick the packet belongs to (-1 while the slot is free) and the offset of
 * its recorded data in the queue's VirtualMemory pool. */
struct ReplayFrame {
    /* 0x0 */ int tick;
    /* 0x4 */ int unk4;
    /* 0x8 */ int dataOfs;
};
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" int isTickAtOrAfterReplayBase(int, int);
extern "C" int getReplayFrameData(void *queue, void **outCurrent, void **outNext, float *outFraction, int tick) {
    int frameIndex;
    int dataOffset;
    volatile ReplayFrame *frame;
    void *memoryPool;
    /* Replay playback: for the frame covering tick, fetch its recorded data and
       the next frame's (reusing the current one on the last frame) from the
       queue's VirtualMemory pool, and output the interpolation fraction. */
    if (hasReplayFrames((char *)queue) == 0)
        return 0;
    frameIndex = ((int (*)(void *, int))findReplayFrameIndex)(queue, tick);
    frame = ((volatile ReplayFrame *(*)(void *, int))getReplayFrameAt)(queue, frameIndex);
    dataOffset = frame->dataOfs;
    memoryPool = *(void **)((char *)queue + 4);
    *outCurrent = (void *)((F801B49D4 *)memoryPool)->f1(dataOffset, 0x2200);
    if (isTickAtOrAfterReplayBase((int)queue, tick) != 0) {
        *outNext = *outCurrent;
    } else {
        frame = ((volatile ReplayFrame *(*)(void *, int))getNextReplayFrame)(queue, frameIndex);
        dataOffset = frame->dataOfs;
        memoryPool = *(void **)((char *)queue + 4);
        *outNext = (void *)((F801B49D4 *)memoryPool)->f1(dataOffset, 0x2200);
    }
    *outFraction = replayFrameFraction((int)queue, tick);
    return 1;
}
/* Replay playback: after this tick's audio command list has been built, hand the current and next replay frame's recorded data offsets to the queue's VirtualMemory pool (slot 0x14, a stub in that class). */ extern "C" void releaseReplayFrameData(int queue, int tick) {
    int frameIndex;
    volatile ReplayFrame *frame;
    int dataOffset;
    F801B4AC4 *memory;

    frameIndex = ((int (*)(int, int))findReplayFrameIndex)(queue, tick);
    frame = ((volatile ReplayFrame *(*)(int, int))getReplayFrameAt)(queue, frameIndex);
    dataOffset = frame->dataOfs;
    memory = *(F801B4AC4 **)(queue + 4);
    memory->f3(dataOffset);
    frame = ((volatile ReplayFrame *(*)(int, int))getNextReplayFrame)(queue, frameIndex);
    dataOffset = frame->dataOfs;
    memory = *(F801B4AC4 **)(queue + 4);
    memory->f3(dataOffset);
}
#pragma cplusplus off
int hasReplayFrames(char *queue) {
    /* Returns nonzero if the replay queue is enabled (flag byte at +0) and its
       frame pool at +4 holds at least one unread frame. */
    int result = 0;
    if (countUsedFrames((int)(queue + 4)) != 0 && *(unsigned char *)queue != 0) result = 1;
    return result;
}

int getReplayQueueFrameTick(int queueState) {
    /* Return the tick of the replay queue's current frame: the first field of the 12-byte
     * ReplayFrame at the frame pool's current index (pool object at queueState+4). */
    return *getReplayFrameSlot(queueState + 4, getReplayRingIndex(queueState + 4));
}

int getPreviousReplayFrameTick(int arg0);

#pragma scheduling invalid_target
/* Return whether tick has reached the current replay frame's base tick (tick vs the frame tick reported by getPreviousReplayFrameTick for the queue). */ int isTickAtOrAfterReplayBase(int queue, int tick) {
    /* Return whether tick has reached the current replay frame's base tick: test it against the frame tick reported for the queue (getPreviousReplayFrameTick). */
    int frameTick = (int)getPreviousReplayFrameTick(queue);
    int currentTick = tick;
    return currentTick >= frameTick;
}
/* Return the tick of the ReplayFrame before the replay queue's current frame (the first field of that frame in the FramePool). */ int getPreviousReplayFrameTick(int queueState) {
    /* Return the tick of the replay frame at the queue's adjusted current index (its previous/current frame): the first field of that frame in the FramePool. */
    void *state = (void *)(queueState + 4);
    return *getReplayFrameSlot(queueState + 4, getPrevRingIndex(state));
}

/* Return the replay frame at index from the FramePool at +4 of the queue; the tail-call passes the frame pointer back in r3 and callers use it. */
/* Returns the ReplayFrame at index in the FramePool at +4 of the queue (callers use the pointer passed back in r3). */ void getReplayFrameAt(int queue, int index) {
    getReplayFrameSlot(queue + 4, index);
}

/* Return the replay frame after `index` in the pool: step the pool's cursor at +4 through the ring and index the FramePool. */ void getNextReplayFrame(int pool, int index) {
    /* Pick the replay frame after index by stepping the queue's cursor at +4 forward and indexing the FramePool; callers use the returned pointer. */
    getReplayFrameSlot(pool + 4, getNextRingIndex(pool + 4, index));
}

#pragma push
#pragma scheduling invalid_target
void findReplayFrameIndex(int queue, int targetTick) {
    /* Advance a cursor over the queue at arg0 to reach position arg1: count
       how many 6-byte steps lie between arg1 and the queue base (getReplayQueueFrameTick),
       seed from the start index (getReplayRingIndex of the subobject at +4), then step
       forward that many times with getNextRingIndex. */
#define QueueBase getReplayQueueFrameTick
#define QueueStart getReplayRingIndex
#define QueueStep getNextRingIndex
    int count;
    int value;

    count = targetTick - ((int (*)(int))QueueBase)(queue);
    value = QueueStart(queue + 4);
    count /= 6;
    while (count-- != 0) {
        value = QueueStep(queue + 4, value);
    }
#undef QueueBase
#undef QueueStart
#undef QueueStep
}
#pragma pop
extern float lbl_80562660;
extern float replayFrameTicks;
/* Interpolation fraction (0..1) of tick within the replay queue's current 6-tick frame. */ float replayFrameFraction(int queue, int tick) {
    /* Return the interpolation fraction (0..1) of tick within the replay
       queue's current 6-tick frame: ticks elapsed past the frame's base tick,
       modulo 6, divided by 6.0. */
    return ((tick - ((int (*)(int))getReplayQueueFrameTick)(queue)) % 6) / replayFrameTicks;
}

extern const float lbl_80562668, lbl_8056266C, lbl_80562670, lbl_80562674, lbl_80562678, lbl_8056267C, lbl_80562680;
extern const double lbl_80562688;
int fn_801B4D80(void *arg0, int p1, int p2, float arg3)
{
    struct Out {
        int f0;
        int f4;
        float f8;
        float fC;
        float f10;
    };
    struct In {
        int f0;
        unsigned char f4;
        unsigned char f5;
        unsigned short f6;
        unsigned short f8;
        unsigned short fA;
    };
    struct Out *out = (struct Out *)arg0;
    const struct In *arg1 = (const struct In *)p1;
    const struct In *arg2 = (const struct In *)p2;
    float a, b, c, t;
    unsigned short x;
    int temp;

    temp = arg1->f0;
    out->f0 = temp;
    out->f4 = arg1->f4;
    x = arg2->f6;

    a = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    a = (a > lbl_80562674) ? a : lbl_80562674;
    t = lbl_8056266C + a * lbl_80562670;

    x = arg1->f6;
    b = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    b = (b > lbl_80562674) ? b : lbl_80562674;
    c = lbl_8056266C + b * lbl_80562670;
    x = arg2->f8;
    out->f8 = c + arg3 * (t - c);

    a = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    a = (a > lbl_80562674) ? a : lbl_80562674;
    t = lbl_8056267C + a * lbl_80562680;

    x = arg1->f8;
    b = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    b = (b > lbl_80562674) ? b : lbl_80562674;
    c = lbl_8056267C + b * lbl_80562680;
    x = arg2->fA;
    out->fC = c + arg3 * (t - c);

    a = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    a = (a > lbl_80562674) ? a : lbl_80562674;
    t = lbl_8056267C + a * lbl_80562680;

    x = arg1->fA;
    b = (lbl_80562668 < (((float)x - lbl_80562674) / lbl_80562678)) ? lbl_80562668 : (((float)x - lbl_80562674) / lbl_80562678);
    b = (b > lbl_80562674) ? b : lbl_80562674;
    c = lbl_8056267C + b * lbl_80562680;
    out->f10 = c + arg3 * (t - c);

    return (int)arg0;
}
void *__AXGetStudio_80178C90(void);
int fn_801B4D80(void *, int, int, float);
#pragma push
#pragma scheduling invalid_target
void audioBlendReplayParams(int frameA, int frameB, float fraction) {
    /* Blends the sound parameters of two replay frames and leaves the result in
     * the 20-byte parameter block __AXGetStudio_80178C90() returns.  The frames
     * are 12-byte records: a word at +0 and a byte at +4 are copied from the
     * first one, while the u16 fields at +6, +8 and +0xA are turned into
     * pan (-300..300) and two -4..4 mix values, clamped to 0..1 first, and
     * linearly blended by fraction.  updateReplayAudio calls this with the pointers
     * getReplayFrameData fetched for the current and the next frame of the replay
     * queue, and the part of the 6-tick frame already played. */
    void *params = __AXGetStudio_80178C90();
    fn_801B4D80(params, frameA, frameB, fraction);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
/* Per-frame audio update while a replay is playing: blend the sound parameters
 * of the replay frame covering the current tick with the next one, let every
 * registered sound object write its audio out of the two frames' recorded data,
 * and - once per replay frame - run the command handlers the recorded stream
 * holds.  Finishes by telling the replay queue its data was used, and kicks
 * the DSP init callback once the tick has reached the current frame's base
 * tick. */
extern "C" void updateReplayAudio(void **objects, int objectCount) {
    void *queue = gReplayPacketQueue;
    unsigned char *data;
    unsigned char *frameData;
    int nextData;
    float fraction;
    int i;

    if (queue == 0 || !hasReplayFrames((char *)queue))
        return;

    if (getReplayFrameData(gReplayPacketQueue, (void **)&data, (void **)&nextData, &fraction, gCurrentTick) != 0) {
        int used;
        int nextUsed;

        frameData = data;
        audioBlendReplayParams((int)data, nextData, fraction); /* the 12-byte parameter record */
        data += 0xC;
        nextData += 0xC;

        for (i = 0; i < objectCount; i++) {
            ReplaySoundObject *object = *(ReplaySoundObject **)objects;
            if (object != 0 && object->isValid() != 0) {
                used = -1;
                nextUsed = -1;
                object->writeAudio(data, nextData, &used, &nextUsed, fraction);
                data += used;
                nextData += nextUsed;
            }
            objects++;
        }

        if (gReplayParsedData != (char *)frameData) {
            /* Commands of a replay frame not parsed yet: opcode byte, then the
               handler registered for it, which eats the bytes it needs. */
            for (;;) {
                unsigned int opcode = *data;
                int (*handler)(unsigned char *, int);
                void *handlerSlot;

                if (opcode >= 0x10)
                    break;
                handlerSlot = (char *)replayCommandBlock + ((opcode * 4) & 0x3FC);
                handler = *(int (**)(unsigned char *, int))((char *)handlerSlot + REPLAY_CMD_HANDLERS);
                if (handler == 0)
                    break;
                data += handler(data + 1, gReplayRate) + 1;
            }
        }
        gReplayParsedData = (char *)frameData;
        releaseReplayFrameData((int)gReplayPacketQueue, gCurrentTick);
    }

    if (isTickAtOrAfterReplayBase((int)gReplayPacketQueue, gCurrentTick) != 0)
        __AXDSPInitCallback_801769E0();
}
#pragma cplusplus off
#pragma pop

char isReplayMode(void) {
    /* Replay-state flag byte gReplayModeFlag (kept with the replay packet queue
     * globals and cleared by resetReplayState); callers test it as a boolean mode
     * flag to gate driving effects and bypass the track-order remap. */
    return gReplayModeFlag;
}

extern int memset(void *, int, unsigned int);
extern int lbl_8055E6D4;
#pragma push
#pragma small_data off
/* Reset replay state: clear the 16-entry command callback table (replayCommandBlock+0x208) and its two header words, drop the replay packet queue and mode flag, and restore the default replay rate. */
void resetReplayState(void) {
    #pragma scheduling invalid_target
    int tableBytes = 0x40;
    memset((char *)&replayCommandBlock + 0x208, 0, tableBytes);
    *(int *)((char *)&replayCommandBlock + 0x200) = 0;
    *(int *)((char *)&replayCommandBlock + 0x204) = 0;
    gReplayPacketQueue = 0;
    gReplayModeFlag = 0;
    gReplayRate = 3;
}
#pragma push
#pragma scheduling invalid_target
/* Initialize replay recording: logs "replay: done creating", allocates/creates the replay packet queue (tag 0x2C, "ReplayPacketQueue::recording") via operatorNew/constructReplayStateMachine, and stores it in gReplayPacketQueue. */
void initReplayRecording(void) {
    int queue;

    Abend_Log((int *)&lbl_80335E10);
    queue = operatorNew(0x2C, (int *)&lbl_80335E28);
    if (queue != 0) {
        queue = ((int (*)(int))constructReplayStateMachine)(queue);
    }
    gReplayPacketQueue = (void *)queue;
}
#pragma pop
/* No operation. */
/* No-op post-registration hook called from addRegisteredObject. */ void noopPostRegisterHook(void) {

}

extern void *lbl_8055E6D8;
extern void markReplayStateMachineActive(void *);
extern int __dt__15shdStateMachineFv_801B496C();
/* Tear down the replay state-machine singleton if it was created, then clear its handle. */ void shutdownReplayStateMachine(void) {
    /* Tear down the replay state-machine singleton if it was created, then clear its handle. */
    #define gReplayQueue  lbl_8055E6D8                        /* replay queue (shdStateMachine) singleton */
    #define DestroyQueue  __dt__15shdStateMachineFv_801B496C   /* shdStateMachine::~shdStateMachine */
    if (gReplayQueue != 0) {
        ((int (*)(void *, int))DestroyQueue)(gReplayQueue, 1);
        gReplayQueue = 0;
    }
    #undef DestroyQueue
    #undef gReplayQueue
}

void activateReplayStateMachine(void) {
    /* Mark the replay state-machine singleton active: set gReplayQueue's byte-0
     * step flag to 1 (the flag resetReplayState clears); called from the race
     * step sequence. */
    #define gReplayQueue  lbl_8055E6D8
    markReplayStateMachineActive(gReplayQueue);
    #undef gReplayQueue
}

/* Empty audio-update callback: updateSoundAndEffects calls this for normal playback instead of the replay audio processor (updateReplayAudio). */
/* No-op post-registration hook called from addRegisteredObject. */ void noopAudioUpdate(void) {

}

/* No operation. */
/* No-op event-record append stub called alongside appendEventRecord (tag, record, size); does nothing. */ void noopEventRecordAppend(void) {

}

#pragma push
#pragma scheduling invalid_target
/* Registers a replay-event handler pointer in slot eventCode (0-15) of the dispatch table at replayCommandBlock+0x208. */ void registerReplayEventHandler(int eventCode, int handler) {
    /* Register a replay-event handler pointer in slot eventCode (0-15) of the dispatch table. */
    *(int *)((char *)replayCommandBlock + 0x208 + eventCode * 4) = handler;
}
#pragma push
#pragma scheduling invalid_target
/* Remove a physics replay event handler by handle; panics if the handle is not registered. */
/* Clears the given handler's slot in the replay command block's 16-entry table; panics if the handle is not registered. */ void uninstallReplayEventHandler(int handler) {
    unsigned int *entry;
    int i;

    entry = (unsigned int *)replayCommandBlock;
    for (i = 0; i < 16; i++) {
        if ((unsigned int)entry[0x82] == (unsigned int)handler) {
            *(unsigned int *)((char *)replayCommandBlock + 0x208 + i * 4) = 0;
            return;
        }
        entry++;
    }
    Abend_Panic(lbl_80335E48, handler);
}
#pragma pop
