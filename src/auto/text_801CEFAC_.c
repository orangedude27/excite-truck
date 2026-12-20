/* Replay-mode state helpers: enter/leave replay, toggle it via the arena-event
 * subsystem, and start/end cutscene replay playback with a debug log. */

extern char sReplayMode; /* nonzero while replay mode is active */
extern char replayPlaybackActive;
extern char lbl_8055E8A1;
#define sReplayPlayback  replayPlaybackActive /* nonzero while cutscene replay is playing */
#define sReplayAuxFlag   lbl_8055E8A1 /* secondary flag raised on entering replay */
extern void disableArenaEvent(void);
extern void setArenaEventReplayFlag(void);
/* Enter replay mode: raise the replay and auxiliary flags while clearing the
 * in-playback flag. */
/* Enter replay mode: raise the replay and auxiliary flags while clearing the in-playback flag. */ void enterReplayMode(void) {
    sReplayMode = 1;
    sReplayPlayback = 0;
    sReplayAuxFlag = 1;
}

/* Leave replay mode: clear the replay-mode and in-playback flags. */
/* Leaves replay mode by clearing the replay-mode and playback flags. */ void leaveReplayMode(void) {
    sReplayMode = 0;
    sReplayPlayback = 0;
}

/* Set the replay-mode flag and enable or disable its associated subsystem. */
/* Set the replay-mode flag and enable or disable its associated subsystem. */ void setReplayModeEnabled(int enabled) {
    sReplayMode = enabled;
    if (enabled) {
        disableArenaEvent();
    } else {
        setArenaEventReplayFlag();
    }
}

extern char csReplayEndMsg[];
extern char csReplayStartMsg[];
#define sLogReplayStart  csReplayStartMsg /* "CSReplayStartReplayPlayback" */
#define sLogReplayEnd    csReplayEndMsg /* "CSReplayEndReplayPlayback" */
extern void Abend_Log(char *, ...);
#pragma scheduling invalid_target
/* Log that cutscene replay playback has started and set the in-playback flag. */
void startReplayPlayback(void) {
    Abend_Log(sLogReplayStart);
    sReplayPlayback = 1;
}
#pragma scheduling on
void endReplayPlayback(void) {
    /* Log that cutscene replay playback ended and clear the in-playback flag. */
    char *message;
    message = sLogReplayEnd;
    Abend_Log(message);
    sReplayPlayback = 0;
}

#pragma scheduling on
/* Return nonzero while replay mode is active (replay-mode flag set). */
/* Return nonzero while replay mode is active (replay-mode flag set). */ int isReplayModeActive(void) {
    return *(unsigned char *)&sReplayMode != 0;
}

/* Return nonzero while cutscene replay playback is in progress. */
/* Return nonzero while cutscene replay playback is in progress. */ int isReplayPlayback(void) {
    return *(unsigned char *)&sReplayPlayback != 0;
}

