# Weather: the level weather state, rain/thunder sound machine and race-state floats

Each level carries a weather setting — precipitation, night, fog and lightning — read from the level's parameter archive and used by the race state, the sound mixer and the renderer. The state/sound half lives in `main/auto/text_801E1874_`; the drawing/effects half in `main/auto/text_802A4A50_` (`drawWeatherEffects`, `drawSnowWeather`, `applyWeatherFog`, `updateWeatherEffects`).

## The weather state ([loadWeatherState](../src/auto/text_801E1874_.c "[[loadWeatherState]]"))

[getWeatherState](../src/auto/text_801E1874_.c "[[getWeatherState]]") returns the `WeatherState` block (`gWeatherState`), loading it on first use: `precipType` (0 none / 1 rain / 2 snow), `isNight`, `fogColor` (0xFFRRGGBB), `fogStart`, `fogStop`, `fogDensity`, `fogActive`. [loadWeatherState](../src/auto/text_801E1874_.c "[[loadWeatherState]]") fills it from the parameter archive's "weather" object:

- `precip` text: "rain" → PRECIP_RAIN, "snow" → PRECIP_SNOW, else none.
- `lightning` flag; when the key is absent it defaults to "it is raining".
- `is_night` value.
- the "fog" child group: its `color` vector is scaled by 255.0 and clamped to 0..255 per channel (branchless max via `x & ((-x & ~x) >> 31)`), plus `start`, `stop` and `density` floats; `fogActive` is set.

`clearWeatherState` resets it (no precip, not night, no fog, lightning off). `invalidateWeatherParameters` / `markWeatherParametersStale` clear the loaded flag so the next `getWeatherState` re-reads (called from physics init/shutdown). `forceWeatherRefresh` sets `gForceWeather`, which makes the sound machine below pick a new mode immediately.

## Rain and thunder sound ([stepWeatherSounds](../src/auto/text_801E1874_.c "[[stepWeatherSounds]]"))

`loadWeatherSounds` creates the two sounds on a raining level: the "rain.sfx" loop and the "thunder.sfx" one-shot (`createSoundObject`), held in the `WeatherSound` block (`gWeatherSound`): `mode` (0 off, 1 quiet, 2 rain spell, 3 a clap is due), `volume` eased toward `targetVolume`, `strikeAt` (time the clap is due, -1 for none), `spellTime`, and the two sound pointers. `startWeatherSounds` zeroes volume/target and picks mode 1 (quiet) when the lightning flag is on, else 0. `releaseWeatherSounds` deletes both sounds and nulls the slots.

[advanceWeatherSounds](../src/auto/text_801E1874_.c "[[advanceWeatherSounds]]") runs once per frame: it keeps the rain loop playing (`loop=1`, `playPending=1`, `releasePending=0`) and steps the machine when mode ≠ 0. The step picks events at random (`randomInt(4, 0x12C) == 0`, or forced): in quiet/forced mode it either starts a rain spell (mode 2, random spell duration) with 60% odds or schedules a clap (`strikeAt = now + random`); otherwise it just raises a new random target volume. The volume eases toward the target each frame (lerp factor `lbl_80562CB4`); when within `lbl_80562CC4` of it the value snaps and, if the target is ~0, the mode returns to quiet. When `strikeAt` passes, the thunder sound is fired through its manager flags (one-shot play, or release-then-play when its +0x19 flag says it is still looping) and `strikeAt` is reset to none.

## Feeding the race state ([applyWeatherCarFloats](../src/auto/text_801E1874_.c "[[applyWeatherCarFloats]]"))

Per frame, `applyWeatherCarFloats` writes three floats into every active car slot of the race-state buffer (0xE0-byte slots at +0x04, active count at +0x394): during a rain spell, +0xD4/+0xD8 get the rain volume scaled by 0.25/0.1 and +0xDC the spell duration; with a clap due, +0xD8 gets the volume scaled by 0.15; otherwise all three are zero. The physics/effect code reads these as the wet-weather modifiers for that car.

## Track consistency ([checkWeatherMatch](../src/auto/text_80009D70_.c "[[checkWeatherMatch]]"))

`checkWeatherMatch` (thunked as `verifyWeatherMatchesTrack`) compares the contest's active weather name — the track root's weather manager's "weather" value — against the "weather" entry of the **weather.val** resource file (default "none") and panics with a mismatch message when they differ, so a track can only run with the weather its resources were built for.
