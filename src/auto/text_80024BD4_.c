// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char __current_locale[];
#pragma scheduling invalid_target
/* mbtowc: tail-call the current locale's mbtowc hook (ctype_cmpts +0x20). */
/* MSL mbtowc: tail-call the current locale's mbtowc hook (ctype_cmpts +0x20). */ /* msize's mbtowc: tail-call the current locale's mbtowc hook (ctype_cmpts +0x20). */ int mbtowcLocale(short *pwc, const char *s, int n) {
    struct CtypeCmpts {
        char pad[0x20];
        int (*mbtowc)(short *, const char *, int);
    };
    struct Locale {
        char pad[0x38];
        struct CtypeCmpts *ctypeCmpts;
    };
    return ((struct Locale *)__current_locale)->ctypeCmpts->mbtowc(pwc, s, n);
}
#pragma scheduling on
/* mbtowc for the no-conversion locale: store the byte as a wide char and
 * return 1; 0 if s is null or the byte is NUL, -1 if n is 0. */
int mbtowcNoconv(short *pwc, unsigned char *s, int n) {
    if (s == 0) return 0;
    if (n == 0) return -1;
    if (pwc != 0) *pwc = *s;
    if ((signed char)*s == 0) return 0;
    return 1;
}

/* wctomb for the no-conversion locale: store the wide char as one byte and return 1, or 0 if s is null. */
int wctombNoconv(signed char *dest, signed char wideChar) {
    if (dest == 0) return 0;
    *dest = wideChar;
    return 1;
}

