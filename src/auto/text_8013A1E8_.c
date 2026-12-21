// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* Empty hook called during AI car setup (fn_8013477C), just before the neighbor no-op aiCarSetupNoopHookSecond and initGradeSchedule. */ void aiCarSetupNoopHook(void) {

}

/* Empty no-op hook in shutdownAiCarInfo's sequence (between releaseObstacleParamData and clearAiSkillSpeedTableBuilt); the shipped game leaves it doing nothing. */ void aiShutdownNoopHook(void) {

}

/* Empty no-op hook run last by resetAiSubsystem (after relinkCurrentProxer); reserved, does nothing. */ void resetProxerNoopHook(void) {

}

/* Empty no-op stub among the adjacent empty hooks in this unit; no callers identified in the matched code. */ void noopStub8013A1F4(void) {

}

/* No-op stub returning zero, among the adjacent empty hooks in this unit. */ s32 returnZeroStub(void) {
    // No-op stub among the adjacent empty functions; reports a zero/false result.
    return 0;
}

/* Per-AI-car hook run when a car's proximity record is re-armed after a restart
 * (rearmAiCarProximityRecords passes the car index): the shipped game leaves it empty. */
/* Per-AI-car hook invoked when a car's proximity record is re-armed after a restart; empty in the shipped game. */ void rearmAiCarProximityHook(s32 carIndex) {

}

/* No-op hook notified with a proximity entry's value after its enabled/disabled
 * transition is applied (updateAIProximity); the shipped game leaves it empty. */
/* Empty hook notified with a proximity entry's value after its enabled/disabled transition (updateAIProximity). */ void proxEntryNotifyHook(s32 entryValue) {

}

/* Empty hook that Sound_start tail-calls right after it requests the sound/steering
 * reset (state 2 in gSoundInitState); the shipped game leaves it doing nothing. */
/* Empty hook that Sound_start tail-calls right after it requests the sound/steering reset (state 2 in gSoundInitState); the shipped game leaves it doing nothing. */ void soundStartResetNoopHook(void) {

}

