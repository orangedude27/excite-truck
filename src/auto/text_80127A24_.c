// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int pointerEventReadIndex;
extern int pointerEventWriteIndex;
extern int currentPointerX;
extern int currentPointerY;
extern int currentPointerButtons;
extern int pointerEventRing[][5];
extern int pointerEventRingIsEmpty(void);
extern int PumpSystemTasks(int);
extern int popPointerEvent(void *);
void pumpAndResetPointerEvents(void) {
    typedef int (*FlushFn)(void);
    // Flush pending system work through PumpSystemTasks, then clear the 16-entry record ring (pointerEventRing)
    // by resetting its read (pointerEventReadIndex) and write (pointerEventWriteIndex) indices.
    ((FlushFn)PumpSystemTasks)();
    pointerEventWriteIndex = 0;
    pointerEventReadIndex = 0;
}

void PumpAndPopPointerEvent(int record) {
    /* Forward to the pump helper, then pop the next 5-word record from the
       16-entry ring (pointerEventRing) into the caller's buffer. */
    PumpSystemTasks(record);
    popPointerEvent((void *)record);
}

/* Copy the current pointer X/Y position and button bitmask into the caller's outputs. */ void getPointerPosition(int *outX, int *outY, int *outButtons) {
    /* Copy the current pointer X/Y position and button bitmask into the caller's outputs. */
    *outX = currentPointerX;
    *outY = currentPointerY;
    *outButtons = currentPointerButtons;
}

/* True when the 16-entry pointer-event ring has no unread records (read index == write index). */ int pointerEventRingIsEmpty(void) {
    /* Reports whether the 16-entry pointer-event ring is empty (read index pointerEventReadIndex == write index pointerEventWriteIndex). */
    return pointerEventReadIndex == pointerEventWriteIndex;
}

#pragma push
#pragma dont_inline on
#pragma scheduling 603
/* Pops the next 5-word pointer-event record from the 16-entry ring into the caller's buffer; returns 1 on success, 0 while the ring is empty. */ int popPointerEvent(void *outRecord) {
    int offset;
    int (*table)[5];
    int (*row)[5];
    int *out = (int *)outRecord;
    if (pointerEventRingIsEmpty() != 0) goto fail;
    offset = pointerEventReadIndex * 20;
    table = pointerEventRing;
    row = (int (*)[5])((char *)table + offset);
    out[0] = *(int *)((char *)table + offset);
    out[1] = row[0][1];
    out[2] = row[0][2];
    out[3] = row[0][3];
    out[4] = row[0][4];
    pointerEventReadIndex = (pointerEventReadIndex + 1) % 16;
    return 1;
fail:
    return 0;
}
#pragma pop
