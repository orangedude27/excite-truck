#include <revolution/GX.h>
#include <revolution/OS.h>
#include <string.h>

static GXFifoObj DisplayListFifo;
static GXData __savedGXdata;
static GXFifoObj OldCPUFifo;

/* Start a display list: flush dirty GX state, optionally save GX data, point the DisplayListFifo at the list buffer and switch the CPU FIFO to it. */ void GXBeginDisplayList(void* list, u32 size) {
    GXFifoObjImpl* impl = (GXFifoObjImpl*)&DisplayListFifo;

    if (gxdt->gxDirtyFlags != 0) {
        __GXSetDirtyState();
    }

    if (gxdt->dlistSave) {
        memcpy(&__savedGXdata, gxdt, sizeof(GXData));
    }

    impl->base = list;
    impl->end = (u8*)list + size - 4;
    impl->size = size;
    impl->count = 0;
    impl->readPtr = list;
    impl->writePtr = list;

    gxdt->dlistActive = TRUE;

    GXGetCPUFifo(&OldCPUFifo);
    GXSetCPUFifo(&DisplayListFifo);
    GXResetWriteGatherPipe();
}

/* End the active display list: save the display-list FIFO state back out, restore the previous CPU FIFO,
   restore the saved GX state (keeping cpCtrlReg) if dlistSave was on, and return the queued FIFO byte
   count only when the list did not wrap. */
u32 GXEndDisplayList(void) {
    u8 wrap;
    BOOL enabled;
    u32 ctrl;

    GXGetCPUFifo(&DisplayListFifo);
    wrap = GXGetFifoWrap(&DisplayListFifo);
    GXSetCPUFifo(&OldCPUFifo);

    if (gxdt->dlistSave) {
        enabled = OSDisableInterrupts();

        ctrl = gxdt->cpCtrlReg;
        memcpy(gxdt, &__savedGXdata, sizeof(GXData));
        gxdt->cpCtrlReg = ctrl;

        OSRestoreInterrupts(enabled);
    }

    gxdt->dlistActive = FALSE;

    if (!wrap) {
        return GXGetFifoCount(&DisplayListFifo);
    }

    return 0;
}

void GXCallDisplayList(void* list, u32 size) {
    if (gxdt->gxDirtyFlags != 0) {
        __GXSetDirtyState();
    }

    if (gxdt->WORD_0x0 == 0) {
        __GXSendFlushPrim();
    }

    WGPIPE.c = GX_FIFO_CMD_CALL_DL;
    WGPIPE.p = list;
    WGPIPE.i = size;
}
