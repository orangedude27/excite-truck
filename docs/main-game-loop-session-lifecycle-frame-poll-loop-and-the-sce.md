# Main game loop: session lifecycle, frame poll loop and the scene loop

# Main game loop

The game runs one outer session loop, [runGameLoop](../src/auto/text_8000AC98_.c "[[runGameLoop]]"), per race session. It starts the
session with [startupGameSession](../src/auto/text_8000AC98_.c "[[startupGameSession]]"), polls frames with [runGameLoopPass](../src/auto/text_8000AC98_.c "[[runGameLoopPass]]") plus
[renderGameFrame](../src/auto/text_8000AC98_.c "[[renderGameFrame]]") until `sGameLoopRunning` clears (or a 500-frame limit set by the
profile option expires), builds the frame result with [prepareFrameResult](../src/auto/text_8000AC98_.c "[[prepareFrameResult]]"), submits it
through the optional callback interface (`begin`/`submit`/`finish`), then chooses how to
end: DSP mode 1 restarts the whole session, DSP mode 2 runs the scene loop
([enterSceneLoop](../src/auto/text_80008390_.c "[[enterSceneLoop]]") → [RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]")) with restart requests, and a game-restart request
restarts the session; otherwise [shutdownGameSession](../src/auto/text_8000AC98_.c "[[shutdownGameSession]]") tears everything down.

## Session startup and shutdown

[startupGameSession](../src/auto/text_8000AC98_.c "[[startupGameSession]]") begins the race scene ([beginRaceScene](../src/auto/text_801E78D8_.c "[[beginRaceScene]]")), installs the HUD-reset
shutdown hook ([callResetHudOverlaysHook](../src/auto/text_8000AC98_.c "[[callResetHudOverlaysHook]]")), waits for a named resource, verifies the
weather matches the track ([verifyWeatherMatchesTrack](../src/auto/text_80009D70_.c "[[verifyWeatherMatchesTrack]]")), loads the UI font and split-screen
car texture, starts the stat/UI/game managers, the pause menu ([initPauseMenuUiResources](../src/auto/text_8000C7CC_.c "[[initPauseMenuUiResources]]")),
volume options, track music and debug resources, starts sound, and fills the four player
records (`sPlayerRecords`, `{value, limit}` pairs) from the per-player `last_race_cam`
option slot (limit 0x22, falling back to the saved value when out of range or not an
allowed setting). It then sets the game state (0, or 0xD when the game was already active).

[shutdownGameSession](../src/auto/text_8000AC98_.c "[[shutdownGameSession]]") is the mirror: it saves each player's last_race_cam value back to
its option slot and destroys the resources in reverse order, ending with [endRaceEntry](../src/auto/text_801E78D8_.c "[[endRaceEntry]]").

## The frame poll loop

While `sGameLoopRunning` is set, each iteration runs one game pass and one render pass and
counts frames. The frame limit is `((-profileOption | profileOption) >> 31) & 0x1F4`:
0 (unlimited) normally, 500 frames when the profile option is set. When the limit hits,
`sGameLoopRunning` is forced to 0 and the loop falls through to result submission.

[prepareFrameResult](../src/auto/text_8000AC98_.c "[[prepareFrameResult]]") restarts post-race physics, runs end-of-race processing and builds
the competitor summary the callback submits (0x14-byte entries after the count). Frame
result byte 0xD with byte 0xE clear commits pending awards/achievements; otherwise pending
achievements are cleared.

## The scene loop (RunSceneLoop)

[RunSceneLoop](../src/auto/text_80008390_.c "[[RunSceneLoop]]") (thunked by [enterSceneLoop](../src/auto/text_80008390_.c "[[enterSceneLoop]]")) is the DSP-mode-2 loop. Per frame it:

- paces the physics fade: while the frame limit is reached, every 2 s it re-inits the DSP
  ([\_\_AXDSPInitCallback\_801769E0](../src/auto/text_80176460_.c "[[__AXDSPInitCallback_801769E0]]")) and calls [restartPhysicsFade](../src/auto/text_80176460_.c "[[restartPhysicsFade]]");
- pauses/resumes the sound manager on [isPhysicsReady](../src/auto/text_80176460_.c "[[isPhysicsReady]]") transitions and while the home
  menu is active (a pending-resume flag restarts sound when the menu closes);
- reads keys: key 0x54 updates the debug replay; in sound-test input mode
  ([buildSoundTestCommandIds](../src/auto/text_80008390_.c "[[buildSoundTestCommandIds]]") provides the command set) keys pick a selection (0..2),
  and confirming with key 0xD starts the DSP and begins a 60-frame screen-fade exit;
- runs the frame draw: [updateUiModeFromPad](../src/auto/text_80008390_.c "[[updateUiModeFromPad]]"), draw-list begin/viewport, [updateFrameData](../src/auto/text_801E78D8_.c "[[updateFrameData]]"),
  [requestCameraMode](../src/auto/text_80265DD8_.c "[[requestCameraMode]]"), [updateGameFrame](../src/auto/text_801E78D8_.c "[[updateGameFrame]]"), default view matrix with the near/far/FOV
  constants, letterbox bars, replay-clock accumulation (frozen while the home menu is up),
  then [updateReplayOverlay](../src/auto/text_80008390_.c "[[updateReplayOverlay]]") (or the sound-test selection overlay), the fade quad and
  draw-list shutdown, ending with [endFrameFlush](../src/auto/text_802C2A48_.c "[[endFrameFlush]]").

On exit it restores the camera mode, destroys the replay overlay, clears `gSceneActive`
([isSceneActive](../src/auto/text_80008390_.c "[[isSceneActive]]")) and writes the exit selection into `gRestartRequestFlags`: selection 1
sets the whole-game restart byte, selection 2 the scene-restart byte.
[consumeGameRestartRequest](../src/auto/text_80008390_.c "[[consumeGameRestartRequest]]") and [consumeRestartRequest](../src/auto/text_80008390_.c "[[consumeRestartRequest]]") read those bytes once the scene
is no longer active, so [runGameLoop](../src/auto/text_8000AC98_.c "[[runGameLoop]]") can restart or re-enter the loop.
