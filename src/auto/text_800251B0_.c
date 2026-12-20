// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* MSL sign-of-double helper: return the sign bit (0x80000000 when negative, else 0). */
/* MSL sign-of-double helper: return the sign bit (0x80000000 when negative, else 0). */ int signbitd(double value) {
    union {
        double d;
        unsigned int words[2];
    } bits;
    bits.d = value;
    return bits.words[0] & 0x80000000;
}
