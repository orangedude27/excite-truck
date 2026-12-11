/* Car-record defaults from code that had no original source file: the four
 * 0xA0-byte car records of gCarRecordTable are initialized here. */

/* Table of four 0xA0-byte car-parameter records, indexed by carIndex. */
extern unsigned char gCarRecordTable[];

/* One 0xA0-byte car record: a 0x20-byte car name (initCarParameters copies it
 * from the racer object) followed by four 0x20-byte parameter groups of eight
 * floats each. */
typedef struct CarTableRecord {
    char name[0x20];       /* 0x00: the car's name */
    float group[4][8];     /* 0x20: the four parameter groups */
} CarTableRecord;

/* Default float values stored into every record's parameter groups: the first
 * three floats of a group, the next three, then the last two. */
extern float lbl_805640D8;  /* 287.556f */
extern float lbl_805640DC;  /* 1.0f */
extern float lbl_805640E0;  /* 25.0f */
extern float lbl_805640E4;  /* 35.0f */

void resetCarTableRecord(int arg0);
/* Reset all four 0xA0-byte records in the global table to their defaults by
 * initializing each one in turn. */
void fn_80279370(void) {
#define InitEntry resetCarTableRecord
    int index;

    index = 0;
    do {
        InitEntry(index);
        index += 1;
    } while (index < 4);
#undef InitEntry
}

/* No-op second-stage alarm handler: invoked by the alarm callback fn_80279488
 * with the result of fn_80279D3C; this build leaves it empty. */
void fn_802793AC(void) {}
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Initialize one 0xA0-byte entry in gCarRecordTable with default float values. */
void resetCarTableRecord(int index) {
    unsigned char *entry = gCarRecordTable + index * 0xA0;
    *(unsigned char *)(entry + 0x00) = 0;
    *(float *)(entry + 0x28) = lbl_805640D8;
    *(float *)(entry + 0x24) = lbl_805640D8;
    *(float *)(entry + 0x20) = lbl_805640D8;
    *(float *)(entry + 0x34) = lbl_805640DC;
    *(float *)(entry + 0x30) = lbl_805640DC;
    *(float *)(entry + 0x2C) = lbl_805640DC;
    *(float *)(entry + 0x38) = lbl_805640E0;
    *(float *)(entry + 0x3C) = lbl_805640E4;
    *(float *)(entry + 0x48) = lbl_805640D8;
    *(float *)(entry + 0x44) = lbl_805640D8;
    *(float *)(entry + 0x40) = lbl_805640D8;
    *(float *)(entry + 0x54) = lbl_805640DC;
    *(float *)(entry + 0x50) = lbl_805640DC;
    *(float *)(entry + 0x4C) = lbl_805640DC;
    *(float *)(entry + 0x58) = lbl_805640E0;
    *(float *)(entry + 0x5C) = lbl_805640E4;
    *(float *)(entry + 0x68) = lbl_805640D8;
    *(float *)(entry + 0x64) = lbl_805640D8;
    *(float *)(entry + 0x60) = lbl_805640D8;
    *(float *)(entry + 0x74) = lbl_805640DC;
    *(float *)(entry + 0x70) = lbl_805640DC;
    *(float *)(entry + 0x6C) = lbl_805640DC;
    *(float *)(entry + 0x78) = lbl_805640E0;
    *(float *)(entry + 0x7C) = lbl_805640E4;
    *(float *)(entry + 0x88) = lbl_805640D8;
    *(float *)(entry + 0x84) = lbl_805640D8;
    *(float *)(entry + 0x80) = lbl_805640D8;
    *(float *)(entry + 0x94) = lbl_805640DC;
    *(float *)(entry + 0x90) = lbl_805640DC;
    *(float *)(entry + 0x8C) = lbl_805640DC;
    *(float *)(entry + 0x98) = lbl_805640E0;
    *(float *)(entry + 0x9C) = lbl_805640E4;
}
#pragma pop
