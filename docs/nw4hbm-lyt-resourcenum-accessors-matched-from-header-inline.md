# nw4hbm lyt ResourceNum accessors: matched from header-inline bodies, with no C of their own

# nw4hbm lyt ResourceNum accessors: matched from header-inline bodies, with no C of their own

## What they are

`nw4hbm::lyt::MaterialResourceNum` is a 4-byte wrapper around one packed `u32 bits` field. Every
"count"/"has" query on it is defined **inline in the SDK header**, as a bit-field extraction
(`include/rvl_sdk/RVL_SDK/revolution/hbm/nw4hbm/lyt/resources.h:29-49`; the NW4R donor copy at
`include/wii_ipl_donor/libs/NW4R/include/nw4r/lyt/resources.h` is the same class):

| method | header line | body |
| --- | --- | --- |
| `GetTexMapNum` | 35 | `return detail::GetBits<>(bits, 0, 4);` |
| `GetTexSRTNum` | 36 | `return detail::GetBits<>(bits, 4, 4);` |
| `GetTexCoordGenNum` | 37 | `return detail::GetBits<>(bits, 8, 4);` |
| `GetTevStageNum` | 41 | `return detail::GetBits<>(bits, 18, 5);` |
| `HasAlphaCompare` | 42 | `return detail::TestBit<>(bits, 23);` |
| `GetMatColNum` | 45 | `return detail::GetBits<>(bits, 27, 1);` |

Because the extraction is a single `rlwinm` (plus cleanup) and a `blr`, each one is **12 bytes of target
code the compiler emitted out of line**, even though no `.cpp` writes a definition for it. The bodies are
odr-used from `src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp` (the material constructor reads the flag
word at `res+0x3C`), and the unit carries them as functions, including:

- [GetTexMapNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexMapNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") at `0x800D8720`
- [GetTexCoordGenNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexCoordGenNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") at `0x800D8738`
- [GetMatColNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetMatColNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") at `0x800D8750`
- [HasAlphaCompare\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[HasAlphaCompare__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") at `0x800D8768`
- [GetTevStageNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTevStageNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") at `0x800D8798`

`resolve_addresses` reports these as function entries with **no symbol-table name** (`symbols: []`)
and only the app-discovered candidate entry, and their stored "matching C" is the empty string.

`GetTevStageNum` is the one the material constructors lean on hardest: both copies of the constructor
(`src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp`, `lyt_material_2.cpp`) clamp its result with
`ut::Min<u8>(pRes->resNum.GetTevStageNum(), GX_MAX_TEVSTAGE)` and then advance a resource cursor by
`sizeof(TevStage) * pRes->resNum.GetTevStageNum()`, so the 5-bit field at bit 18 is what decides how many
TEV-stage records are read out of the `mat1` chain.

## Consequence for decompilation

These entries are already **matched**, but they can never be made *readable* by editing C: there is no
function body in any `.cpp` to rename or comment, and the readable definition is the header line above,
which is exactly where a reader will look. The correct disposition is to set them aside as SDK/header
code (`set_aside_sdk`), not to add an out-of-line definition — that risks a duplicate or conflicting
symbol in a unit that already emits the body.

The same class of entry (a header body a caller instantiates, hence matched with empty C) occurs for the
out-of-line `operator=` block copies in the same unit; `lyt_material.cpp` already carries notes about
those around lines 454-458, 498-500, 512-516 and 527-531.

The meaning of the packed `bits` word these accessors read — and how the counts drive the
variable-length table chain in the `mat1` block — is on
[lyt material resource block (mat1): packed counts and the variable-length table chain](lyt-material-resource-block-mat1-packed-counts-and-the-varia.md "[[page:lyt-material-resource-block-mat1-packed-counts-and-the-varia]]").
