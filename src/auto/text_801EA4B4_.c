// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Tail-call thunks for the carstate routines in another unit. */
extern void createCarStateTable();  /* allocate/clear/seed the table */
extern void freeCarStateTable(void); /* free the table and clear its pointer */

/* Forward to the carstate table setup (createCarStateTable). */
/* Thunk: tail-call createCarStateTable to allocate and seed the carstate table. */ void createCarStateTableThunk(void) {
    createCarStateTable();
}

/* Forward to carstate teardown: freeCarStateTable frees the table. */
/* Thunk that tail-calls freeCarStateTable to free the "cs_block" carstate table. */ void freeCarStateTableThunk(void) {
    freeCarStateTable();
}

