// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Returns 0 with no side effects. Nothing in the game's code refers to it by
 * name, so its real role is unknown; if used at all it is as an always-succeeds
 * no-op installed through a function pointer. */
int alwaysSucceedCallback(void) {
    return 0;
}
