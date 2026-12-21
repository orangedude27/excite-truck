// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
extern void *gCarStateTable;
extern s32 gCarStateCount;
extern void freeNewArrayBlock(s32);
extern void *operatorNewArray(s32, const char *);
extern void initCarStateEntries(void);
extern void initCarStateEntryFields();
extern void Abend_Log(const char *, ...);
extern char lbl_80347818[];
extern char lbl_80347824[];
extern void *memset(void *, int, u32);

/* One vehicle's entry in the carstate table (the "cs_block" allocation this file
   keeps in gCarStateTable, gCarStateCount entries): the vehicle number it belongs to
   and the state block that follows it, which initCarStateEntryFields() initializes. */
typedef struct {
    s32             vehicleId;      /* 0x000: vehicle number */
    unsigned char   state[0x2B4];   /* 0x004: the state block */
} CarStateEntry;                    /* 0x2B8 */
#pragma opt_propagation off
void initCarStateEntryFields(arg0)
void *arg0;
{
    extern f32 lbl_805640F0;
    register unsigned char *p asm("r3");
    register int offset asm("r4");
    register int count asm("r0");
    f32 value;

    memset(arg0, 0, 0x2B4);
    value = lbl_805640F0;
    offset = 0;
    *(s32 *)((char *)arg0 + 0x298) = 0;
    *(f32 *)((char *)arg0 + 0x290) = value;
    p = (unsigned char *)arg0;
    for (count = 10; count != 0; --count) {
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p[4] = 0x80;
        p[5] = 0x80;
        p[6] = 0x80;
        p[8] = 0x80;
        p[9] = 0x80;
        p[10] = 0x80;
        p[12] = 0x80;
        p[13] = 0x80;
        p[14] = 0x80;
        p[16] = 0x80;
        p[17] = 0x80;
        p[18] = 0x80;
        p[20] = 0x80;
        p[21] = 0x80;
        p[22] = 0x80;
        p[24] = 0x80;
        p[25] = 0x80;
        p[26] = 0x80;
        p[28] = 0x80;
        p[29] = 0x80;
        p[30] = 0x80;
        p[32] = 0x80;
        p[33] = 0x80;
        p[34] = 0x80;
        p[36] = 0x80;
        p[37] = 0x80;
        p[38] = 0x80;
        p[40] = 0x80;
        p[41] = 0x80;
        p[42] = 0x80;
        p[44] = 0x80;
        p[45] = 0x80;
        p[46] = 0x80;
        p[48] = 0x80;
        p[49] = 0x80;
        p[50] = 0x80;
        p[52] = 0x80;
        p[53] = 0x80;
        p[54] = 0x80;
        p[56] = 0x80;
        p[57] = 0x80;
        p[58] = 0x80;
        p[60] = 0x80;
        p[61] = 0x80;
        p[62] = 0x80;
        p += 0x40;
        offset += 0x10;
    }
    *(f32 *)((char *)arg0 + 0x294) = value;
    p = (unsigned char *)arg0 + (offset << 2);
    p[0] = 0x80;
    p[1] = 0x80;
    p[2] = 0x80;
    p[4] = 0x80;
    p[5] = 0x80;
    p[6] = 0x80;
    p[8] = 0x80;
    p[9] = 0x80;
    p[10] = 0x80;
    p[12] = 0x80;
    p[13] = 0x80;
    p[14] = 0x80;
}
#pragma opt_propagation reset
/* Initialize every CarStateEntry in gCarStateTable by clearing and filling its fields (skipping the vehicleId word at offset 0). */ void initCarStateEntries(void) {
    /* Call initCarStateEntryFields for each 0x2B8-byte entry in the array at gCarStateTable
     * (count gCarStateCount), passing a pointer 4 bytes into each entry. */
    s32 byteOffset;
    s32 i;
    byteOffset = 0;
    i = 0;
    goto check;
loop:
    initCarStateEntryFields((char *)gCarStateTable + byteOffset + 4);
    byteOffset += 0x2B8;
    i++;
check:
    if (i < gCarStateCount) goto loop;
}

#pragma push
#pragma scheduling invalid_target
#pragma inline_depth(0)
/* Allocate the carstate ("cs_block") table for vehicleCount vehicles, tag each 0x2B8-byte entry with its vehicle number, then initialize every entry's state block. */ void createCarStateTable(s32 *vehicleIds, s32 vehicleCount) {
    /* Allocate and clear the carstate table: one 0x2B8 byte entry per vehicle,
     * tagged with its vehicle number, then initialize each entry's state block. */
    s32 entryOffset;
    s32 index;
    char *entry;
    s32 vehicleId;

    gCarStateCount = vehicleCount;
    gCarStateTable = operatorNewArray(vehicleCount * 0x2B8, lbl_80347818);
    index = 0;
    entryOffset = 0;
    for (; index < gCarStateCount; entryOffset += 0x2B8, vehicleIds++, index++) {
        entry = (char *)gCarStateTable + entryOffset;
        memset(entry, 0, 0x2B8);
        vehicleId = *vehicleIds;
        ((CarStateEntry *)entry)->vehicleId = vehicleId;
    }
    initCarStateEntries();
}
#pragma pop
/* Free the "cs_block" carstate table back to the ring-buffer heap and clear the global. */ void freeCarStateTable(void) {
    // Free the carstate block ("cs_block") held in gCarStateTable back to the
    // ring-buffer heap via freeNewArrayBlock, then clear the global pointer.
    freeNewArrayBlock((s32)gCarStateTable);
    gCarStateTable = 0;
}

#pragma scheduling invalid_target
/* Return the carstate entry for this vehicle number, or NULL (after logging an
 * abend) when the vehicle is not in the table. */
CarStateEntry *findCarStateEntry(s32 vehicleId) {
    CarStateEntry *entry;
    CarStateEntry *base;
    s32 count;
    s32 i;

    i = 0;
    count = gCarStateCount;
    base = (CarStateEntry *)gCarStateTable;
    entry = base;
    for (; i < count; entry++, ++i) {
        if (vehicleId == entry->vehicleId)
            return base + i;
    }
    Abend_Log(lbl_80347824, vehicleId);
    return 0;
}
#pragma scheduling reset
/* Returns the fade-level float at +0x294 of a carstate entry: carStateFadeColors re-blends the palette toward grey by this value's bound, and updateCarColorFade tests it against random thresholds. */
f32 getCarStateFadeLevel(void *entry) {
    return *(f32 *)((char *)entry + 0x294);
}

extern f32 lbl_805640F0;
extern f32 lbl_805640F4;
extern f32 lbl_805640F0;
#pragma opt_propagation off
unsigned char lerpByteClamped(u32 from, u32 to, f32 weight) {
    extern f32 lbl_805640F0;
    extern f32 lbl_805640F4;
#define sZero lbl_805640F0              /* 0.0f */
#define sHalf lbl_805640F4              /* 0.5f */
    /* Interpolate two byte values by weight, bias by +/-0.5 to round to the
       nearest integer, then clamp that integer to [0,255] and return it as a byte. */
    s32 nonNegative;
    s32 rounded;
    f32 adjusted;
    if (((f32)from + (weight * ((f32)to - (f32)from))) < sZero) {
        adjusted = ((f32)from + (weight * ((f32)to - (f32)from))) - sHalf;
    } else {
        adjusted = sHalf + ((f32)from + (weight * ((f32)to - (f32)from)));
    }
    rounded = (s32)adjusted;
    nonNegative = rounded & ((-rounded & ~rounded) >> 31);
    return (unsigned char)((nonNegative < 0xFF) ? nonNegative : 0xFF);
#undef sZero
#undef sHalf
}
#pragma opt_propagation reset
extern unsigned char lerpByteClamped(unsigned int, unsigned int, float);
extern float lbl_80564100, lbl_80564104;
#pragma dont_inline on
#pragma processor 603
#pragma scheduling invalid_target
/* Car state: re-blend the car's 0xA4-entry palette (4 bytes per entry, at the start of
 * the state block) toward grey using (1 - level/end) as the weight, where level is first
 * raised to at least end - amount (end has a 0.001 floor). The clamped level is stored in
 * the entry's +0x294 float, the +0x298 word and the eighteen trailing bytes are cleared. */
void carStateFadeColors(void *entry, float amount) {
    unsigned char *p;
    unsigned char *palette;
    float level;
    float end;
    float floorLevel;
    float weight;
    int i;

    palette = (unsigned char *)entry + 4;
    end = *(float *)((unsigned char *)entry + 0x294);
    level = *(float *)((unsigned char *)entry + 0x298);
    floorLevel = end - amount;
    level = level > floorLevel ? level : floorLevel;
    end = end > lbl_80564100 ? end : lbl_80564100;
    weight = lbl_80564104 - level / end;
    *(float *)(palette + 0x290) = level;
    p = palette;
    *(int *)(palette + 0x298) = 0;
    for (i = 0; i < 0xA4; i++, p += 4) {
        p[0] = lerpByteClamped(p[0], 0x80, weight);
        p[1] = lerpByteClamped(p[1], 0x80, weight);
        p[2] = lerpByteClamped(p[2], 0x80, weight);
        p[3] = lerpByteClamped(p[3], 0, weight);
    }
    palette[0x2A0] = 0;
    palette[0x2A1] = 0;
    palette[0x2A2] = 0;
    palette[0x2A3] = 0;
    palette[0x2A4] = 0;
    palette[0x2A5] = 0;
    palette[0x2A6] = 0;
    palette[0x2A7] = 0;
    palette[0x2A8] = 0;
    palette[0x2A9] = 0;
    palette[0x2AA] = 0;
    palette[0x2AB] = 0;
    palette[0x2AC] = 0;
    palette[0x2AD] = 0;
    palette[0x2AE] = 0;
    palette[0x2AF] = 0;
    palette[0x2B0] = 0;
    palette[0x2B1] = 0;
}
#pragma push
#pragma optimize_for_size on
/* Copy a carstate entry's state block into a packed car-state buffer (the
 * inverse of CarStateCopyIn). The state starts four bytes into the entry (past
 * its vehicleId), so bytes/floats/words are read 4 bytes further into the
 * entry than they are written to the buffer. */
/* Pack a carstate entry's state block (starting 4 bytes past vehicleId) into a tightly packed buffer; inverse of CarStateCopyIn. */ void CarStateCopyOut(unsigned char *entry, unsigned char *buffer) {
    unsigned char secondByte = entry[5];
    unsigned char firstByte;
    unsigned char *readPtr;
    unsigned char *writePtr;
    int i;

    writePtr = buffer - 1;
    readPtr = entry + 3;
    for (i = 0; i < 0x148; i++) {
        firstByte = readPtr[1];
        secondByte = *(readPtr += 2);
        writePtr[1] = firstByte;
        *(writePtr += 2) = secondByte;
    }

    *(f32 *)(buffer + 0x290) = *(f32 *)(entry + 0x294);
    *(f32 *)(buffer + 0x294) = *(f32 *)(entry + 0x298);
    *(s32 *)(buffer + 0x298) = *(s32 *)(entry + 0x29C);
    *(s32 *)(buffer + 0x29C) = *(s32 *)(entry + 0x2A0);
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2A4];
        unsigned char odd = p[0x2A5];
        buffer[0x2A0] = even;
        buffer[0x2A1] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2A6];
        unsigned char odd = p[0x2A7];
        buffer[0x2A2] = even;
        buffer[0x2A3] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2A8];
        unsigned char odd = p[0x2A9];
        buffer[0x2A4] = even;
        buffer[0x2A5] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2AA];
        unsigned char odd = p[0x2AB];
        buffer[0x2A6] = even;
        buffer[0x2A7] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2AC];
        unsigned char odd = p[0x2AD];
        buffer[0x2A8] = even;
        buffer[0x2A9] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2AE];
        unsigned char odd = p[0x2AF];
        buffer[0x2AA] = even;
        buffer[0x2AB] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2B0];
        unsigned char odd = p[0x2B1];
        buffer[0x2AC] = even;
        buffer[0x2AD] = odd;
    }
    {
        volatile unsigned char *p = entry;
        unsigned char even = p[0x2B2];
        unsigned char odd = p[0x2B3];
        buffer[0x2AE] = even;
        buffer[0x2AF] = odd;
    }
    buffer[0x2B0] = entry[0x2B4];
    buffer[0x2B1] = entry[0x2B5];
}
#pragma opt_unroll_loops off
/* Copy a packed car-state buffer into a carstate entry's state
 * block (the inverse of CarStateCopyOut). The state starts four bytes into the entry
 * (past its vehicleId), so every byte/float/word is written 4 bytes further into
 * the entry than it is read from the buffer. */
void CarStateCopyIn(unsigned char *entry, unsigned char *buffer) {
    unsigned char secondByte, firstByte;
    unsigned char *src, *dst;
    int i;
    dst = entry + 3;
    src = buffer - 1;

    for (i = 0; i < 0x148; i++) {
        firstByte = src[1];
        secondByte = *(src += 2);
        dst[1] = firstByte;
        *(dst += 2) = secondByte;
    }

    *(f32 *)(entry + 0x294) = *(f32 *)(buffer + 0x290);
    *(f32 *)(entry + 0x298) = *(f32 *)(buffer + 0x294);
    *(s32 *)(entry + 0x29C) = *(s32 *)(buffer + 0x298);
    *(s32 *)(entry + 0x2A0) = *(s32 *)(buffer + 0x29C);
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2A0];
        unsigned char odd = p[0x2A1];
        entry[0x2A4] = even;
        entry[0x2A5] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2A2];
        unsigned char odd = p[0x2A3];
        entry[0x2A6] = even;
        entry[0x2A7] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2A4];
        unsigned char odd = p[0x2A5];
        entry[0x2A8] = even;
        entry[0x2A9] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2A6];
        unsigned char odd = p[0x2A7];
        entry[0x2AA] = even;
        entry[0x2AB] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2A8];
        unsigned char odd = p[0x2A9];
        entry[0x2AC] = even;
        entry[0x2AD] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2AA];
        unsigned char odd = p[0x2AB];
        entry[0x2AE] = even;
        entry[0x2AF] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2AC];
        unsigned char odd = p[0x2AD];
        entry[0x2B0] = even;
        entry[0x2B1] = odd;
    }
    {
        volatile unsigned char *p = buffer;
        unsigned char even = p[0x2AE];
        unsigned char odd = p[0x2AF];
        entry[0x2B2] = even;
        entry[0x2B3] = odd;
    }
    entry[0x2B4] = buffer[0x2B0];
    entry[0x2B5] = buffer[0x2B1];
}
/* Re-initialize an embedded car-state block in place by forwarding it to initCarStateEntryFields
   (tail call, no frame); used for the state block at +0x1E44 of a vehicle with no separate state. */
void initEmbeddedCarState(void *state) { initCarStateEntryFields(state); }

