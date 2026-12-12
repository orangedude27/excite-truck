// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The game's base64 alphabet is "abcdefghijklmnopqrstuvwxyz"
 * "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,." (gBase64Alphabet, 64 characters).
 * base64CharValue builds the reverse table once and hands out the 6-bit value of
 * a character, 0xFF for one the alphabet does not hold. */
extern unsigned char gBase64TableReady;          /* set until the table is built */
extern unsigned char gBase64DecodeTable[];        /* character -> 6-bit value */
extern signed char gBase64Alphabet[];          /* the alphabet itself */
extern int memset(void *, int, unsigned int);
/* base64CharValue: the 6-bit value of a base64 character, building the reverse of
 * the alphabet above on the first call. */
#pragma scheduling 603
#pragma dont_inline on
unsigned char base64CharValue(signed char arg0) {
    int i;
    if (gBase64TableReady != 0) {
        gBase64TableReady = 0;
        memset(gBase64DecodeTable, 0xFF, 0x100);
        for (i = 0; i < 64; i++) {
            gBase64DecodeTable[gBase64Alphabet[i]] = i;
        }
    }
    return gBase64DecodeTable[arg0];
}

/* Decodes one block of four base64 characters into the 24 bits they hold, six
 * bits to a character; returns 0xFF000000 if the block holds a character the
 * alphabet does not (base64CharValue answers 0xFF for those). */
/* Decode one base64 block of four characters into the 24 bits they carry, six bits each; returns 0xFF000000 as soon as a character is outside the alphabet (base64CharValue answers 0xFF for those). */ int decodeBase64Block(unsigned char *block) {
    unsigned char *cursor = block;
    int accumulator = 0;
    int charIndex = 0;
    do {
        unsigned char value;
        accumulator <<= 6;
        value = base64CharValue((signed char)*cursor);
        if (!(value & 0xC0)) {
            accumulator |= value;
        } else {
            accumulator = 0xFF000000;
            break;
        }
        charIndex++;
        cursor++;
    } while (charIndex < 4);
    return accumulator;
}

extern int strlen(const char *);
extern int decodeBase64Block(unsigned char *);
#pragma use_lmw_stmw off
/* Decode a base64-like string (length must be a multiple of 4) into bytes; return 1 on success, 0 on bad length or an invalid character. */ int decodeBase64(unsigned char *decodedBytes, int maxDecodedBytes, unsigned char *encodedText) {
    /* Decodes a base64-like string (length multiple of 4) into bytes, returning 1 on success or 0 on bad length/invalid chars. */
    int encodedLen = strlen((const char *)encodedText);
    int ok = 1;
    if (encodedLen & 3) return 0;
    {
        int inputPos = 0;
        int outputPos = 0;
        while (inputPos < encodedLen && outputPos < maxDecodedBytes) {
            int decodedBlock = decodeBase64Block(encodedText + inputPos);
            if (!(decodedBlock & 0xFF000000)) {
                int shift = 16;
                while (outputPos < maxDecodedBytes && shift >= 0) {
                    decodedBytes[outputPos] = (unsigned int)decodedBlock >> shift;
                    shift -= 8;
                    outputPos++;
                }
            } else {
                ok = 0;
                break;
            }
            inputPos += 4;
        }
    }
    return ok;
}
#pragma use_lmw_stmw on
