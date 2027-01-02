// cpulight - cpu lighting ("I only cpu-light from 8888 textures").
// Recovered TU window 0x802DB2D4..0x802DD430+thunk (see docs/attribution_analysis.md).
// Static-init thunk initCpuLightBillboardBatch (+ .ctors slot 0x802ED5DC) remains in
// auto/text_802DD430_.c pending a promotion pass.
#include "revolution/GX/GXHardware.h"
extern void GXSetAlphaCompare(int, unsigned char, int, unsigned char, int);
extern void bindTextureSlotToUnit(int, int);
extern void GXSetupCpuLightTevPipeline(void);
extern void *gCpuLightLastDrawSurf;
extern unsigned char gCpuLightTwoPassAlpha, gCpuLightClampWrapS, gCpuLightSpriteBatchMode, gAlphaCompareRef;
extern unsigned char gCpuLightBillboardBatch[];
extern void gxApplyTransformRecord(int);
extern void drawFifoTriangles(int, int, int, int);
extern void GXSetZMode(int, int, int);
extern void GXSetNumChans(int);
extern void GXSetChanCtrl(int, int, int, int, int, int, int);
extern unsigned char gCpuLightEnableFlag;
extern double lbl_80565058, lbl_80565070;
extern float lbl_80565050, lbl_80565060, lbl_80565064, lbl_80565068, lbl_80565078;
extern void GXSetNumTexGens(unsigned char);
extern void GXSetNumTevStages(unsigned char);
extern double mslLog2(double);
extern double powThunk(double, double);
extern double ceil(double);
extern double __fabs(double);
extern void gxSetIndirectTexture(int, int, float, float);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct { unsigned char r, g, b, a; } fn_802DCAE4_GXColor;
extern void GXSetTevKColor(int, fn_802DCAE4_GXColor);

extern unsigned char gCpuLightIndirectPassActive;
extern int gGxDrawSyncCount;
extern void gxInitRenderState(void);
extern void GXSetTevKAlphaSel(int, int);
extern void GXSetBlendMode(int, int, int, int);
extern unsigned char gCpuLightMode, gCpuLightEnableFlag;
extern signed char gCpuLightTexDirty;
extern int gCpuLightCachedTevAlpha, gCpuLightNumTex;
#pragma push
#pragma small_data off
extern void *gCpuLightTextures[];
#pragma pop
extern void *drGetActiveTexRecord(void);
extern void *gCpuLightCachedPositionArray;
extern void *gCpuLightCachedVertexCount;
extern void GXLoadTexMtxImm(float *, unsigned int, unsigned char);
extern void GXLoadTexObj(void *, int);
extern float gCpuLightTexScale;
extern float lbl_80565040, lbl_80565044, lbl_80565048, lbl_8056504C;
extern unsigned char cpuLightParams[];
extern unsigned char sCpuLightTexMtx0Template[];
extern unsigned char sTexMtx2x4Template[];
extern unsigned char gCpuLightTwoPassAlpha, gAlphaCompareRef;
#pragma scheduling invalid_target
/* Clear the two-pass-alpha flag and configure GX alpha compare to pass alpha greater
   than the alpha reference byte (0xE4) of the first bound CPU-light texture. */
void setupCpuLightAlphaCompare(void) {
    gCpuLightTwoPassAlpha = 0;
    gAlphaCompareRef = ((unsigned char *)gCpuLightTextures[0])[0xE4];
    GXSetAlphaCompare(4, ((unsigned char *)gCpuLightTextures[0])[0xE4], 1, 0, 0);
}

/* Collect the bound CPU-light texture objects for a draw mode into dest: one for
 * mode 0, two for mode 2, or three for mode 1. */
void copyCpuLightTextures(void *dest, int mode) {
    void **dst = (void **)dest;

    switch (mode) {
    case 0:
        dst[0] = gCpuLightTextures[0];
        return;
    case 2:
        dst[0] = gCpuLightTextures[0];
        dst[1] = gCpuLightTextures[1];
        return;
    case 1:
        dst[0] = gCpuLightTextures[0];
        dst[1] = gCpuLightTextures[1];
        dst[2] = gCpuLightTextures[2];
        return;
    }
}

#pragma scheduling on
int CpuLight_GetTevColorInput(int mode, int textureIndex) {
    /* TEV colour input for GXSetTevOrder: GX_COLOR0A0 for the first texture in 2-texture mode 2, else GX_COLOR_NULL. */
    int color = GX_COLOR_NULL;
    if (mode == 2) {
        if (textureIndex == 0) color = GX_COLOR0A0;
    }
    return color;
}

/* Configure a minimal two-stage TEV setup for CPU-light draws: both stages replace colour, stage 1 with APREV/ZERO alpha inputs. */ void setupCpuLightTevReplace(void) {
    /* Configure a minimal two-stage TEV setup for CPU-light draws: both stages replace colour, stage 1 with APREV/ZERO alpha inputs. */
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOp(GX_TEVSTAGE1, GX_REPLACE);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
}

#pragma push
#pragma processor 750
/* Sets up the four TEV stages of CPU-light draw mode 1: stage 0 replaces the
 * colour, stage 1 passes it through taking alpha from the texture, stage 2
 * modulates, and stage 3 passes colour through with alpha from APREV and TEXA. */
/* Sets up the four TEV stages of CPU-light draw mode 1: stage 0 replaces the colour, stage 1 passes it through taking alpha from the texture, stage 2 modulates, and stage 3 passes colour through with alpha from APREV and TEXA. */ void cpulightSetupTevForMode1(void) {
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOp(GX_TEVSTAGE1, GX_PASSCLR);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevOp(GX_TEVSTAGE2, GX_MODULATE);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevOp(GX_TEVSTAGE3, GX_PASSCLR);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
}
#pragma push
#pragma scheduling on
/* Build two 2x4 texture matrices from the global light-parameter block (params[3]/[4] -> TEXMTX0, params[6]/[7] -> TEXMTX1, all other entries zero) and load them into GX_TEXMTX0/GX_TEXMTX1. */ void loadCpuLightTexMtx01(void) {
    /* Build the CPU-light pass's two 2x4 texture matrices from the global light
     * parameter block and load them into GX_TEXMTX0 and GX_TEXMTX1: TEXMTX0 takes
     * its U/V terms from params[3]/params[4], TEXMTX1 from params[6]/params[7],
     * and every other matrix entry is zero. */
    int texMtx[16];
    float *params = (float *)cpuLightParams;
    texMtx[8] = 0;
    texMtx[14] = 0;
    texMtx[0] = 0;
    texMtx[6] = 0;
    texMtx[9] = 0;
    texMtx[10] = 0;
    texMtx[11] = 0;
    texMtx[12] = 0;
    texMtx[13] = 0;
    texMtx[15] = 0;
    *(float *)&texMtx[8] = params[3];
    *(float *)&texMtx[14] = params[4];
    texMtx[1] = 0;
    texMtx[2] = 0;
    texMtx[3] = 0;
    texMtx[4] = 0;
    texMtx[5] = 0;
    texMtx[7] = 0;
    *(float *)&texMtx[0] = params[6];
    *(float *)&texMtx[6] = params[7];
    GXLoadTexMtxImm((float *)texMtx + 8, GX_TEXMTX0, GX_MTX_2x4);
    GXLoadTexMtxImm((float *)texMtx, GX_TEXMTX1, GX_MTX_2x4);
}
#pragma pop
void loadCpuLightTexMtxScaled(void) {
    /* Load texture matrix 0x1E (GX_MTX2x4): copy the 8-word template into a
       scratch matrix, overwrite the X/Y scale entries with the CPU-light
       parameter block's scale, and upload it. */
    int texMtx[8];
    int *templateWords = (int *)sTexMtx2x4Template;
    float *lightParams = (float *)cpuLightParams;
    texMtx[0] = templateWords[0]; texMtx[1] = templateWords[1]; texMtx[2] = templateWords[2]; texMtx[3] = templateWords[3];
    texMtx[4] = templateWords[4]; texMtx[5] = templateWords[5]; texMtx[6] = templateWords[6]; texMtx[7] = templateWords[7];
    *(float *)&texMtx[0] = lightParams[3];
    *(float *)&texMtx[6] = lightParams[3];
    GXLoadTexMtxImm((float *)texMtx, 0x1e, 1);
}
#pragma scheduling on
/* Load texture matrix 0x1E (GX_MTX2x4) from the sCpuLightTexMtx0Template template (translation 0.5, 0.5), setting X/Y scale to gCpuLightTexScale (1.0f). */
/* Load texture matrix 0x1E (GX_MTX2x4) from the sCpuLightTexMtx0Template template (translation 0.5, 0.5), setting X/Y scale to gCpuLightTexScale (1.0f). */ void CpuLight_LoadTexMtx0(void) {
    int texMtx[8];
    int *texMtxSrc = (int *)sCpuLightTexMtx0Template;

    texMtx[0] = texMtxSrc[0];
    texMtx[1] = texMtxSrc[1];
    texMtx[2] = texMtxSrc[2];
    texMtx[3] = texMtxSrc[3];
    texMtx[4] = texMtxSrc[4];
    texMtx[5] = texMtxSrc[5];
    texMtx[6] = texMtxSrc[6];
    texMtx[7] = texMtxSrc[7];
    *(float *)&texMtx[0] = gCpuLightTexScale;
    *(float *)&texMtx[6] = gCpuLightTexScale;
    GXLoadTexMtxImm((float *)texMtx, 0x1e, 1);
}
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Layout of a CPU-light texture record (the same object setupCpuLightAlphaCompare reads at 0xE4):
 * the primary GX TexObj is embedded at 0x24, an optional second map at 0x78, and the
 * byte at 0xCC flags that the second map exists. */
#define CPULIGHT_TEX_PRIMARY_OFF   0x24
#define CPULIGHT_TEX_SECONDARY_OFF 0x78
#define CPULIGHT_TEX_HAS_SECOND    0xCC
/* Load each active texture object into GX and assign TEV stages: one stage per texture, plus an extra stage for textures carrying a second map. Returns the number of TEV stages configured. */
int cpulightLoadTexObjsAndSetTev(void **texObjs, int mode) {
    extern int gCpuLightNumTex;
    extern void GXLoadTexObj(void *, int);
    extern void GXSetTevOrder(int, int, int, int);
    extern void GXSetNumTexGens(unsigned char);
    void **objIter = texObjs;
    int tevStage = 0;
    int nextTexMap = 0;
    unsigned char *texObj;
    int texIndex = 0;
    while (texIndex < gCpuLightNumTex) {
        int baseTexMap;
        unsigned char *baseTexObj;
        texObj = *objIter;
        baseTexMap = nextTexMap;
        baseTexObj = texObj + CPULIGHT_TEX_PRIMARY_OFF;
        nextTexMap = baseTexMap + 1;
        GXLoadTexObj(baseTexObj, baseTexMap);
        if (texObj[CPULIGHT_TEX_HAS_SECOND]) {
            int extraTexMap = nextTexMap++;
            GXLoadTexObj(texObj + CPULIGHT_TEX_SECONDARY_OFF, extraTexMap);
            GXSetTevOrder(tevStage++, texIndex, extraTexMap, GX_COLOR_NULL);
        }
        {
            int curTevStage = tevStage++;
            GXSetTevOrder(curTevStage, texIndex, baseTexMap, CpuLight_GetTevColorInput(mode, texIndex));
        }
        objIter++;
        texIndex++;
    }
    GXSetNumTexGens((unsigned char)gCpuLightNumTex);
    return tevStage;
}

// Re-applies this module's GX pipeline for one of its three draw modes, and only
// when the mode's textures changed: the flag is raised by the texture setters
// (cpulightResetGxCache / cpulightSetTexture) and cleared here, and each draw entry point calls
// this for its mode right before sending its display list. It sets the alpha
// compare from the texture entry, loads the mode's textures with their TEV order
// (returning how many TEV stages that needs), picks the TEV stages and the
// texture coordinate generation of the mode, and blends on the source alpha.
/* Re-applies this module's GX pipeline for one of three draw modes, but only when the texture-changed flag (raised by the texture setters, cleared here) is set: sets alpha compare from the bound texture, loads the mode's textures with TEV order, selects the mode's TEV stages and texture-coordinate generation, and blends on source alpha. */ void cpulightSetupGxForMode(int mode) {
    void *texObjs[3];
    int numTevStages;

    if ((unsigned char)gCpuLightTexDirty != 0) {
        gCpuLightTexDirty = 0;
        setupCpuLightAlphaCompare();
        copyCpuLightTextures(texObjs, mode);
        numTevStages = cpulightLoadTexObjsAndSetTev(texObjs, mode);
        switch (mode) {
        case 0:
            setupCpuLightTevReplace();
            break;
        case 1:
            cpulightSetupTevForMode1();
            break;
        case 2:
            // stage 0: the texture modulated by the vertex colour, alpha from the vertex
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            if (numTevStages >= 2) {
                // stage 1: keep the previous colour where the second texture is lit
                GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_COMP_R8_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
                GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_C1, GX_CC_TEXC, GX_CC_A1, GX_CC_CPREV);
                GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
                GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            }
            break;
        }
        GXSetNumTevStages((unsigned char)numTevStages);
        switch (mode) {
        case 0:
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
            break;
        case 1:
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
            break;
        case 2:
            CpuLight_LoadTexMtx0();
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
            break;
        }
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
}

/* SetCpuLightBlendMode: set additive alpha blending for one CPU-lit billboard
 * batch; the first light of a chain replaces the framebuffer (dst=ZERO) while
 * later ones add to it (dst=ONE). Skipped in the second lighting mode. */
/* Set additive alpha blending for one CPU-lit billboard batch; the first light of a chain replaces the framebuffer (dst=ZERO), later ones add (dst=ONE); skipped in the second lighting mode. */ void setCpuLightBlendMode(int replaceFramebuffer) {
    if (gCpuLightMode != 0)
        return;
    if (replaceFramebuffer != 0) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ZERO, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    }
}

/* Sets up GX for one batch of CPU-lit billboards and picks the pipeline for it.

 * The two 2x4 texture matrices of the light pass are copied out of the read-only
 * matrix pair and loaded into GX_TEXMTX2 and GX_TEXMTX3 (loadCpuLightTexMtx01 loads the
 * GX_TEXMTX0/GX_TEXMTX1 pair next to them), the alpha compare is set to always
 * pass, and then one of the two texture sets of gCpuLightTextures is bound to texmaps
 * 0-4: each entry is a texture wrapper whose first GXTexObj sits at +0x24 and
 * whose second one at +0x78. The first lighting mode binds the plain textures and
 * installs GXSetupFiveStageTevPipelineA; the second mode (gCpuLightMode) binds the
 * set that includes the two extra textures, installs
 * GXSetupFiveStageTevPipelineB and turns the Z test off, because that mode
 * replays the batch a second time with colour writes off to fill the Z buffer. */
/* Set up GX for one CPU-lit billboard batch: load the two light-pass 2x4 matrices into TEXMTX2/3, set alpha compare, then bind the chosen gCpuLightTextures set and install TEV pipeline A or B (the second mode disables Z testing for a depth-fill replay). */ void setupCpuLightPass(unsigned char secondMode) {
    extern unsigned char lbl_802FAD18[];   /* the light pass's 2x4 matrix, GX_TEXMTX2 */
    extern unsigned char lbl_802FAD38[];   /* the light pass's 2x4 matrix, GX_TEXMTX3 */
    extern void *gCpuLightTextures[];           /* the light pass's textures: GXTexObj at +0x24, a second at +0x78 */
    extern void GXSetupFiveStageTevPipelineA(void);
    extern void GXSetupFiveStageTevPipelineB(void);
    int lightMatrix2[8];
    int lightMatrix3[8];
    int *matrixSource;
    int matrixIndex;

    matrixSource = (int *)lbl_802FAD18;
    for (matrixIndex = 0; matrixIndex < 8; matrixIndex++)
        lightMatrix2[matrixIndex] = matrixSource[matrixIndex];
    GXLoadTexMtxImm((float *)lightMatrix2, GX_TEXMTX2, 1 /* GX_MTX2x4_TB */);

    matrixSource = (int *)lbl_802FAD38;
    for (matrixIndex = 0; matrixIndex < 8; matrixIndex++)
        lightMatrix3[matrixIndex] = matrixSource[matrixIndex];
    GXLoadTexMtxImm((float *)lightMatrix3, GX_TEXMTX3, 1 /* GX_MTX2x4_TB */);

    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    loadCpuLightTexMtx01();
    if (secondMode == 0) {
        GXLoadTexObj((unsigned char *)gCpuLightTextures[0] + 0x24, GX_TEXMAP0);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[1] + 0x24, GX_TEXMAP1);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[2] + 0x24, GX_TEXMAP2);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[2] + 0x78, GX_TEXMAP3);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[3] + 0x24, GX_TEXMAP4);
        GXSetupFiveStageTevPipelineA();
    } else {
        GXLoadTexObj((unsigned char *)gCpuLightTextures[0] + 0x24, GX_TEXMAP0);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[1] + 0x24, GX_TEXMAP1);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[1] + 0x78, GX_TEXMAP2);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[2] + 0x24, GX_TEXMAP3);
        GXLoadTexObj((unsigned char *)gCpuLightTextures[2] + 0x78, GX_TEXMAP4);
        GXSetupFiveStageTevPipelineB();
        GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_DISABLE);
    }
}

#pragma dont_inline reset
#pragma use_lmw_stmw on

/* Bind the CPU-light position vertex array: when the cached buffer changes, reset the vertex descriptor, set GX attribute 9 to three floats, point GX at the buffer and flush it from the data cache. */
void bindCpuLightPositionArray(int positionArray, int vertexCount) {
    /* Bind the CPU-light position vertex array: only when the cached buffer changes,
       reset the vertex descriptor, describe attribute GX_VA_POS as 3 floats indexed
       16-bit, point GX at the buffer and flush its vertexCount * 12 bytes from the
       data cache. */
    if ((void *)gCpuLightCachedPositionArray != (void *)positionArray) {
        gCpuLightCachedPositionArray = (void *)positionArray;
        gCpuLightCachedVertexCount = (void *)vertexCount;
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, (void *)positionArray, 0xC);
        DCFlushRange((void *)positionArray, vertexCount * 0xC);
    }
}

extern void setupCpuLightPositionsMode1(int,int);
/* Configure GX to draw the indexed position array for the mode-1 CPU-light pass, but
 * only when the cached array pointer changes; then flush its vertex data from the
 * data cache. */
void setupCpuLightPositionsMode1(int positionArray, int vertexCount) {
    if ((void *)gCpuLightCachedPositionArray != (void *)positionArray) {
        gCpuLightCachedPositionArray = (void *)positionArray;
        gCpuLightCachedVertexCount = (void *)vertexCount;
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, (void *)positionArray, 0xC);
        DCFlushRange((void *)positionArray, vertexCount * 0xC);
    }
}

extern void setupCpuLightPositionsMode0(int,int);
/* Sets up the GX position vertex array (GX_VA_POS, XYZ floats, GX_INDEX16) when the
 * cached buffer changes, then flushes the new buffer from the data cache. */
/* Bind the CPU-light position vertex array for mode 0: when the cached buffer changes, reset the vertex descriptor, configure GX_VA_POS as XYZ floats fed from an index-16 array, and flush the buffer from the data cache. */ void setupCpuLightPositionsMode0(int positionBuffer, int vertexCount) {
    if ((void *)gCpuLightCachedPositionArray != (void *)positionBuffer) {
        gCpuLightCachedPositionArray = (void *)positionBuffer;
        gCpuLightCachedVertexCount = (void *)vertexCount;
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, (void *)positionBuffer, 0xC);
        DCFlushRange((void *)positionBuffer, vertexCount * 0xC);
    }
}

#pragma push
#pragma small_data off
/* Reset CPU-light GX vertex array cache/state and bind the default texture object. */
/* Reset the CPU-light GX vertex-array cache and texture state, then bind the currently active texture as the default. */ void cpulightResetGxCache(void) {
    void *boundTexture;
    void **textureSlots;
    gCpuLightCachedPositionArray = 0;
    gCpuLightCachedVertexCount = 0;
    gCpuLightTexDirty = 1;
    gCpuLightCachedTevAlpha = -1;
    boundTexture = drGetActiveTexRecord();
    gCpuLightNumTex = 1;
    textureSlots = (void **)&gCpuLightTextures;
    *textureSlots = boundTexture;
}
#pragma pop
/* Cached GX position vertex array: the buffer pointer and the vertex count. */
#define sCachedPositionArray gCpuLightCachedPositionArray
#define sCachedVertexCount   gCpuLightCachedVertexCount
void CpuLight_InvalidatePositionArray(void) {
    /* Invalidate the cached GX position array so the next setup reconfigures it. */
    gCpuLightCachedPositionArray = 0;
    gCpuLightCachedVertexCount = 0;
}

/* Stores tex in CPU-light texture slot `slot` (stamp it with the current draw-sync count and usage counter), counts the active slots, and marks the light state dirty. */ void cpulightSetTexture(int slot, void *tex) {
    if (tex != 0) {
        *(int *)((char *)tex + 0xEC) = gGxDrawSyncCount;
        (*(int *)((char *)tex + 0xF0))++;
    }
    gCpuLightTextures[slot] = tex;
    for (gCpuLightNumTex = 0; gCpuLightNumTex < 3 && gCpuLightTextures[gCpuLightNumTex] != 0; gCpuLightNumTex++) {
    }
    gCpuLightTexDirty = 1;
}

#pragma push
#pragma optimization_level 2
/* Turn CPU lighting on: restore the identity view transform and flush the GX
 * FIFO, enable the depth test, light color 0 (and its alpha) from the vertex
 * colors with no GX light, and latch the CPU-lighting enabled flag. */
void enableCpuLighting(void) {
    #pragma opt_propagation off
    int enable; // stays in a callee-saved register, as in the original

    gxApplyTransformRecord(0); // record 0 is the identity transform
    drawFifoTriangles(0, 0, 0, 0);
    enable = 1;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    gCpuLightEnableFlag = enable;
}
#pragma pop
void disableCpuLighting(void) {
    /* Disable CPU lighting: reinitialize the GX/TEV render state, reset TEV stage 0's
     * constant-alpha selector, and clear the CPU-lighting enabled flag. */
    gxInitRenderState();
    GXSetTevKAlphaSel(0, 0);
    gCpuLightEnableFlag = 0;
}

#pragma dont_inline on
/* Reset the CPU-light GX cache (vertex arrays, texture and TEV state), then record the
   lighting mode the following draws use. */
void setCpuLightMode(signed char lightMode) {
    cpulightResetGxCache();
    gCpuLightMode = lightMode;
}
#pragma dont_inline reset
typedef unsigned char u8;
extern void CpuLight_InvalidatePositionArray(void);
extern void GXResetTevSwapModes0To4(void);
extern void cpulightResetGxCache(void);
extern void gxInitRenderState(void);
extern void GXSetTevKAlphaSel(int, int);
extern void gxApplyTransformRecord(int);
extern void drawFifoTriangles(int, int, int, int);
extern void GXSetZMode(int, int, int);
extern void GXSetNumChans(int);
extern void GXSetChanCtrl(int, int, int, int, int, int, int);
extern u8 gCpuLightMode;
extern u8 gCpuLightEnableFlag;
extern int gGxDrawSyncCount, gCpuLightNumTex;
extern signed char gCpuLightTexDirty;
extern int gCpuLightCachedTevAlpha;
extern void *gCpuLightCachedPositionArray, *gCpuLightCachedVertexCount;
extern void *drGetActiveTexRecord(void);
extern void setupCpuLightPass(unsigned char);
extern void setCpuLightBlendMode(int);
extern void bindCpuLightPositionArray(int,int);
extern void replayTriangleFanList(unsigned short *__restrict, int);
extern void GXSetColorUpdate(int);
extern void GXSetZMode(int,int,int);
extern unsigned char gCpuLightMode;
#pragma dont_inline on
/* Reset per-frame render state: clear the CPU light tracking pointers
   (CpuLight_InvalidatePositionArray) and restore all TEV swap-mode selectors to their defaults
   (GXResetTevSwapModes0To4). */
/* Reset per-frame render state: invalidate the cached CPU-light position array (CpuLight_ClearState) and restore default TEV swap modes. */ void CpuLight_ResetFrameState(void) {
    CpuLight_InvalidatePositionArray();
    GXResetTevSwapModes0To4();
}

extern void GXBegin(int, int, unsigned short);
#pragma processor 750
#pragma use_lmw_stmw off
/* Replay a packed triangle-fan index list into the GX FIFO: each packet starts with its index count, followed by that many u16 vertex indices. */ /* Replay a packed triangle-fan index list into the GX FIFO, one packet of an index count followed by that many u16 vertex indices at a time. */ void replayTriangleFanList(unsigned short *__restrict list, int entryCount) {
    /* Replay a packed triangle-fan index list into the GX FIFO: each packet
       starts with its index count, followed by that many u16 vertex indices. */
    int packetSize;
    int i;
    volatile unsigned short *fifo = (volatile unsigned short *)0xCC008000;
    while (entryCount > 0) {
        packetSize = *list++;
        GXBegin(GX_TRIANGLEFAN, 0, packetSize);
        entryCount -= packetSize + 1;
        for (i = 0; i < packetSize; i++) {
            unsigned short vertexIndex = *list++;
            *fifo = vertexIndex;
        }
    }
}
#pragma push
#pragma use_lmw_stmw off
/* Draws one batch of CPU-lit billboards (a light's triangle-fan display list)
 * with the current lighting mode: applies the mode's texture and TEV setup, the
 * blend mode, points GX at the batch's position array and replays the list into
 * the FIFO.  `first` is the lowest light of a chain, which replaces the
 * framebuffer instead of adding to it; the light index is passed in unused.
 * In the second mode (gCpuLightMode) the list is replayed once more with colour
 * writes off and the Z test and Z write on, so the batch also fills the Z
 * buffer it was blended over. */
/* Draw one batch of CPU-lit billboards: set up the light pass, blend mode and position array, replay the triangle-fan list; in the second mode replay it again with color writes off to fill the Z buffer. */ void drawLitBillboardBatch(void* positions, s32 posCount, u16* fanList, s32 entryCount, s32 firstLight,
                 s32 lightIndex) {
    setupCpuLightPass(gCpuLightMode);
    setCpuLightBlendMode(firstLight);
    bindCpuLightPositionArray((int)positions, posCount);
    replayTriangleFanList(fanList, entryCount);
    if (gCpuLightMode != 0) {
        GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_ENABLE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetColorUpdate(GX_DISABLE);
        replayTriangleFanList(fanList, entryCount);
        GXSetColorUpdate(GX_ENABLE);
    }
}
#pragma pop
extern void GXSetBlendMode(int, int, int, int);
/* Forwarder: resets the CPU-light GX vertex-array cache and binds the default texture (cpulightResetGxCache). */
/* Thunk: resets the CPU-light GX vertex-array cache and binds the default texture before indexed CPU-light draws. */ void cpulightResetGxCacheThunk(void) {
    cpulightResetGxCache();
}

/* Forwarder: invalidate the cached GX position array/vertex count so the next
   setup reconfigures it (CpuLight_InvalidatePositionArray). */
/* Thunk: invalidates the cached GX position array/vertex count after indexed CPU-light draws. */ void cpulightInvalidatePositionArrayThunk(void) {
    CpuLight_InvalidatePositionArray();
}

/* Submit indexed GX triangle-fan primitives in CPU-light draw mode 0: apply the
   mode's GX pipeline and position array, then for each run in the index list read
   its fan length, begin a fan of that many indices and stream the indices to the
   GP FIFO. */
void drawCpuLightIndexedMode0(int positionArray, int vertexCount, unsigned short *__restrict indexList, int indexListSize) {
    int runLength;
    int idx;
    volatile unsigned short *fifo = (volatile unsigned short *)0xCC008000;

    cpulightSetupGxForMode(0);
    setupCpuLightPositionsMode0(positionArray, vertexCount);
    while (indexListSize > 0) {
        runLength = *indexList;
        indexList++;
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, runLength);
        indexListSize -= runLength + 1;
        #pragma unroll 8
        for (idx = 0; idx < runLength; idx++, indexList++) {
            *fifo = *indexList;
        }
    }
}

/* Forwarder: resets the CPU-light GX vertex-array cache and binds the default texture (same as cpulightResetGxCacheThunk). */
/* Thunk: resets the CPU-light GX vertex-array cache and binds the default texture before indexed CPU-light draws. */ void cpulightResetGxCacheTexThunk(void) { cpulightResetGxCache(); }

/* Forwarder: invalidates the cached GX position array/vertex count so the next setup reconfigures it (same as cpulightInvalidatePositionArrayThunk). */
/* Thunk: invalidate the cached GX position array/vertex count after mode-1/mode-2 CPU-light draws (CpuLight_InvalidatePositionArray). */ void cpulightInvalidatePositionArrayThunk2(void) { CpuLight_InvalidatePositionArray(); }

#pragma push
#pragma use_lmw_stmw off
/* Submit indexed GX triangle-fan primitives (mode 1): apply the mode 1 CPU-light
   state and position array, then for each run in the index list read its length,
   begin a fan of that many indices, and stream the indices to the GP FIFO. */
void drawCpuLightIndexedMode1(int positionArray, int vertexCount, unsigned short *__restrict indexList, int indexListSize) {
    int runLength;
    int idx;
    volatile unsigned short *fifo = (volatile unsigned short *)0xCC008000;

    cpulightSetupGxForMode(1);
    setupCpuLightPositionsMode1(positionArray, vertexCount);
    while (indexListSize > 0) {
        runLength = *indexList;
        indexList++;
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, runLength);
        indexListSize -= runLength + 1;
        #pragma unroll 8
        for (idx = 0; idx < runLength; idx++, indexList++) {
            *fifo = *indexList;
        }
    }
}

/* Prepare cpulight draw state for the given light mode: reset the cached GX state and texture matrix,
   bind the mode's texture to unit 1, load the two CPU-light textures into texmaps 0 and 1, set the
   alpha compare to always-pass, and configure the two-stage TEV/blend pipeline. */
/* Prepare the CPU-light draw state for one draw mode: reset the cached GX state and texture matrix, bind the mode's texture to unit 1, load the two CPU-light textures into texmaps 0/1, set alpha compare to always-pass, and configure the two-stage TEV/blend pipeline. */ void cpulightSetupDrawForMode(int drawMode) {
    cpulightResetGxCache();
    loadCpuLightTexMtxScaled();
    bindTextureSlotToUnit(drawMode, 1);
    GXLoadTexObj((unsigned char *)gCpuLightTextures[0] + 0x24, GX_TEXMAP0);
    GXLoadTexObj((unsigned char *)gCpuLightTextures[1] + 0x24, GX_TEXMAP1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetupCpuLightTevPipeline();
}

#pragma pop

extern void GXResetTevSwapModes0And1(void);
extern int GXGetTexObjMipMap(void *);
extern unsigned short GXGetTexObjWrapS(void *);
extern int GXGetTexObjFmt(void *);
extern void Abend_Panic(const char *);
extern char sCpuLight8888PanicMsg[];
extern char sCpuLight512PanicMsg[];
extern unsigned int gCpuLightTexData;
  
/* Clear the cached CPU-light state (CpuLight_ClearState), then restore the video TEV swap selectors and blend state. */ void CpuLight_ResetVideoState(void) {
    /* Clear the cached CPU-light state, then restore the video TEV swap and blend setup. */
    ((void (*)(void))CpuLight_InvalidatePositionArray)();
    GXResetTevSwapModes0And1();
}

extern float lbl_80565040, lbl_80565044, lbl_80565048;
extern void GXSetTevColor();
/* Draws an indexed triangle-fan overlay with a CPU-light fade alpha. */
#define CpuLight_SetPositionArray bindCpuLightPositionArray
#define CpuLight_AlphaScale lbl_80565040 /* 255.0f */
#define CpuLight_RoundHalf lbl_80565044  /* 0.5f */
#define CpuLight_Zero lbl_80565048       /* 0.0f */
/* Float 5 of the global cpu-light parameter block cpuLightParams (the same falloff
 * scale the surf shading uses): current light strength in 0..1. */
#define CpuLight_FadeScale (((float *)cpuLightParams)[5])
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Bind the CPU-light position array, update the faded TEV colour, then stream indexed triangle fans to the GX FIFO. */ void CpuLight_DrawFadeFans(int positionArray, int vertexCount, unsigned short *__restrict indexList, int indexListSize) {
    /* Point the GX position array at `positionArray` (vertexCount xyz vertices), fade TEV
     * colour 1 to round(255 * CpuLight_FadeScale) clamped to 0..255 (only when that byte
     * changed since the last call), then push every [count, index...] run of `indexList`
     * to the GP FIFO as a GX triangle fan until indexListSize words have been written. */
    float fadeFactor;
    float scaledAlpha;
    float roundedAlpha;
    int alpha;
    int positiveMask;
    int positiveAlpha;
    int roundedInt;
    unsigned char alphaByte;
    GXColor color;
    int indexCount;
    int i;
    unsigned short vertexIndex;
    volatile unsigned short *fifo = (volatile unsigned short *)GXFIFO_ADDR;
    CpuLight_SetPositionArray(positionArray, vertexCount);
    fadeFactor = CpuLight_FadeScale;
    scaledAlpha = CpuLight_AlphaScale * fadeFactor;
    if (scaledAlpha < CpuLight_Zero)
        roundedAlpha = scaledAlpha - CpuLight_RoundHalf;
    else
        roundedAlpha = CpuLight_RoundHalf + scaledAlpha;
    roundedInt = (int)roundedAlpha;
    positiveMask = -roundedInt & ~roundedInt;
    positiveMask >>= 31;
    positiveAlpha = roundedInt & positiveMask;
    alpha = 0xFF;
    if (positiveAlpha < 0xFF)
        alpha = positiveAlpha;
    alphaByte = (unsigned char)alpha;
    if (alphaByte != gCpuLightCachedTevAlpha) {
        color.b = 0xFF;
        color.g = 0xFF;
        color.r = 0xFF;
        color.a = alphaByte;
        gCpuLightCachedTevAlpha = alphaByte;
        GXSetTevColor(GX_TEVREG0, color);
    }
    while (indexListSize > 0) {
        indexCount = *indexList++;
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, indexCount);
        indexListSize -= indexCount + 1;
        for (i = 0; i < indexCount; ++i) {
            vertexIndex = *indexList++;
            *fifo = vertexIndex;
        }
    }
}
#pragma pop

/* Stubbed lookup hook: returns the passed pointer unchanged (identity), leaving every register untouched. */ void cpuLightLookupIdentityStub(void) {
    /* No-op default lookup hook: returns without touching any register. */
}

#pragma push
#pragma small_data off
/* Validate the CPU-light source GX texture (mipmap count 6, S wrap 0x200) and
 * cache its GX format, tagged with 0x80000000, for texel lookups. */
void validateCpuLightTex(void) {
    volatile unsigned char *cpuLightTexObj = (volatile unsigned char *)*(void **)&gCpuLightTextures;
    if (GXGetTexObjMipMap((void *)(cpuLightTexObj + 0x24)) != 6)
        ((void (*)(const char *, ...))Abend_Panic)(sCpuLight8888PanicMsg);
    if (GXGetTexObjWrapS((void *)(cpuLightTexObj + 0x24)) != 0x200)
        ((void (*)(const char *, ...))Abend_Panic)(sCpuLight512PanicMsg);
    gCpuLightTexData = GXGetTexObjFmt((void *)(cpuLightTexObj + 0x24)) + 0x80000000;
}
#pragma pop
extern int GXGetTexObjMipMap(void *);
extern unsigned short GXGetTexObjWrapS(void *);
extern int GXGetTexObjFmt(void *);
extern void Abend_Panic(const char *);
extern char sCpuLight8888PanicMsg[];
extern char sCpuLight512PanicMsg[];
extern unsigned int gCpuLightTexData;
/* Sample two vertically adjacent 16-bit CPU-light texels at (x,y) and pack them
 * as (lower texel << 16) | upper texel. */
int sampleCpuLightTexelPair(int x, unsigned int y) {
    int row = x / 4;
    int col = (int)y / 4;
    int tileX = x % 4;
    int tileY = (int)y % 4;
    int index = ((tileX + (tileY << 2)) << 4) / 8;
    char *tile = (char *)gCpuLightTexData + (row + (col << 7)) * 64 + index;
    int result = *(unsigned short *)(tile + 32) | ((unsigned int)*(unsigned short *)tile << 16);
    return result;
}

extern void bindTextureSlotToUnit(int, int);
extern void GXLoadPosMtxImm(float (*)[4], unsigned int);
extern void GXCallDisplayList(void *, unsigned int);
extern void PSMTXScale(float (*)[4], float, float, float);
extern int gxAllocDisplayListBuffer();
extern void drSetPassAlphaZState(int);
extern void gxLoadLightPosMtx(int, int);
extern void gxLoadPrimaryLightPosMtx(int);
extern void gxLoadTexMtx(void *, int);
extern void drUpdateDisplayList(void *);
extern void drDrawSurfStandard(void *);
extern void drDrawSurfCpuLitThunk(void *);
extern void buildViewXform(void);
extern void GXSetupThreeStageTevPipelineAlt(void);
extern void GXSetupTwoStageTevPipelineNoAlt(void);
extern void GXSetupAltTextureTevPipeline(void);
extern void GXSetupOneStageKColorTevPipelineA(void);
extern void GXSetupThreeStageTevPipeline(void);
extern void GXSetupModulateAddTevPipeline(void);
extern int __cntlzw(unsigned int);
#pragma scheduling invalid_target
#pragma push
#pragma optimization_level 3
#pragma cplusplus on
extern "C" void fn_802DC71C(int handle, int slot) {
    extern void GXLoadTexObj(void *, int);
    int useAlt;
    void *tex1;
    int wrapS;
    cpulightResetGxCache();
    gCpuLightLastDrawSurf = 0;
    bindTextureSlotToUnit(slot, 1);
    buildViewXform();
    tex1 = gCpuLightTextures[1];
    useAlt = *((unsigned char *)tex1 + 0xCC);
    *(bool *)&gCpuLightSpriteBatchMode = (*((unsigned char *)((void *(*)(int))cpuLightLookupIdentityStub)(handle) + 8) == 0x1D);
    wrapS = GXGetTexObjWrapS((unsigned char *)gCpuLightTextures[0] + 0x24);
    *(bool *)&gCpuLightClampWrapS = (wrapS == 0x200);
    GXLoadTexObj((unsigned char *)gCpuLightTextures[0] + 0x24, 0);
    GXLoadTexObj((unsigned char *)tex1 + 0x24, 1);
    if (useAlt != 0) GXLoadTexObj((unsigned char *)tex1 + 0x78, 2);
    if (gCpuLightSpriteBatchMode != 0) {
        if (useAlt != 0) GXSetupThreeStageTevPipelineAlt();
        else GXSetupTwoStageTevPipelineNoAlt();
        gCpuLightTwoPassAlpha = 0;
    } else {
        if (gCpuLightClampWrapS != 0) {
            if (useAlt != 0) GXSetupAltTextureTevPipeline();
            else GXSetupOneStageKColorTevPipelineA();
            validateCpuLightTex();
        } else if (useAlt != 0) GXSetupThreeStageTevPipeline();
        else GXSetupModulateAddTevPipeline();
        gCpuLightTwoPassAlpha = (*(unsigned int *)((unsigned char *)tex1 + 0xE0) >> 3) & 1;
    }
    GXSetAlphaCompare(4, *((unsigned char *)tex1 + 0xE4), 1, 0, 0);
    gAlphaCompareRef = *((unsigned char *)tex1 + 0xE4);
    *(unsigned int *)(gCpuLightBillboardBatch + 4) = 0;
    *(unsigned int *)(gCpuLightBillboardBatch + 0x214) = 0;
    *(unsigned char *)(gCpuLightBillboardBatch + 0x218) = 1;
    GXSetBlendMode(1, 4, 5, 5);
}
#pragma pop
#pragma cplusplus off
#pragma push
#pragma processor 750
void flushLightBatch(void)
{
int __repair_literal;

  float *coordOut;
  int byteOffset;
  unsigned int *colorOut;
  void *data;
  unsigned char *g;
  int i;
  int n;
  float *coords;
  unsigned int *colors;
  float matrix[3][4];
  float temp_f31;
  float temp_f30;
  float temp_f29;
  g = gCpuLightBillboardBatch;
__repair_literal = 0;

  if ((*((int *) (g + 4))) > __repair_literal)
  {
    colors = (unsigned int *) gxAllocDisplayListBuffer(0x28);
    coords = (float *) gxAllocDisplayListBuffer(0x50);
    if ((colors != 0) && (coords != 0))
    {
      if ((*((unsigned char *) (g + 0x218))) != 0)
      {
        drUpdateDisplayList(*((void **) (g + 0x214)));
      }
      data = ((void *(*)(void *)) cpuLightLookupIdentityStub)(*((void **) (gCpuLightBillboardBatch + 0x214)));
      n = *((int *) (gCpuLightBillboardBatch + 4));
      temp_f29 = lbl_80565040;
      colorOut = colors;
      temp_f30 = lbl_8056504C;
      temp_f31 = lbl_80565044;
      coordOut = coords;
      i = 0;
      byteOffset = 0;
      while (i < n)
      {
        unsigned char *r = (*((unsigned char **) gCpuLightBillboardBatch)) + byteOffset;
        int v = (int) (temp_f29 * (*((float *) (r + 0x30))));
        int c = 0xFF;
        v = (unsigned char) v;
        v = v & (((-v) & (~v)) >> 31);
        if (v < 0xFF)
        {
          c = v;
        }
        *colorOut = 0xFFFFFF00U | ((unsigned char) c);
        coordOut[0] = temp_f31 + ((*((float *) (r + 0x24))) / temp_f30);
        coordOut[1] = temp_f31 + ((*((float *) (r + 0x2C))) / temp_f30);
        gxLoadLightPosMtx((int) r, i);
        byteOffset += 0x34;
        colorOut++;
        coordOut += 2;
        i++;
      }

      if (i < 10)
      {
        int mtxId;
        PSMTXScale(matrix, lbl_80565048, lbl_80565048, lbl_80565048);
        mtxId = i * 3;
        while (i < 10)
        {
          GXLoadPosMtxImm(matrix, mtxId);
          mtxId += 3;
          i++;
        }

      }
      if ((*((unsigned char *) (gCpuLightBillboardBatch + 0x218))) != 0)
      {
        GXSetArray(9, *((void **) (((unsigned char *) data) + ((char) 0x20))), 0xC);
        GXSetArray(0xD, *((void **) (((unsigned char *) data) + 0x28)), 4);
      }
      GXSetArray(0xB, colors, 4);
      GXSetArray(0xE, coords, 8);
      GXCallDisplayList(*((void **) (((unsigned char *) data) + 0x30)), *((unsigned int *) (((unsigned char *) data) + 0x2C)));
      *((unsigned char *) (gCpuLightBillboardBatch + 0x218)) = 0;
    }
    *((int *) (gCpuLightBillboardBatch + 4)) = 0;
    *((void **) (gCpuLightBillboardBatch + 0x214)) = 0;
  }
  bindTextureSlotToUnit(-1, 1);
  CpuLight_InvalidatePositionArray();
}
#pragma pop

#pragma scheduling on
extern unsigned char gCpuLightTwoPassAlpha, gCpuLightClampWrapS, gCpuLightSpriteBatchMode;
extern void *gCpuLightLastDrawSurf;
extern float lbl_80565040, lbl_80565044, lbl_80565048, lbl_8056504C;
#pragma push
#pragma small_data off
extern unsigned char gCpuLightBillboardBatch[];
/** Queues a CPU light sprite: in batch mode it appends the light's transform words to
 * gCpuLightBillboardBatch and flushes the whole batch as a GX display list once full;
 * otherwise it draws the sprite immediately from the CPU light texture.
 * `handle` is the light state, `transform` holds its texture coords (+0x24/+0x2C),
 * `farg0` is the light's alpha/intensity. */
void queueLightSprite(void *handle, void *transform, float farg0) {
    unsigned char *g;
    void *data;
    float *coordOut;
    unsigned int *colorOut;
    void *input;
    void *state;
    int byteOffset;
    int i;
    int n;
    float *coords;
    unsigned int *colors;
    float matrix[3][4];
    float temp_f31;
    float temp_f30;
    float temp_f29;
    float alpha;
    int count;
    unsigned int first;
    unsigned int *dstWords;
    unsigned int *srcWords;

    input = transform;
    state = handle;
    alpha = farg0;
    if (gCpuLightSpriteBatchMode != 0) {
        g = gCpuLightBillboardBatch;
        srcWords = (unsigned int *)input;
        first = srcWords[0];
        dstWords = *(unsigned int **)g;
        count = *(int *)(g + 4);
        *(void **)(g + 0x214) = state;
        dstWords += count * 0xD;
        dstWords[1] = srcWords[1];
        *(int *)(g + 4) = count + 1;
        dstWords[4] = srcWords[4];
        dstWords[0] = first;
        dstWords[3] = srcWords[3];
        dstWords[2] = srcWords[2];
        dstWords[7] = srcWords[7];
        dstWords[6] = srcWords[6];
        dstWords[5] = srcWords[5];
        dstWords[8] = srcWords[8];
        dstWords[9] = srcWords[9];
        dstWords[10] = srcWords[10];
        dstWords[11] = srcWords[11];
        *(float *)(dstWords + 12) = alpha;
        if (*(int *)(gCpuLightBillboardBatch + 4) + 1 > *(int *)(gCpuLightBillboardBatch + 8)) {
            colors = (unsigned int *)gxAllocDisplayListBuffer(0x28);
            coords = (float *)gxAllocDisplayListBuffer(0x50);
            if (colors != 0 && coords != 0) {
                if (*(unsigned char *)(gCpuLightBillboardBatch + 0x218) != 0)
                    drUpdateDisplayList(*(void **)(gCpuLightBillboardBatch + 0x214));
                data = ((void *(*)(void *))cpuLightLookupIdentityStub)(*(void **)(gCpuLightBillboardBatch + 0x214));
                n = *(int *)(gCpuLightBillboardBatch + 4);
                temp_f29 = lbl_80565040;
                colorOut = colors;
                temp_f30 = lbl_8056504C;
                temp_f31 = lbl_80565044;
                coordOut = coords;
                i = 0;
                byteOffset = 0;
                while (i < n) {
                    unsigned char *r = *(unsigned char **)gCpuLightBillboardBatch + byteOffset;
                    int v = (int)(temp_f29 * *(float *)(r + 0x30));
                    int c = 0xFF;
                    v = (unsigned char)v;
                    v = v & ((-v & ~v) >> 31);
                    if (v < 0xFF) c = v;
                    *colorOut = 0xFFFFFF00U | (unsigned char)c;
                    coordOut[0] = temp_f31 + *(float *)(r + 0x24) / temp_f30;
                    coordOut[1] = temp_f31 + *(float *)(r + 0x2C) / temp_f30;
                    gxLoadLightPosMtx((int)r, i);
                    byteOffset += 0x34;
                    colorOut++;
                    coordOut += 2;
                    i++;
                }
                if (i < 10) {
                    int mtxId;
                    PSMTXScale(matrix, lbl_80565048, lbl_80565048, lbl_80565048);
                    mtxId = i * 3;
                    while (i < 10) {
                        GXLoadPosMtxImm(matrix, mtxId);
                        mtxId += 3;
                        i++;
                    }
                }
                if (*(unsigned char *)(gCpuLightBillboardBatch + 0x218) != 0) {
                    GXSetArray(9, *(void **)((unsigned char *)data + 0x20), 0xC);
                    GXSetArray(0xD, *(void **)((unsigned char *)data + 0x28), 4);
                }
                GXSetArray(0xB, colors, 4);
                GXSetArray(0xE, coords, 8);
                GXCallDisplayList(*(void **)((unsigned char *)data + 0x30), *(unsigned int *)((unsigned char *)data + 0x2C));
                *(unsigned char *)(gCpuLightBillboardBatch + 0x218) = 0;
            }
            *(int *)(gCpuLightBillboardBatch + 4) = 0;
            *(void **)(gCpuLightBillboardBatch + 0x214) = 0;
        }
    } else {
        if (gCpuLightClampWrapS != 0) {
            fn_802DCAE4_GXColor col;
            float t = lbl_80565040 * alpha;
            float rounded;
            int a;
            unsigned int pixel;
            if (t < lbl_80565048)
                rounded = t - lbl_80565044;
            else
                rounded = lbl_80565044 + t;
            a = 0xFF;
            {
                int raw = (int)rounded;
                int masked = raw & ((-raw & ~raw) >> 31);
                if (masked < 0xFF) a = masked;
            }
            pixel = sampleCpuLightTexelPair(((int)*(float *)((unsigned char *)input + 0x24) / 4) + 0x100,
                                ((int)*(float *)((unsigned char *)input + 0x2C) / 4) + 0x100);
            col.r = (unsigned char)(pixel >> 16);
            col.g = (unsigned char)(pixel >> 8);
            col.b = (unsigned char)pixel;
            col.a = a;
            GXSetTevKColor(1, col);
        } else {
            float matrix[2][4];
            float x = *(float *)((unsigned char *)input + 0x24);
            float scale = lbl_8056504C;
            float y = *(float *)((unsigned char *)input + 0x2C);
            matrix[0][0] = lbl_80565048;
            matrix[0][1] = lbl_80565048;
            matrix[0][2] = lbl_80565048;
            matrix[1][0] = lbl_80565048;
            matrix[1][1] = lbl_80565048;
            matrix[1][2] = lbl_80565048;
            matrix[0][3] = lbl_80565044 + x / scale;
            matrix[1][3] = lbl_80565044 + y / scale;
            gxLoadTexMtx(0, (int)matrix);
            {
                fn_802DCAE4_GXColor col;
                float t = lbl_80565040 * alpha;
                float rounded;
                int a;
                if (t < lbl_80565048)
                    rounded = t - lbl_80565044;
                else
                    rounded = lbl_80565044 + t;
                a = 0xFF;
                {
                    int raw = (int)rounded;
                    int masked = raw & ((-raw & ~raw) >> 31);
                    if (masked < 0xFF) a = masked;
                }
                if ((unsigned char)a != gCpuLightCachedTevAlpha) {
                    fn_802DCAE4_GXColor color;
                    color.a = a; color.b = 0xFF; color.g = 0xFF; color.r = 0xFF;
                    GXSetTevKColor(1, color);
                }
            }
        }
        gxLoadPrimaryLightPosMtx((int)input);
        if (gCpuLightLastDrawSurf != state) {
            gCpuLightLastDrawSurf = state;
            if (gCpuLightTwoPassAlpha != 0) {
                drDrawSurfCpuLitThunk(state);
                return;
            }
            drDrawSurfStandard(state);
            return;
        }
        if (gCpuLightTwoPassAlpha != 0) {
            drSetPassAlphaZState(0);
            GXCallDisplayList(*(void **)((unsigned char *)state + 0x30), *(unsigned int *)((unsigned char *)state + 0x2C));
            drSetPassAlphaZState(1);
            GXCallDisplayList(*(void **)((unsigned char *)state + 0x30), *(unsigned int *)((unsigned char *)state + 0x2C));
        } else {
            GXCallDisplayList(*(void **)((unsigned char *)state + 0x30), *(unsigned int *)((unsigned char *)state + 0x2C));
        }
    }
}
#pragma optimization_level 4
/* Set up the CPU-light indirect (bump-map) pass: bind the pass texture to
 * texcoord slot 1 unless texSlot1 == -2, derive a base-2 indirect-matrix scale
 * from the light level and load it into indirect matrix 1, then configure the
 * indirect TEV and vertex state. indTexSlot == -2 skips the indirect setup;
 * arg0 is unused. */
void CpuLight_BeginIndirectPass(int arg0, int indTexSlot, int texSlot1, float lightLevel, float texScale) {
    float logDiff;
    float magnitude;
    float sign;
    float base;
    float scale;
    int clampedExp;
    int rawExp;
    int scaleExp;
    float powResult;
    fn_802DCAE4_GXColor col;

    gCpuLightTexScale = texScale;
    cpulightResetGxCache();
    if (texSlot1 != -2) {
        bindTextureSlotToUnit(texSlot1, 1);
    }
    cpulightSetupGxForMode(2);
    if (indTexSlot != -2) {
        gCpuLightIndirectPassActive = 1;
        base = lbl_80565050 * lightLevel;
        logDiff = (float)mslLog2(lbl_80565058) - (float)mslLog2(base);
        magnitude = (float)ceil(lbl_80565060 + (float)__fabs(logDiff));
        if (logDiff > lbl_80565048) {
            sign = lbl_80565064;
        } else {
            sign = lbl_80565068;
        }
        clampedExp = -0x2E;
        rawExp = (int)(sign * magnitude);
        if (rawExp > -0x2E) {
            clampedExp = rawExp;
        }
        scaleExp = 0x11;
        if (clampedExp < 0x11) {
            scaleExp = clampedExp;
        }
        powResult = (float)powThunk(lbl_80565070, (float)scaleExp);
        scale = base * lbl_80565078 / powResult;
        gxSetIndirectTexture(getTextureSlotTexObj(indTexSlot), scaleExp, scale, scale);
        GXSetNumIndStages(1);
        GXSetTevIndirect(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_ST, GX_ITM_0, GX_ITW_OFF,
                         GX_ITW_OFF, FALSE, FALSE, GX_ITBA_OFF);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, gCpuLightNumTex, GX_TEXMAP2);
        GXSetNumTexGens((unsigned char)(gCpuLightNumTex + 1));
        GXSetTexCoordGen2(gCpuLightNumTex, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX2, FALSE, GX_PTIDENTITY);
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    col.r = 0xC0;
    col.g = 0xC0;
    col.b = 0xC0;
    col.a = 0x14;
    GXSetTevColor(GX_TEVREG1, col);
}

#pragma pop
/* End the indirect-texture pass CpuLight_BeginIndirectPass set up: clear the
 * indirect tex matrix flag if a pass is running, forget the cached position
 * array, unbind the pass' texture from texcoord slot 1, turn indirect stages
 * off and leave tev stage 0 sampling directly. */
void CpuLight_EndIndirectPass(void) {
    /* Whether CpuLight_BeginIndirectPass left an indirect-texture pass running. */
#define indirectPassRunning gCpuLightIndirectPassActive
#define ClearIndTexMtxFlag gxClearIndTexMtxFlag /* gRenderRequest[13]: indirect tex matrix loaded */
#define ForgetPositionArray CpuLight_InvalidatePositionArray /* cached position array + vertex count */
#define BindTextureSlot bindTextureSlotToUnit /* (texture handle, texcoord slot) */
#define NO_TEXTURE (-1) /* BindTextureSlot's "clear this slot" handle */
#define TEXCOORD_SLOT_INDIRECT 1 /* the slot the indirect pass' texture sits in */

    if (indirectPassRunning != 0) {
        ClearIndTexMtxFlag();
        indirectPassRunning = 0;
    }
    ForgetPositionArray();
    BindTextureSlot(NO_TEXTURE, TEXCOORD_SLOT_INDIRECT);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
#undef indirectPassRunning
#undef ClearIndTexMtxFlag
#undef ForgetPositionArray
#undef BindTextureSlot
#undef NO_TEXTURE
#undef TEXCOORD_SLOT_INDIRECT
}

/* The vertex record the light renderer builds and points the GX vertex arrays
 * at: a position, one RGBA8 color and one texture coordinate, 24 bytes. */
typedef struct { f32 x, y, z; } LightVec3;
typedef struct { LightVec3 pos; u32 color; f32 u, v; } LightVtx;

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draws one batch of CPU-lit geometry as an indexed triangle list: points the
 * position, color 0 and texture coordinate 0 arrays at the vertex buffer,
 * flushes it and begins a GX_TRIANGLES draw in vertex format 0, writing each
 * 16-bit index three times (once per array) to the FIFO. */
void CpuLight_DrawIndexedTriangles(LightVtx *__restrict vertices, s32 vertexCount,
                                   u16 *__restrict indices, s32 indexCount) {
    register s32 listIndex;
    u16 vertexIndex;
    volatile u16 *fifo = (volatile u16 *)0xCC008000;

    /* Draw one batch of CPU-lit geometry as an indexed triangle list: bind the
     * position/color/texcoord arrays, flush the vertices, then push each 16-bit
     * index three times (once per array) into a GX_TRIANGLES draw. */
    GXSetArray(GX_VA_POS, vertices, sizeof(LightVtx));
    GXSetArray(GX_VA_CLR0, (char *)&vertices->color, sizeof(LightVtx));
    GXSetArray(GX_VA_TEX0, (char *)&vertices->u, sizeof(LightVtx));
    DCFlushRange(vertices, vertexCount * sizeof(LightVtx));
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16)indexCount);
    for (listIndex = 0; listIndex < indexCount; ++listIndex) {
        vertexIndex = indices[listIndex];
        *fifo = vertexIndex;
        *fifo = vertexIndex;
        *fifo = vertexIndex;
    }
}
#pragma pop
/* Bump-allocate the CPU-light renderer's vertex buffer (callers ask for 0x6000
   bytes) from the GX dynamic display-list buffer and return its base. */
int cpulightAllocVertexBuffer(int size) {
    return gxAllocDisplayListBuffer(size);
}

