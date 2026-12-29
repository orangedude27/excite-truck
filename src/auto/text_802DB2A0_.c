// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;

/* No-op hook: mlist calls it once at the end of a display-list build, after every
   item callback and the DrawList mode restore, to let a title finalize the list. */
void mlistEndSubmitHook(void) {}

/* Empty placeholder hook: invoked in the single-player update when the frame value at
   playerFrameData + 0x58 (or the PA-hint constant 0.5f) exceeds 0.1, immediately
   before the blur-copy screen effect fn_802DD754. */
void noopBlurEffectPreHook(void) {
}

/* Reserve a starting cursor for a run of slotCount list slots; 0 tells the caller to skip the run. */
/* Stub: reserves the start cursor for a run of slotCount list slots; always returns 0 here. */ s32 reserveListSlotRunCursor(s32 slotCount) {
    return 0;
}

/* No-op stub marking the end of a list-building run; slotCount is the number of
   slots finalized via reserveListSlotRunCursor/finishListSlotRun in runMlistSlot. */
/* No-op: finalizes a started display-list slot run (callbackCount slots) before DrawList_RestoreNormalMode; this build has no end-of-run behavior. */ void finishListSlotRun(s32 callbackCount) {}

/* No-op model-manager hook forwarded by mrModelHookNoopThunk; this build leaves it empty. */
/* Empty model-manager hook: called from the water surface path (via mrModelHookNoopThunk with a wave period) but performs no action in this build. */ void mrModelHookNoop(void) {}

/* No-op model-config hook: setWaterAmplitude forwards the water-surface amplitude
   (in f1) here, but this build keeps no such setting. */
void waterAmplitudeHook(void) {}

/* No-op status-hook: mrmodel forwards each torn-down node's status byte
   (and a final 1 after a full refresh); this build ignores it. */
/* Empty model-manager hook: called from the water surface path (via mrModelHookNoopThunk with a wave period) but performs no action in this build. */ void mrModelStatusHook(void) {}

/* No-op texture trace hook: forwarded a texture slot's +0x28 handle by
   Texture_BindRenderTarget, but this build does nothing with it. */
/* No-op: Texture_BindRenderTarget forwards the texture slot's +0x28 GPU handle here; this build discards it (counterpart of Texture_ShadowMapTraceHook). */ void Texture_RenderTargetTraceHook(void) {}

/* No-op trace hook: texture.c forwards a texture slot's +0x28 handle here;
   this build discards it. */
void Texture_ShadowMapTraceHook(void) {}

/* No-op blit hook: gxCanvasBlitWhole calls this instead of drawing when the global
   canvas's "no draw" flag (bit 2) is set; this build does nothing. */
/* No-op blit hook called by gxCanvasBlitWhole when the canvas no-draw flag is set. */ void gxCanvasNoDrawHook(void) {}

