#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern u8 gZoneLiteActive;
extern s32 gZoneLiteTextureId;
extern char gZoneLiteModelSlots[];
typedef struct { s32 a, b, c; f32 d; } Unk804BD790;
typedef struct { s32 carKind; s32 displayKind; s32 lastValue; f32 timeLeft; } ZoneLitePlayerState;
__declspec(section ".data") extern ZoneLitePlayerState gZoneLitePlayerState[2];
extern f32 lbl_80564978;
// split_file divides it into the game's real files (file_status shows its range).

extern u8 gZoneLiteForceSlot;
extern char lbl_804BD6F8[];
extern f32 lbl_80564970, lbl_80564974, lbl_8056497C, lbl_80564980;
extern void MRModel_GetBoundingBoxArray(void *, f32 *);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern void PSVECNormalize(f32 *, f32 *);
extern void fn_80128668(void*);
/* Global destructor for the model-group registry: clear its groups pointer, count and capacity, and free the storage when shouldFree > 0. */ void *destroyModelGroupRegistry(void *obj, s32 shouldFree) {
    /* Clear a 3-word object and optionally free it. */
    if (obj != 0) {
        if (obj != 0) {
            *(s32 *)obj = 0;
            *((s32 *)obj + 1) = 0;
            *((s32 *)obj + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(obj);
    }
    return obj;
}

extern f32 queryGroundHeight(f32, f32);
#pragma scheduling invalid_target
#pragma processor 750
/* Projects a 2D point (x, z) onto the terrain: writes (x, ground height, z) to out. */ void projectPointToGround(const void *out, const void *srcPoint)
{
  f32 *dst;
  f32 *src = (f32 *) srcPoint;
  f32 z = src[1];
  f32 groundY = queryGroundHeight(src[0], z);
  f32 x = src[0];
  volatile unsigned short pad;
  if (out || z)
  {
    ((f32 *) out)[1] = groundY;
    ((f32 *) out)[0] = x;
    ((f32 *) out)[2] = z;
  }
  else
  {
    ((f32 *) out)[1] = groundY;
    ((f32 *) out)[0] = x;
    ((f32 *) out)[2] = z;
  }
}
s32 isZoneLiteModeActive(void) {
    /* Zone-Lite track lighting is used by the 0x1803xx scenes except free-style
     * (0x180303) and crush (0x180304): true when the scene-id word (scene state
     * +4) has the 0x100 family bit set and its low part is neither of those ids. */
    u32 sceneId;
    s32 active;

    sceneId = *((u32 *)getSceneState() + 1);
    active = 0;
    if (sceneId & 0x100) {
        sceneId -= 0x180000;
        if (sceneId != 0x303U && sceneId != 0x304U) {
            active = 1;
        }
    }
    return active;
}

#pragma dont_inline on
void fn_802A9090(f32 *pos, f32 *dir)
{
  struct V2
  {
    f32 x;
    f32 y;
  };
  f32 *g = (f32 *) lbl_804BD6F8;
  f32 *m;
  f32 w[6];
  f32 c[3];
  f32 d[3];
  f32 r[2];
  f32 a[2];
  f32 b[2];
  f32 s;
  f32 ns;
  f32 f9;
  f32 p0;
  f32 p1;
  f32 t1;
  f32 t0;
  f32 dx = dir[0];
  f32 dy = dir[1];
  r[0] = dx;
  r[1] = dy;
  ns = -r[0];
  r[0] = r[1];
  r[1] = ns;
  if ((*((s32 *) (lbl_804BD6F8 + 0x4C))) != ((-1) & 0xFFFFu))
  {
    MRModel_GetBoundingBoxArray(*((void **) (lbl_804BD6F8 + 0x4C)), w);
    if (1)
    {
    }
    s = w[1] - w[0];
  }
  else
  {
    s = lbl_80564970;
  }
  ns = -s;
  p0 = pos[0];
  p1 = pos[1];
  t0 = r[0] * ns;
  t1 = r[1] * ns;
  a[0] = p0 + t0;
  a[1] = p1 + t1;
  b[0] = p0 + (r[0] * s);
  b[1] = p1 + (r[1] * s);
  projectPointToGround(c, a);
  ((f32 *) lbl_804BD6F8)[0] = c[0];
  g[1] = c[1];
  g[2] = c[2];
  projectPointToGround(d, b);
  m = ((f32 *) lbl_804BD6F8) + (0x68 / 4);
  {
    f32 x = g[0] + d[0];
    f32 y = g[1] + d[1];
    f32 z = g[2] + d[2];
    f9 = g[1];
    m[0x24 / 4] = x;
    m[0x28 / 4] = y;
    m[0x2C / 4] = z;
    g[3] = d[0];
    g[4] = d[1];
    g[5] = d[2];
    m[0x24 / 4] = x * lbl_80564974;
    m[0x28 / 4] = y * lbl_80564974;
    m[0x2C / 4] = z * lbl_80564974;
  }
  if (f9 > d[1])
  {
  }
  else
  {
    f9 = d[1];
  }
  m = g + (0x68 / 4);
  {
    f32 dx2 = g[3] - g[0];
    f32 dy2 = g[4] - g[1];
    f32 dz = ((0, g[5])) - ((0, g[2]));
    m[1] = dy2;
    m[0x28 / 4] = f9;
    m[0] = dx2;
    m[2] = dz;
    m[1] = lbl_80564978;
    m[3] = lbl_80564978;
    m[4] = lbl_8056497C;
    m[5] = lbl_80564978;
  }
  PSVECCrossProduct(m, m + 3, m + 6);
  PSVECNormalize(m, m);
  PSVECNormalize(m + 6, m + 6);
  PSVECCrossProduct(m + 6, m, m + 3);
  if ((*((u32 *) (((char *) getSceneState()) + 0x10))) & 2)
  {
    m[0] *= lbl_80564980;
    m[1] *= lbl_80564980;
    m[2] *= lbl_80564980;
  }
}
extern u8 gZoneLiteCrossPos;
extern volatile f32 gZoneLiteSideNormal[2];
extern volatile f32 gZoneLitePlaneNormal[2];
extern char sZoneLiteTextureName[];
extern s32 isResourceRegistered(s32);
extern void findDecalTrackCrossing(void *, void *);
extern void fn_802A9090();
extern s32 mrModelCreateFromPath(s32, s32, s32);
extern s32 RegisterTextureByName(void *, s32);
extern void resetZoneLiteDisplay(void);
#pragma scheduling invalid_target
#pragma dont_inline on
void initZoneLiteDisplay(void) {
    /* If Zone-Lite mode is active: record the flag, derive the side normal from
     * the track-crossing plane normal, create the four track-part models,
     * rebuild the light plane, and register the zonelite texture. */
    f32 planeY;
    f32 planeX;
    u8 active;
    s32 *slot;
    u32 i;

    active = (u8)isZoneLiteModeActive();
    gZoneLiteActive = active;
    if (active != 0) {
        findDecalTrackCrossing((void *)&gZoneLiteCrossPos, (void *)&gZoneLitePlaneNormal);
        planeX = *(f32 *)&gZoneLitePlaneNormal;
        planeY = *((f32 *)&gZoneLitePlaneNormal + 1);
        *(f32 *)&gZoneLiteSideNormal = planeX;
        slot = (s32 *)gZoneLiteModelSlots;
        *((f32 *)&gZoneLiteSideNormal + 1) = planeY;
        i = 0;
        *(f32 *)&gZoneLiteSideNormal = planeY;
        *((f32 *)&gZoneLiteSideNormal + 1) = -planeX;
        do {
            if (isResourceRegistered(slot[0]) != 0)
                slot[1] = mrModelCreateFromPath(slot[0], 0, 0);
            i++;
            slot += 2;
        } while (i < 4U);
        fn_802A9090(&gZoneLiteCrossPos, &gZoneLitePlaneNormal);
        gZoneLiteForceSlot = 0;
        gZoneLiteTextureId = RegisterTextureByName(sZoneLiteTextureName, 0);
        resetZoneLiteDisplay();
    }
}
#pragma scheduling on
#pragma dont_inline reset

#pragma scheduling invalid_target
/* Release the four active Zone-Lite model slots and the registered texture, marking the texture id as unloaded (-2); the teardown counterpart of initZoneLiteDisplay. */ void destroyZoneLiteDisplay(void) {
    /* Release all four active model-slot references and clear the cached texture id. */
    s32 *modelSlot;
    s32 model;
    u32 slotIndex;
    if (gZoneLiteActive != 0) {
        modelSlot = (s32 *)gZoneLiteModelSlots;
        slotIndex = 0;
        do {
            model = modelSlot[1];
            if (model != -1) {
                MRModel_ReleaseModel(model);
                modelSlot[1] = -1;
            }
            slotIndex++;
            modelSlot += 2;
        } while (slotIndex < 4);
        releaseTextureRef(gZoneLiteTextureId);
        gZoneLiteTextureId = -2;
    }
}
#pragma scheduling on
extern char lbl_804BD6F8[];
#pragma force_active on
static u8 s_zoneLitePad00[0x48] = {0};
#pragma force_active reset
static s32 s_zoneLiteSlots[4][2] = {0};
static u8 s_zoneLiteTransform[0x30] = {0};
static ZoneLitePlayerState s_zoneLiteState[2] = {0};
extern f32 lbl_80564984;
extern f32 lbl_80564988;
extern s32 getCurrentPlayerIndex(void);
extern s32 GetPlayerCarIndex(s32);
extern void *getCarRecord(void);
extern f32 readFrameTime(void);
extern void *getGameStateSub(void *);
extern void MRModel_SetInstanceTransform(s32, void *);
#pragma push
#pragma use_lmw_stmw off
void fn_802A9428(void)
{
  s32 index;
  s32 kind;
  s32 value;
  s32 selected;
  s32 *current;
  f32 elapsed;

  if (gZoneLiteActive == 0)
  {
    return;
  }
  selected = -1;
  index = getCurrentPlayerIndex();
  kind = GetPlayerCarIndex(-1);
  value = *((s32 *) (((u8 *) getCarRecord()) + 0x1C));
  if ((kind != s_zoneLiteState[index].carKind) || (value < s_zoneLiteState[index].lastValue))
  {
    s_zoneLiteState[index].timeLeft = lbl_80564978;
    s_zoneLiteState[index].carKind = kind;
    s_zoneLiteState[index].displayKind = value;
    s_zoneLiteState[index].lastValue = value;
  }
  else if (value != s_zoneLiteState[index].lastValue)
  {
    s_zoneLiteState[index].displayKind = s_zoneLiteState[index].lastValue;
    s_zoneLiteState[index].lastValue = value;
    s_zoneLiteState[index].timeLeft = lbl_80564984;
  }
  else if (s_zoneLiteState[index].timeLeft < lbl_80564988)
  {
    s_zoneLiteState[index].displayKind = s_zoneLiteState[index].lastValue;
  }
  else
  {
    elapsed = readFrameTime();
    s_zoneLiteState[index].timeLeft -= elapsed;
  }
  kind = s_zoneLiteState[index].displayKind;
  current = (s32 *) getGameStateSub(&s_zoneLiteState[index].carKind);
  {
    s32 limit = current[2];
    if ((gZoneLiteForceSlot != 0) || (kind >= limit))
    {
      selected = 3;
    }
    else if (((u32) (kind + 1)) < 4U)
    {
      selected = kind;
    }
  }
  if (selected >= 0)
  {
    if (s_zoneLiteSlots[selected][1] != (-1))
    {
      MRModel_SetInstanceTransform(s_zoneLiteSlots[selected][1], s_zoneLiteTransform);
    }
  }
}
#pragma push
#pragma opt_propagation off
/* Reset the per-player ZoneLite display state: for both player slots clear
 * carKind/displayKind/lastValue to -1 and timeLeft to 0.0f. Called at the
 * end of initZoneLiteDisplay, after the display models are created. */
void resetZoneLiteDisplay(void) {
    int player;
    for (player = 0; player < 2; player++) {
        ((ZoneLitePlayerState *)gZoneLitePlayerState)[player].carKind = ((ZoneLitePlayerState *)gZoneLitePlayerState)[player].displayKind = ((ZoneLitePlayerState *)gZoneLitePlayerState)[player].lastValue = -1;
        ((ZoneLitePlayerState *)gZoneLitePlayerState)[player].timeLeft = 0.0f;
    }
}
#pragma pop
/* Tail-call alias: forwards the (pos, dir) pair straight to fn_802A9090. */
/* Tail-call thunk to fn_802A9090: updates the ZoneLite display orientation from a (pos, dir) pair projected onto the terrain. */ void zoneLiteOrientationUpdateThunk(f32 *pos, f32 *dir) {
    fn_802A9090(pos, dir);
}

/* Set the global flag read by fn_802A9428 when choosing a model slot. */
/* Set the global flag read when choosing a model slot in zone-lite mode. */ void setZoneLiteForceSlot(u8 value) {
    gZoneLiteForceSlot = value;
}
extern u8 gZoneLiteActive;
extern s32 gZoneLiteTextureId;
extern f32 lbl_80564978;
