// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Race-event bootstrap reset: clear the four controller entries (resetAllCarTableRecords),
 * then zero the event table (clearCarSetupTweakTable). The callback argument is unused. */
/* Race-event init step: reset the four car-table records, then zero the car-setup tweak table; callback argument unused. */ void resetRaceEventBootstrap(void* unused) {
    clearCarSetupTweakTable(resetAllCarTableRecords(unused));
}

extern void* alarmHandlerFirstStage(void*);
extern void alarmHandlerSecondStage(void*);
/* Alarm callback: runs the empty first- and second-stage alarm handlers in sequence and forwards the result. */ void runAlarmHandlerStages(void* context) {
    /* Alarm callback: run the alarmHandlerFirstStage and alarmHandlerSecondStage handlers (both currently no-ops). */
    alarmHandlerSecondStage(alarmHandlerFirstStage(context));
}

extern void *getSceneState(void);
extern void Abend_Panic(char *, ...);
extern char lbl_803477F0[]; // "CarTypeIsReal: Unrecognized CarType"
#pragma push
#pragma scheduling invalid_target
/* Return whether the given car type is considered "real"/valid (1) or not (0).
 * For type 0x53, checks bit 0 of the flag word at offset 0x10 in carInfo;
 * if carInfo is NULL, uses the default context from getSceneState(). */
/* Return 1 when `carType` is a real vehicle type (0x50, 0x51, 0x52), 0 for 0x54 and for a 0x53 whose flag word (carInfo+0x10, or the scene state when carInfo is 0) has bit 0 clear; any other type panics. */ int carTypeIsReal(int carType, void *carInfo) {
    switch (carType) {
    case 0x50:
    case 0x51:
    case 0x52:
        return 1;
    case 0x54:
        return 0;
    case 0x53:
        if (carInfo == 0) {
            carInfo = getSceneState();
        }
        return *(unsigned int *)((char *)carInfo + 0x10) & 1;
    default:
        Abend_Panic(lbl_803477F0, carType);
        return 0;
    }
}
#pragma pop
