// Code of main that had no source file yet: decomp.wtf gave it this one.
    // split_file divides it into the game's real files (file_status shows its range).
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

/* The seven AI driving values a track section can tune. The names in the comments are the
   keys they are read under in the track's "exception" container (see buildAiExceptionList). */
typedef struct AiParams {
    f32 onT;             /* "on_t": time the driver blends towards these values over */
    f32 moveout;         /* "moveout" */
    f32 passout;         /* "passout" */
    f32 pushSensitivity; /* "push_sensitivity" */
    f32 lookahead;       /* "lookahead_f" */
    f32 checks;          /* "checks" */
    f32 landing;         /* "landing_f" */
} AiParams;

/* One "AIException" entry (0x28 bytes): the parameters to drive with while the car's
   longitudinal track position is between onLon and offLon; entries form a list. */
typedef struct AiException {
    f32 onLon;                /* "on_lon":  start of the section this entry covers */
    f32 offLon;               /* "off_lon": end of the section this entry covers */
    AiParams params;          /* +0x08 */
    struct AiException *next; /* +0x24 */
} AiException;

/* The track's "exception" settings: default parameters plus the parsed AIException list
   (most recently read entry first). */
typedef struct AiExceptionConfig {
    AiException *list; /* +0x00 */
    AiParams params;   /* +0x04 defaults, used when no entry covers the position */
} AiExceptionConfig;

#pragma push
#pragma cplusplus on
struct Entry {
    virtual const char *GetName();
    virtual void _0C();
    virtual void _10();
    virtual void _14();
    virtual void _18();
    virtual void _1C();
    virtual void _20();
    virtual f32 GetFloat(const void *);
    virtual f32 GetFloatDef(const void *, f32);
};

struct Container {
    virtual void _00();
    virtual void _04();
    virtual void _08();
    virtual void _0C();
    virtual void _10();
    virtual void _14();
    virtual void _18();
    virtual void _1C();
    virtual void _20();
    virtual void _24();
    virtual void _28();
    virtual void _2C();
    virtual void _30();
    virtual void _34();
    virtual void _38();
    virtual void _3C();
    virtual void _40();
    virtual void _44();
    virtual void _48();
    virtual void _4C();
    virtual void _50();
    virtual void _54();
    virtual Entry *GetEntry(int);
};
#pragma pop

void *operatorNew(unsigned int, const void *);   /* alloc of that size, tagged with this string */
void *fn_80128668();                             /* free */
int stricmp(const char *, const char *);
void Abend_Log(const char *, ...);             /* log */
extern f32 sAiKeyStrings[]; /* "pushpass_factor", "moveout_factor", "push_sensitivity", "exception",
                               "AIException", "lookahead_f", "landing_f", "ai: track has %d ai-exception%s" */
/* Offsets of those keys in the string block above. */
#define AI_KEY_PUSHPASS_FACTOR  0x00 /* "pushpass_factor" -- read into params.passout */
#define AI_KEY_MOVEOUT_FACTOR   0x10 /* "moveout_factor" */
#define AI_KEY_PUSH_SENSITIVITY 0x20 /* "push_sensitivity" */
#define AI_KEY_EXCEPTION        0x34 /* "exception" -- the entry name the parser accepts */
#define AI_EXCEPTION_TAG        0x40 /* "AIException" -- heap tag the nodes are allocated under */
#define AI_KEY_LOOKAHEAD_F      0x4C /* "lookahead_f" */
#define AI_KEY_LANDING_F        0x58 /* "landing_f" */
#define AI_FMT_EXCEPTIONS       0x68 /* "ai: track has %d ai-exception%s" */

/* The same kind of keys, held in small data instead of that block. */
#define AI_KEY_CHECKS           (&lbl_80559C60) /* "checks" */
#define AI_KEY_ON_LON           (&lbl_80559C68) /* "on_lon" */
#define AI_KEY_OFF_LON          (&lbl_80559C70) /* "off_lon" */
#define AI_KEY_ON_T             (&lbl_80559C78) /* "on_t" */
#define AI_KEY_MOVEOUT          (&lbl_80559C80) /* "moveout" */
#define AI_KEY_PASSOUT          (&lbl_80559C88) /* "passout" */
#define AI_PLURAL_S             (&lbl_80559C90) /* "s" -- for the log message above */
#define AI_PLURAL_NONE          (&lbl_80559C94) /* "" */

extern f32 lbl_80559C60;    /* "checks" -- a key string */
extern char lbl_80559C68;   /* "on_lon" */
extern char lbl_80559C70;   /* "off_lon" */
extern char lbl_80559C78;   /* "on_t" */
extern char lbl_80559C80;   /* "moveout" */
extern char lbl_80559C88;   /* "passout" */
extern char lbl_80559C90;   /* "s" -- plural for the log message above */
extern char lbl_80559C94;   /* "" */
extern f32 lbl_80561418, lbl_8056141C, lbl_80561420; /* default parameter values */
#define AI_DEFAULT_ONE          lbl_80561418 /* 1.0 -- default of every factor */
#define AI_DEFAULT_CHECKS       lbl_8056141C /* 10.0 */
#define AI_DEFAULT_ON_T         lbl_80561420 /* 3.0 */
extern f32 lbl_80561424, lbl_80561428, lbl_8056142C; /* track max, track min and blend time for a section wrapping the end */
#define AI_LON_MAX              lbl_80561424 /* 10000.0 -- end of a wrapping entry's section */
#define AI_LON_MIN              lbl_80561428 /* 0.0 -- start of that section */
#define AI_WRAP_ON_T            lbl_8056142C /* 0.1 -- blend time given to it */
f32 getAiConfigFloat(f32 *, f32);                     /* value set for this key, or the default */

#pragma scheduling on
void *initLineBlocks(void *arg0) {
    /* Key strings live in .data here (section-anchor pooling); keep as arrays. */
    static char sPushPassFactor[] = "pushpass_factor";
    static char sMoveoutFactor[] = "moveout_factor";
    static char sPushSensitivity[] = "push_sensitivity";
    AiExceptionConfig *cfg = (AiExceptionConfig *)arg0;
    cfg->params.passout = ((f32 (*)(const char *, f32))getAiConfigFloat)(sPushPassFactor, 1.0f);
    cfg->params.moveout = ((f32 (*)(const char *, f32))getAiConfigFloat)(sMoveoutFactor, 1.0f);
    cfg->params.pushSensitivity = ((f32 (*)(const char *, f32))getAiConfigFloat)(sPushSensitivity, 1.0f);
    cfg->params.checks = ((f32 (*)(const char *, f32))getAiConfigFloat)((const char *)&lbl_80559C60, 10.0f);
    cfg->params.lookahead = 1.0f;
    cfg->params.landing = 1.0f;
    cfg->params.onT = 3.0f;
    cfg->list = 0;
    return cfg;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Builds the track's AI-exception list from a resource container (the "exceptions" section a
   LineInfo is loaded with): every entry named "exception" becomes an AiException node holding
   the longitudinal range it applies over and the seven driving values it changes, each falling
   back to the config's default when the entry omits it, and is pushed on config->list. An entry
   whose on_lon is past its off_lon wraps the end of the track, so a twin node is pushed for the
   other end, covering [0, off_lon] with a short blend time. Logs how many were found.
   The third argument's incoming value is ignored: it becomes the entry counter. */
extern "C" void buildAiExceptionList(AiExceptionConfig *aiConfig, struct Container *exceptionContainer, int entryCount) {
    #pragma scheduling invalid_target
    const char *keys = (const char *)sAiKeyStrings;
    if (exceptionContainer != 0) {
        f32 wrapOnT;
        f32 minLon;
        f32 maxLon;
        struct Entry *entry;

        maxLon = AI_LON_MAX;
        entryCount = 0;
        minLon = AI_LON_MIN;
        wrapOnT = AI_WRAP_ON_T;

        for (; (entry = exceptionContainer->GetEntry(entryCount)) != 0; entryCount++) {
            if (stricmp(entry->GetName(), keys + AI_KEY_EXCEPTION) == 0) {
                AiException &node = *(AiException *)operatorNew(sizeof(AiException), keys + AI_EXCEPTION_TAG);
                node.onLon = entry->GetFloat(AI_KEY_ON_LON);
                node.offLon = entry->GetFloat(AI_KEY_OFF_LON);
                node.params.onT = entry->GetFloatDef(AI_KEY_ON_T, aiConfig->params.onT);
                node.params.moveout = entry->GetFloatDef(AI_KEY_MOVEOUT, aiConfig->params.moveout);
                node.params.passout = entry->GetFloatDef(AI_KEY_PASSOUT, aiConfig->params.passout);
                node.params.pushSensitivity = entry->GetFloatDef(keys + AI_KEY_PUSH_SENSITIVITY, aiConfig->params.pushSensitivity);
                node.params.lookahead = entry->GetFloatDef(keys + AI_KEY_LOOKAHEAD_F, aiConfig->params.lookahead);
                node.params.checks = entry->GetFloatDef(AI_KEY_CHECKS, aiConfig->params.checks);
                node.params.landing = entry->GetFloatDef(keys + AI_KEY_LANDING_F, aiConfig->params.landing);
                node.next = aiConfig->list;
                aiConfig->list = &node;

                if (node.onLon > node.offLon) {
                    AiException *wrap = (AiException *)operatorNew(sizeof(AiException), keys + AI_EXCEPTION_TAG);
                    if (wrap != 0) {
                        *wrap = node;
                    }
                    node.offLon = maxLon;
                    wrap->onLon = minLon;
                    wrap->params.onT = wrapOnT;
                    wrap->next = aiConfig->list;
                    aiConfig->list = wrap;
                }
            }
        }

        Abend_Log(keys + AI_FMT_EXCEPTIONS, entryCount, (entryCount != 1) ? AI_PLURAL_S : AI_PLURAL_NONE);
    }
}
#pragma pop

/* Frees the AIException list whose head pointer is stored at *listHead (next at +0x24); when
   doDelete > 0 it also frees the head storage itself, i.e. the config the list head lives in. */
/* Free every node of a linked list whose head pointer is at *listHead (next at node +0x24), unlinking as it frees; if doDelete > 0 also free the head storage itself. Returns listHead. */ void **destroyNodeList(void **listHead, s32 doDelete) {
    if (listHead != 0) {
        while (*listHead != 0) {
            *listHead = *(void **)((u8 *)*listHead + 0x24);
            fn_80128668();
        }
        if (doDelete > 0) fn_80128668(listHead);
    }
    return listHead;
}

/* Returns the AI driving parameters that apply at longitudinal track position `lon`: those of
   the first AIException entry whose [onLon, offLon] section covers it, or, when no entry does,
   the defaults held in the config itself. */
/* Returns the AiParams whose exception section covers track position lon, or the config's defaults. */ AiParams *getAiParamsAtPosition(AiExceptionConfig *config, f32 lon) {
    AiException *entry = config->list;
    s32 covers;
    while (entry != 0) {
        covers = 0;
        if (lon >= entry->onLon && lon <= entry->offLon) covers = 1;
        if (covers) return &entry->params;
        entry = entry->next;
    }
    return &config->params;
}
