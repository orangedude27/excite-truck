// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void fn_8000D838(void *);
void initLocalizedMessage();
extern unsigned char sExciteBetaRaceStrings[];
extern unsigned char sRaceMsgTable[];
extern unsigned int sRaceMsgDtorRecord;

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
    register int *src = (int *)sExciteBetaRaceStrings;
    register int *dst = (int *)sRaceMsgTable;
    fn_8000D838(&sRaceMsgDtorRecord);
    dst[1] = 0x7b;
    dst[0] = 0;
    dst[2] = 0;
    dst[3] = 0;
    dst[4] = 0;
    initLocalizedMessage(dst + 0x80, ((int *)sExciteBetaRaceStrings) + 0x44, dst);
    initLocalizedMessage(dst + 0x83, src + 0x49);
    initLocalizedMessage(dst + 0x86, src + 0x4E);
    initLocalizedMessage(dst + 0x89, src + 0x53);
    initLocalizedMessage(dst + 0x8C, src + 0x58);
    initLocalizedMessage(dst + 0x8F, src + 0x5E);
    initLocalizedMessage(dst + 0x92, src + 0x63);
    initLocalizedMessage(dst + 0x95, src + 0x69);
    initLocalizedMessage(dst + 0x98, src + 0x6F);
    initLocalizedMessage(dst + 0x9B, src + 0x75);
    initLocalizedMessage(dst + 0x9E, src + 0x7A);
    initLocalizedMessage(dst + 0xA1, src + 0x7F);
}
#pragma pop
