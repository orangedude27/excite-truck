// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The carstate configuration block embedded in the game context at +0x3F8:
 * how many vehicles follow, then that many vehicle numbers. */
typedef struct {
    char pad[0x24];
    int vehicleCount;   /* 0x24 */
    int vehicleIds[1];  /* 0x28 */
} CarStateConfig;

/* createCarStateTableThunk is a tail-call thunk for createCarStateTable, which allocates and clears
 * the carstate ("cs_block") table in gCarStateTable. */
extern void createCarStateTableThunk(int *, int);

/* CarStateInit: build the carstate table from the counted vehicle array in
 * `config`.  The first argument (the game context) is unused. */
void setupVehicleIds(void *context, CarStateConfig *config) {
    /* CarStateInit: build the carstate table from the counted vehicle array in `config`; the game context is unused. */
    createCarStateTableThunk(config->vehicleIds, config->vehicleCount);
}

/* freeCarStateTableThunk is a tail-call thunk for freeCarStateTable, which frees the "cs_block"
 * held in gCarStateTable and clears the pointer. */
extern void freeCarStateTableThunk(void);

/* CarStateFree: release the current carstate allocation. */
/* CarStateFree: tail-call wrapper that frees the current carstate allocation (frees the "cs_block" in gCarStateTable and clears the pointer). */ void freeVehicleIds(void) {
    freeCarStateTableThunk();
}

