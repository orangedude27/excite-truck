// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma ppc_psq_save off
extern int lbl_8055ED6C;
extern void releaseTextureRef(void);
extern int RegisterTextureByName(const char *, int);
extern char lbl_8033BC40[];
extern int GetRacerCount(void);
extern unsigned char setViewRangeEnabled(unsigned char);
extern void drawSplitScreenCenterBands(void);
extern int anyRacerRacing(void);
extern void drawSplitScreenDivider(void);
extern void drawSplitScreenStartFinishText(void);
extern void drawSplitScreenRacerProgress(void);
extern int isArenaSlotAvailable(void);
extern void GetPlayerCarIndex(int);
#pragma inline no anyRacerRacing
extern void DrawList_beginProjection(int);
extern void beginDrawListPass(int);
extern void DrawList_endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern void drawSplitScreenVertex(int, int, float, float, float, float);
#pragma dont_inline drawSplitScreenVertex
extern float lbl_80563194, lbl_805631A8, lbl_805631B8, lbl_805631BC, lbl_805631C0;
#pragma dont_inline on
extern void fn_802C8E00(float, float, float, float, float, float, float);
extern int sScreenWidth;
extern int sScreenHeight;
extern float lbl_80563190, lbl_80563194, lbl_80563198, lbl_8056319C;
extern float lbl_805631A0, lbl_805631A4, lbl_805631A8;
#pragma scheduling invalid_target
void drawSplitScreenVertex(int arg0, int arg1, float arg2, float arg3, float arg4, float arg5) {
    float coords[3];
    float fx;
    float fy;

    fy = lbl_805631A0 + (arg3 * lbl_805631A4);
    fx = arg2 - lbl_80563194;
    fx *= lbl_80563198;
    fx *= lbl_8056319C;
    fx = lbl_80563190 + fx;

    coords[0] = (float)sScreenWidth * fx;
    coords[1] = (float)sScreenHeight * fy;
    coords[2] = lbl_805631A8;
    ((void (*)(int, int, float, float, float, float, float))fn_802C8E00)(
        arg0, arg1, coords[0], coords[1], coords[2], arg4, arg5);
}
/* Initializes/configures a set of 8 parameter entries via drawSplitScreenVertex using constant float globals (-1, 0, 1, 0.005, 0.995), bracketed by setup/teardown calls to DrawList_beginProjection/DBC/E48/D74. */
/* Split-screen divider: emit the eight vertices along the left (-1.0) and right (+1.0) viewport edges (y = 0.0, 0.005, 0.995, 1.0) that frame the divider between the two halves of the screen. */ void drawSplitScreenDivider(void) {
    DrawList_beginProjection(-1);
    beginDrawListPass(0x20);
    drawSplitScreenVertex(-1, 0, lbl_80563194, lbl_805631A8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, lbl_805631B8, lbl_805631A8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_80563194, lbl_805631BC, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_805631B8, lbl_805631BC, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, lbl_80563194, lbl_805631C0, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, lbl_805631B8, lbl_805631C0, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_80563194, lbl_805631B8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_805631B8, lbl_805631B8, lbl_805631A8, lbl_805631A8);
    DrawList_endMeshPass();
    DrawList_RestoreNormalMode();
}

#pragma dont_inline
int anyRacerRacing(void) {
    /* Check all players/entries: select each by index and return 1 if any passes isArenaSlotAvailable. */
    int index = 0;
    while (index < GetRacerCount()) {
        GetPlayerCarIndex(index);
        if (isArenaSlotAvailable() != 0) return 1;
        ++index;
    }
    return 0;
}
extern float getPathProgress(void);
extern void *getGameStateSub(void);
extern void *getCarRecord(int);
extern float lbl_80563194,lbl_805631A8,lbl_805631B8,lbl_805631C4,lbl_805631C8,lbl_805631CC,lbl_805631D0,lbl_805631D4,lbl_805631D8,lbl_805631DC,lbl_805631E0,lbl_805631E4,lbl_805631E8;
extern double lbl_805631B0;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
void drawSplitScreenRacerProgress(void)
{
  double sp20;
  double sp18;
  double bias;
  float temp_f14;
  float temp_f15;
  float kD4;
  float temp_f16;
  float temp_f19;
  float temp_f21;
  float f1;
  float f0;
  float f2;
  float k0;
  float k1;
  float f18;
  float kC4;
  float f20;
  float kD8;
  float kC8;
  float kCC;
  float kD0;
  float kDC;
  float kE0;
  int n;
  int i;
  int col;
  int col2;
  int c24;
  int c23;
  int c4;
  int cnt;
  void *obj;
  union 
  {
    struct 
    {
      unsigned int hi;
      unsigned int lo;
    } w;
    double d;
  } conv;
  temp_f21 = getPathProgress();
  temp_f19 = temp_f21 * ((float) (*((int *) (((char *) getGameStateSub()) + ((8 & 0xFFu) & 0xFFu)))));
  n = GetRacerCount();
  sp18 = lbl_805631E8; k0 = lbl_805631A8; i = 0;
  sp20 = lbl_805631E4; k1 = lbl_805631B8; bias = lbl_805631B0;
  kC4 = lbl_805631C4;
  if (1)
  {
    kC8 = lbl_805631C8; kCC = lbl_805631CC; kD4 = lbl_805631D4;
  }
  kD0 = lbl_805631D0; kD8 = lbl_805631D8; kDC = lbl_805631DC; kE0 = lbl_805631E0;
  for (; i < n; i++)
  {
    col = ((int (*)(int)) GetPlayerCarIndex)(i);
    if (isArenaSlotAvailable() == 0)
    {
      continue;
    }
    obj = getCarRecord(col);
    cnt = *((int *) (((char *) obj) + 0x1C));
    f1 = *((float *) (((char *) (*((void **) (((char *) obj) + 8)))) + 0x2C8));
    if (cnt == 0)
    {
      cnt = 1; f1 = lbl_805631A8;
    }
    conv.w.hi = 0x43300000; conv.w.lo = ((unsigned int) (cnt - 1)) ^ 0x80000000U;
    {
      float delta = (float) (conv.d - bias);
      f1 = (f1 + (delta * temp_f21)) / temp_f19;
    }
    if (k1 < f1)
    {
      f1 = k1;
    }
    f0 = (f1 - k0) / kC4;
    if (k1 < f0)
    {
      f0 = k1;
    }
    if (k0 > f0)
    {
      f0 = k0;
    }
    c4 = (int) (k0 + (f0 * kC8));
    c24 = (c4 << 24) | (((i == 0) ? (0xFFFF0000) : (0xFF0000FF)) & 0xFFFF); c23 = c24 & 0xFF7F7F7F;
    if (i == 0)
    {
      f18 = lbl_80563194;
    }
    else
      if (1)
    {
      f18 = lbl_805631B8;
    }
    temp_f16 = f18 * kCC;
    temp_f15 = kD0 * (kD4 * kCC);
    f2 = (f1 - k0) / k1;
    if (k1 < f2)
    {
      f2 = k1;
    }
    if (k0 > f2)
    {
      f2 = k0;
    }
    temp_f14 = temp_f15 + (f2 * (k1 - temp_f15));
    if (((unsigned char) c4) != 0)
    {
      DrawList_beginProjection(-1);
      beginDrawListPass(6);
      col = c24 & 0xFFFFFF; col2 = c23 & 0xFFFFFF;
      drawSplitScreenVertex(c24 & 0xFFFFFF, 0, f18, temp_f14, lbl_805631A8, lbl_805631A8);
      drawSplitScreenVertex(col2, 0, lbl_805631A8, temp_f14, lbl_805631A8, lbl_805631A8);
      f20 = temp_f14 - kD8;
      if (k0 > f20)
      {
        f20 = k0;
      }
      drawSplitScreenVertex(c24, 1, f18, f20, lbl_805631A8, lbl_805631A8);
      drawSplitScreenVertex(c23, 1, lbl_805631A8, f20, lbl_805631A8, lbl_805631A8);
      f1 = (f20 - kDC) / kE0;
      if (k1 < f1)
      {
        f1 = k1;
      }
      if (k0 > f1)
      {
        f1 = k0;
      }
      f20 = f20 - (((float) sp20) + (f1 * ((float) sp18)));
      if (k0 > f20)
      {
        f20 = k0;
      }
      drawSplitScreenVertex(col, 1, f18, f20, lbl_805631A8, lbl_805631A8);
      drawSplitScreenVertex(c23 & 0xFFFFFF, 1, lbl_805631A8, f20, lbl_805631A8, lbl_805631A8);
      DrawList_endMeshPass();
      DrawList_RestoreNormalMode();
    }
    if (lbl_8055ED6C != (-2))
    {
      ((void (*)(int)) DrawList_beginProjection)(0);
      beginDrawListPass(4);
      drawSplitScreenVertex(-1, 0, temp_f16, temp_f14, lbl_805631B8, lbl_805631A8);
      drawSplitScreenVertex(-1, 0, lbl_805631A8, temp_f14, lbl_805631B8, lbl_805631B8);
      temp_f14 = temp_f14 - temp_f15;
      drawSplitScreenVertex(-1, 1, temp_f16, temp_f14, lbl_805631A8, lbl_805631A8);
      drawSplitScreenVertex(-1, 1, lbl_805631A8, temp_f14, lbl_805631A8, lbl_805631B8);
      DrawList_endMeshPass();
      DrawList_RestoreNormalMode();
    }
  }

}
#pragma pop
extern int lbl_802F9D90[4];
extern float lbl_805631D4, lbl_805631EC;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
void drawSplitScreenCenterBands(void)
{
  int rawr[4];
  float off[4];
  float a[3];
  float b[3];
  float c[3];
  float d[3];
  float f3;
  float f0;
  float f31;
  int i;
  float temp;
  DrawList_beginProjection(-1);
  beginDrawListPass(0x10);
  f3 = 0.01f * ((float) sScreenWidth);
  f3 *= 0.5f;
  {
    float new_var = (float) sScreenWidth;
    f31 = new_var / 2.0f;
  }
  {
    typedef struct 
    {
      int x0;
      int x1;
      int x2;
      int x3;
    } FourInts;
    *((FourInts *) rawr) = *((FourInts *) lbl_802F9D90);
  }
  f0 = 1.5f * f3;
  off[0] = f0;
  off[1] = f3;
  off[2] = f3;
  off[3] = f0;
  for (i = 0; i < 4; i++)
  {
    a[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    a[0] = f31 + off[i];
    a[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) fn_802C8E00)(0x404040, i > 0, a[0], a[1], a[2], 0.0f, 0.0f);
    b[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    b[0] = f31;
    b[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) fn_802C8E00)(0xFF404040, i > 0, f31, b[1], b[2], 0.0f, 0.0f);
  }

  for (i = 0; i < 4; i++)
  {
    c[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    c[0] = f31 - off[i];
    c[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) fn_802C8E00)(0x404040, i > 0, c[0], c[1], c[2], 0.0f, 0.0f);
    d[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    d[0] = f31;
    d[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) fn_802C8E00)(0xFF404040, i > 0, f31, d[1], d[2], 0.0f, 0.0f);
  }

  DrawList_endMeshPass();
  DrawList_RestoreNormalMode();
}
#pragma pop
extern float lbl_80563198, lbl_805631A0, lbl_805631CC, lbl_805631E4, lbl_805631F0, lbl_805631F4;
extern double lbl_805631B0;
extern char lbl_804891D0[];
extern char lbl_804891DC[];
extern char lbl_8033BC18[];
extern char lbl_8033BC2C[];
extern int sScreenWidth, sScreenHeight;
extern unsigned int cacheGeneration;
extern unsigned char lbl_8055ED70, lbl_8055ED71;
extern void *DrawList_getCurrentMatrix(void);
extern void fn_802C88FC();
extern void DrawList_loadMatrix(void *);
extern void initLocalizedMessage(void *, void *);
extern void fn_80131318(void);
extern void drawUITextf(int, int, int, ...);
typedef struct { float m[12]; } Mtx48;
typedef struct { int w[8]; } Blk32;
typedef struct { int x, y; } Pair2;
typedef struct { Blk32 a; int b; Pair2 c; int d; } Cam48;
typedef struct { int x, y; } Pair2B;
typedef union { struct { unsigned int hi, lo; } w; double d; } Conv48;
typedef struct { Mtx48 buf; Cam48 cam; Conv48 conv1, conv2; } Work48;
#pragma push
#pragma processor 750
void drawSplitScreenStartFinishText(void) {
    Cam48 cam;
    Mtx48 buf;
    float f31;
    Cam48 *src = (Cam48 *)DrawList_getCurrentMatrix();
    cam.a = src->a;
    cam.b = src->b;
    cam.c = src->c;
    cam.d = src->d;
    fn_802C88FC(&buf);
    buf.m[3] *= lbl_80563194;
    buf.m[4] *= lbl_80563194;
    buf.m[5] *= lbl_80563194;
    DrawList_loadMatrix(&buf);
    if ((signed char)lbl_8055ED70 == 0) {
        initLocalizedMessage(lbl_804891D0, lbl_8033BC18);
        lbl_8055ED70 = 1;
    }
    if ((signed char)lbl_8055ED71 == 0) {
        initLocalizedMessage(lbl_804891DC, lbl_8033BC2C);
        lbl_8055ED71 = 1;
    }
    if (*(unsigned int *)(lbl_804891DC + 8) != cacheGeneration) ((void (*)(void *))fn_80131318)(lbl_804891DC);
    drawUITextf(-1, 0xC, ((int *)lbl_804891DC)[1], lbl_805631F0, lbl_80563198 * (float)sScreenWidth, lbl_805631CC + lbl_805631E4 * (float)sScreenHeight);
    f31 = lbl_805631A0 * (float)sScreenHeight + lbl_805631F4;
    if (*(unsigned int *)(lbl_804891D0 + 8) != cacheGeneration) ((void (*)(void *))fn_80131318)(lbl_804891D0);
    drawUITextf(-1, 0x24, *(int *)(lbl_804891D0 + 4), lbl_805631F0, lbl_80563198 * (float)sScreenWidth, f31);
    DrawList_loadMatrix(&cam);
}
#pragma pop
void fn_802061F8(void) {
#define gMpovCarTexture lbl_8055ED6C
#define kMpovCarTexPath lbl_8033BC40
    /* Load the "mpov_car.tex" texture and cache its handle for the post-race cleanup in releaseCarTextureCache. */
    gMpovCarTexture = RegisterTextureByName(kMpovCarTexPath, 0);
#undef kMpovCarTexPath
#undef gMpovCarTexture
}

typedef void (*ReleaseTextureFn)(int);
void releaseCarTextureCache(void) {
    /* Release the "mpov_car.tex" texture cached by fn_802061F8, if any (-2 means none loaded). */
    if (lbl_8055ED6C != -2) {
        ((ReleaseTextureFn)releaseTextureRef)(lbl_8055ED6C);
        lbl_8055ED6C = -2;
    }
}

#pragma dont_inline reset
/* Draw the multiplayer split-screen overlay for one frame (with the view range disabled): marker pass, then the divider, UI text and per-racer progress bars when any racer is active. */ void drawSplitScreenOverlay(void) {
    /* Draw the two-player split-screen chrome: temporarily disable view-range culling, draw the
       center shading bands, and - while at least one racer is still in the race - the divider and
       the start/finish texts, then the per-racer progress markers, and restore the view ranges. */
    unsigned char viewRangesWereEnabled;

    if (GetRacerCount() > 1) {
        viewRangesWereEnabled = setViewRangeEnabled(0);
        drawSplitScreenCenterBands();
        if (anyRacerRacing() != 0) {
            drawSplitScreenDivider();
            drawSplitScreenStartFinishText();
        }
        drawSplitScreenRacerProgress();
        setViewRangeEnabled(viewRangesWereEnabled);
    }
}

extern int lbl_8055ED6C;
extern void releaseTextureRef(void);
extern int RegisterTextureByName(const char *, int);
extern char lbl_8033BC40[];
extern int GetRacerCount(void);
extern unsigned char setViewRangeEnabled(unsigned char);
extern void drawSplitScreenCenterBands(void);
extern int anyRacerRacing(void);
extern void drawSplitScreenDivider(void);
extern void drawSplitScreenStartFinishText(void);
extern void drawSplitScreenRacerProgress(void);
extern int isArenaSlotAvailable(void);
extern void GetPlayerCarIndex(int);
