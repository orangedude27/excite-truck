// Background-task manager (the "bg" module): task table, dispatch, hook add/remove.
// split_file divides it into the game's real files (file_status shows its range).

extern int gBgTaskTable[];
extern int gBgLastDispatchMs;
extern char lbl_80329FC0[];
extern void Abend_Panic(const char *, ...);
extern char lbl_80329FA0[];

#pragma cplusplus on
struct B5Obj {
    virtual void slot0();
    virtual void call();
};
static inline void b5_dispatch(void *obj) {
    ((B5Obj *)obj)->call();
}
static inline void b5_dispatch_nonnull(void *obj) {
    if (obj != 0) {
        ((B5Obj *)obj)->call();
    }
}
#pragma cplusplus off

#pragma use_lmw_stmw off
/* Run every registered background task (function callbacks, or objects dispatched
 * through their virtual call), then compact the task table: with the iteration
 * flag clear, each entry marked deleted (byte +0x14) is swap-removed with the last
 * entry and the count is decremented; entries re-marked during iteration are kept.
 * Finally record arg0 as the last dispatch time. */
void dispatchBgTasks(int nowMs) {
#pragma scheduling 603
    unsigned char *taskEntry;
    int taskIndex;
    int scanIndex;
    int taskCount;

    ((unsigned char *)gBgTaskTable)[0] = 1;
    taskEntry = (unsigned char *)gBgTaskTable + 8;
    for (taskIndex = 0; taskIndex < gBgTaskTable[1]; taskEntry += 16, taskIndex++) {
        void (*func)(void) = *(void (**)(void))taskEntry;
        if (func != 0) {
            func();
        } else {
            void *obj = *(void **)(taskEntry + 4);
            if (obj != 0) {
                b5_dispatch(obj);
            }
        }
    }

    ((unsigned char *)gBgTaskTable)[0] = 0;
    {
        unsigned char *scanEntry = (unsigned char *)gBgTaskTable;
        scanIndex = 0;
        while (scanIndex < (taskCount = *(volatile int *)&gBgTaskTable[1])) {
            if (scanEntry[20] != 0) {
                if (scanIndex >= 0 && scanIndex < taskCount) {
                    if (((unsigned char *)gBgTaskTable)[0] != 0) {
                        scanEntry[20] = 1;
                    } else {
                        int lastIndex = *(volatile int *)&gBgTaskTable[1] - 1;
                        unsigned char *lastEntry = (unsigned char *)gBgTaskTable + lastIndex * 16;
                        *(volatile int *)&gBgTaskTable[1] = lastIndex;
                        *(int *)(scanEntry + 8) = *(int *)(lastEntry + 8);
                        *(int *)(scanEntry + 12) = *(int *)(lastEntry + 12);
                        *(int *)(scanEntry + 16) = *(int *)(lastEntry + 16);
                        scanEntry[20] = lastEntry[20];
                    }
                }
            } else {
                scanEntry += 16;
                scanIndex++;
            }
        }
    }

    gBgLastDispatchMs = nowMs;
}
#pragma use_lmw_stmw reset
/* Start-up hook of the "bg" background-task manager (the module whose log
 * strings read "bg: too many tasks (adding %s)" and "bg: Unfreed hook! \"%s\"").
 * It has nothing to do: the hook table at gBgTaskTable sits in .bss (168 bytes =
 * an 8-byte header -- iteration flag at +0, entry count at +4 -- followed by 10
 * 16-byte entries of callback/object/name/deleted), so it is already empty when
 * the kernel start-up sequence (KERNEL_Init) calls this.  reportLeakedBgHooks is the
 * matching shut-down, which reports the hooks that were never removed. */
/* Start-up hook of the "bg" background-task manager: the hook table (gBgTaskTable) lives in .bss and is already empty, so there is nothing to do. */ void initBgTasks(void) {

}

#pragma scheduling invalid_target
#pragma opt_propagation off
void addBgCallback(int callback, int name) {
    /* Register a callback task in the bg task table if space is available; log overflow otherwise. */
    int taskCount;
    int *table;
    int masked;
    int shifted;
    int value;
    unsigned int available;
    char *slot;
    table = gBgTaskTable;
    taskCount = table[1];
    value = taskCount ^ 10;
    masked = value & 10;
    shifted = value >> 1;
    available = (unsigned int)(shifted - masked) >> 31;
    if (available != 0) {
        table[1] = taskCount + 1;
        slot = (char *)table + taskCount * 16;
        *(int *)(slot + 8) = callback;
        *(int *)(slot + 12) = 0;
        *(int *)(slot + 16) = name;
        slot[20] = 0;
    }
    if (available == 0)
        ((void (*)(const char *, ...))Abend_Panic)(lbl_80329FA0);
}
/* Add an object task (callback slot 0, object at +0xC, name at +0x10) to the 10-entry bg task table; panic "bg: too many task objects" when full. */ void addBgObject(int object, int name) {
    /* Register an object task in the bg task table if space is available; log overflow otherwise. */
    int taskCount;
    int *table;
    int andTerm;
    int shiftTerm;
    int xorTerm;
    unsigned int hasSpace;
    char *taskEntry;
    table = gBgTaskTable;
    taskCount = table[1];
    xorTerm = taskCount ^ 10;
    andTerm = xorTerm & 10;
    shiftTerm = xorTerm >> 1;
    hasSpace = (unsigned int)(shiftTerm - andTerm) >> 31;
    if (hasSpace != 0) {
        table[1] = taskCount + 1;
        taskEntry = (char *)table + taskCount * 16;
        *(int *)(taskEntry + 8) = 0;
        *(int *)(taskEntry + 12) = object;
        *(int *)(taskEntry + 16) = name;
        taskEntry[20] = 0;
    }
    if (hasSpace == 0)
        ((void (*)(const char *, ...))Abend_Panic)(lbl_80329FC0);
}
/* Remove the callback task whose callback pointer matches `callback` and whose object
 * slot is 0 (a pure-callback entry). If the table is currently iterating (gBgTaskTable
 * byte 0 set), mark the entry for deferred deletion (byte at entry +0xC) instead;
 * otherwise swap-remove it with the last entry and decrement the count at +4.
 * Entries are 16 bytes: callback, object, name, deleted-flag. */
void removeBgCallback(unsigned int callback) {
    char *cursor = (char *)gBgTaskTable;
    int index = 0;
    int count = *(int *)(cursor + 4);
    for (; index < count; cursor += 16, index++) {
        int found = 0;
        if (*(unsigned int *)(cursor + 8) == callback && *(int *)(cursor + 12) == 0)
            found = 1;
        if (found != 0) {
            if (index < 0)
                return;
            if (index >= count)
                return;
            if (*(unsigned char *)gBgTaskTable != 0) {
                char *mark = (char *)gBgTaskTable;
                mark += index * 16;
                mark[20] = 1;
                return;
            }
            {
                char *dest;
                int last;
                char *base = (char *)gBgTaskTable;
                last = *(int *)(base + 4);
                dest = base + index * 16;
                last--;
                *(int *)(base + 4) = last;
                {
                    char *src = base + last * 16;
                    *(int *)(dest + 8) = *(int *)(src + 8);
                    *(int *)(dest + 12) = *(int *)(src + 12);
                    *(int *)(dest + 16) = *(int *)(src + 16);
                    dest[20] = src[20];
                }
            }
            return;
        }
    }
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Remove the bg-task entry whose object pointer (+0xC) equals `object` and whose
 * callback slot (+8) is 0. If the table is currently iterating (gBgTaskTable byte 0
 * set), mark the entry for deferred deletion (byte at +0x14). Otherwise swap-remove
 * it with the last entry and decrement the count at +4. Entries are 16 bytes. */
void removeBgObject(unsigned int object) {
    char *cursor = (char *)gBgTaskTable;
    int i = 0;
    int count = *(int *)(cursor + 4);
    for (; i < count; cursor += 16, i++) {
        int matched = 0;
        if (*(int *)(cursor + 8) == 0 && *(unsigned int *)(cursor + 12) == object)
            matched = 1;
        if (matched != 0) {
            if (i < 0)
                return;
            if (i >= count)
                return;
            if (*(unsigned char *)gBgTaskTable != 0) {
                char *mark = (char *)gBgTaskTable;
                mark += i * 16;
                mark[20] = 1;
                return;
            }
            {
                char *dest;
                int last;
                char *base = (char *)gBgTaskTable;
                last = *(volatile int *)(base + 4);
                dest = base + i * 16;
                last--;
                *(volatile int *)(base + 4) = last;
                {
                    char *src = base + last * 16;
                    *(int *)(dest + 8) = *(int *)(src + 8);
                    *(int *)(dest + 12) = *(int *)(src + 12);
                    *(int *)(dest + 16) = *(int *)(src + 16);
                    dest[20] = src[20];
                }
            }
            return;
        }
    }
}
#pragma pop
extern int KERNEL_GetTimeMs();
extern void dispatchBgTasks();
extern int gBgLastDispatchMs;
extern int gBgTaskTable[];
extern char bgUnfreedHookMsg[];
extern char lbl_80329FC0[];
extern char lbl_80329FA0[];
extern void Abend_Log();
/* Log each hook that was not freed before shutdown. */
/* Log each bg hook still on the task table (unfreed) at shutdown. */ void reportLeakedBgHooks(void) {
    int *entry = gBgTaskTable;
    int entryIndex;

    for (entryIndex = 0; entryIndex < gBgTaskTable[1]; entry += 4, entryIndex++) {
        ((void (*)(const char *, ...))Abend_Log)(bgUnfreedHookMsg, entry[4]);
    }
}

/* OSAlarm callback: dispatch pending background tasks, recording the current
 * elapsed-millisecond time (KERNEL_GetTimeMs) as the last dispatch time. */
/* Alarm callback: run pending background tasks at the current elapsed-ms time. */ void dispatchBgTasksOnAlarm(void* alarm) {
    dispatchBgTasks(KERNEL_GetTimeMs(alarm));
}

void dispatchBgTasksIfDue(void) {
    /* Dispatch pending background tasks when over 16 ms have elapsed since the last dispatch (gBgLastDispatchMs). */
    if (KERNEL_GetTimeMs() - gBgLastDispatchMs > 0x10)
        dispatchBgTasks();
}

