// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void initLocalizedMessage(void *, void *);
extern int gNoSoundMessageDtorRecord;
extern char gNoSoundMessageRecord[];
extern char kNoSoundMessageName[];
void initNoSoundMessageModule(void) {
    /* __sinit_ thunk (registered in .ctors at 0x802ED380): hang this module's
     * static-destructor node (gNoSoundMessageDtorRecord) on the runtime's global chain via
     * fn_8000D838 (tag 0x31, head at gDtorChainHead), then bring up the
     * "Sound:NoSound" lazy-lookup handle record at gNoSoundMessageRecord: key = the name
     * string kNoSoundMessageName, cached handle = none,
     * token = ~current generation counter (cacheGeneration). */
    fn_8000D838(&gNoSoundMessageDtorRecord);
    initLocalizedMessage(gNoSoundMessageRecord, kNoSoundMessageName);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80209410_0)(void) = initNoSoundMessageModule;
#pragma force_active reset
