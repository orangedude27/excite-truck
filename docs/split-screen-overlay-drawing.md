# Split-screen overlay drawing

# Split-screen overlay drawing

The two-player split-screen chrome drawn on top of the race view. The system lives in
the auto unit `text_802057A8_.c` and is driven frame by frame by
[drawSplitScreenOverlay](../src/auto/text_802057A8_.c "[[drawSplitScreenOverlay]]"): when `GetRacerCount() > 1` it disables view-range culling
([setViewRangeEnabled](../src/auto/text_802C2A48_.c "[[setViewRangeEnabled]]")), draws the center shading bands, then — while
[anyRacerRacing](../src/auto/text_802057A8_.c "[[anyRacerRacing]]") reports at least one active racer — the divider and the start/finish
texts, and finally the per-racer progress markers, before restoring the view ranges.

## The vertex emitter: drawSplitScreenVertex

[drawSplitScreenVertex](../src/auto/text_802057A8_.c "[[drawSplitScreenVertex]]") is the one vertex helper every pass uses. It takes a color, a
flags value, a normalized x in [-1, 1] and y, a u and v, and maps them to pixels:

- x is mapped onto the narrow center band of the screen: `0.49 + (x+1)/2 * (0.51-0.49)`,
  times `sScreenWidth` — so x = -1 lands on the left half's inner edge and x = +1 on the
  right half's (`sideLeft` / `lbl_805631B8` are the ±1 edges; the band edges are
  `centerBandLeft` = 0.49 and `centerBandLeft + centerBandWidth` = 0.51);
- y maps to `overlayYBase + y * overlayYScale` (0.93 - 0.86·y), times `sScreenHeight` —
  a band near the bottom;
- z is always 0.

The pixel position, color, flags and texture coordinates go to the draw-list emitter
(`updateDrawListActiveFlag` in this unit's declaration).

## Divider, bands and text

[drawSplitScreenDivider](../src/auto/text_802057A8_.c "[[drawSplitScreenDivider]]") emits the eight vertices (pass `0x20`) along the left and
right viewport edges at y = 0, `dividerYLow` (0.005), `dividerYHigh` (0.995), 1.0 that
frame the divider between the two screen halves.

[drawSplitScreenCenterBands](../src/auto/text_802057A8_.c "[[drawSplitScreenCenterBands]]") (pass `0x10`) shades vertical bands around the screen
center: `f3 = 0.01 * sScreenWidth / 2` sets the band width, and the four y offsets from
the table `lbl_802F9D90` (reinterpreted as floats, scaled by `sScreenHeight`) place
gray (`0x404040`) edge vertices and red (`0xFF404040`) center vertices in two mirrored
loops.

[drawSplitScreenStartFinishText](../src/auto/text_802057A8_.c "[[drawSplitScreenStartFinishText]]") installs an orthographic projection
([buildOrthoProjectionMatrix](../src/game/drawlist.c "[[buildOrthoProjectionMatrix]]") with the x scale flipped by `sideLeft`), lazily
initializes two localized messages (`lbl_804891D0` "start", `lbl_804891DC` "finish") and
draws them with [drawUITextf](../src/auto/text_8000DFA8_.c "[[drawUITextf]]") at `splitTextScale` and screen-scaled positions (the
second at `overlayYBase * sScreenHeight + splitTextYOffset`), then restores the camera
matrix.

## Per-racer progress

[drawSplitScreenRacerProgress](../src/auto/text_802057A8_.c "[[drawSplitScreenRacerProgress]]") walks the racers (`GetRacerCount`, `GetPlayerCarIndex`)
and, for each in the arena, reads the car record: lap at `+0x1C` and distance at
`path+0x2C8`. Progress is `(dist + (lap-1) * lapLength) / totalLength`, clamped to 1;
the icon alpha fades in over `fadeRampWidth` of progress. Player 1 gets red
(`0xFFFF0000`), player 2 blue (`0xFF0000FF`), with a dimmed second color
(`& 0xFF7F7F7F`). Two quads are drawn per racer: a progress bar (pass 6) from the
bottom to `barTop` (with a fade/shift correction near the top) and, when the icon
texture `gMpovCarTexture` is loaded (pass 4), the car icon quad above it. The icon
texture itself is loaded by [loadSplitScreenCarTexture](../src/auto/text_802057A8_.c "[[loadSplitScreenCarTexture]]") ("mpov_car.tex") and freed by
[releaseCarTextureCache](../src/auto/text_802057A8_.c "[[releaseCarTextureCache]]") (-2 means "none loaded").
