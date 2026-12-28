// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void initLocalizedMessage(void *, void *);
extern int s_highScoresDNFInitNode;
extern int s_highScoresDNFInitNodeState;
extern char s_highScoresDNFMsg[];
extern char s_highScoresDNFKey[];
extern void fn_8000D838(void *);
extern void initLocalizedMessage(void *, void *);
extern int s_highScoresDNFInitNode;
extern int s_highScoresDNFInitNodeState;
extern char s_highScoresDNFMsg[];
extern char s_highScoresDNFKey[];
#pragma scheduling invalid_target
void initHighScoresDNF(void) {
    /* __sinit_: hang this module's init node (s_highScoresDNFInitNode) on the runtime's
     * global-destructor chain via fn_8000D838 (tag 0x31, linked at gDtorChainHead),
     * arm the node's state word (s_highScoresDNFInitNodeState) to 0xFFFF0000, then bring up the
     * "High_Scores:DNF" lazy-lookup handle record at s_highScoresDNFMsg: key = the name
     * string, cached handle = none, token = ~current generation counter. */
    fn_8000D838(&s_highScoresDNFInitNode);
    *(volatile int *)&s_highScoresDNFInitNodeState = 0xFFFF0000;
    initLocalizedMessage(s_highScoresDNFMsg, s_highScoresDNFKey);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801777D4_0)(void) = initHighScoresDNF;
#pragma force_active reset
