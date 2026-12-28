# Spotter phrase table

# Spotter phrase table

The initializer `[[fn_801B6670]]` (0x801B6670, unit `main/auto/text_801B6670_`) fills the global 129-entry table at data label `lbl_80435EE8`. Each entry is 0x1C bytes:

| offset | size | content |
|--------|------|---------|
| +0x00 | 4 | phrase id (s32) |
| +0x04 | 4 | sfx file name (e.g. `"carhi.sfx"`) |
| +0x08 | 4 | display label (e.g. `"Car high"`) |
| +0x0C | 4 | float value |
| +0x10, +0x14 | 8 | always 0 |
| +0x18 | 4 | float scale (3.0 for every entry) |

The strings live in one block at data label `lbl_80335F70` (.data+0x1AE08), which starts with the error text `"spotter: too many phrases"`; later entries reuse a few shared labels (`lbl_8055A8D8` = `"Car low"`, `lbl_8055A900` = empty string) or NULL names.

Known phrase pairs (id — label / file), from the entry offsets: 1 Car low / carleft.sfx, 2 Car high / carhi.sfx, 3 *Three wide / 3wide.sfx, 4 Clear low / clrlo.sfx, 5 Clear high / clrhi.sfx, 6 (shared label `lbl_8055A8E0`) / clrclr.sfx, 7 All clear / clrall.sfx, 0xA Still there / stilther.sfx, 0xB Stay low / (string after `"Stay low"`), and more up to 0x3F, plus ids 0x72–0x75.

The `value` floats come from a small constant pool (`lbl_805626C8`…`lbl_805626FC`): 0.0, 1.2, 1.5, 2.0, 2.5, 3.0, 10, 12, 20, 30, 35, 40, 100. Most entries use 0.0; the meaning of `value` (priority? duration? pitch?) is a **guess** — no consumer was identified this session.

Entries 72–128 are zeroed (`memset` of 0x1C bytes each) with id 0: a reserved/empty tail.

The function also calls `[[fn_8000D838]]` with `&lbl_8055E728` first: that is the game's shared static-destructor registrar (it tags the record `0x31` and chains it onto the global list run at exit; see [Unit .ctors initializers and the static-destructor chain](unit-ctors-initializers-and-the-static-destructor-chain.md "[[page:unit-ctors-initializers-and-the-static-destructor-chain]]") and `src/auto/text_8000D838.c`).

*Evidence: the saved C of `fn_801B6670` (claim output), string/float reads at `lbl_80335F70`, `lbl_8055A8D8`, `lbl_805626C8`–`FC`; the registrar's purpose confirmed from `src/auto/text_8000D838.c`.*
