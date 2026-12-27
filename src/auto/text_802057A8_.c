// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma ppc_psq_save off
extern int gMpovCarTexture;
extern void releaseTextureRef(void);
extern int RegisterTextureByName(const char *, int);
extern char sMpovCarTexPath[];
extern int GetRacerCount(void);
extern unsigned char setViewRangeEnabled(unsigned char);
extern void drawSplitScreenCenterBands(void);
extern int anyRacerRacing(void);
extern void drawSplitScreenDivider(void);
extern void drawSplitScreenStartFinishText(void);
extern void drawSplitScreenRacerProgress(void);
extern int isArenaSlotAvailable(int);
extern int GetPlayerCarIndex(int);
#pragma inline no anyRacerRacing
extern void DrawList_beginProjection(int);
extern void beginDrawListPass(int);
extern void DrawList_endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern void drawSplitScreenVertex(int, int, float, float, float, float);
#pragma dont_inline drawSplitScreenVertex
extern const float centerBandLeft, sideLeft, lbl_80563198, centerBandWidth, overlayYBase, overlayYScale, lbl_805631A8, lbl_805631B8, dividerYLow, dividerYHigh, fadeRampWidth, alphaScale255, iconScale3, iconHeightBase, iconWidthScale, barTopInset, barFadeBase, barFadeRange, barShiftBase, barShiftRange, lbl_805631EC, splitTextScale, splitTextYOffset;
#pragma dont_inline on
extern void updateDrawListActiveFlag(float, float, float, float, float, float, float);
extern int sScreenWidth;
extern int sScreenHeight;
#pragma scheduling invalid_target
/* Emit one split-screen overlay vertex: map the normalized x in [-1, 1] onto the
   narrow center band of the screen (0.49..0.51 of sScreenWidth) and y onto the
   lower band (0.93 + y * overlayYScale of sScreenHeight), then hand the pixel
   position, color, flags and texture coordinates to the draw-list vertex emitter. */
void drawSplitScreenVertex(int color, int flags, float x, float y, float u, float v) {
    float position[3];
    float fx;
    float fy;
    float shifted;
    shifted = x - (-1.0f);
    fx = shifted;
    fx *= 0.5f;
    fx *= (0.51f - 0.49f);
    fx = 0.49f + fx;
    fy = 0.93f + (y * overlayYScale);

    position[0] = (float)sScreenWidth * fx;
    position[1] = (float)sScreenHeight * fy;
    position[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float))updateDrawListActiveFlag)(
        color, flags, position[0], position[1], position[2], u, v);
}
/* Initializes/configures a set of 8 parameter entries via drawSplitScreenVertex using constant float globals (-1, 0, 1, 0.005, 0.995), bracketed by setup/teardown calls to DrawList_beginProjection/DBC/E48/D74. */
/* Split-screen divider: emit the eight vertices along the left (-1.0) and right (+1.0) viewport edges (y = 0.0, 0.005, 0.995, 1.0) that frame the divider between the two halves of the screen. */ void drawSplitScreenDivider(void) {
    DrawList_beginProjection(-1);
    beginDrawListPass(0x20);
    drawSplitScreenVertex(-1, 0, sideLeft, lbl_805631A8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, lbl_805631B8, lbl_805631A8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, sideLeft, dividerYLow, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_805631B8, dividerYLow, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, sideLeft, dividerYHigh, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 0, lbl_805631B8, dividerYHigh, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, sideLeft, lbl_805631B8, lbl_805631A8, lbl_805631A8);
    drawSplitScreenVertex(-1, 1, lbl_805631B8, lbl_805631B8, lbl_805631A8, lbl_805631A8);
    DrawList_endMeshPass();
    DrawList_RestoreNormalMode();
}

#pragma dont_inline
int anyRacerRacing(void) {
    /* Report whether any racer currently in the race would accept an arena slot:
       walk the racer list, select each racer's car and ask isArenaSlotAvailable
       about that car. */
    int index = 0;
    while (index < GetRacerCount()) {
        if (isArenaSlotAvailable(GetPlayerCarIndex(index)) != 0) return 1;
        ++index;
    }
    return 0;
}
extern float getPathProgress(void);
extern void *getGameStateSub(void);
extern void *getCarRecord(int);
extern double lbl_805631B0;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Draw each racer's split-screen progress bar and car icon: bar height tracks lap progress, icon alpha fades in near the start, colors mark player 1 (red) vs player 2 (blue). */ void drawSplitScreenRacerProgress(void) {
    float barTop;
    float pathLen = getPathProgress();
    float totalLen = pathLen * (float)(*(int *)((char *)getGameStateSub() + 8));
    int n = GetRacerCount();
    int i;

    for (i = 0; i < n; i++) {
        int carIdx = GetPlayerCarIndex(i);
        if (isArenaSlotAvailable(carIdx)) {
            void *obj = getCarRecord(carIdx);
            int lap = *(int *)((char *)obj + 0x1C);
            float dist = *(float *)(*(char **)((char *)obj + 8) + 0x2C8);
            float prog;
            float t;
            int alpha;
            unsigned int color1;
            unsigned int color2;
            float side;
            float scale;
            float iconW;
            float iconH;
            float y;

            if (lap == 0) {
                lap = 1;
                dist = lbl_805631A8;
            }
            prog = (dist + (float)(lap - 1) * pathLen) / totalLen;
            if (lbl_805631B8 < prog) {
                prog = lbl_805631B8;
            }
            t = (prog - lbl_805631A8) / fadeRampWidth;
            if (lbl_805631B8 < t) {
                t = lbl_805631B8;
            }
            t = (t > lbl_805631A8) ? t : lbl_805631A8;
            alpha = (int)(lbl_805631A8 + t * alphaScale255);
            color1 = ((unsigned int)alpha << 24) | (((i == 0) ? 0xFFFF0000U : 0xFF0000FFU) & 0x00FFFFFFU);
            color2 = color1 & 0xFF7F7F7FU;
            side = (i == 0) ? sideLeft : lbl_805631B8;
            scale = iconScale3;
            iconW = side * scale;
            iconH = iconHeightBase * (iconWidthScale * scale);
            t = (prog - lbl_805631A8) / lbl_805631B8;
            if (lbl_805631B8 < t) {
                t = lbl_805631B8;
            }
            t = (t > lbl_805631A8) ? t : lbl_805631A8;
            y = iconH + t * (lbl_805631B8 - iconH);

            if ((unsigned char)alpha != 0) {
                DrawList_beginProjection(-1);
                beginDrawListPass(6);
                drawSplitScreenVertex(color1 & 0x00FFFFFFU, 0, side, y, lbl_805631A8, lbl_805631A8);
                drawSplitScreenVertex(color2 & 0x00FFFFFFU, 0, lbl_805631A8, y, lbl_805631A8, lbl_805631A8);
                barTop = y - barTopInset;
                if (lbl_805631A8 > barTop) {
                    barTop = lbl_805631A8;
                }
                drawSplitScreenVertex(color1, 1, side, barTop, lbl_805631A8, lbl_805631A8);
                drawSplitScreenVertex(color2, 1, lbl_805631A8, barTop, lbl_805631A8, lbl_805631A8);
                t = (barTop - barFadeBase) / barFadeRange;
                if (lbl_805631B8 < t) {
                    t = lbl_805631B8;
                }
                t = (t > lbl_805631A8) ? t : lbl_805631A8;
                barTop -= (barShiftBase + t * barShiftRange);
                if (lbl_805631A8 > barTop) {
                    barTop = lbl_805631A8;
                }
                drawSplitScreenVertex(color1 & 0x00FFFFFFU, 1, side, barTop, lbl_805631A8, lbl_805631A8);
                drawSplitScreenVertex(color2 & 0x00FFFFFFU, 1, lbl_805631A8, barTop, lbl_805631A8, lbl_805631A8);
                DrawList_endMeshPass();
                DrawList_RestoreNormalMode();
            }

            if (gMpovCarTexture != -2) {
                DrawList_beginProjection(gMpovCarTexture);
                beginDrawListPass(4);
                drawSplitScreenVertex(-1, 0, iconW, y, lbl_805631B8, lbl_805631A8);
                drawSplitScreenVertex(-1, 0, lbl_805631A8, y, lbl_805631B8, lbl_805631B8);
                y -= iconH;
                drawSplitScreenVertex(-1, 1, iconW, y, lbl_805631A8, lbl_805631A8);
                drawSplitScreenVertex(-1, 1, lbl_805631A8, y, lbl_805631A8, lbl_805631B8);
                DrawList_endMeshPass();
                DrawList_RestoreNormalMode();
            }
        }
    }
}
#pragma pop
extern int lbl_802F9D90[4];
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
  f3 = (0.01f * ((float) sScreenWidth)) / 2.0f;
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
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0x404040, i > 0, a[0], a[1], a[2], 0.0f, 0.0f);
    b[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    b[0] = f31;
    b[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0xFF404040, i > 0, f31, b[1], b[2], 0.0f, 0.0f);
  }

  for (i = 0; i < 4; i++)
  {
    c[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    c[0] = f31 - off[i];
    c[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0x404040, i > 0, c[0], c[1], c[2], 0.0f, 0.0f);
    d[1] = ((float) sScreenHeight) * (*((float *) (&rawr[i])));
    d[0] = f31;
    d[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0xFF404040, i > 0, f31, d[1], d[2], 0.0f, 0.0f);
  }

  DrawList_endMeshPass();
  DrawList_RestoreNormalMode();
}
#pragma pop
extern double lbl_805631B0;
extern char lbl_804891D0[];
extern char lbl_804891DC[];
extern char lbl_8033BC18[];
extern char lbl_8033BC2C[];
extern int sScreenWidth, sScreenHeight;
extern unsigned int cacheGeneration;
extern unsigned char lbl_8055ED70, lbl_8055ED71;
extern void *DrawList_getCurrentMatrix(void);
extern void buildOrthoProjectionMatrix();
extern void DrawList_loadMatrix(void *);
extern void initLocalizedMessage(void *, void *);
extern void resolveLocalizedMessage(void);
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
    buildOrthoProjectionMatrix(&buf);
    buf.m[3] *= sideLeft;
    buf.m[4] *= sideLeft;
    buf.m[5] *= sideLeft;
    DrawList_loadMatrix(&buf);
    if ((signed char)lbl_8055ED70 == 0) {
        initLocalizedMessage(lbl_804891D0, lbl_8033BC18);
        lbl_8055ED70 = 1;
    }
    if ((signed char)lbl_8055ED71 == 0) {
        initLocalizedMessage(lbl_804891DC, lbl_8033BC2C);
        lbl_8055ED71 = 1;
    }
    if (*(unsigned int *)(lbl_804891DC + 8) != cacheGeneration) ((void (*)(void *))resolveLocalizedMessage)(lbl_804891DC);
    {
        int msg = *(int *)(lbl_804891DC + 4);
        drawUITextf(-1, 0xC, msg, splitTextScale, lbl_80563198 * (float)sScreenWidth, iconScale3 + barShiftBase * (float)sScreenHeight);
    }
    f31 = (float)sScreenHeight * overlayYBase + splitTextYOffset;
    if (*(unsigned int *)(lbl_804891D0 + 8) != cacheGeneration) ((void (*)(void *))resolveLocalizedMessage)(lbl_804891D0);
    drawUITextf(-1, 0x24, *(int *)(lbl_804891D0 + 4), splitTextScale, lbl_80563198 * (float)sScreenWidth, f31);
    DrawList_loadMatrix(&cam);
}
#pragma pop
/* Load the split-screen car icon texture ("mpov_car.tex") and cache its slot
   handle; releaseCarTextureCache frees it after the race. */
void loadSplitScreenCarTexture(void) {
    gMpovCarTexture = RegisterTextureByName(sMpovCarTexPath, 0);
}

typedef void (*ReleaseTextureFn)(int);
/* Release the cached "mpov_car.tex" texture (gMpovCarTexture) if one is loaded (-2 means none), then reset the cache to empty. */ void releaseCarTextureCache(void) {
    /* Release the "mpov_car.tex" texture cached by loadSplitScreenCarTexture, if any (-2 means none loaded). */
    if (gMpovCarTexture != -2) {
        ((ReleaseTextureFn)releaseTextureRef)(gMpovCarTexture);
        gMpovCarTexture = -2;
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
