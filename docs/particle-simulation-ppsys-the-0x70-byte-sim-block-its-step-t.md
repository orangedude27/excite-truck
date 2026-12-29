# Particle simulation (ppsys): the 0x70-byte sim block, its step, the wave kick and fence ropes

# Particle simulation (ppsys)

The game's rope/wave animation runs on a small Verlet-style particle solver in
`src/auto/text_801C109C`. Each simulation is a 0x70-byte block allocated from the
"ppsys" heap tag ([createParticleSim](../src/auto/text_801C109C.cpp "[[createParticleSim]]") / [createParticleSimFromParams](../src/auto/text_801C109C.cpp "[[createParticleSimFromParams]]") → [initParticleSim](../src/auto/text_801C109C.cpp "[[initParticleSim]]")).

## Sim block layout (from [fn\_801C1CBC](../src/auto/text_801C109C.cpp "[[fn_801C1CBC]]"))

| offset | field |
|---|---|
| 0x14 / 0x18 / 0x1C / 0x20 | numParticles / numConstraints / numAnchors / numOther |
| 0x24 / 0x28 / 0x2C | `pos` (Vec3*), `prev` (Vec3*), `acc` (Vec3*) — 12-byte stride each |
| 0x30 / 0x34 / 0x38 | invMass*, radius*, active flags |
| 0x48 / 0x4C | constraints*, anchors* |
| 0x58 / 0x64 | wave anchor point A / anchor direction+scale used by the solver |

[fn\_801C1CBC](../src/auto/text_801C109C.cpp "[[fn_801C1CBC]]") builds a sim from `ParticleInit` (x,y,z,rad,invMass),
`ConstraintInit` (first, second, len, factor) and `AnchorInit` (first, bone matrix, pos)
arrays: constraint rest length is `len + dist(p1,p2)`, stiffness is `|factor|` and a
negative factor sets the one-way flag; anchor offsets are the particle position minus the
bone translation (mat[9..11]) rotated by the bone's 3x3 matrix, and the anchored particle
is deactivated so the solver pins it.

## One step

[stepParticleSim](../src/auto/text_801C109C.cpp "[[stepParticleSim]]") is exactly three calls: [integrateParticlePositions](../src/auto/text_801C109C.cpp "[[integrateParticlePositions]]"),
[solveParticleConstraints](../src/auto/text_801C109C.cpp "[[solveParticleConstraints]]") (springs between constraint pairs with mass/radius weights,
then anchor pulls against the +0x58 anchor point), and [fillParticleSimOutputs](../src/auto/text_801C109C.cpp "[[fillParticleSimOutputs]]").

## Kick entry points

- [updateFenceRopeSim](../src/auto/text_801C109C.cpp "[[updateFenceRopeSim]]") — stores the wave's two anchor points at +0x58/+0x64, adds
  `push * WAVE_PUSH_SCALE` to every `acc` entry (+0x2C array, count +0x14), runs one
  [stepParticleSim](../src/auto/text_801C109C.cpp "[[stepParticleSim]]") step and copies the stepped point cloud back out to the caller's
  output buffer. Used by the fence-rope owners in `text_801A9660_`, `text_801BF210_` and
  `text_801FFB08_`.
- [offsetResourceVertices](../src/auto/text_801C109C.cpp "[[offsetResourceVertices]]") — the same kick without the copy-out.
  [applyWaveAnimationOffsets](../src/auto/text_8018185C_.c "[[applyWaveAnimationOffsets]]") (vehicle unit) calls it every frame for an object's two
  animation-resource handles (+0x26C4/+0x26C8): the first resource rides a sawtooth wave
  built from three `fmod` phases of `sCurrentGameTime` (x/y/z periods, centres and
  amplitudes are unit constants), the second is simply shifted along the object's own
  position (+0x118) scaled by a fixed factor. This is the simulation side of the wave
  animations whose draw entries are described on
  [[wave-animation-draw-entries-the-mlist-wave-collection-addwav|wave animation draw entries]].
