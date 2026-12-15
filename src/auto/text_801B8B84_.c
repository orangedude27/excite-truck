// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Alarm-event queue: a tagged 0x500-byte buffer of AlarmEvent records, a pending
 * count, and the DSP frame counter used as the current time. */
extern void *gAlarmEventQueue; /* alarm-event queue allocation */
extern int gAlarmEventCount; /* number of pending events */
extern int gAlarmEventTagName[]; /* "alarm_event" allocation tag */
extern int gFrameCount; /* current DSP frame count */
#define s_alarmEventTag gAlarmEventTagName
#define s_alarmEventQueue gAlarmEventQueue
#define s_alarmEventCount gAlarmEventCount
#define s_frameCount gFrameCount

/* One queued alarm event: the DSP frame count at which it fires, a callback
   and the callback's three integer arguments. Records are 20 bytes. */
struct AlarmEvent {
    int time;
    void (*callback)(int, int, int);
    int a, b, c;
};

void freeNewArrayBlock(int);
int operatorNewArray(int, int *);
#pragma scheduling invalid_target
/* Initialize the alarm-event queue: allocate the 0x500-byte buffer tagged
   "alarm_event" and reset the pending-event count to zero. */
void InitAlarmEventQueue(void) {
    s_alarmEventQueue = (void *)operatorNewArray(0x500, s_alarmEventTag);
    s_alarmEventCount = 0;
}
#pragma scheduling on
/* Tear down the alarm-event queue: free the ring-buffer allocation and clear the pointer. */
void FreeAlarmEventQueue(void) {
    freeNewArrayBlock((int)s_alarmEventQueue);
    s_alarmEventQueue = 0;
}

void __AXDSPInitCallback_801B8BE8(void) {
    /* AX DSP init callback: reset the pending alarm-event count. */
    s_alarmEventCount = 0;
}

#pragma push
#pragma scheduling invalid_target
void DispatchAlarmEvents(void) {
    /* Run alarm events whose scheduled time has
       arrived: invoke the head's callback, remove it and slide the rest of the
       queue down, stopping as soon as the head is not yet due. */
    int now = s_frameCount;
    goto outer_check;
outer_body: {
    struct AlarmEvent *event = (struct AlarmEvent *)s_alarmEventQueue;
    if (now < event->time)
        return;
    event->callback(event->a, event->b, event->c);
    s_alarmEventCount = s_alarmEventCount - 1;
    {
        struct AlarmEvent *queue;
        int *due;
        int slotByteOffset;
        int slot;
        int *slotWords;
        slot = 0;
        slotByteOffset = 0;
        while (slot < s_alarmEventCount) {
            queue = (struct AlarmEvent *)s_alarmEventQueue;
            due = (int *)&queue[slot + 1];
            slotWords = (int *)((char *)queue + slotByteOffset);
            *slotWords++ = due[0];
            slotWords[0] = due[1];
            slotWords[1] = due[2];
            slotWords[2] = due[3];
            slotWords[3] = due[4];
            slot = slot + 1;
            slotByteOffset = slotByteOffset + 20;
        }
    }
}
outer_check:
    if (s_alarmEventCount > 0)
        goto outer_body;
}
#pragma pop
