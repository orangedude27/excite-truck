// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma paired off
#pragma paired_single off
typedef struct { float x, y, z; int color; float u, v; } Vtx;
typedef struct { float x, y, z; } Vec3;
typedef union { double d; float f[2]; } VtxXY;
typedef struct { VtxXY xy; float z; int color; float u, v; } VtxU;
typedef union { double d; float f[2]; } VtxPair;
typedef union { int i; float f; } VtxWord;
extern void initPadStates(void);
extern void endFrameFlush(void);
extern void DrawList_beginFrame(void);
extern void DrawList_shutdown(void);
extern void DrawList_loadMatrix(float*);
extern void setSavedFadeColor(unsigned int);
extern void DrawList_setViewport(int, int, int, int);
extern void HomeMenu_applySavedFade(int);
extern void DrawList_RestoreNormalMode(void);
extern void DrawList_SubmitTriangles(float*, int, unsigned short*, int);
extern void setCameraProjection(float, float, float);
extern int RegisterTextureByName(void*, int);
extern void releaseTextureRef(int);
extern void Abend_Log(void*, ...);
extern unsigned short readLatestKey(void);
extern int isInputPending(void);
extern char lbl_80343E90[];
extern unsigned short lbl_802FA510[];
extern int sScreenWidth;
extern int sScreenHeight;
extern float lbl_80563908;
extern float lbl_8056390C;
extern float lbl_80563910;
extern float lbl_80563914;
extern float lbl_80563918;
extern float lbl_8056391C;
extern void refreshContestValueTable(void*);
extern void refreshSelectedContest(void*);
/* C++ this-adjusting thunk: the pointer received is a base subobject at +0x34
   inside the derived object, so adjust back to the object start and tail-call
   the real method. */
/* this-adjusting thunk: the value table sits at +0x34 inside its derived object, so subtract 0x34 to recover the object start and tail-call refreshContestValueTable. */ void refreshContestValueTableThunk(void* valueTableSubobject) {
    refreshContestValueTable((char*)valueTableSubobject - 0x34);
}

extern void DisposeCallbackManager_deletingDestructor(void*);
/* C++ this-adjusting destructor thunk: the pointer received is a base subobject
   at +0x34 inside a DisposeCallbackManager, so adjust back to the object start
   and tail-call the real destructor. */
/* C++ this-adjusting destructor thunk: adjusts the +0x34 base subobject back to the DisposeCallbackManager start and tail-calls its deleting destructor. */ void DisposeCallbackManagerDeleteThunk(void* baseSubobject) {
    DisposeCallbackManager_deletingDestructor((char*)baseSubobject - 0x34);
}

/* C++ this-adjusting thunk: the received pointer is a base subobject 0x18 bytes into the derived object, so shift back to the object start and tail-call refreshSelectedContest. */
void refreshSelectedContestThunk(void* subobject) {
    refreshSelectedContest((char*)subobject - 0x18);
}

extern void refreshSelectedContestAlt(void*);
/* C++ this-adjusting thunk: the pointer received is a base subobject at +0x18
   inside the derived object, so adjust back to the object start and tail-call
   the real method refreshSelectedContestAlt. */
/* this-adjusting thunk: the receiver is a base subobject at +0x18 inside its derived object (which holds the contest selector at +0x30), so subtract 0x18 and tail-call refreshSelectedContestAlt. */ /* this-adjusting thunk: the contest selector sits at +0x18 inside its derived object, so subtract 0x18 to recover the object start and tail-call refreshSelectedContestAlt. */ void refreshSelectedContestAltThunk(void* selectorSubobject) {
    refreshSelectedContestAlt((char*)selectorSubobject - 0x18);
}

extern void __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8024A1AC(void*);
/* C++ destructor thunk for a base subobject at +0x18: adjust the pointer back
   to the object start and tail-call the MemorySoundArchive destructor. */
/* Scalar-deleting-destructor thunk: the archive subobject sits at +0x18 inside its derived object, so subtract 0x18 and tail-call the MemorySoundArchive scalar deleting destructor. */ void MemorySoundArchiveDeleteThunk(void* archiveSubobject) {
    __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8024A1AC((char*)archiveSubobject - 0x18);
}

extern void DrawList_ResetAndBeginMode2(int);
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
void fn_8024BE04(void) {
    unsigned short *tbl;
    float *mp;
    int i;
    int h;
    Vtx v[4];
    float m[12];
    unsigned short idx[6];
    volatile Vec3 p0, p1, p2, p3;
    float one, zero, z;
    Abend_Log("ModelTest!");
    h = RegisterTextureByName("leather.tex", 0);
    zero = lbl_8056390C;
    one = lbl_80563908;
    z = zero - lbl_80563910;
    mp = m;
    for (i = 0;; i++) {
        m[0] = one; m[1] = zero; m[2] = zero; m[3] = zero;
        m[4] = one; m[5] = zero; m[6] = zero; m[7] = zero;
        m[8] = one; m[9] = zero; m[10] = zero; m[11] = z;
        DrawList_beginFrame();
        DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
        setSavedFadeColor(0xFF7F7F7F);
        HomeMenu_applySavedFade(3);
        setCameraProjection(lbl_80563914, lbl_80563918, lbl_8056391C);
        mp = m;
        DrawList_loadMatrix(mp);
        v[0].x = zero; v[0].y = zero; v[0].z = zero;
        *(double *)&v[1].x = *(double *)&v[0].x; *(int *)&v[1].z = *(int *)&v[0].z;
        *(double *)&v[2].x = *(double *)&v[0].x; *(int *)&v[2].z = *(int *)&v[0].z;
        v[2].y = one; v[2].x = zero; v[2].z = zero;
        *(double *)&v[3].x = *(double *)&v[2].x; *(int *)&v[3].z = *(int *)&v[2].z;
        v[0].u = zero; v[0].v = zero; v[0].color = -1;
        p0.x = zero; p1.x = one; p0.y = zero;
        p0.z = zero; v[1].color = -1;
        v[1].v = zero; p1.y = zero; p1.z = zero;
        v[1].y = zero; v[1].x = one; v[1].z = zero; v[1].u = one;
        v[2].color = -1; v[2].u = zero;
        p2.x = zero; p2.z = zero; p2.y = one;
        v[2].v = one;
        v[3].color = -1; v[3].v = one;
        p3.x = one; p3.y = one; p3.z = zero;
        v[3].x = one; v[3].y = one; v[3].z = zero; v[3].u = one;
        tbl = lbl_802FA510 - 1;
        idx[0] = *++tbl;
        idx[1] = *++tbl;
        idx[2] = *++tbl;
        idx[3] = *++tbl;
        idx[4] = *++tbl;
        idx[5] = *++tbl;
        DrawList_ResetAndBeginMode2(h);
        DrawList_SubmitTriangles((float*)v, 4, idx, 6);
        DrawList_RestoreNormalMode();
        DrawList_shutdown();
        endFrameFlush();
        if ((i & 0x3f) == 0) Abend_Log("frame %08x", i);
        initPadStates();
        if (isInputPending() != 0 && readLatestKey() == 0x1b) break;
    }
    releaseTextureRef(h);
    Abend_Log("-ModelTest");
}
#pragma pop
