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
| `HasTevSwapTable` | 38 | `return detail::TestBit<>(bits, 12);` |
| `GetIndTexSRTNum` | 39 | `return detail::GetBits<>(bits, 13, 2);` |
| `GetIndTexStageNum` | 40 | `return detail::GetBits<>(bits, 15, 3);` |
| `GetTevStageNum` | 41 | `return detail::GetBits<>(bits, 18, 5);` |
| `HasAlphaCompare` | 42 | `return detail::TestBit<>(bits, 23);` |
| `HasBlendMode` | 43 | `return detail::TestBit<>(bits, 24);` |
| `GetChanCtrlNum` | 44 | `return detail::GetBits<>(bits, 25, 1);` |
| `GetMatColNum` | 45 | `return detail::GetBits<>(bits, 27, 1);` |

Because the extraction is a single `rlwinm`/`extrwi` and a `blr`, each one is a **12-byte block of target
code the compiler emitted out of line**, even though no `.cpp` writes a definition for it. All eleven sit
back to back at `0x800D8720`-`0x800D87A3`, immediately before `__as__Q36nw4hbm3lyt11TexCoordGenF...`:

| address | recorded symbol | header method |
| --- | --- | --- |
| `0x800D8720` | [GetTexMapNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexMapNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetTexMapNum` |
| `0x800D872C` | [GetTexSRTNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexSRTNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetTexSRTNum` |
| `0x800D8738` | [GetTexCoordGenNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexCoordGenNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetTexCoordGenNum` |
| `0x800D8744` | [GetChanCtrlNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetChanCtrlNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetChanCtrlNum` |
| `0x800D8750` | [GetMatColNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetMatColNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetMatColNum` |
| `0x800D875C` | [HasTevSwapTable\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[HasTevSwapTable__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `HasTevSwapTable` |
| `0x800D8768` | [HasAlphaCompare\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[HasAlphaCompare__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `HasAlphaCompare` |
| `0x800D8774` | [HasBlendMode\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[HasBlendMode__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `HasBlendMode` |
| `0x800D8780` | [GetIndTexSRTNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetIndTexSRTNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetIndTexSRTNum` |
| `0x800D878C` | [GetIndTexStageNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetIndTexStageNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetIndTexStageNum` |
| `0x800D8798` | [GetTevStageNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTevStageNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") | `GetTevStageNum` |

`resolve_addresses` reports each of them as a function entry in unit
`main/revolution/HBM/nw4hbm/lyt/lyt_material`, **matched**, with the empty C of a
header-inline body: the body exists only in the header and is inlined into callers, so
MWCC emits a copy per used inline, which is what the address really is. The bodies are
odr-used from `src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp` (the material constructor
reads the flag word at `res+0x3C`).

`GetTevStageNum` is the one the material constructors lean on hardest: both copies of the constructor
(`src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp`, `lyt_material_2.cpp`) clamp its result with
`ut::Min<u8>(pRes->resNum.GetTevStageNum(), GX_MAX_TEVSTAGE)` and then advance a resource cursor by
`sizeof(TevStage) * pRes->resNum.GetTevStageNum()`, so the 5-bit field at bit 18 is what decides how many
TEV-stage records are read out of the `mat1` chain.

## Consequence for decompilation

These entries match with an **empty C** (the body exists only in the header and is inlined into callers),
so there is no function body in any `.cpp` to rename a local or comment: the readable definition is the
header line above, which is exactly where a reader will look. Do not try to give them their own C: adding
an out-of-class definition in `lyt_material.cpp` is a C++ redefinition (MWCC 10333, the class body is
already visible), and making the header body conditional per translation unit would rebuild the ~60 units
that include `resources.h` and de-inline the already-matched callers.

Earlier the entries were carried under short camelCase names (`getTexMapNum`, `getChanCtrlNum`, …) while
a `set_aside_sdk` resolution was pending a harness fix (`propose_change` failed with `bad arguments:
missing target_function`); they are now recorded under their canonical C++ member symbols as shown above,
matched, and the set-aside is no longer needed.

The same class of entry (a header body a caller instantiates, hence matched with empty C) occurs for the
out-of-line `operator=` block copies in the same unit, e.g. `__as__11_GXColorS10FRC11_GXColorS10` at
`0x800D86F0` and `__as__Q36nw4hbm3lyt11TexCoordGenFRCQ36nw4hbm3lyt11TexCoordGen` at
`0x800D87A4`; `lyt_material.cpp` already carries notes about those around lines 454-458, 498-500,
512-516 and 527-531.

The meaning of the packed `bits` word these accessors read — and how the counts drive the
variable-length table chain in the `mat1` block — is on
[lyt material resource block (mat1): packed counts and the variable-length table chain](lyt-material-resource-block-mat1-packed-counts-and-the-varia.md "[[page:lyt-material-resource-block-mat1-packed-counts-and-the-varia]]").
