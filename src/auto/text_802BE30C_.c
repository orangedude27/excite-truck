#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/BTE/stack/include/hcimsgs.h"
#include "revolution/BTE/gki/platform/gki_int.h"

extern s32 getResourceData(s32, s32, s32, s32, s32, s32);
extern void ensureResourceLoaded(s32);
extern void releaseResource(void *);
extern void Abend_Panic(const char *, ...);
extern char lbl_8034AC68[];
extern char lbl_8034AC74[];
extern void *gFanInfoGrids[];
extern u8 gFanInfoLoaded;

/* The FanInfo grids (faninfo.fnf) are one cell grid per cell size, indexed by the
 * size itself: only entries 4, 8, 16, 32 and 64 of gFanInfoGrids are ever used. */
#define FAN_INFO_MIN_CELL_SIZE 4
#define FAN_INFO_MAX_CELL_SIZE 0x40
/* exclusive upper bound the grid loops use: cellSize < FAN_INFO_CELL_SIZE_LIMIT */
#define FAN_INFO_CELL_SIZE_LIMIT (FAN_INFO_MAX_CELL_SIZE + 1)

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 field;
} FanEntry;

typedef struct {
    u32 index;
    u32 count;
} FanHeader;

typedef struct {
    u8 flag;
    u32 length;
    u32 size;
} FanFileOut;

extern void *operatorNewArray(s32, void *);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_80128668(void*);
extern void initFanInfoGrids(void);
extern void freeFanInfoGrids(void);
extern void *lbl_8055FAC8;
extern struct {
    void *ptr;
    s32 value;
    s32 flags;
} gFallbackFanCell;
/* Scalar deleting destructor for the sTreeVolumeList object: zeroes its items/count/capacity header and frees it when shouldDelete > 0. */ void* destroyTreeVolumeList(void* object, s32 shouldDelete) {
    /* Clears a 3-word object header and frees it when requested (global destructor). */
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

/* Zero a FanInfo cell (the three-word FanEntry at cell). */
/* Zero a FanInfo cell (the three-word FanEntry at cell). */ void clearFanCell(void *cell) {
    FanEntry *entry = (FanEntry *)cell;
    entry->unk4 = 0;
    entry->unk0 = 0;
    entry->field = 0;
}

/* Number of cells in one square FanInfo grid: each axis spans -0x200..0x200 (0x400)
 * divided into (cellSize*2)-wide cells, so the count is cellsPerRow squared. */
/* Number of cells in one square FanInfo grid: (0x400 / (cellSize*2)) squared. */ s32 fanGridCellCount(s32 cellSize) {
    s32 cellsPerRow = 0x400 / (cellSize * 2);
    return cellsPerRow * cellsPerRow;
}

#pragma scheduling invalid_target
/* Load faninfo.fnf (magic FINF, version 2), byte-swap its words when asked and
   patch the fan-cell grids in gFanInfoGrids with the per-cell field bits. */
void loadFanInfo(void) {
    void *fileData;
    u32 loadInfo[3];
    u32 path;
    u32 *cursor;
    u32 gridIndex;
    u32 cellCount;
    u8 *bytes;
    u32 wordIndex;
    s32 cellIndex;

    path = (u32)lbl_8034AC68;
    ensureResourceLoaded(path);
    gFanInfoLoaded = 0;
    fileData = (void *)getResourceData(path, 0x46494E46, (s32)&loadInfo[2], (s32)&loadInfo[1], 0, (s32)&loadInfo[0]);
    if (fileData != NULL) {
        if (loadInfo[2] == 2) {
            cursor = (u32 *)fileData;
            if (*(u8 *)&loadInfo[0] != 0) {
                bytes = (u8 *)fileData;
                for (wordIndex = 0; wordIndex < (loadInfo[1] >> 2); wordIndex++) {
                    u8 t = bytes[0];
                    bytes[0] = bytes[3];
                    bytes[3] = t;
                    t = bytes[1];
                    bytes[1] = bytes[2];
                    bytes[2] = t;
                    bytes += 4;
                }
            }
            while (((FanHeader *)cursor)->index != 0) {
                FanHeader *header = (FanHeader *)cursor;
                cellCount = header->count;
                gridIndex = header->index;
                cursor += 2;
                for (cellIndex = 0; cellIndex < (s32)cellCount; cellIndex++) {
                    FanEntry *entry = (FanEntry *)gFanInfoGrids[gridIndex] + cellIndex;
                    entry->field = (entry->field & 0xFF800200) | (*cursor & 0x7FFDFF);
                    cursor++;
                }
            }
            gFanInfoLoaded = 1;
        } else {
            Abend_Panic(lbl_8034AC74, loadInfo[2]);
        }
        releaseResource(fileData);
    }
}
#pragma scheduling on
extern void *operatorNewArray(s32, void *);
extern s32 fanGridCellCount(s32);
extern void clearFanCell(void *);
extern s32 fanGridCellIndex(s32, s32, s32);
extern char sFanInfoAllocTag[];
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Allocate and clear the FanInfo cell grids for each supported cell size (gFanInfoGrids, indexed by cell size 4..64), then load faninfo.fnf via loadFanInfo. */
/* Allocate and clear the FanInfo cell grids for each supported cell size (gFanInfoGrids, indexed by cell size 4..64), then load faninfo.fnf via loadFanInfo. */ void initFanInfoGrids(void) {
    s32 cellCount;
    u32 cellSize;
    s32 cellIndex;
    for (cellSize = 4; cellSize < 0x41U; cellSize <<= 1) {
        cellCount = fanGridCellCount((s16)cellSize);
        gFanInfoGrids[cellSize] = operatorNewArray(cellCount * 0xC, sFanInfoAllocTag);
        for (cellIndex = 0; cellIndex < cellCount; cellIndex++) {
            clearFanCell((char *)gFanInfoGrids[cellSize] + cellIndex * 0xC);
        }
    }
    loadFanInfo();
}
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma dont_inline off
extern void freeOwnedFanInfoGrid(void *);
/* Frees the FanInfo cell grids allocated for each cell size (4, 8, 16, 32, 64)
 * and clears the pointers to them. */
void freeFanInfoGrids(void) {
    u32 cellSize;
    for (cellSize = FAN_INFO_MIN_CELL_SIZE; cellSize < FAN_INFO_CELL_SIZE_LIMIT; cellSize <<= 1) {
        freeOwnedFanInfoGrid(&gFanInfoGrids[cellSize]);
    }
}

/* Frees the FanInfo grid buffer owned at offset 0 of the owner block, if set, and clears the pointer. */ void freeOwnedFanInfoGrid(void *owner) {
    /* If a FanInfo grid buffer is owned at offset 0, free it and clear the pointer. */
    void *gridBuffer = *(void **)owner;
    if (gridBuffer != NULL) {
        freeNewArrayBlock(gridBuffer);
        *(void **)owner = NULL;
    }
}

#pragma scheduling invalid_target
/* Map world coordinates (x, y) to a linear cell index in the square FanInfo grid for
 * this cell size; the grid covers -0x200..0x200 on each axis. */
/* Map world coordinates to a linear index in the square FanInfo grid of the given cell size (the grid spans -0x200..0x200 on each axis). */ s32 fanGridCellIndex(s32 worldX, s32 worldY, s32 cellSize) {
    s32 cellSpan;
    s32 gridWidth;
    worldY -= cellSize;
    cellSpan = cellSize * 2;
    worldY = (worldY + 0x200) / cellSpan;
    gridWidth = 0x400 / cellSpan;
    worldX = (worldX - cellSize + 0x200) / cellSpan;
    return worldX + worldY * gridWidth;
}
#pragma scheduling on
/* Intentionally empty no-op; placeholder post-processing hook after the terrain-cell height pass. */
/* Empty placeholder called at the end of initFanInfoVisibilityMasks, after the terrain-cell fan visibility pass. */ void fanVisibilityFinalizeNoop(void) {}

#pragma dont_inline on
void fn_802BE7F8(void) {
    FanEntry *p;
    initFanInfoGrids();
    gFallbackFanCell.ptr = &lbl_8055FAC8;
    p = (FanEntry *)&gFallbackFanCell;
    p->field = 0x200;
    p->field |= 0x84;
    p->unk4 = 0;
    p->field |= 0x800000;
}
/* Thin shutdown wrapper for freeFanInfoGrids: frees every allocated FanInfo cell grid. */
/* Thin shutdown wrapper: frees every allocated FanInfo cell grid via freeFanInfoGrids. */ void freeAllFanGridCells(void) { freeFanInfoGrids(); }

/* Returns a pointer to the cell entry for (x, y) in the grid for the given cell size, or a fallback entry if out of range. */
/* Return the FanInfo cell entry for world position (x, y) in the grid of the given cell size, or the fallback entry when out of range. */ void *findGridCell(s32 x, s32 y, s32 cellSize) {
    if (x < -0x200 || x >= 0x200 || y < -0x200 || y >= 0x200)
        return &gFallbackFanCell;
    return (char *)gFanInfoGrids[cellSize] + fanGridCellIndex(x, y, cellSize) * 0xC;
}

extern s32 fn_802BBD38(s16, s16, s32);
#pragma scheduling on
#pragma use_lmw_stmw off
void updateGridCellLod(s16 arg0, s16 arg1, s32 arg2)
{
  typedef union 
  {
    u32 raw;
    struct 
    {
      u32 hi : 23;
      u32 best : 3;
      u32 lo : 6;
    } b;
  } Cell;
  s32 counts[6];
  s32 *countPtr;
  s32 flags;
  s16 x;
  s16 y;
  s32 half;
  s32 i;
  s32 value;
  s32 xOffset;
  s32 yOffset;
  s32 best;
  Cell *entry;
  flags = 0;
  memset(counts, 0, 0x18);
  if (arg2 == 4)
  {
    if (1)
    {
      x = arg0 - arg2;
    }
    while (x <= (arg0 + arg2))
    {
      y = arg1 - arg2;
      while (y <= (arg1 + arg2))
      {
        half = 0;
        do
        {
          value = fn_802BBD38(x, y, half);
          counts[half] += value;
          if (value != 0)
          {
            flags |= 1 << half;
          }
          half++;
        }
        while (half < 6);
        y += 2;
      }

      x += 2;
    }

  }
  else
  {
    half = ((s32) ((((u32) ((long) arg2)) >> 31) + arg2)) >> 1;
    i = 0;
    do
    {
      int temp;
      xOffset = (i & 1) ? (half) : (-half);
      temp = arg0 + xOffset;
      yOffset = (i & 2) ? (half) : (-half);
      entry = findGridCell((s16) temp, (s16) (arg1 + yOffset), half);
      value = *((u32 *) (((char *) entry) + 8));
      i++;
      countPtr = counts + (((value >> 5) >> 1) & 7);
      (*(counts + (((value >> 5) >> 1) & 7)))++;
      flags |= value & 0x3f;
    }
    while (i < 4);
  }
  countPtr = counts;
  best = 0;
  if (countPtr[0] < countPtr[1])
  {
    best = 1;
  }
  if (countPtr[best] < countPtr[2])
  {
    best = 2;
  }
  if (countPtr[best] < countPtr[3])
  {
    best = 3;
  }
  if (countPtr[best] < countPtr[4])
  {
    best = 4;
  }
  if (countPtr[best] < countPtr[5])
  {
    best = 5;
  }
  entry = (Cell *) (((char *) findGridCell(arg0, arg1, arg2)) + 8);
  entry->raw = (entry->raw & (~0x3fU)) | flags;
  entry->raw &= ~0x1c0U;
  entry->b.best = best;
}
#pragma scheduling invalid_target
/* Seed every FanInfo grid cell (sizes 4..64) with default flags when faninfo.fnf was never loaded. */ void initDefaultFanGridCells(void) {
    s32 cellStep;
    s32 firstCoord;
    s32 rawFlags;
    s16 cellSize;
    s16 x;
    s16 y;
    void *cell;

    /* Initialize grid entries for each tile size (4..64) when not already initialized, adjusting flags at offset +8. */
    if (gFanInfoLoaded == 0) {
        for (cellSize = 4; cellSize <= 0x40; cellSize *= 2) {
            firstCoord = cellSize - 0x200;
            x = firstCoord;
            cellStep = cellSize * 2;
            for (; x < 0x200; x += cellStep) {
                for (y = firstCoord; y < 0x200; y += cellStep) {
                    findGridCell(x, y, cellSize);
                    cell = findGridCell(x, y, cellSize);
                    rawFlags = *(s32 *)((char *)cell + 8);
                    *(s32 *)((char *)cell + 8) = (((rawFlags & ~0x3F) | 2) & ~0x1C0) | 0x40;
                }
            }
        }
    }
}

extern f32 getGroundHeightAndNormal(s32, f32, f32);
extern f64 ceil(f64);
extern f64 lbl_80564D70;
extern f32 lbl_80564D50;
extern f32 lbl_80564D54;
extern f32 lbl_80564D5C;
extern f32 lbl_80564D58;
extern f64 lbl_80564D60;
extern f32 lbl_80564D68;
#pragma push
#pragma processor 750
void initFanInfoVisibilityMasks(void)
{
  s32 step;
  s32 start;
  s32 size;
  s16 x;
  s16 y;
  s32 raw;
  f32 rounded;
  if (gFanInfoLoaded != 0)
  {
    return;
  }
  size = 4;
  goto size_check;
  size_loop:
  start = size - 0x200;

  x = (s16) start;
  step = size;
  step = step * 2;
  goto x_check;
  x_loop:
  y = (s16) start;

  goto y_check;
  y_loop:
  {
    void *cell = findGridCell(x, y, size);
    f32 height = getGroundHeightAndNormal(0, 2.0f * ((f32) x), 2.0f * ((f32) y)) - (-12.0f);
    f64 ceilArg;
    if (height < 0.0f)
    {
      height = height - 0.5f;
    }
    else
    {
      height = 0.5f + height;
    }
    ceilArg = lbl_80564D60;
    *((s32 *) (((char *) cell) + 8)) = ((*((s32 *) (((char *) cell) + 8))) & 0xFF803FFF) | (((s32) height) << 14);
    rounded = ((f32) ceil(ceilArg)) - 1.0f;
    raw = *((s32 *) (((char *) cell) + 8));
    *((s32 *) (((char *) cell) + 8)) = (raw & 0xFFFFC3FF) | (((s32) rounded) << 10);
  }

  y = (s16) (y + step);
  y_check:
  if (y < 0x200)
  {
    goto y_loop;
  }

  x = (s16) (x + step);
  x_check:
  if (x < 0x200)
  {
    goto x_loop;
  }

  size = (s16) (size * 2);
  size_check:
  if (size <= 0x40)
  {
    goto size_loop;
  }

  fanVisibilityFinalizeNoop();
}
#pragma pop
