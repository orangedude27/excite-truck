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

void resetCarTableRecord(int index);
/* Reset all four 0xA0-byte records in the global table to their defaults by
 * initializing each one in turn. */
void resetAllCarTableRecords(void) {
#define InitEntry resetCarTableRecord
    int index;

    index = 0;
    do {
        InitEntry(index);
        index += 1;
    } while (index < 4);
#undef InitEntry
}

/* No-op second-stage alarm handler: invoked by the alarm callback runAlarmHandlerStages
 * with the result of alarmHandlerFirstStage; this build leaves it empty. */
/* No-op second-stage alarm handler: runAlarmHandlerStages invokes it with the first stage's result; empty in this build. */ void alarmHandlerSecondStage(void) {}
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Reset one car's 0xA0-byte record in gCarRecordTable: clear its name and set
 * all four parameter groups to their default floats. */
void resetCarTableRecord(int index) {
    CarTableRecord *record = (CarTableRecord *)(gCarRecordTable + index * 0xA0);
    record->name[0] = 0;
    record->group[0][2] = lbl_805640D8;
    record->group[0][1] = lbl_805640D8;
    record->group[0][0] = lbl_805640D8;
    record->group[0][5] = lbl_805640DC;
    record->group[0][4] = lbl_805640DC;
    record->group[0][3] = lbl_805640DC;
    record->group[0][6] = lbl_805640E0;
    record->group[0][7] = lbl_805640E4;
    record->group[1][2] = lbl_805640D8;
    record->group[1][1] = lbl_805640D8;
    record->group[1][0] = lbl_805640D8;
    record->group[1][5] = lbl_805640DC;
    record->group[1][4] = lbl_805640DC;
    record->group[1][3] = lbl_805640DC;
    record->group[1][6] = lbl_805640E0;
    record->group[1][7] = lbl_805640E4;
    record->group[2][2] = lbl_805640D8;
    record->group[2][1] = lbl_805640D8;
    record->group[2][0] = lbl_805640D8;
    record->group[2][5] = lbl_805640DC;
    record->group[2][4] = lbl_805640DC;
    record->group[2][3] = lbl_805640DC;
    record->group[2][6] = lbl_805640E0;
    record->group[2][7] = lbl_805640E4;
    record->group[3][2] = lbl_805640D8;
    record->group[3][1] = lbl_805640D8;
    record->group[3][0] = lbl_805640D8;
    record->group[3][5] = lbl_805640DC;
    record->group[3][4] = lbl_805640DC;
    record->group[3][3] = lbl_805640DC;
    record->group[3][6] = lbl_805640E0;
    record->group[3][7] = lbl_805640E4;
}
#pragma pop
