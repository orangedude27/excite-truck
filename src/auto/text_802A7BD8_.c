// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* No-op per-entry constructor for the 8-entry, 0xC4-byte pool set up at
 * particleEffectEntryPool by the initWeatherParticleStatics module initialiser; entries need no
 * initialisation in this build. */
/* Empty per-element constructor passed to constructArrayElements by initWeatherParticleStatics for the 8-entry 0xC4-byte particle-effect entry pool at particleEffectEntryPool; entries start zeroed and are filled in by the spawn paths, so there is nothing to initialise. */ void noopParticleEffectEntryCtor(void) {
}

/* No-op "add item to collection" hook called by exportSceneCallbackEntries for each item it
 * collects; this build ignores both and returns the collection unchanged. */
/* No-op "add entry to scene callback collection" hook called by exportSceneCallbackEntries; ignores both args and returns the collection unchanged. */ int noopSceneEntryAdd(int collection, int item) {
    return collection;
}

