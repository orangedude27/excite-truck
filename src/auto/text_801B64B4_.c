// Code of main that had no source file yet: decomp.wtf gave it this one.
    // split_file divides it into the game's real files (file_status shows its range).
extern int handleWorldEventDraw();

#pragma scheduling off
extern int fn_801E3CB4(void *, void *, int, float);
extern int drawSphereAt(void *, int, float);
extern int drawGradientBeam(void *, void *, int, int, float);
extern int fn_801E41E0(void *, int, float);
extern int drawFrameAxes(void *, float, float);
extern void projectWorldToScreen(void *, float *);
extern int isScreenPosVisible(float *, float);
extern void drawEventMessage(int, int, void *);
extern void Abend_Panic(char *, ...);
extern float lbl_805626C0;
extern float lbl_805626C4;
extern char lbl_80335F40[];
extern int strlen(const char *);
#pragma push
#pragma scheduling 603
#pragma opt_propagation on
int handleWorldEventDraw(const void *p) {
    float converted[4];
    switch (*(const unsigned char *)p) {
    case 0: {
        float f = *(const float *)((const unsigned char *)p + 0x1C);
        fn_801E3CB4((void *)((const unsigned char *)p + 4), (void *)((const unsigned char *)p + 0x10), *(const int *)((const unsigned char *)p + 0x20), f);
        return 0x24;
    }
    case 1: {
        float f = *(const float *)((const unsigned char *)p + 0x1C);
        drawGradientBeam((void *)((const unsigned char *)p + 4), (void *)((const unsigned char *)p + 0x10), *(const int *)((const unsigned char *)p + 0x20), *(const int *)((const unsigned char *)p + 0x24), f);
        return 0x28;
    }
    case 2: {
        float f = *(const float *)((const unsigned char *)p + 0x10);
        drawSphereAt((void *)((const unsigned char *)p + 4), *(const int *)((const unsigned char *)p + 0x14), f);
        return 0x18;
    }
    case 3:
        projectWorldToScreen((void *)((const unsigned char *)p + 4), converted);
        if (isScreenPosVisible(converted, lbl_805626C0) != 0) {
            drawEventMessage((int)converted[0], (int)converted[1], (void *)((const unsigned char *)p + 0x10));
        }
        return strlen((const char *)((const unsigned char *)p + 0x10)) + 0x11;
    case 4: {
        float f = *(const float *)((const unsigned char *)p + 0x10);
        fn_801E41E0((void *)((const unsigned char *)p + 4), *(const int *)((const unsigned char *)p + 0x14), f);
        return 0x18;
    }
    case 5: {
        float f = *(const float *)((const unsigned char *)p + 0x34);
        drawFrameAxes((void *)((const unsigned char *)p + 4), f, lbl_805626C4);
        return 0x38;
    }
    default:
        Abend_Panic(lbl_80335F40);
        return 0;
    }
}
#pragma opt_propagation reset
#pragma scheduling on
/* Register the handleWorldEventDraw debug-draw world-event handler for event type 3. */ void registerWorldEventDebugDrawHandler(void) {
    /* Register handleWorldEventDraw as a handler for world event type 3. */
    Event_RegisterHandler(handleWorldEventDraw, 3);
}
#pragma scheduling reset
/* Unregisters the handleWorldEventDraw world-event handler (registered for type 3 by
   registerWorldEventDebugDrawHandler) by clearing its slot in the event handler table. */
/* Unregister the handleWorldEventDraw handler from the world-event registry (its slot is cleared). */ void unregisterWorldEventHandler(void) { EventUnInstallHandler(handleWorldEventDraw); }
