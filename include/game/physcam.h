#ifndef GAME_PHYSCAM_H
#define GAME_PHYSCAM_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PhysCamVec3 {
    float x;
    float y;
    float z;
} PhysCamVec3;

typedef struct PhysCamFrame {
    float rot[9];    /* +0x00..+0x23 (3x3 rotation matrix) */
    float pos[3];    /* +0x24..+0x2F (camera position: x, y, z) */
    float unk30;     /* +0x30 */
    float fovTan;    /* +0x34 */
    unsigned char pad38[0x08];
    int height;      /* +0x40 */
    int width;       /* +0x44 */
    float nearZ;     /* +0x48 */
    unsigned char pad4C[0x0C];
    int mode;        /* +0x58 */
} PhysCamFrame;

typedef struct PhysCamOffsetCfg {
    unsigned char pad00[0x10];
    float scale;     /* +0x10 */
    float liftScale; /* +0x14 */
} PhysCamOffsetCfg;

/*
 * Shared layout for an Excite Truck PhysCam slot (sCameras[4] at lbl_80499080,
 * stride 0x228, TU 0x80265DD8..0x8026A584).
 */
typedef struct PhysCam {
    unsigned char pad000[0x008];
    float unk008;            /* +0x008 */
    float unk00C;            /* +0x00C */
    unsigned char pad010[0x018];
    float up[3];             /* +0x028..+0x033 */
    unsigned char pad034[0x00C];
    float pos40[3];          /* +0x040..+0x04B */
    unsigned char pad04C[0x06C];
    int subjectId;           /* +0x0B8 */
    unsigned char pad0BC[0x07C];
    unsigned char resetFlag0;/* +0x138 */
    unsigned char resetFlag1;/* +0x139 */
    unsigned char pad13A[0x002];
    float unk13C;            /* +0x13C */
    unsigned char pad140[0x004];
    int mode144;             /* +0x144 */
    int mode148;             /* +0x148 */
    int target14C;           /* +0x14C */
    int target150;           /* +0x150 */
    unsigned char pad154[0x004];
    float startVal;          /* +0x158 */
    float slotIndexF;        /* +0x15C */
    unsigned char noiseWalk[0x18];    /* +0x160..+0x177 */
    unsigned char splineCursor[0x1C]; /* +0x178..+0x193 */
    float viewAngle;         /* +0x194 */
    float unk198;            /* +0x198 */
    float unk19C;            /* +0x19C */
    unsigned char pad1A0[0x004];
    float helperMatA[12];    /* +0x1A4..+0x1D3 */
    float helperMatB[6];     /* +0x1D4..+0x1EB */
    int unk1EC;              /* +0x1EC */
    float bottom1F0;         /* +0x1F0 */
    float limit1F4;          /* +0x1F4 */
    float viewMatrix[12];    /* +0x1F8..+0x227 */
} PhysCam;                   /* size 0x228 */

#ifdef __cplusplus
}
#endif

#endif /* GAME_PHYSCAM_H */
