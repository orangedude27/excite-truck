// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Empty placeholder hook called during AI car-info construction, just before the catchup-status init (setupCatchupParams) and after createProxer; it currently does nothing. */ void initAiCatchupHook(void) {

}

extern void* getLeagueData(int);
extern float kGapBaseFloat;
extern float kGapPerTruckLengthFloat;
#pragma scheduling invalid_target
/* Returns the current AI league's length-derived gap: 0.305 + 0.5 * its truck length (carLength at +0x04). */
float getAIGapDistance(void) {
    return kGapBaseFloat + kGapPerTruckLengthFloat * ((float*)getLeagueData(-1))[1];
}
#pragma scheduling on
