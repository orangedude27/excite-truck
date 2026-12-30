// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <revolution/OS/OSMessage.h>

extern "C" u32 GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(u32, u32);
extern "C" void Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(void *, const void *);
extern "C" void Start__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Pause__Q46nw4hbm3snd6detail7AxVoiceFb(void *, u8);

/* forward decls for helpers defined further down in this file */
extern "C" s32 fn_80128668(void *);
extern "C" void *TaskManager_GetInstance(void);
extern "C" void TaskManager_Execute(void *taskManager);
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FDFA0(void *, s32);
extern u8 sTaskThreadCreated;
#pragma push
#pragma small_data off
extern u8 sTaskThread[];
#pragma pop

extern u32 sndRandomSeed;
#pragma push
#pragma small_data off
extern u8 sndWavePacketListEmptyAssertMsg[];
extern u8 sndWavePlayerCppFile[];
extern u8 lbl_8032733C[];
extern u8 utLinkListHeaderIsEmpty[];
extern u8 utIsEmptyAssertMsg[];
extern u8 utNodeNullAssertMsg[];
extern u8 utLinkListHeaderGetNode[];
extern u8 lbl_803274C0[];
extern u8 lbl_8032749C[];
extern u8 utLinkListHeaderNode[];
extern u8 utPointerNullAssertMsg[];
extern u8 sWavePlayerList[];
#pragma pop
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);

extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, s32, const char *, ...);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, void *);
extern "C" void OSLockMutex(void *);
extern "C" void OSUnlockMutex(void *);
extern "C" void *MEMAdjustFrmHeap(void *, void *);
#pragma push
#pragma small_data off
extern u8 lbl_80326F98[], lbl_80326F74[], lbl_80326F38[], lbl_80326F14[], lbl_80326F68[], lbl_80326F44[], sndTaskManagerCppFile[], utHeapHandleAssertMsg[];
#pragma pop
extern double __ieee754_pow(double, double);
extern "C" double powThunk(double, double);

#pragma push
#pragma small_data off
extern u8 sndUtilCppFile[];
extern u8 utInvalidDataRefRefTypeMsg[];
extern f32 lbl_805610C8; // 1.0
extern f32 lbl_805610CC; // 2.0
extern f32 lbl_805610D0; // 0.5
extern f32 lbl_805610E4; // 256.0
extern f32 lbl_805610E8; // 0.0
extern double lbl_805610F0; // 32000.0
extern double lbl_805610F8; // 2.0
extern double lbl_80561100; // 10.0
extern double lbl_80561108; // 1.0
extern f32 lbl_802F6124[]; // pan table
#pragma pop

extern "C" void __array_delete(void*, void*, s32, s32);
extern "C" s32 ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv(void*);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(u32 level);
extern "C" void Stop__Q36nw4hbm3snd10WavePlayerFv(void *);
extern "C" void Free__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void Stop__Q46nw4hbm3snd6detail7AxVoiceFv(void *);
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, u32);

#pragma push
#pragma small_data off
extern u8 lbl_80327334[];
extern u8 lbl_802F5210[];
#pragma pop

extern f32 lbl_805610D4; // 1.0
extern f32 lbl_805610D8; // 0.0
extern f32 lbl_805610DC; // 128.0
extern f32 lbl_805610E0; // 0.0

extern "C" u32 nextSndRandom(void);

/* Detaches a sound handle from its owner: if the sound held at *handle still
 * references this handle through its back-reference at +0x5F4, clear that
 * back-reference, then clear the handle itself. (nw4hbm SoundHandle detach) */
/* Detaches a sound handle from its owner: clears the owner's back-reference at +0x5F4 if it points at this handle, then clears the handle. */ extern "C" void detachSoundHandle(void *soundHandle) {
    void *sound = *(void **)soundHandle;
    if (sound && *(void **)((u8 *)sound + 0x5F4) == soundHandle) {
        *(void **)((u8 *)sound + 0x5F4) = NULL;
    }
    if (*(void **)soundHandle) {
        *(void **)soundHandle = NULL;
    }
}

extern "C" void initTaskManagerTaskList(void *);
extern "C" void *fn_8002F53C(void *, void *, void *, s32, s32);
extern "C" void OSInitMutex(void *);
extern "C" void *MEMRecordStateForFrmHeap(void *, s32, s32, s32, s32);
extern "C" u32 MEMResizeForMBlockFrmHeap(void);
extern "C" void __register_global_object(void *, void *, void *);
extern "C" void *__dt__Q46nw4hbm3snd6detail11TaskManagerFv(void *, s32);
#pragma push
#pragma small_data off
extern u8 sTaskManagerStorage[];
#pragma pop
extern u8 sTaskManagerCreated;
#pragma dont_inline on
/* Return the snd module's TaskManager singleton, creating it on first use: zero the current-task slot, build the three task queues' link lists, init the lock, allocate a 0x2044-byte frame heap for tasks (panicking if it is too small), and register the destructor. */ extern "C" void *TaskManager_GetInstance(void) {
    extern u8 sndTaskManagerCppFile[];
    extern u8 lbl_80326E20[];
    struct Manager {
        u8 pad[0x1C];
        s32 unk_0x1C;
    };
    static u8 buf[0x2044];
    static u8 dtorLink[0xC];
    static Manager instance;
    if ((s8)sTaskManagerCreated == 0) {
        u8 *mgr = (u8 *)&instance;
        *(s32 *)(mgr + 0x1C) = 0;
        fn_8002F53C(mgr + 0x20, (void *)initTaskManagerTaskList,
                    (void *)__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FDFA0, 0xC, 3);
        OSInitMutex(mgr);
        *(void **)(mgr + 0x18) =
            MEMRecordStateForFrmHeap(buf, 0x2044, 0x40, 4, 0);
        if (MEMResizeForMBlockFrmHeap() < 0x80)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndTaskManagerCppFile, 0x37,
                                        (const char *)lbl_80326E20);
        __register_global_object(&instance,
                                 (void *)__dt__Q46nw4hbm3snd6detail11TaskManagerFv,
                                 dtorLink);
        sTaskManagerCreated = 1;
    }
    return &instance;
}
#pragma dont_inline reset

/* nw4hbm::snd::detail::TaskManager destructor: destroy the embedded array of 3
   tasks at offset 0x20 (0xC bytes each) via __array_delete with the task element
   destructor, then delete this object when the deleting-destructor flag is set. */
extern "C" void *__dt__Q46nw4hbm3snd6detail11TaskManagerFv(void *this_, s32 deletingFlag) {
    if (this_) {
        __array_delete((u8 *)this_ + 0x20,
                    (void *)__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FDFA0,
                    0xC, 3);
        if (deletingFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FDFA0(
    void *archive, s32 shouldDelete) {
    /* Destruct a MemorySoundArchive (via LinkListImpl base), deleting the
     * object when shouldDelete > 0. */
    if (archive) {
        __dt__Q46nw4hbm2ut6detail12LinkListImplFv(archive, 0);
        if (shouldDelete > 0) {
            fn_80128668(archive);
        }
    }
    return archive;
}

/* Initialize the TaskManager's embedded task LinkList as empty: clear the count and point the sentinel at itself. */ extern "C" void initTaskManagerTaskList(void *list) {
    /* Initialize an embedded nw4r::ut::LinkListImpl: clear the node count, then
     * make the sentinel link at +4 point to itself so the list starts empty. */
    s32 *sentinel = (s32 *)((u8 *)list + 4);
    *(s32 *)((u8 *)list + 4) = 0;
    *(s32 *)((u8 *)list + 8) = 0;
    *(s32 *)list = 0;
    *(s32 *)((u8 *)list + 4) = (s32)sentinel;
    *(s32 *)((u8 *)list + 8) = (s32)sentinel;
}

#pragma push
#pragma small_data off
extern u8 sndTaskManagerCppFile[];
#pragma pop
extern "C" s32 MEMFreeByStateToFrmHeap(s32);
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* nw4hbm::snd::detail::TaskManager::Alloc (snd_TaskManager.cpp, asserts at lines
   69 and 76 = 0x45/0x4C): assert the task heap handle (manager+0x18) is valid, then,
   with interrupts off, pop the task heap back to its saved state - the callee returns
   the freed region, or 0 when there is nothing to free.  While nothing came back, run
   one queued sound task (which frees memory back to the heap; panic if no task is
        queued) and retry.  Returns the region.  The name is the SDK's mangled symbol
     for nw4hbm::snd::detail::TaskManager::Alloc() and is kept as-is. */
extern "C" s32 Alloc__Q46nw4hbm3snd6detail11TaskManagerFv(void *taskManager)
{
    struct AutoInterruptLock {
        u32 mOld;
        AutoInterruptLock() : mOld(OSDisableInterrupts()) {}
        ~AutoInterruptLock() { OSRestoreInterrupts(mOld); }
    };
    s32 allocBuf;
    static char sFile[0x68] = "snd_TaskManager.cpp";
    static char sMsg1[0x40] = "NW4HBM:Failed assertion mHeapHandle != MEM_HEAP_INVALID_HANDLE";
    static char sMsg2[] = "NW4HBM:Failed assertion result";

    if (*(s32 *)((u8 *)taskManager + 0x18) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x45, sMsg1);
    }
    AutoInterruptLock lock;
    allocBuf = MEMFreeByStateToFrmHeap(*(s32 *)((u8 *)taskManager + 0x18));
    while (allocBuf == 0) {
        if (ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv(taskManager) == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x4C, sMsg2);
        }
        allocBuf = MEMFreeByStateToFrmHeap(*(s32 *)((u8 *)taskManager + 0x18));
    }
    return allocBuf;
}
#pragma pop
// Read a count field from the task manager's frame heap (manager+0x18, heap+0x40); callers compare it against a minimum before allocating a task.
/* Reads the size word at +0x40 of the snd TaskManager's task heap (manager+0x18); callers compare it against the byte size of the task they are about to append (0x28/0x30/0x40). */ extern "C" s32 getTaskHeapSizeWord(void *taskManager) {
    void *heapHead = *(void **)((u8 *)taskManager + 0x18);
    return *(s32 *)((u8 *)heapHead + 0x40);
}

extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void *, void *);
#pragma push
#pragma small_data off
extern u8 sndTaskPriorityOutOfBoundsMsg[];
extern u8 sndPointerNullAssertMsg[];
extern u8 utLinkListHeaderAppend[];
#pragma push
#pragma small_data off
#pragma pop
namespace nw4hbm {
namespace ut {
namespace detail {
/* LinkList.h: a doubly-linked list with an embedded sentinel node.  A queued
   object holds its node inside itself (here at object+4). */
struct LinkListImpl {
    s32 size;    /* +0x00 number of nodes; the list is empty when zero */
    void *next;  /* +0x04 sentinel's next: the first node */
    void *prev;  /* +0x08 sentinel's prev: the last node */
};
}  // namespace detail
}  // namespace ut

namespace snd {
namespace detail {
/* A unit of work the sound thread runs (snd_TaskManager.cpp).  Its list node
   is at +0x04 and its task ID at +0x0C; the vtable starts with the destructor
   slots, the scalar deleting destructor being at +0x08. */
struct Task {
    virtual void Destroy(); /* +0x08 scalar deleting destructor */
    virtual void Execute(); /* +0x0C run the task */
    virtual void Cancel();  /* +0x10 cancel it (TaskManager::CancelByTaskId) */
};

/* snd_TaskManager.cpp: three priority queues of tasks and the frame heap a
   running task allocates from, drained one task at a time by the sound
   thread.  TaskManager_GetInstance() builds the one instance of it. */
struct TaskManager {
    enum TaskPriority {
        TaskPriorityLow = 0,  /* drained last */
        TaskPriorityMid = 1,
        TaskPriorityHigh = 2  /* drained first */
    };
    u8 lock[0x18];                    /* +0x00 ut::Lock, held while a task runs */
    void *heap;                       /* +0x18 MEM frame heap tasks allocate from */
    Task *task;                       /* +0x1C task currently being executed */
    ut::detail::LinkListImpl list[3]; /* +0x20 queued tasks, one list per priority */
    inline void *GetTaskListBase(TaskPriority priority) {
        return (u8 *)this + priority * 0xC;
    }
    void AppendTask(Task *, TaskPriority);
};
}
}
}

void nw4hbm::snd::detail::TaskManager::AppendTask(
    nw4hbm::snd::detail::Task *task,
    nw4hbm::snd::detail::TaskManager::TaskPriority priority) {
    /* Append a task to the end of the queue for the given priority. */
    struct TaskList {
        u32 count;
        u8 end[8];
    };
    u32 savedInterrupts;
    void *endIterator;
    TaskList *taskQueue;
    s32 isValidPriority;

    isValidPriority = 0;
    if (priority >= 0 && priority < 3) isValidPriority = 1;
    if (isValidPriority == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndTaskManagerCppFile, 0x7D, (const char *)sndTaskPriorityOutOfBoundsMsg, priority, 0, 3);
    }
    savedInterrupts = OSDisableInterrupts();
    taskQueue = &((TaskList *)((u8 *)this + 0x20))[priority];
    endIterator = taskQueue->end;
    if (task == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderAppend, 0x233, (const char *)sndPointerNullAssertMsg);
    }
    void *iterator = endIterator;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(taskQueue, &iterator, (u8 *)task + 4);
    OSRestoreInterrupts(savedInterrupts);
}

#pragma dont_inline on
/* TaskManager::Execute: drains the task queues, running ExecuteSingle() until every priority queue is empty. */ extern "C" void TaskManager_Execute(void *mgr) {
    /* nw4hbm::snd::detail::TaskManager::Execute(): drain the manager's task
       queues -- run tasks one at a time with ExecuteSingle() until every
       priority queue is empty.  The sound thread calls this when it is woken
       with the "work" message (fn_800FE814); the manager itself is the single
       instance TaskManager_GetInstance() builds. */
    do {
    } while (ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv(mgr) != 0);
}

/* Run one queued sound task: take the first task of the highest-priority
   non-empty queue (high, then mid, then low), remember it as the current task
   and run it through its vtable, then rewind the frame heap to the mark taken
   before the task was allocated - everything a task allocates comes from that
   heap.  Returns 0 when every queue was empty.
   The queue checks are nw4hbm::ut::LinkListImpl's inlined Front()/Erase()
   (LinkList.h: !IsEmpty(), "Pointer must not be NULL (p)"). */
extern "C" s32 ExecuteSingle__Q46nw4hbm3snd6detail11TaskManagerFv(void *arg0) {
    typedef nw4hbm::snd::detail::Task Task;
    typedef nw4hbm::snd::detail::TaskManager TaskManager;
    struct Iterator { void *node; };  /* ut::detail::LinkListImpl::Iterator */
    typedef void (*EraseFn)(void *, struct Iterator);
    u32 level;
    TaskManager *mgr = (TaskManager *)arg0;
    void *task;

    OSLockMutex(mgr);
    level = OSDisableInterrupts();
    if (mgr->list[TaskManager::TaskPriorityHigh].size == 0) {
        OSRestoreInterrupts(level);
        task = 0;
    } else {
        struct Iterator it;
        if (mgr->list[TaskManager::TaskPriorityHigh].size == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F98, 0x1F1, (const char *)lbl_80326F74);
        task = mgr->list[TaskManager::TaskPriorityHigh].next;
        if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F38, 0x23D, (const char *)lbl_80326F14);
        task = (u8 *)task - 4;  /* the queue node sits at Task+4 */
        if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F68, 0x193, (const char *)lbl_80326F44);
        it.node = mgr->list[TaskManager::TaskPriorityHigh].next;
        ((EraseFn)Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator)((void *)&mgr->list[TaskManager::TaskPriorityHigh], it);
        OSRestoreInterrupts(level);
    }
    mgr->task = (Task *)task;
    if (task == 0) {
        level = OSDisableInterrupts();
        if (mgr->list[TaskManager::TaskPriorityMid].size == 0) {
            OSRestoreInterrupts(level);
            task = 0;
        } else {
            struct Iterator it;
            if (mgr->list[TaskManager::TaskPriorityMid].size == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F98, 0x1F1, (const char *)lbl_80326F74);
            task = mgr->list[TaskManager::TaskPriorityMid].next;
            if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F38, 0x23D, (const char *)lbl_80326F14);
            task = (u8 *)task - 4;
            if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F68, 0x193, (const char *)lbl_80326F44);
            it.node = mgr->list[TaskManager::TaskPriorityMid].next;
            ((EraseFn)Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator)((void *)&mgr->list[TaskManager::TaskPriorityMid], it);
            OSRestoreInterrupts(level);
        }
        mgr->task = (Task *)task;
        if (task == 0) {
            level = OSDisableInterrupts();
            if (mgr->list[TaskManager::TaskPriorityLow].size == 0) {
                OSRestoreInterrupts(level);
                task = 0;
            } else {
                struct Iterator it;
                if (mgr->list[TaskManager::TaskPriorityLow].size == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F98, 0x1F1, (const char *)lbl_80326F74);
                task = mgr->list[TaskManager::TaskPriorityLow].next;
                if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F38, 0x23D, (const char *)lbl_80326F14);
                task = (u8 *)task - 4;
                if (!task) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80326F68, 0x193, (const char *)lbl_80326F44);
                it.node = mgr->list[TaskManager::TaskPriorityLow].next;
                ((EraseFn)Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator)((void *)&mgr->list[TaskManager::TaskPriorityLow], it);
                OSRestoreInterrupts(level);
            }
            mgr->task = (Task *)task;
            if (task == 0) {
                OSUnlockMutex(mgr);
                return 0;
            }
        }
    }
    {
        Task *running = mgr->task;
        running->Execute();
    }
    task = mgr->task;
    if (mgr->heap == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndTaskManagerCppFile, 0x5D, (const char *)utHeapHandleAssertMsg);
    level = OSDisableInterrupts();
    MEMAdjustFrmHeap(mgr->heap, task);  /* free what the task allocated */
    OSRestoreInterrupts(level);
    mgr->task = 0;
    OSUnlockMutex(mgr);
    return 1;
}

#pragma dont_inline reset

extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void *, void *);
extern "C" void *MEMAdjustFrmHeap(void *, void *);
extern "C" void OSRestoreInterrupts(u32);
extern u8 lbl_80326F38[], lbl_80326F14[], lbl_80326F68[], lbl_80326F44[], sndTaskManagerCppFile[], utHeapHandleAssertMsg[];
#pragma opt_common_subs off
#pragma use_lmw_stmw off
extern "C" void CancelByTaskId__Q46nw4hbm3snd6detail11TaskManagerFUl(void *arg0, u32 taskId) {
    typedef nw4hbm::snd::detail::TaskManager TaskManager;
    struct Iterator { void *node; };
    struct TaskIf {
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
    };
    TaskManager *mgr = (TaskManager *)arg0;
    int level = OSDisableInterrupts();
    unsigned int count = 0;
    s32 offset = 0;
    void *node;
    void *temp;
    for (; (s32)count < 3; count++, offset += 0xC) {
        void *current;
        u8 *adjusted;
        u8 *base = (u8 *)mgr->GetTaskListBase((TaskManager::TaskPriority)count);
        u8 *list = base + 0x20;
        void *sentinel = list + 4;
        temp = *(void **)(base + 0x24);
        node = temp;
        while (node != sentinel) {
            current = node;
            node = *(void **)node;
            if (current == 0) Panic__Q26nw4hbm2dbFPCciPCce((char *)lbl_80326F38, 0x23d, (char *)lbl_80326F14);
            if ((u32)taskId == *(u32 *)((u8 *)current + 8)) {
                struct Iterator it;
                it.node = current;
                ((void (*)(void *, struct Iterator))Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator)(list, it);
                if (!current) Panic__Q26nw4hbm2dbFPCciPCce((char *)lbl_80326F38, 0x23d, (char *)lbl_80326F14);
                adjusted = (u8 *)current - 4;
                if (!adjusted) Panic__Q26nw4hbm2dbFPCciPCce((char *)lbl_80326F68, 0x193, (char *)lbl_80326F44);
                if (!mgr->heap) Panic__Q26nw4hbm2dbFPCciPCce((char *)sndTaskManagerCppFile, 0x5d, (char *)utHeapHandleAssertMsg);
                current = (void *)OSDisableInterrupts();
                MEMAdjustFrmHeap(mgr->heap, adjusted);
                OSRestoreInterrupts((u32)current);
            }
        }
    }
    node = mgr->task;
    if (node && (unsigned)taskId == *(u32 *)((u8 *)node + 0xC))
        ((TaskIf *)node)->vf2();
    OSRestoreInterrupts(level);
}
extern "C" void *GetInstance__Q46nw4hbm3snd6detail10TaskThreadFv(void) {
    /* Get the shared sound TaskThread object; on first use clear its created
       flag and mark the one-time setup as done. */
    s8 initialized = (s8)sTaskThreadCreated;
    if (initialized != 0) {
    } else {
        sTaskThread[0x2360] = 0;
        sTaskThreadCreated = 1;
    }
    return sTaskThread;
}

extern "C" s32 fn_800FE814(s32);
/* Create and start the NW4HBM sound task thread once, using a shared thread object. */
extern "C" s32 Create__Q46nw4hbm3snd6detail10TaskThreadFl(OSThread *arg0, s32 arg1) {
    s32 result;
    u8 *self = (u8 *)arg0;

    if (self[0x2360])
        return 1;
    self[0x2360] = 1;
    OSInitThreadQueue((OSThreadQueue *)(self + 0x2318));
    if ((s8)sTaskThreadCreated == 0) {
        sTaskThreadCreated = 1;
        sTaskThread[0x2360] = 0;
    }
    result = OSCreateThread(arg0, (OSThreadFunc)fn_800FE814, sTaskThread,
             (OSThreadQueue *)(self + 0x2318), 0x2000, arg1, 0);
    if (result)
        OSResumeThread(arg0);
    return result != 0;
}

#pragma push
#pragma small_data off
extern u8 sndTaskThreadCppFile[];
extern u8 utResultNotNullAssertMsg[];
#pragma pop
extern "C" s32 Destroy__Q46nw4hbm3snd6detail10TaskThreadFv(void *arg0) {
    /* Stop the NW4HBM sound task thread and wait for it to exit. */
    if (*(u8 *)((u8 *)arg0 + 0x2360) == 0) return 0;
    if ((s8)sTaskThreadCreated == 0) {
        sTaskThread[0x2360] = 0;
        sTaskThreadCreated = 1;
    }
    if (OSSendMessage((OSMessageQueue *)(sTaskThread + 0x2320), (OSMessage)2, 0) == 0) return 0;
    if (OSJoinThread((OSThread *)arg0, 0) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndTaskThreadCppFile, 0x62, (const char *)utResultNotNullAssertMsg);
    *(u8 *)((u8 *)arg0 + 0x2360) = 0;
    return 1;
}

extern "C" void wakeSoundTaskThread(void *taskThread) {
    /* Wake the sound task thread to run pending tasks: send it message 1 on its queue. */
    OSSendMessage((OSMessageQueue *)((u8 *)taskThread + 0x2320), (OSMessage)0x1, 0);
}

extern "C" s32 fn_800FE814(s32 taskThread) {
    /* Worker thread loop: initialize its message queue and process work/stop messages until requested to exit. */
    u32 message;

    OSInitMessageQueue((OSMessageQueue *)(taskThread + 0x2320), (OSMessage *)(taskThread + 0x2340), 8);
    for (;;) {
        OSReceiveMessage((OSMessageQueue *)(taskThread + 0x2320), (OSMessage *)&message, 1);
        if (message == 1) {
            /* run every task queued so far */
            TaskManager_Execute(TaskManager_GetInstance());
            continue;
        }
        if (message != 2) {
            continue;
        }
        return 0;
    }
}

extern f32 lbl_802F4DE0[];
extern f32 lbl_802F4E10[];
#pragma ctrloop on
#pragma unroll off
extern "C" f32 CalcPitchRatio__Q46nw4hbm3snd6detail4UtilFi(s32 pitch)
{
  /* Convert a pitch in microtones (0x100 = one semitone, 0xC00 = one octave) to a linear frequency ratio. */
#define kRatioOne lbl_805610C8
#define kRatioOctaveUp lbl_805610CC
#define kRatioOctaveDown lbl_805610D0
#define kSemitoneRatios lbl_802F4DE0
#define kFineRatios lbl_802F4E10
  s32 octave = 0;
  f32 ratio = kRatioOne;
  while (pitch < 0)
  {
    pitch += 0xC00;
    octave -= 1;
  }

  while (pitch >= 0xC00)
  {
    pitch -= 0xC00;
    octave += 1;
  }

  while (octave > 0)
  {
    ratio *= kRatioOctaveUp;
    octave -= 1;
  }

  while (octave < 0)
  {
    ratio *= kRatioOctaveDown;
    octave += 1;
  }

  s32 semitone = pitch / 0x100;
  pitch = pitch % 0x100;
  if (semitone != 0)
  {
    ratio *= kSemitoneRatios[semitone];
  }
  if (pitch != 0)
  {
    ratio *= kFineRatios[pitch];
  }
  return ratio;
}
extern "C" f32 CalcVolumeRatio__Q46nw4hbm3snd6detail4UtilFf(f32 volumeDb) {
#define kMinVolumeDb lbl_805610D8
#define kDbScale lbl_805610DC
#define gVolumeDbTable lbl_802F5210
    f32 clampedDb;
    s32 tableIndex;
    u8 *ratioTable;

    /* Map a decibel volume to a linear amplitude ratio: clamp to [-90.4, 6.0] dB, then look it up in the table. */
    if (volumeDb > 6.0f) {
        clampedDb = 6.0f;
    } else if (volumeDb < kMinVolumeDb) {
        clampedDb = kMinVolumeDb;
    } else {
        clampedDb = volumeDb;
    }

    tableIndex = (s32)(kDbScale * clampedDb);
    ratioTable = gVolumeDbTable;
    return *(f32 *)(ratioTable + (tableIndex + 0x388) * 4);
#undef kMinVolumeDb
#undef kDbScale
#undef gVolumeDbTable
}
#pragma push
#pragma scheduling invalid_target
extern "C" f32 CalcPanRatio__Q46nw4hbm3snd6detail4UtilFf(f32 pan) {
#define kPanMin lbl_805610E0
#define kPanBias lbl_805610C8
#define kHalf lbl_805610D0
#define kTableScale lbl_805610E4
#define gPanRatioTable lbl_802F6124
    f32 clampedPan;
    f32 shiftedPan;

    /* Clamp the pan to [-1, 1] and look up its left/right gain ratio in the pan table. */
    if (pan > 1.0f) {
        clampedPan = 1.0f;
    } else if (pan < kPanMin) {
        clampedPan = kPanMin;
    } else {
        clampedPan = pan;
    }

    shiftedPan = kPanBias + clampedPan;
    return gPanRatioTable[(s32)(kHalf + kTableScale * (shiftedPan * kHalf))];
#undef gPanRatioTable
#undef kTableScale
#undef kHalf
#undef kPanBias
#undef kPanMin
}
#pragma pop
extern "C" f32 CalcSurroundPanRatio__Q46nw4hbm3snd6detail4UtilFf(f32 pan) {
#define kSurroundMin lbl_805610E8
#define kHalf lbl_805610D0
#define kTableScale lbl_805610E4
#define gPanRatioTable lbl_802F6124
    f32 clampedPan;

    /* Clamp the front-to-back pan to [0, 2] and look up its gain ratio in the pan table. */
    if (pan > 2.0f) {
        clampedPan = 2.0f;
    } else if (pan < kSurroundMin) {
        clampedPan = kSurroundMin;
    } else {
        clampedPan = pan;
    }

    return gPanRatioTable[(s32)(kHalf + kTableScale * (clampedPan * kHalf))];
#undef gPanRatioTable
#undef kTableScale
#undef kHalf
#undef kSurroundMin
}

extern "C" s32 CalcLpfFreq__Q46nw4hbm3snd6detail4UtilFf(f32 value) {
    // Convert a normalized LPF parameter in [0.0, 1.0] to an AX low-pass cutoff frequency.
    f32 clamped;

    if (value > 1.0f) {
        clamped = 1.0f;
    } else if (value < lbl_805610E8) {
        clamped = lbl_805610E8;
    } else {
        clamped = value;
    }

    return (s32)(lbl_805610F0 * powThunk(lbl_805610F8, lbl_80561100 * ((double)clamped - lbl_80561108)));
}

u32 nextSndRandom(void) {
    /* Advance the global LCG seed sndRandomSeed (starts 0x12345678) with the
       Numerical-Recipes constants, then return the high 16 bits as a random value. */
    u32 product = sndRandomSeed * 0x19660D;
    product += 0x3C6F0000;
    u32 nextState = product;
    nextState -= 0x0CA1;
    sndRandomSeed = nextState;
    return nextState >> 16;
}

/* Resolve a data reference to an address: ADDRESS returns value, OFFSET adds base, others panic. */
extern "C" void *GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(
    s32 refType, u32 value, void *base) {
    if (refType == 1) {
        return (void *)(value + (u32)base);
    }

    if (refType == 0) {
        return (void *)value;
    }

    Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndUtilCppFile, 0x1F6,
                                 (const char *)utInvalidDataRefRefTypeMsg);
    return NULL;
}

/* Store value through out. The wave-parameter readers use this to place a
 * resolved wave-file pointer into their local ref-address buffer. */
extern "C" void storeWaveParamRefAddress(s32 *out, s32 value) {
    *out = value;
}

extern "C" u32 GetSampleByDspAddress__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(const void *, u32, u32);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
extern "C" s32 ReadWaveParam__Q46nw4hbm3snd6detail14WaveFileReaderCFPQ46nw4hbm3snd6detail8WaveDataPCv(void * const *self, u8 *out, const void *base) {
    struct Coef { u16 v[20]; };
    register u8 *h = (u8 *)*self;
    u16 *d;
    u16 *s;
    u32 *dst;
    u32 *table;
    s32 i;
    register u8 *h2;
    u32 fmt;
    u32 f;
    out[0] = h[0];
    out[2] = h[2];
    *(u32 *)(out + 4) = (h[3] << 16) + *(u16 *)(h + 4);
    out[1] = h[1];
    fmt = h[0];
    if (fmt == 1) {
        f = 10;
    } else {
        f = 0;
        if (fmt == 0) f = 0x19;
    }
    *(u32 *)(out + 8) = GetSampleByDspAddress__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(
        0, *(u32 *)(h + 8), f);
    h2 = (u8 *)*self;
    fmt = h2[0];
    if (fmt == 1) {
        f = 10;
    } else {
        f = 0;
        if (fmt == 0) f = 0x19;
    }
    *(u32 *)(out + 0xC) = GetSampleByDspAddress__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(
        0, *(u32 *)(h2 + 0xC), f) + 1;
    h = (u8 *)*self;
    table = (u32 *)(*(u32 *)(h + 0x10) + (u32)h);
    dst = (u32 *)(out + 0x10);
    for (i = 0; i < ((u8 *)*self)[2]; table++, i++, dst += 0x11) {
        u8 *entry = (u8 *)(*table + (u32)*self);
        u32 off;
        dst[1] = *(u32 *)(entry + 8);
        dst[2] = *(u32 *)(entry + 0xC);
        dst[3] = *(u32 *)(entry + 0x10);
        dst[4] = *(u32 *)(entry + 0x14);
        off = *(u32 *)(entry + 4);
        if (off != 0) {
            s = (u16 *)(off + *(u32 * volatile)self);
            d = (u16 *)(dst + 5);
            *(Coef *)d = *(Coef *)s;
            d[20] = s[20];
            d[21] = s[21];
            d[22] = s[22];
            d[23] = s[23];
        }
        dst[0] = (*(u32 *)entry + (u32)base) + *(u32 *)((u8 *)*self + 0x14);
    }
    return 1;
}
#pragma pop
extern "C" void* __dt__Q36nw4hbm3snd10WavePlayerFv(void *this_, s32 deleteFlag, u32 arg2) {
    // nw4hbm::snd::WavePlayer deleting destructor: sets the WavePlayer vtable
    // (lbl_80327334), stops playback, frees the detail::AxVoice at +0x18, clears
    // the voice/task pointers, destroys the pending-wave LinkListImpl at +0x4,
    // and (when deleteFlag > 0) releases the object itself.
    if (this_ != NULL) {
        *(void **)this_ = lbl_80327334;
        u32 level = OSDisableInterrupts();
        Stop__Q36nw4hbm3snd10WavePlayerFv(this_);
        if (*(void **)((u8 *)this_ + 0x18) != NULL) {
            Free__Q46nw4hbm3snd6detail7AxVoiceFv(*(void **)((u8 *)this_ + 0x18));
        }
        *(void **)((u8 *)this_ + 0x18) = NULL;
        *(void **)((u8 *)this_ + 0x10) = NULL;
        OSRestoreInterrupts(level);
        void *list = (void *)((u8 *)this_ + 4);
        if (list != NULL) {
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(list, 0);
        }
        if (deleteFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

#pragma push
#pragma scheduling on
#pragma use_lmw_stmw off
extern "C" void Stop__Q36nw4hbm3snd10WavePlayerFv(void *arg0) {
    typedef void (*Callback)(s32, void *, void *, u32);
    struct LinkList { void *next; void *prev; };
    struct WavePlayer {
        u8 pad_0[4];
        u32 count;
        LinkList waves;
        u8 pad_10[8];
        void *voice;
        u8 inList;
        u8 stopped;
        u8 pad_1e[0x6E];
        Callback callback;
        u32 callbackArg;
    };
    struct AutoIntLock {
        u32 level;
        AutoIntLock() { level = OSDisableInterrupts(); }
        ~AutoIntLock() { OSRestoreInterrupts(level); }
    };
    AutoIntLock lock;
    if (((WavePlayer *)arg0)->inList != 0) {
        if (arg0 == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_803274C0, 0x233,
                                         (const char *)lbl_8032749C);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(
            sWavePlayerList, (u8 *)arg0 + 0x94);
        ((WavePlayer *)arg0)->inList = 0;
    }
    {
        AutoIntLock voiceLock;
        if (((WavePlayer *)arg0)->voice != 0)
            Stop__Q46nw4hbm3snd6detail7AxVoiceFv(((WavePlayer *)arg0)->voice);
        ((WavePlayer *)arg0)->stopped = 0;
    }

    void *sentinel = (u8 *)arg0 + 8;
    void *node = ((WavePlayer *)arg0)->waves.next;
    while (node != sentinel) {
        void *entry = node;
        node = *(void **)node;
        if (entry == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23D,
                                         (const char *)utNodeNullAssertMsg);
        *((u8 *)entry - 4) = 0;
        void *iterator = entry;
        Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(
            (u8 *)arg0 + 8, &iterator);
        if (((WavePlayer *)arg0)->callback != 0) {
            if (entry == 0)
                Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23D,
                                             (const char *)utNodeNullAssertMsg);
            void *userData = (u8 *)entry - 0x18;
            if (userData == 0)
                Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                             (const char *)utPointerNullAssertMsg);
            ((WavePlayer *)arg0)->callback(1, arg0, userData,
                                           ((WavePlayer *)arg0)->callbackArg);
        }
    }
    if (*(volatile u32 *)((volatile u8 *)arg0 + 4) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)sndWavePlayerCppFile, 0x162,
                                     (const char *)sndWavePacketListEmptyAssertMsg);
    *((u8 *)arg0 + 0x1F) = 0;
}

extern "C" void fn_800FF090(void *arg0) {
    struct WaveData {
        u8 format;
        u8 loop;
        u8 channels;
        u8 pad0;
        u32 sampleRate;
        u32 loopStart;
        u32 sampleBytes;
        const void *sampleData;
        u8 pad[0x34];
    };
    struct AutoInterruptLock {
        u32 mLevel;
        AutoInterruptLock() : mLevel(OSDisableInterrupts()) {}
        ~AutoInterruptLock() { OSRestoreInterrupts(mLevel); }
    };
    const char *base = (const char *)sndWavePlayerCppFile;
    if (*(u32 *)((u8 *)arg0 + 4) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1F7, base + 0x240);
    }
    if (*(void **)((u8 *)arg0 + 0x18) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1F8, base + 0x274);
    }
    AutoInterruptLock lock;
    if (*(u32 *)((u8 *)arg0 + 4) == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1F1,
                                    (const char *)utIsEmptyAssertMsg);
    }
    u8 *wave = (u8 *)*(void **)((u8 *)arg0 + 8);
    if (wave == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23D,
                                    (const char *)utNodeNullAssertMsg);
    }
    wave -= 0x18;
    if (wave == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                    (const char *)utPointerNullAssertMsg);
    }
    struct WaveData waveData[2];
    u32 format;
    switch (*(u32 *)((u8 *)arg0 + 0x20)) {
    case 1:
        waveData[0].format = 1;
        format = 0xA;
        break;
    case 2:
        waveData[0].format = 0;
        format = 0x19;
        break;
    default:
        Panic__Q26nw4hbm2dbFPCciPCce(base, 0x20B, base + 0xD4);
        return;
    }
    waveData[0].loop = 0;
    waveData[0].channels = *(u32 *)((u8 *)arg0 + 0x10);
    waveData[0].sampleRate = (u16)*(u32 *)((u8 *)arg0 + 0x24);
    waveData[0].loopStart = 0;
    waveData[0].sampleBytes =
        GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(
            *(u32 *)(wave + 0x10), format);
    u8 *waveOut = (u8 *)&waveData[0];
    for (int i = 0; i < *(int *)((u8 *)arg0 + 0x10); i++) {
        *(const void **)(waveOut + 0x10) = *(const void **)(wave + 8);
        wave += 4;
        waveOut += 0x44;
    }
    Setup__Q46nw4hbm3snd6detail7AxVoiceFRCQ46nw4hbm3snd6detail8WaveData(
        *(void **)((u8 *)arg0 + 0x18), &waveData[0]);
    Start__Q46nw4hbm3snd6detail7AxVoiceFv(*(void **)((u8 *)arg0 + 0x18));
    Pause__Q46nw4hbm3snd6detail7AxVoiceFb(*(void **)((u8 *)arg0 + 0x18),
                                         *(u8 *)((u8 *)arg0 + 0x1F));
    *(u8 *)((u8 *)arg0 + 0x1D) = 1;
    *(u8 *)((u8 *)arg0 + 0x1E) = 0;
}

#pragma pop

extern "C" u32 GetCurrentPlayingDspAddress__Q46nw4hbm3snd6detail7AxVoiceCFv(void *);
extern "C" u32 GetDspAddressBySample__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(const void *, u32, u32);
extern "C" u32 GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(u32, u32);
extern "C" s32 IsPlayFinished__Q46nw4hbm3snd6detail7AxVoiceCFv(void *);
extern u8 lbl_8032737C[], lbl_803273A0[], lbl_803273AC[], lbl_803273D0[], lbl_803273DC[], lbl_80327400[];
#pragma use_lmw_stmw off
/* Checks whether the next wave packet is within the current voice's playback range. */
extern "C" s32 IsNextWavePacket__Q36nw4hbm3snd10WavePlayerCFv(void *wavePlayer) {
    void *rawWave;
    void *wave;
    u32 currentDspAddr, format, startDspAddr, endDspAddr;
    s32 sampleCount;
    if (!*(void **)((u8 *)wavePlayer + 0x18)) return 0;
    if (IsPlayFinished__Q46nw4hbm3snd6detail7AxVoiceCFv(*(void **)((u8 *)wavePlayer + 0x18))) return 0;
    if (*(s32 *)((u8 *)wavePlayer + 4) == 0) return 0;
    if (*(s32 *)((u8 *)wavePlayer + 4) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80327400, 0x1f6, (const char *)lbl_803273DC);
    rawWave = *(void **)((u8 *)wavePlayer + 8);
    if (!rawWave) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_803273A0, 0x242, (const char *)lbl_8032737C);
    wave = (u8 *)rawWave - 0x18;
    if (!wave) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_803273D0, 0x1bf, (const char *)lbl_803273AC);
    currentDspAddr = GetCurrentPlayingDspAddress__Q46nw4hbm3snd6detail7AxVoiceCFv(*(void **)((u8 *)wavePlayer + 0x18));
    format = *(u32 *)((u8 *)*(void **)((u8 *)wavePlayer + 0x18) + 0x118);
    sampleCount = GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(*(u32 *)((u8 *)wave + 0x10), format);
    startDspAddr = GetDspAddressBySample__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(*(void **)((u8 *)wave + 8), 0, format);
    endDspAddr = GetDspAddressBySample__Q46nw4hbm3snd6detail7AxVoiceFPCvUlQ56nw4hbm3snd6detail7AxVoice6Format(*(void **)((u8 *)wave + 8), sampleCount, format);
    if (currentDspAddr < startDspAddr) goto yes;
    if (endDspAddr > currentDspAddr) goto no;
yes:
    return 1;
no:
    return 0;
}

extern "C" void SetBaseAddress__Q46nw4hbm3snd6detail7AxVoiceFiPCv(void *, s32, const void *);
extern "C" void StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);

namespace nw4hbm {
namespace snd {
/* One block of wave samples queued on a WavePlayer.  The per-channel sample
 * pointers follow one another in the packet, so the code that feeds the voice
 * reads them four bytes at a time. */
struct WavePacket {
    u32 unk0;                    /* 0x00 */
    u32 unk4;                    /* 0x04 */
    const void *channelData[2];  /* 0x08 sample data, one pointer per channel */
    u32 sampleBytes;             /* 0x10 bytes of sample data in the packet */
    u8 valid;                    /* 0x14 cleared once the packet leaves the queue */
    u8 pad15[3];                 /* 0x15 */
    void *listLink[2];           /* 0x18 ut::detail::LinkListNode in WavePlayer::packets */
};

/* Why a WavePlayer hands a packet to its callback. */
enum WavePlayerCallbackStage {
    WAVE_CALLBACK_PACKET_PLAYED = 0,  /* the voice has played it to its end */
    WAVE_CALLBACK_PACKET_DROPPED = 1  /* Stop gave up a packet still queued */
};

/* nw4hbm::snd::WavePlayer: plays the wave packets queued for it through one
 * nw4hbm::snd::detail::AxVoice, one of its channels per packet channel.  Only
 * the fields the sound code here touches are named. */
class WavePlayer {
public:
    struct PacketList {  /* ut::detail::LinkListImpl of WavePacket */
        u32 count;       /* 0x04 packets waiting */
        void *head;      /* 0x08 first packet's list node */
        void *tail;      /* 0x0C */
    };

    void *vtable;        /* 0x00 */
    PacketList packets;  /* 0x04 wave packets waiting to be played */
    u32 voiceCount;      /* 0x10 channels to feed */
    u32 unk14;           /* 0x14 */
    void *voice;         /* 0x18 detail::AxVoice playing the packets */
    u8 inPlayerList;     /* 0x1C queued in the detail::WavePlayer list */
    u8 playing;          /* 0x1D the voice has been set up on these packets */
    u8 loopSet;          /* 0x1E loop points set for the queued packets */
    u8 paused;           /* 0x1F pause state to hand the voice */
    s32 format;          /* 0x20 1: 4-bit ADPCM, 2: 8-bit PCM */
    u32 sampleRate;      /* 0x24 */
    s64 samplesPlayed;   /* 0x28 samples handed to the voice so far */
    u8 pad30[0x5C];      /* 0x30 */
    void (*callback)(s32 stage, WavePlayer *player, WavePacket *packet,
                     u32 arg);  /* 0x8C told about every packet */
    u32 callbackArg;     /* 0x90 handed to that callback */
    void *playerLink[2]; /* 0x94 ut::detail::LinkListNode in the player list */

    void UpdateWavePacket();
};
}  // namespace snd
}  // namespace nw4hbm
/* Hands the voice the packet queued behind the one it is playing.  The voice
 * has played its way past the front packet, so that packet leaves the queue
 * and is reported to the callback, and every channel of the voice is moved on
 * to the packet behind it, stopping at that packet's end. */
void nw4hbm::snd::WavePlayer::UpdateWavePacket() {
    register WavePacket *packet;
    u32 byteCount;
    void *iterator;
    if (packets.count == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1f1,
                                     (const char *)utIsEmptyAssertMsg);
    packet = (WavePacket *)packets.head;
    if (packet == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23d,
                                     (const char *)utNodeNullAssertMsg);
    packet = (WavePacket *)((u8 *)packet - 0x18);
    if (packet == 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                     (const char *)utPointerNullAssertMsg);
    packet->valid = 0;
    iterator = packets.head;
    Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator((u8 *)this + 4, &iterator);
    byteCount = packet->sampleBytes;
    if (format == 1) byteCount >>= 1;  /* 4-bit ADPCM: two samples to a byte */
    samplesPlayed += byteCount;
    if (callback != 0)
        callback(WAVE_CALLBACK_PACKET_PLAYED, this, packet, callbackArg);
    if (packets.count != 0) {
        u32 stopSample;
        s32 channel;
        if (packets.count == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderIsEmpty, 0x1f1,
                                         (const char *)utIsEmptyAssertMsg);
        packet = (WavePacket *)packets.head;
        if (packet == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderGetNode, 0x23d,
                                         (const char *)utNodeNullAssertMsg);
        packet = (WavePacket *)((u8 *)packet - 0x18);
        if (packet == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)utLinkListHeaderNode, 0x193,
                                         (const char *)utPointerNullAssertMsg);
        stopSample = GetSampleByByte__Q46nw4hbm3snd6detail7AxVoiceFUlQ56nw4hbm3snd6detail7AxVoice6Format(
            packet->sampleBytes, *(u32 *)((u8 *)voice + 0x118));
        /* the queued packets' channel data pointers follow one another */
        for (channel = 0; channel < (s32)voiceCount;
             packet = (WavePacket *)((u8 *)packet + 4), ++channel) {
            SetBaseAddress__Q46nw4hbm3snd6detail7AxVoiceFiPCv(voice, channel,
                                                              packet->channelData[0]);
            StopAtPoint__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(
                voice, channel, packet->channelData[0], stopSample);
        }
    }
    loopSet = 0;
}

#pragma use_lmw_stmw reset
extern "C" s32 IsNextWavePacket__Q36nw4hbm3snd10WavePlayerCFv(void *);
extern "C" void UpdateWavePacket__Q36nw4hbm3snd10WavePlayerFv(void *);
extern "C" void SetLoopFlag__Q46nw4hbm3snd6detail7AxVoiceFb(void *, BOOL);
extern "C" void SetLoopStart__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(void *, s32, const void *, u32);
extern "C" void fn_800FF090(void *);
extern u8 utNullPointerMsgP[], utLinkListHeaderIterator[], utNodeNullAssertMsg[], utLinkListHeaderGetNode[];
#pragma use_lmw_stmw off
extern "C" void detail_UpdateBufferAllPlayers__Q36nw4hbm3snd10WavePlayerFv(void *arg0)
{
  extern u8 sWavePlayerList[];
  void **node = (void **) (*(void **) (sWavePlayerList + 4));
  void *entry;
  void *player;
  void **new_var;
  void *wave;
  void *list;
  int i;
  void **end = (void **) (sWavePlayerList + 4);
  goto check_player;
  player_loop:
  entry = node;

  node = (void **) (*node);
  if (!entry)
  {
    Panic__Q26nw4hbm2dbFPCciPCce((char *) utLinkListHeaderIterator, 0x23d, (char *) utNullPointerMsgP);
  }
  player = ((u8 *) entry) - 0x94;
  new_var = node;
  if (*(((u8 *) entry) - 0x77))
  {
    if (IsNextWavePacket__Q36nw4hbm3snd10WavePlayerCFv(player))
    {
      UpdateWavePacket__Q36nw4hbm3snd10WavePlayerFv(player);
    }
    if ((!(*(((u8 *) player) + 0x1e))) && ((*((u32 *) (((u8 *) player) + 4))) >= 2))
    {
      i = 0;
      wave = *((void **) (((u8 *) player) + 8));
      list = *((void **) wave);
      if ((*((s32 *) (((u8 *) player) + 0x10))) > 0)
      {
        void *base = ((u8 *) list) - 0x18;
        for (; i < (*((s32 *) (((u8 *) player) + 0x10))); i++)
        {
          if (!list)
          {
            Panic__Q26nw4hbm2dbFPCciPCce((char *) utLinkListHeaderGetNode, 0x23d, (char *) utNodeNullAssertMsg);
          }
          SetLoopStart__Q46nw4hbm3snd6detail7AxVoiceFiPCvUl(*((void **) (((u8 *) player) + 0x18)), i, *((void **) ((((u8 *) base) + (i << 2)) + 8)), 0);
        }

      }
      SetLoopFlag__Q46nw4hbm3snd6detail7AxVoiceFb(*((void **) (((u8 *) player) + 0x18)), 1);
      *(((u8 *) player) + 0x1e) = 1;
    }
  }
  else
    if (*((s32 *) (((u8 *) player) + 4)))
  {
    fn_800FF090(player);
  }
  check_player:
  if (new_var != end)
  {
    goto player_loop;
  }

}
#pragma use_lmw_stmw reset
extern "C" void setVoiceMainVolume(s32, f32);
extern "C" void setVoicePlaybackRate(s32, f32);
extern "C" void setVoicePan(s32, f32);
extern "C" void setVoicePanY(s32, f32);
extern "C" void setVoiceVolume(s32, f32);
extern "C" void setVoiceMixParam(s32, s32);
extern "C" void setVoiceExpress(s32, f32);
extern "C" void setVoiceMainSend(s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(s32, s32, f32);
extern "C" void SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(s32, s32, f32);
extern f32 sndVolumeBias;
extern "C" void applyVoiceParams(void *voiceParams) {
    // Apply cached voice parameters to the active AxVoice handle (at +0x18):
    // core params, then remote out volumes (3 buses) and remote/send volumes (4).
    s32 i;
    u8 *ptr;
    if (*(s32 *)((u8 *)voiceParams + 0x18) == 0) return;
    setVoiceMainVolume(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x30));
    setVoicePlaybackRate(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x3C));
    setVoicePan(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x34));
    setVoicePanY(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x38));
    setVoiceVolume(*(s32 *)((u8 *)voiceParams + 0x18), sndVolumeBias + *(f32 *)((u8 *)voiceParams + 0x40));
    setVoiceMixParam(*(s32 *)((u8 *)voiceParams + 0x18), *(s32 *)((u8 *)voiceParams + 0x44));
    setVoiceExpress(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x48));
    setVoiceMainSend(*(s32 *)((u8 *)voiceParams + 0x18), *(f32 *)((u8 *)voiceParams + 0x5C));
    ptr = (u8 *)voiceParams;
    for (i = 0; i < 3; i++, ptr += 4) {
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E5718(*(s32 *)((u8 *)voiceParams + 0x18), i, *(f32 *)(ptr + 0x60));
    }
    ptr = (u8 *)voiceParams;
    for (i = 0; i < 4; i++, ptr += 4) {
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((u8 *)voiceParams + 0x18), i, *(f32 *)(ptr + 0x4C));
        SetRemoteSend__Q46nw4hbm3snd6detail7AxVoiceFif(*(s32 *)((u8 *)voiceParams + 0x18), i, *(f32 *)(ptr + 0x6C));
        SetRemoteOutVolume__Q46nw4hbm3snd6detail7AxVoiceFif_800E58CC(*(s32 *)((u8 *)voiceParams + 0x18), i, *(f32 *)(ptr + 0x6C));
    }
}

#pragma push
#pragma small_data off
extern u8 utNullPointerMsgP[];
extern u8 utLinkListHeaderIterator[];
extern u8 sndWavePlayerCppFile[];
extern u8 sndPlayerListNotEmptyAssertMsg[];
extern u8 sWavePlayerList[];
#pragma pop
extern "C" void applyVoiceParams(void *);
#pragma push
#pragma small_data off
#pragma pop
#pragma use_lmw_stmw off
extern "C" void UpdateAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_800FF824(void) {
#define seqPlayerList sWavePlayerList   /* nw4hbm::snd::detail::SeqPlayer list */
#define linkListH utLinkListHeaderIterator       /* "LinkList.h" */
#define nullPointerMsg utNullPointerMsgP  /* "NW4HBM:Pointer must not be NULL (p)" */

    /* Apply cached voice parameters to every sequence player in the global list. */
    struct LinkListIter { void *node; };
    LinkListIter begin;
    begin.node = *(void **)&seqPlayerList[0x04];
    LinkListIter it = begin;

    while (it.node != (void *)&seqPlayerList[0x04]) {
        void *node = it.node;
        it.node = *(void **)it.node;
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce((const char *)linkListH, 0x23D,
                                         (const char *)nullPointerMsg);
        }
        applyVoiceParams(&((u8 *)node)[-0x94]);
    }
#undef seqPlayerList
#undef linkListH
#undef nullPointerMsg
}
#pragma use_lmw_stmw off
/* Stop every WavePlayer in the global player list, then assert the list is empty.
 * Each list node sits at +0x94 inside its player, so the player is 0x94 bytes
 * before the node; the list's own node ends the walk. */
extern "C" void detail_StopAllPlayers__Q36nw4hbm3snd10WavePlayerFv(void) {
    #define wavePlayerList sWavePlayerList   /* nw4hbm::snd::detail::WavePlayer list */
    #define linkListH utLinkListHeaderIterator        /* "LinkList.h" */
    #define nullPointerMsg utNullPointerMsgP   /* "NW4HBM:Pointer must not be NULL (p)" */
    #define wavePlayerCpp sndWavePlayerCppFile    /* "snd_WavePlayer.cpp" */
    #define listNotEmptyMsg sndPlayerListNotEmptyAssertMsg  /* "NW4HBM:Failed assertion sPlayerList.IsEmpty()" */
    struct Iter { void* node; };
    Iter begin;
    begin.node = *(void**)&wavePlayerList[0x04];
    Iter it = begin;
    struct EndWrap { void* e; } sentinel;
    sentinel.e = (void*)&wavePlayerList[0x04];
    void*& end = sentinel.e;
    while (it.node != end) {
        void* node = it.node;
        it.node = *(void**)it.node;
        if (node == 0)
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)linkListH, 0x23D, (const char*)nullPointerMsg);
        Stop__Q36nw4hbm3snd10WavePlayerFv((u8*)node - 0x94);
    }
    if (*(int*)&wavePlayerList[0] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)wavePlayerCpp, 0x319, (const char*)listNotEmptyMsg);
    #undef wavePlayerList
    #undef linkListH
    #undef nullPointerMsg
    #undef wavePlayerCpp
    #undef listNotEmptyMsg
}
#pragma use_lmw_stmw reset
extern "C" s32 fn_80128668(void *);

#pragma push
#pragma small_data off
extern u8 sTaskThread[];
#pragma pop
extern u8 sTaskThreadCreated;
extern "C" s32 freeObjectWhenDeleteFlagSet(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        ((s32 (*)(void))fn_80128668)();
    }
    return object;
}

