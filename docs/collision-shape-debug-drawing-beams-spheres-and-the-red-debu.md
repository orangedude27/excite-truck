# Collision-shape debug drawing: beams, spheres and the red debug colour

# Collision-shape debug drawing

The collision code can draw its shapes as debug primitives in the 3D scene, using the
shared red debug colour `gShapeBeamColor` (set to `0xFFFF0000` in
`src/auto/text_801A51DC_.c`) and the beam/sphere drawing helpers `drawSolidBeam` /
`drawSphereAt`.

What is known (all matched code, read in `src/auto/text_80198F14.cpp`):

- [debugDrawPolyBeams](../src/auto/text_80198F14.cpp "[[debugDrawPolyBeams]]") draws one beam per vertex of a POLY collision shape: each
  16-byte entry at shape +0x3C has its x/y/z scaled by the entry's 4th float, is
  transformed by the 3x4 matrix at shape +0xC, and a beam of width `sShapeBeamWidth`
  is drawn from the matrix translation (the shape's world origin) to the transformed
  point. The vertex count is at shape +0xBC, the same fields [initPolyShape](../src/auto/text_80198F14.cpp "[[initPolyShape]]") fills.
- [debugDrawCapsule](../src/auto/text_80198F14.cpp "[[debugDrawCapsule]]") draws a single solid yellow (`0x40FFFF00`) beam along a capsule
  shape's axis, from center − axis·extent to center + axis·extent; the width is
  `2 * radius`.
- [drawChildBeamSphere](../src/auto/text_80198F14.cpp "[[drawChildBeamSphere]]") draws a red beam sphere at the child referenced at shape +0xC
  (its +0x24 position), radius = shape+0x24 + shape+0x28, by forwarding to
  `drawSphereAt` with `gShapeBeamColor`.
- A sibling sphere helper (near line 3201) clamps the shape's +0x24 radius to a 0.2
  minimum (`lbl_80562300`) and draws a red sphere at its +0x34 position.

The beam width constant `sShapeBeamWidth` (float at `lbl_80562314`) is also passed to
the contact-impulse path ([computeContactImpulse](../src/auto/text_80198F14.cpp "[[computeContactImpulse]]")), so it doubles as a contact
tolerance there.

Most of this is a guess about intent (debug/visualization of collision shapes); the
colour constant and the primitive calls are plain from the code.
