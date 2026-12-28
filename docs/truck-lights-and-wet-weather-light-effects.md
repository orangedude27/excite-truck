# Truck lights and wet-weather light effects

# Truck lights and wet-weather light effects

The game's cars/trucks carry a fixed light queue: a global pool of 0x184-byte
per-truck blocks (declared file-locally as `truckLightQueue` in the truck-effects
unit), each twelve queued lights (a 0x1C-byte entry: light object, hang point
x/y/z, height, width, packed RGB colour, type) followed by an in-use count at
+0x180. The number of trucks iterated is [getTrackCount](../src/auto/text_802875B8_.c "[[getTrackCount]]") (active objects in
the car snapshot pool), and each truck's per-car effect table entry comes from
[getNoteTrack](../src/auto/text_802875B8_.c "[[getNoteTrack]]").

## Setup and teardown

[initTruckLights](../src/auto/text_8029496C_.c "[[initTruckLights]]") runs at game startup: it zeroes every truck's light count,
registers the two effect textures `lights.tex` and `glowz.tex` (cached in the
file-global truckLightsTextureRef/truckGlowTextureRef) via RegisterTextureByName,
and then — only when the weather state ([getWeatherState](../src/auto/text_801E1874_.c "[[getWeatherState]]")) reports wet weather
(byte flag at +4 set, or weather type == 1) — queues onto each truck: left/right
headlights (white, size 0.35, hung at z=+1), left/right taillights (red, size
0.15, hung at z=-1) and eight accent lights named "acc light 1".."acc light 8"
(white, size 0.15). [shutdownTruckEffectTextures](../src/auto/text_8029496C_.c "[[shutdownTruckEffectTextures]]") releases both texture refs
and resets them to -1.

## Queuing a light

[addTruckLightByName](../src/auto/text_8029496C_.c "[[addTruckLightByName]]") looks a light up by name: it asks the car-effect system
([queryCarEffectItemValue](../src/auto/text_802875B8_.c "[[queryCarEffectItemValue]]")) for the item value; if the scene object matches the
name ([sceneObjectMatchesName](../src/auto/text_802875B8_.c "[[sceneObjectMatchesName]]")) it reads the object's "color" vector, base
size, width/height and "light_type" properties (via the object's virtual
getVec/getFloat/getInt); otherwise it packs the fallback colour directly. The
packed RGBA colour and size are handed to [addTruckLight](../src/auto/text_8029496C_.c "[[addTruckLight]]"), which appends the
entry to the truck's queue and bumps its count.

## Drawing

The drawing pass (fn_80294ED4, unnamed) walks each truck's queue and renders
every entry as a billboard using the lights.tex/glowz.tex texture page (it is
invoked through [updateTruckEffectsModeThunk](../src/auto/text_8029496C_.c "[[updateTruckEffectsModeThunk]]")).

*Guessed details: the exact weather semantics of the +4 flag and type==1; the
property names ("color", "light_type") are inferred from the label strings used
by addTruckLightByName.*
