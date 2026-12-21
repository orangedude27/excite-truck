#include <types.h>

extern u32 trkEventCallback;

/* MetroTRK query stub: always reports the debugger connected (1) in retail builds. */
u32 isMetroTRKConnected(void) {
    return 1;
}

u32 metroTrkNoopWriteHandler(void) {
    /* No-op MetroTRK console-write handler; its caller __write_console ignores the result. */
    return 1;
}

/* MetroTRK debug-interface init hook (no-op in this retail build); invoked by address from __start. */
void InitMetroTRK(void) {
}

/* Reserved MetroTRK debug hook: enable debug interrupts (no-op in this build). */
void EnableMetroTRKInterrupts(void) {
}

/* Atomically replace the MetroTRK callback handler and return the previous one. */
/* Atomically replace the MetroTRK event callback (trkEventCallback) and return the previous one. */ u32 setCallbackIntDisabled(u32 handler) {
    u32 old = trkEventCallback;
    BOOL enabled = OSDisableInterrupts();
    trkEventCallback = handler;
    OSRestoreInterrupts(enabled);
    return old;
}
