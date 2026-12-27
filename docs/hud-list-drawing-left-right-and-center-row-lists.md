# HUD list drawing: left, right and center row lists

# HUD list drawing (text_8000DFA8_.c)

The in-race HUD keeps three row lists, each a block whose `+0x288` word is the
row count and whose rows are `0x40` bytes (name at `+0`, value words at
`+0x2C`/`+0x30`/`+0x34`, art/anchor at `+0x38`/`+0x3C`, second art word at
`+0x40`). [drawAllHudLists](../src/auto/text_8000DFA8_.c "[[drawAllHudLists]]") draws all three for one player region; a negative
player index selects the shared whole-screen layout.

- [drawLeftHudList](../src/auto/text_8000DFA8_.c "[[drawLeftHudList]]") walks `gHudList0` down the left layout edge; row kind at
  `+0x38` selects text kinds 1-5 (shadowed text, ordinal/percent formatting via
  `formatOrdinalString`, blinking kind 5) or bar kinds 6-9 (`drawHudBarRow`,
  `hudBarColorForPercent`).
- [drawRightHudList](../src/auto/text_8000DFA8_.c "[[drawRightHudList]]") walks `gHudList1` anchored at the right screen edge
  (`sScreenWidth`), same kinds plus kind 10 (icon from `gHudIconArtSet`).
- [drawCenterHudList](../src/auto/text_8000DFA8_.c "[[drawCenterHudList]]") stacks the `gHudList2` DCIT items centered: it sums
  `getCenterItemScale` over the rows for [getHudListTop](../src/auto/text_8000DFA8_.c "[[getHudListTop]]"), then draws each row
  with `getCenterItemColor`/scale, stepping down by each scaled height.

Row x-positions come from the row's `+0x3C` anchor fraction across the layout
region width; bars are 89 units wide with a 17-unit fill quad for kind 7.

[drawUiFrameAt](../src/auto/text_8000DFA8_.c "[[drawUiFrameAt]]") draws 9-slice UI frames from an art-set handle: slices 0-3 are
corners, 4-7 stretched edges, 8 the middle, each placed with
`getPictureWidth`/`getPictureHeight` + `drawPictureScaled`; [drawUiFrameAlt](../src/auto/text_8000DFA8_.c "[[drawUiFrameAlt]]")
is the float-register tail-call entry with the cached `frameArtSet` handle.
