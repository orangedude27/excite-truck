// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* initAllRngSlots seeds the seven RNG state blocks; initTocLibSubsystem initializes the
 * TOC/resource subsystem; shutdownResourceSystem tears it down; rngFrameEndHook is an empty
 * completion hook. */
extern void initAllRngSlots(void);
extern int initTocLibSubsystem(void);
extern void shutdownResourceSystem();
extern void rngFrameEndHook(void);

/* Startup step of AppMain: seed the seven RNG state blocks, then initialize the TOC/resource subsystem. */
/* Startup step of AppMain: seed the seven RNG state blocks (initAllRngSlots), then initialize the TOC/resource subsystem (initTocLibSubsystem). */ void initRandomAndResources(void) {
    initAllRngSlots();
    initTocLibSubsystem();
}

/* Shutdown step of AppMain: release the TOC/resource subsystem, then run its completion hook. */
/* Shutdown step of AppMain: release the TOC/resource subsystem (shutdownResourceSystem), then run the empty RNG end-of-frame hook. */ void shutdownRandomAndResources(void* alarm) {
    shutdownResourceSystem(alarm);
    rngFrameEndHook();
}

