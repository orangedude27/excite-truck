#ifndef GAME_AI_DRIVER_H
#define GAME_AI_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AIDriverControlOut {
    float targetX;         /* +0x00 */
    float targetY;         /* +0x04 */
    float speedOrThrottle; /* +0x08 */
    float steerOrTarget;   /* +0x0C */
} AIDriverControlOut;

typedef struct AISideData {
    unsigned int unk00; /* +0x00 */
    float pos;          /* +0x04 */
    float dist;         /* +0x08 */
    float vel;          /* +0x0C */
    unsigned char pad10[0x08];
    int carId;          /* +0x18 */
    unsigned char pad1C[0x08];
} AISideData;

typedef struct AISideSlot {
    unsigned char active; /* +0x00 */
    unsigned char pad01[0x03];
    AISideData data;      /* +0x04 (size 0x24) */
} AISideSlot;             /* size 0x28 */

typedef struct AIConfig {
    unsigned char pad00[0x60];
    float lookaheadParam60; /* +0x60 */
    float lookaheadParam64; /* +0x64 */
    float minLookahead;     /* +0x68 */
    float lookaheadScale;   /* +0x6C */
    float lookaheadBase;    /* +0x70 */
} AIConfig;

typedef struct AIPathNode {
    unsigned char pad00[0x14];
    struct AIPathNode *next; /* +0x14 */
    unsigned char pad18[0x0C];
    float param24;           /* +0x24 */
    unsigned char pad28[0x04];
    float param2C;           /* +0x2C */
} AIPathNode;

typedef struct AIPathSample {
    AIPathNode *node; /* +0x00 */
    float t;          /* +0x04 */
    int limit;        /* +0x08 */
} AIPathSample;

typedef struct AIVehicle {
    unsigned char pad0000[0x0024];
    int field24;           /* +0x0024 */
    int field28;           /* +0x0028 */
    unsigned char pad002C[0x0028];
    float dir[3];          /* +0x0054 */
    float pos[3];          /* +0x0060 */
    unsigned char pad006C[0x001C]; /* +0x006C */
    float pushAxis[3];          /* +0x0088 axis a stuck truck gets pushed along */
    unsigned char pad0094[0x0040]; /* +0x0094 force point and padding */
    float massScaleD4;     /* +0x00D4 */
    unsigned char pad00D8[0x0040];
    float vel[3];          /* +0x0118 */
    unsigned char pad0124[0x0004];
    float speed128;        /* +0x0128 */
    unsigned char pad012C[0x00C4];
    int state1F0;          /* +0x01F0 */
    unsigned char pad01F4[0x03FC];
    float boostScale5F0;   /* +0x05F0 */
    unsigned char pad05F4[0x1F94];
    float turboTimer2588;  /* +0x2588 */
    unsigned char pad258C[0x0014];
    float turboMeter25A0;  /* +0x25A0 */
    unsigned char pad25A4[0x0028];
    float speed25CC;       /* +0x25CC */
    unsigned char pad25D0[0x0004];
    float metric25D4;      /* +0x25D4 */
    unsigned char pad25D8[0x0048];
    int wheelContactCount; /* +0x2620 */
    unsigned char pad2624[0x00B4];
    float lastState50Time; /* +0x26D8 */
} AIVehicle;

/*
 * Shared layout for the Excite Truck AIDriver object (TU 0x8019309C..0x80198EAC).
 * Every field offset is verified directly against REXE01 PowerPC assembly.
 */
typedef struct AIDriver {
    unsigned char pad000[0x008];
    float pathSlope;           /* +0x008 */
    float targetX;             /* +0x00C */
    float targetY;             /* +0x010 */
    unsigned char hasTarget;   /* +0x014 */
    unsigned char pad015[0x003];
    int laneSide;              /* +0x018 */
    unsigned char pad01C[0x004];
    float input20;             /* +0x020 */
    float input24;             /* +0x024 */
    float input28;             /* +0x028 */
    float input2C;             /* +0x02C */
    unsigned char pad030[0x010];
    float vec40;               /* +0x040 */
    float vec44;               /* +0x044 */
    float originX;             /* +0x048 */
    float originY;             /* +0x04C */
    float unk050;              /* +0x050 */
    float lookaheadTime;       /* +0x054 */
    float rightDirX;           /* +0x058 */
    float rightDirY;           /* +0x05C */
    unsigned char pad060[0x014];
    AISideSlot primarySide;    /* +0x074..+0x09B */
    AISideSlot secondarySide;  /* +0x09C..+0x0C3 */
    float leftBound;           /* +0x0C4 */
    float rightBound;          /* +0x0C8 */
    float sideBias;            /* +0x0CC */
    unsigned char pad0D0[0x00C];
    int sideCarId;             /* +0x0DC */
    float avoidBlend;          /* +0x0E0 */
    float avoidOffset;         /* +0x0E4 */
    float avoidDelta;          /* +0x0E8 */
    float targetHitTime;       /* +0x0EC */
    float targetHitBlend;      /* +0x0F0 */
    float targetHitDist;       /* +0x0F4 */
    float targetHitOffset;     /* +0x0F8 */
    unsigned char hasTargetHit;/* +0x0FC */
    unsigned char pad0FD[0x003];
    int targetHitCount;        /* +0x100 */
    float targetHitOutput;     /* +0x104 */
    float targetHitHeight;     /* +0x108 */
    float targetHitSign;       /* +0x10C */
    float targetHitArg2;       /* +0x110 */
    int targetHitId;           /* +0x114 */
    int prevTargetHitId;       /* +0x118 */
    unsigned char followActive;/* +0x11C */
    unsigned char pad11D[0x003];
    float followBlendX;        /* +0x120 */
    float unk124;              /* +0x124 */
    float followDist;          /* +0x128 */
    float followLateral;       /* +0x12C */
    float followTargetX;       /* +0x130 */
    float followTargetY;       /* +0x134 */
    int followCarId;           /* +0x138 */
    int prevFollowCarId;       /* +0x13C */
    int followCooldown;        /* +0x140 */
    float followBias;          /* +0x144 */
    float unk148;              /* +0x148 */
    float followRand;          /* +0x14C */
    float followTimer;         /* +0x150 */
    unsigned char followFlag;  /* +0x154 */
    unsigned char pad155[0x00F];
    void *pathFollower;        /* +0x164 */
    unsigned char prevFollowerPad[0x010]; /* +0x168..+0x177 */
    float prevCrossAY;         /* +0x178 */
    float prevCrossAX;         /* +0x17C */
    float prevCrossBX;         /* +0x180 */
    float prevCrossBY;         /* +0x184 */
    unsigned char pad188[0x014];
    unsigned char currFollowerPad[0x004]; /* +0x19C..+0x19F */
    float *currPathTangent;    /* +0x1A0 */
    unsigned char pad1A4[0x008];
    float currCrossAY;         /* +0x1AC */
    float currCrossAX;         /* +0x1B0 */
    float currCrossBX;         /* +0x1B4 */
    float currCrossBY;         /* +0x1B8 */
    unsigned char pad1BC[0x014];
    float crossStartTime;      /* +0x1D0 */
    float unk1D4;              /* +0x1D4 */
    float stuckTimer;          /* +0x1D8 */
    float mode3StartTime;      /* +0x1DC */
    float timer1E0;            /* +0x1E0 */
    unsigned char pad1E4[0x008];
    float activeStartTime;     /* +0x1EC */
    unsigned char pad1F0[0x00C];
    float boostWaitTime;       /* +0x1FC */
    float boostCooldownTime;   /* +0x200 */
    float boostCheckTime;      /* +0x204 */
    unsigned char pad208[0x008];     /* +0x208 */
    int driveState;               /* +0x210 current drive state (dispatchAIDriverState's switch word) */
    int pendingState;             /* +0x214 state to hand driveState over to next */
    float stuckBaseline;          /* +0x218 currentTime saved when the stuck state began */
    unsigned char pad21C[0x024];     /* +0x21C */
    float boostThreshold;      /* +0x240 */
    unsigned char pad244[0x008];
    float scale24C;            /* +0x24C */
    unsigned char steeringOverride; /* +0x250 */
    unsigned char pad251[0x00F];
    int brakeMode;             /* +0x260 */
    unsigned char pad264[0x004];
    int aiMode;                /* +0x268 */
    float currentTime;         /* +0x26C */
    float speed;               /* +0x270 */
    float trackHalfWidth;      /* +0x274 */
    float baseHeight;          /* +0x278 */
    float heightRate;          /* +0x27C */
    unsigned char pad280[0x008];
    void *subObj;              /* +0x288 */
    void *controller;          /* +0x28C */
    int carIndex;              /* +0x290 */
    AIVehicle *vehicle;        /* +0x294 */
    void *context;              /* +0x298 race context: +0x108/+0x17C flag bytes gate the stuck tick */
    unsigned char pad29C[0x008];
    unsigned char enabled;     /* +0x2A4 */
    unsigned char inactiveFlag;/* +0x2A5 */
    unsigned char activeState; /* +0x2A6 */
    unsigned char pad2A7[0x001];
    float brakeDecay;          /* +0x2A8 */
    unsigned char pad2AC[0x018];
    int ignoreCarId;           /* +0x2C4 */
    AIConfig *config;          /* +0x2C8 */
    unsigned char pad2CC[0x004];
    int flags;                 /* +0x2D0 */
    unsigned char pad2D4[0x018];
    float followRangeScale;    /* +0x2EC */
    float speedScale;          /* +0x2F0 */
    float maxSlotCount;        /* +0x2F4 */
    unsigned char pad2F8[0x004];
    unsigned char assignedCarId; /* +0x2FC */
    unsigned char unk2FD;      /* +0x2FD */
    unsigned char pad2FE[0x002];
    int unk300;                /* +0x300 */
    unsigned char throttleHoldFrames; /* +0x304 */
    unsigned char pad305[0x003];
} AIDriver;

#ifdef __cplusplus
}
#endif

#endif /* GAME_AI_DRIVER_H */
