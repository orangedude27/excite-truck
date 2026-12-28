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
extern const float centerBandLeft, sideLeft, scalarHalf, centerBandWidth, overlayYBase, overlayYScale, scalarZero, scalarOne, dividerYLow, dividerYHigh, fadeRampWidth, alphaScale255, iconScale3, iconHeightBase, iconWidthScale, barTopInset, barFadeBase, barFadeRange, barShiftBase, barShiftRange, scalarOneHalf, splitTextScale, splitTextYOffset;
#pragma dont_inline on
extern void updateDrawListActiveFlag(int, int, float, float, float, float, float);
extern int sScreenWidth;
extern int sScreenHeight;
#pragma scheduling invalid_target
/* Emit one split-screen overlay vertex: map the normalized x in [-1, 1] onto the
   narrow center band of the screen (0.49..0.51 of sScreenWidth) and y onto the
   lower band (0.93 + y * overlayYScale of sScreenHeight), then hand the pixel
   position, color, flags and texture coordinates to the draw-list vertex emitter. */
void drawSplitScreenVertex(int color, int flags, float normalizedX, float normalizedY, float texU, float texV) {
    float vertex[3];
    float bandFraction;
    float heightFraction;
    float unipolarX;
    unipolarX = normalizedX - (-1.0f);
    bandFraction = unipolarX;
    bandFraction *= 0.5f;
    bandFraction *= (0.51f - 0.49f);
    bandFraction = 0.49f + bandFraction;
    heightFraction = 0.93f + (normalizedY * overlayYScale);

    vertex[0] = (float)sScreenWidth * bandFraction;
    vertex[1] = (float)sScreenHeight * heightFraction;
    vertex[2] = 0.0f;
    updateDrawListActiveFlag(color, flags, vertex[0], vertex[1], vertex[2], texU, texV);
}
/* Split-screen divider: emit the eight vertices along the left (-1.0) and right (+1.0) viewport edges (y = 0.0, 0.005, 0.995, 1.0) that frame the divider between the two halves of the screen. */
void drawSplitScreenDivider(void) {
    DrawList_beginProjection(-1);
    beginDrawListPass(0x20);
    drawSplitScreenVertex(-1, 0, sideLeft, scalarZero, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 0, scalarOne, scalarZero, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 1, sideLeft, dividerYLow, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 1, scalarOne, dividerYLow, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 0, sideLeft, dividerYHigh, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 0, scalarOne, dividerYHigh, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 1, sideLeft, scalarOne, scalarZero, scalarZero);
    drawSplitScreenVertex(-1, 1, scalarOne, scalarOne, scalarZero, scalarZero);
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
                dist = scalarZero;
            }
            prog = (dist + (float)(lap - 1) * pathLen) / totalLen;
            if (scalarOne < prog) {
                prog = scalarOne;
            }
            t = (prog - scalarZero) / fadeRampWidth;
            if (scalarOne < t) {
                t = scalarOne;
            }
            t = (t > scalarZero) ? t : scalarZero;
            alpha = (int)(scalarZero + t * alphaScale255);
            color1 = ((unsigned int)alpha << 24) | (((i == 0) ? 0xFFFF0000U : 0xFF0000FFU) & 0x00FFFFFFU);
            color2 = color1 & 0xFF7F7F7FU;
            side = (i == 0) ? sideLeft : scalarOne;
            scale = iconScale3;
            iconW = side * scale;
            iconH = iconHeightBase * (iconWidthScale * scale);
            t = (prog - scalarZero) / scalarOne;
            if (scalarOne < t) {
                t = scalarOne;
            }
            t = (t > scalarZero) ? t : scalarZero;
            y = iconH + t * (scalarOne - iconH);

            if ((unsigned char)alpha != 0) {
                DrawList_beginProjection(-1);
                beginDrawListPass(6);
                drawSplitScreenVertex(color1 & 0x00FFFFFFU, 0, side, y, scalarZero, scalarZero);
                drawSplitScreenVertex(color2 & 0x00FFFFFFU, 0, scalarZero, y, scalarZero, scalarZero);
                barTop = y - barTopInset;
                if (scalarZero > barTop) {
                    barTop = scalarZero;
                }
                drawSplitScreenVertex(color1, 1, side, barTop, scalarZero, scalarZero);
                drawSplitScreenVertex(color2, 1, scalarZero, barTop, scalarZero, scalarZero);
                t = (barTop - barFadeBase) / barFadeRange;
                if (scalarOne < t) {
                    t = scalarOne;
                }
                t = (t > scalarZero) ? t : scalarZero;
                barTop -= (barShiftBase + t * barShiftRange);
                if (scalarZero > barTop) {
                    barTop = scalarZero;
                }
                drawSplitScreenVertex(color1 & 0x00FFFFFFU, 1, side, barTop, scalarZero, scalarZero);
                drawSplitScreenVertex(color2 & 0x00FFFFFFU, 1, scalarZero, barTop, scalarZero, scalarZero);
                DrawList_endMeshPass();
                DrawList_RestoreNormalMode();
            }

            if (gMpovCarTexture != -2) {
                DrawList_beginProjection(gMpovCarTexture);
                beginDrawListPass(4);
                drawSplitScreenVertex(-1, 0, iconW, y, scalarOne, scalarZero);
                drawSplitScreenVertex(-1, 0, scalarZero, y, scalarOne, scalarOne);
                y -= iconH;
                drawSplitScreenVertex(-1, 1, iconW, y, scalarZero, scalarZero);
                drawSplitScreenVertex(-1, 1, scalarZero, y, scalarZero, scalarOne);
                DrawList_endMeshPass();
                DrawList_RestoreNormalMode();
            }
        }
    }
}
#pragma pop
extern float bandYRatios[4];
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Draw the gray shading bands that flank the center strip of the split screen: at each of the four
   bandYRatios heights, a semi-transparent vertex (0x00404040) sits a small sideOffset from the
   screen-center line and an opaque gray vertex (0xFF404040) sits on it, mirrored left and right
   around centerX = sScreenWidth / 2. */
void drawSplitScreenCenterBands(void)
{
  int bandRatios[4];
  float sideOffset[4];
  float outerRight[3];
  float onCenterTop[3];
  float outerLeft[3];
  float onCenterBottom[3];
  float narrowOffset;
  float wideOffset;
  float centerX;
  int i;
  float temp;
  DrawList_beginProjection(-1);
  beginDrawListPass(0x10);
  narrowOffset = (0.01f * ((float) sScreenWidth)) / 2.0f;
  {
    float new_var = (float) sScreenWidth;
    centerX = new_var / 2.0f;
  }
  {
    typedef struct 
    {
      int x0;
      int x1;
      int x2;
      int x3;
    } FourInts;
    *((FourInts *) bandRatios) = *((FourInts *) bandYRatios);
  }
  wideOffset = 1.5f * narrowOffset;
  sideOffset[0] = wideOffset;
  sideOffset[1] = narrowOffset;
  sideOffset[2] = narrowOffset;
  sideOffset[3] = wideOffset;
  for (i = 0; i < 4; i++)
  {
    outerRight[1] = ((float) sScreenHeight) * (*((float *) (&bandRatios[i])));
    outerRight[0] = centerX + sideOffset[i];
    outerRight[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0x404040, i > 0, outerRight[0], outerRight[1], outerRight[2], 0.0f, 0.0f);
    onCenterTop[1] = ((float) sScreenHeight) * (*((float *) (&bandRatios[i])));
    onCenterTop[0] = centerX;
    onCenterTop[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0xFF404040, i > 0, centerX, onCenterTop[1], onCenterTop[2], 0.0f, 0.0f);
  }

  for (i = 0; i < 4; i++)
  {
    outerLeft[1] = ((float) sScreenHeight) * (*((float *) (&bandRatios[i])));
    outerLeft[0] = centerX - sideOffset[i];
    outerLeft[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0x404040, i > 0, outerLeft[0], outerLeft[1], outerLeft[2], 0.0f, 0.0f);
    onCenterBottom[1] = ((float) sScreenHeight) * (*((float *) (&bandRatios[i])));
    onCenterBottom[0] = centerX;
    onCenterBottom[2] = 0.0f;
    ((void (*)(int, int, float, float, float, float, float)) updateDrawListActiveFlag)(0xFF404040, i > 0, centerX, onCenterBottom[1], onCenterBottom[2], 0.0f, 0.0f);
  }

  DrawList_endMeshPass();
  DrawList_RestoreNormalMode();
}
#pragma pop
extern char finishTextMsg[];
extern char startTextMsg[];
extern char finishTextKey[];
extern char startTextKey[];
extern unsigned int cacheGeneration;
extern unsigned char finishTextMsgReady, startTextMsgReady;
extern void *DrawList_getCurrentMatrix(void);
extern void buildOrthoProjectionMatrix();
extern void DrawList_loadMatrix(void *);
extern void initLocalizedMessage(void *, void *);
extern void resolveLocalizedMessage(void *);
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
/* Draw the localized "START" and "FINISH" texts over the split screen: save the current
   draw-list matrix, build an ortho projection narrowed by sideLeft, lazily init/resolve both
   messages, draw the start text near the top and the finish text lower, then restore the
   saved matrix. */
void drawSplitScreenStartFinishText(void) {
    Cam48 savedMatrix;
    Mtx48 ortho;
    float finishTextY;
    Cam48 *src = (Cam48 *)DrawList_getCurrentMatrix();
    savedMatrix.a = src->a;
    savedMatrix.b = src->b;
    savedMatrix.c = src->c;
    savedMatrix.d = src->d;
    buildOrthoProjectionMatrix(&ortho);
    ortho.m[3] *= sideLeft;
    ortho.m[4] *= sideLeft;
    ortho.m[5] *= sideLeft;
    DrawList_loadMatrix(&ortho);
    if ((signed char)finishTextMsgReady == 0) {
        initLocalizedMessage(finishTextMsg, finishTextKey);
        finishTextMsgReady = 1;
    }
    if ((signed char)startTextMsgReady == 0) {
        initLocalizedMessage(startTextMsg, startTextKey);
        startTextMsgReady = 1;
    }
    if (*(unsigned int *)(startTextMsg + 8) != cacheGeneration) resolveLocalizedMessage(startTextMsg);
    {
        int msg = *(int *)(startTextMsg + 4);
        drawUITextf(-1, 0xC, msg, splitTextScale, scalarHalf * (float)sScreenWidth, iconScale3 + barShiftBase * (float)sScreenHeight);
    }
    finishTextY = (float)sScreenHeight * overlayYBase + splitTextYOffset;
    if (*(unsigned int *)(finishTextMsg + 8) != cacheGeneration) resolveLocalizedMessage(finishTextMsg);
    drawUITextf(-1, 0x24, *(int *)(finishTextMsg + 4), splitTextScale, scalarHalf * (float)sScreenWidth, finishTextY);
    DrawList_loadMatrix(&savedMatrix);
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
