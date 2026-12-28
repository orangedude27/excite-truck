# lyt material resource block (mat1): packed counts and the variable-length table chain

A material in a Nintendo-ware layout file (`mat1` block) is a fixed 0x40-byte header followed by a chain of variable-length tables. Which tables are present, and how many entries each one has, is packed into a single 32-bit word, `MaterialResourceNum::bits` (offset 0x3C of the header struct `res::Material`).

| bits | width | accessor | meaning |
|------|-------|----------|---------|
| 0-3 | 4 | `GetTexMapNum` | number of `TexMap` entries (4 bytes each) |
| 4-7 | 4 | `GetTexSRTNum` | number of `TexSRT` entries |
| 8-11 | 4 | `GetTexCoordGenNum` | number of `TexCoordGen` entries |
| 12 | 1 | `HasTevSwapTable` | a `TevSwapMode[GX_MAX_TEVSWAP]` table follows |
| 13-14 | 2 | `GetIndTexSRTNum` | number of indirect-texture `TexSRT` entries |
| 15-17 | 3 | `GetIndTexStageNum` | number of `IndirectStage` entries |
| 18-22 | 5 | `GetTevStageNum` | number of `TevStage` entries |
| 23 | 1 | `HasAlphaCompare` | one `AlphaCompare` struct follows |
| 24 | 1 | `HasBlendMode` | one `BlendMode` struct follows |
| 25 | 1 | `GetChanCtrlNum` | 0 or 1 `ChanCtrl` struct |
| 27 | 1 | `GetMatColNum` | 0 or 1 `ut::Color` (material color) |

Bit 26 is unused. The fields are read with `lyt::detail::GetBits` / `TestBit` (include/rvl_sdk/RVL_SDK/revolution/hbm/nw4hbm/lyt/types.h:103-117), which is why each accessor compiles to a shift-and-mask pair.

The tables are stored back to back in exactly the order above, starting at `sizeof(res::Material)` (0x40). The `Material` constructor walks them by keeping a running byte offset `resOffs`, converting it to a typed pointer with `lyt::detail::ConvertOffsToPtr<T>` and advancing it by `count * sizeof(T)` — so nothing after the header has a fixed offset. Because the counts live in narrow bit fields, each one is clamped to the hardware limit before use (`ut::Min<u8>(..., GX_MAX_TEXMAP)`, `GX_MAX_TEXCOORD`, `GX_MAX_TEVSTAGE`, ...). The clamped values size the runtime GX memory reservation, while the raw on-disk counts are what advance `resOffs` — the two differ if an authoring tool wrote more entries than the GX can take.

The `mat1` header also carries 4 `GXColorS10` TEV color registers (0x14) and 4 `GXColor` TEV constant-color registers (0x2C) inline, before `resNum`, so those are not part of the variable-length chain.

See [\_\_ct\_\_Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[__ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet]]") for the walk itself. The per-field accessors named in the table (e.g. `GetTexMapNum`) are no longer separate functions: they were folded into that constructor, where each count is read inline as a shift-and-mask of `resNum.bits`.
