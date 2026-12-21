// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Base hybrid timing interval in milliseconds (12000 ms); createHybrid scales it by a random factor when seeding the timing/limit globals. */
int getHybridTimingBaseMs(void)
{
    return 12000;
}
