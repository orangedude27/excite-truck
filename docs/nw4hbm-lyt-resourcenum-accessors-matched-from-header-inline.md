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
| `0x800D8720` | [getTexMapNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getTexMapNum]]") | `GetTexMapNum` |
| `0x800D872C` | [getTexSrtNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getTexSrtNum]]") | `GetTexSRTNum` |
| `0x800D8738` | [getTexCoordGenNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getTexCoordGenNum]]") | `GetTexCoordGenNum` |
| `0x800D8744` | [getChanCtrlNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getChanCtrlNum]]") | `GetChanCtrlNum` |
| `0x800D8750` | [getMatColNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getMatColNum]]") | `GetMatColNum` |
| `0x800D875C` | [hasTevSwapTable](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[hasTevSwapTable]]") | `HasTevSwapTable` |
| `0x800D8768` | [hasAlphaCompare](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[hasAlphaCompare]]") | `HasAlphaCompare` |
| `0x800D8774` | [hasBlendMode](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[hasBlendMode]]") | `HasBlendMode` |
| `0x800D8780` | [getIndTexSrtNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getIndTexSrtNum]]") | `GetIndTexSRTNum` |
| `0x800D878C` | [getIndTexStageNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getIndTexStageNum]]") | `GetIndTexStageNum` |
| `0x800D8798` | [getTevStageNum](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[getTevStageNum]]") | `GetTevStageNum` |

`resolve_addresses` reports each of them as a function entry with **no symbol-table name**
(`symbols: []`) and only the app-discovered candidate entry; their stored "matching C" is the empty
string. The bodies are odr-used from `src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp` (the material
constructor reads the flag word at `res+0x3C`), so MWCC emits a copy per used inline, which is what the
address really is.

`GetTevStageNum` is the one the material constructors lean on hardest: both copies of the constructor
(`src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp`, `lyt_material_2.cpp`) clamp its result with
`ut::Min<u8>(pRes->resNum.GetTevStageNum(), GX_MAX_TEVSTAGE)` and then advance a resource cursor by
`sizeof(TevStage) * pRes->resNum.GetTevStageNum()`, so the 5-bit field at bit 18 is what decides how many
TEV-stage records are read out of the `mat1` chain.

## Consequence for decompilation

These entries match with an **empty C** (the body exists only in the header and is inlined into callers),
so there is no function body in any `.cpp` to rename a local or comment: the readable definition is the
header line above, which is exactly where a reader will look. They are now recorded as **open**, not
matched; the intended resolution is to set them aside as SDK/header code (`set_aside_sdk`), which is
pending a harness fix (`propose_change` currently fails with `bad arguments: missing target_function`).
Do not try to give them their own C: adding an out-of-class definition in `lyt_material.cpp` is a C++
redefinition (MWCC 10333, the class body is already visible), and making the header body conditional per
translation unit would rebuild the ~60 units that include `resources.h` and de-inline the already-matched
callers.

The only source-side change that is both safe and useful is renaming the *symbol* to the project's
camelCase style; all eleven now follow it (`getTexMapNum`, `getTexSrtNum`, `getTexCoordGenNum`,
`getChanCtrlNum`, `getMatColNum`, `hasTevSwapTable`, `hasAlphaCompare`, `hasBlendMode`, `getIndTexSrtNum`,
`getIndTexStageNum`, `getTevStageNum`), and `rename_symbol` re-verified that every match still matches
after each rename. Their bodies and every call site are unchanged by the rename.

The same class of entry (a header body a caller instantiates, hence matched with empty C) occurs for the
out-of-line `operator=` block copies in the same unit, e.g. `__as__11_GXColorS10FRC11_GXColorS10` at
`0x800D86F0` and `__as__Q36nw4hbm3lyt11TexCoordGenFRCQ36nw4hbm3lyt11TexCoordGen` at
`0x800D87A4`; `lyt_material.cpp` already carries notes about those around lines 454-458, 498-500,
512-516 and 527-531.

The meaning of the packed `bits` word these accessors read — and how the counts drive the
variable-length table chain in the `mat1` block — is on
[lyt material resource block (mat1): packed counts and the variable-length table chain](lyt-material-resource-block-mat1-packed-counts-and-the-varia.md "[[page:lyt-material-resource-block-mat1-packed-counts-and-the-varia]]").
