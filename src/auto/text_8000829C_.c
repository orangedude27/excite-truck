// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void fn_8000D838(void *);
void initLocalizedMessage();
extern unsigned char sExciteBetaRaceStrings[];
extern unsigned char sRaceMsgTable[];
extern unsigned int sRaceMsgDtorRecord;

const char *sRaceStrPad =
    "0123456789abcdef" "0123456789abcdef" "0123456789abcdef" "0123456789abcdef"
    "0123456789abcdef" "0123456789abcdef" "0123456789abcdef" "0123456789abcdef"
    "0123456789abcdef" "0123456789abcdef" "0123456789abcdef" "0123456789abcdef"
    "0123456789abcdef" "0123456789abcdef" "0123456789abcdef" "0123456789abcdef"
    "0123456789abcde";

static char sStrPad[0x110] = { 1 };
static char sStr0[0x14] = { 1 };
static char sStr1[0x14] = { 1 };
static char sStr2[0x14] = { 1 };
static char sStr3[0x14] = { 1 };
static char sStr4[0x18] = { 1 };
static char sStr5[0x14] = { 1 };
static char sStr6[0x18] = { 1 };
static char sStr7[0x18] = { 1 };
static char sStr8[0x18] = { 1 };
static char sStr9[0x14] = { 1 };
static char sStr10[0x14] = { 1 };
static char sStr11[0x14] = { 1 };

static int sRaceMsgState[5] = { 0 };
static unsigned char sRaceMsgPad[0x200 - 0x14] = { 0 };
static int sRaceMsg0[3] = { 0 };
static int sRaceMsg1[3] = { 0 };
static int sRaceMsg2[3] = { 0 };
static int sRaceMsg3[3] = { 0 };
static int sRaceMsg4[3] = { 0 };
static int sRaceMsg5[3] = { 0 };
static int sRaceMsg6[3] = { 0 };
static int sRaceMsg7[3] = { 0 };
static int sRaceMsg8[3] = { 0 };
static int sRaceMsg9[3] = { 0 };
static int sRaceMsg10[3] = { 0 };
static int sRaceMsg11[3] = { 0 };
#pragma push
#pragma scheduling 603
#pragma pool_data on
#pragma opt_propagation off
/* Unit .ctors initializer for the localized race-event message cache:
   registers the table's static-destructor record (sRaceMsgDtorRecord), clears
   the sRaceMsgTable header (entry count 0x7B) and seeds each message slot
   from the "excite_beta_race" string blob with initLocalizedMessage. */
void initRaceEventMessages(void) {
    fn_8000D838(&sRaceMsgDtorRecord);
    sRaceMsgState[1] = 0x7b;
    sRaceMsgState[0] = 0;
    sRaceMsgState[2] = 0;
    sRaceMsgState[3] = 0;
    sRaceMsgState[4] = 0;
    initLocalizedMessage(sRaceMsg0, sStr0);
    initLocalizedMessage(sRaceMsg1, sStr1);
    initLocalizedMessage(sRaceMsg2, sStr2);
    initLocalizedMessage(sRaceMsg3, sStr3);
    initLocalizedMessage(sRaceMsg4, sStr4);
    initLocalizedMessage(sRaceMsg5, sStr5);
    initLocalizedMessage(sRaceMsg6, sStr6);
    initLocalizedMessage(sRaceMsg7, sStr7);
    initLocalizedMessage(sRaceMsg8, sStr8);
    initLocalizedMessage(sRaceMsg9, sStr9);
    initLocalizedMessage(sRaceMsg10, sStr10);
    initLocalizedMessage(sRaceMsg11, sStr11);
}
#pragma pop
