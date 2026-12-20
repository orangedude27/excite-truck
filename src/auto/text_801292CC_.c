// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int gCurrentStreamBankId; /* id of the currently loaded stream bank */
extern float lbl_80561238, lbl_8056123C, lbl_80561240; /* full/half/mute mix levels */
extern char lbl_8032A588[0x14], lbl_80559978; /* "SpuQueueLoadBank!" and "%s.bnk" */
extern char sUnloadBankLog[]; /* "SpuQueueUnloadBank!" */
extern int unloadStrmBankEx(int,int,int);
extern int StrmBank_SetLevel(float);
extern int Abend_Log(const char *, ...);
extern int unloadStrmBank(int);
extern int strmLoadBank(const char *);
extern int sprintf(char *, const char *, ...);
#define spuLogPrint Abend_Log
#define gLoadBankLog lbl_8032A588 /* "SpuQueueLoadBank!" */
#define gUnloadBankLog sUnloadBankLog /* "SpuQueueUnloadBank!" */
#define sBankFileNameFmt lbl_80559978 /* "%s.bnk" */
#define spuUnloadBank unloadStrmBank
#define gLoadedBankId gCurrentStreamBankId
#pragma scheduling invalid_target
/* Loads a sound bank by id: logs the operation, formats "<id>.bnk", and stores the loaded bank handle. */
/* Load a streamed sound bank by id: log the request, format the bank's "<id>.bnk" file name, and store the bank handle strmLoadBank returns. */ void loadStreamBankById(int bankId) {
    char fileName[24];
    spuLogPrint((const char *)(void *)&gLoadBankLog);
    sprintf(fileName, (const char *)(void *)&sBankFileNameFmt, bankId);
    gLoadedBankId = strmLoadBank(fileName);
}
#pragma scheduling on

void unloadStreamBank(void) {
    /* Unload the currently loaded stream bank ("SpuQueueUnloadBank!"): log the
       unload, hand the bank handle to the stream-bank manager, then clear it. */
    spuLogPrint(gUnloadBankLog);
    spuUnloadBank(gLoadedBankId);
    gLoadedBankId = 0;
}

/* Unload the currently loaded stream bank: hand its handle to the stream-bank
   manager's unload routine, forwarding the bank id and flags. */
/* Unload the currently loaded stream bank, forwarding the requested bank id and flags to unloadStrmBankEx. */ void unloadCurrentStreamBank(int newBankId, int unloadFlags) { unloadStrmBankEx(gLoadedBankId, newBankId, unloadFlags); }

/* These level constants are fed to the stream manager's per-channel level setter (f24). */
#define FULL_LEVEL lbl_80561238 /* 1.0f */
#define HALF_LEVEL lbl_8056123C /* 0.5f */
#define MUTE_LEVEL lbl_80561240 /* 0.0f */
#define setStreamBankLevel StrmBank_SetLevel

/* Set a stream-bank channel's mix level: channel 1 uses full scale and channel 0
 * half scale, unless the enable flag is clear, which mutes the channel. */
/* Set a stream-bank channel's mix level: channel 1 gets full scale, any other channel half scale; the level is muted when `enabled` is clear. */ void setStreamBankChannelLevel(int channelId, int enabled) {
    float level;
    if (channelId == 1)
        level = FULL_LEVEL;
    else
        level = HALF_LEVEL;
    setStreamBankLevel(enabled != 0 ? level : MUTE_LEVEL);
}

