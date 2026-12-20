// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* No-op callback: returns 0 and has no side effects, so any caller that
   installs it through a function pointer always sees success. */
int alwaysSucceedCallback(void) {
    return 0;
}
