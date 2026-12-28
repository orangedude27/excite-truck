# lyt Material: GX memory capacity block and resource loading

# lyt Material: GX memory capacity block and resource loading

`nw4hbm::lyt::Material` ([[src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp]], header
`include/rvl_sdk/RVL_SDK/revolution/hbm/nw4hbm/lyt/material.h`) keeps every GX state
array a layout material needs in **one** allocator block `mpGXMem`, handed out by
`Layout::AllocMemory` and freed with `Layout::FreeMemory` (destructor, after
`UnbindAllAnimation`). The arrays — `GXTexObj` tex maps, `TexSRT` texture and indirect
matrices, `TexCoordGen`, `TevStage`, `ChanCtrl`, `ut::Color` mat colors, `TevSwapMode`,
`AlphaCompare`, `BlendMode`, `IndirectStage` — are not separate members: each getter
(`GetTexMapAry`, `GetTexSRTAry`, …) converts `mpGXMem` through a `CalcOffset*Ary(mGXMemCap)`
helper, so where an array sits inside the block depends on what was reserved before it.

## Capacity vs. usage: `detail::BitGXNums`

Two bitfield structs of the same shape track the block:

- `mGXMemCap` — what was reserved: counts for texMap/texSRT/texCoordGen/indSRT/indStage/
  tevStage and one-bit flags for tevSwap, chanCtrl, matCol, alpComp, blendMode.
- `mGXMemNum` — what is currently in use; `SetTextureNum`, `SetTexCoordGenNum`,
  `SetTevStageNum`, `SetIndStageNum` lower the corresponding count.

The one-bit capacity flags are exposed as standalone getters; the ROM emits each as its
own 3-instruction symbol, e.g. [IsAlphaCompareCap\_\_Q36nw4hbm3lyt8MaterialCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[IsAlphaCompareCap__Q36nw4hbm3lyt8MaterialCFv]]") returns
`mGXMemCap.alpComp` (likewise `HasAlphaCompare`, `IsBlendModeCap`, …).
`InitBitGXNums` zeroes one struct; `Init` also resets the default TEV colors (black in
reg 0, white in regs 1–2), `mbUserAllocated = false` and `mpGXMem = NULL`.

## `ReserveGXMem`

Asserts every count against the GX hardware maxima, converts the five boolean
allocations to 0/1, and returns immediately when `mGXMemCap` already covers the
request. Otherwise it frees the old block, allocates a new one sized
`4*(matCol+chanCtrl+texCoordGen+tevSwap+alpComp+blendMode+indStage) + sizeof(TexSRT)*texSRTNum
+ sizeof(GXTexObj)*texMapNum + sizeof(TexSRT)*indSRTNum + sizeof(TevStage)*tevStageNum`,
copies the requested numbers into `mGXMemCap`, then initializes `mGXMemNum` with
defaults: TexSRT identity matrices via `InitTexSRT`, `ChanCtrl()`, white mat color,
the four standard TEV color swizzles, `AlphaCompare()` and `BlendMode()`.

## Loading from a resource material

The `Material(const res::Material*, const ResBlockSet&)` constructor walks the resource
block, copying tex maps, matrices and TEV stages, and for each optional stage asserts
the capacity flag before the memberwise copy — e.g. `NW4HBMAssert_Line(IsAlphaCompareCap(), 568)`
before copying an `AlphaCompare`, likewise `IsBlendModeCap()` and `IsChanCtrlCap()`/
`IsMatColorCap()`/`IsTevSwapCap()`. The four-byte memberwise copies are
`AlphaCompare::operator=` / `BlendMode::operator=` (out-of-line in the constructor,
inlined in `ReserveGXMem`).

`mbUserAllocated` marks blocks the caller reserved itself; `IsUserAllocated` exposes it.
