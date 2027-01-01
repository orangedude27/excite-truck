# Ray-vs-capsule contact: intersectMovingLines and intersectRayCapsule

# Ray-vs-capsule contact

The game tests a ray against a capsule collision shape (see [collision shape creation] as a page) in two steps: an infinite-line intersection, then a radius/clamp check.

## Step 1: infinite line intersection — [intersectMovingLines](../src/auto/text_80198F14.cpp "[[intersectMovingLines]]")

Given a ray (`rayStart + t*rayDir`) and a capsule axis (`axisStart + s*axisDir`), it solves for the parameters `t` and `s` where the two infinite lines meet:

- `normal = rayDir x axisDir` ([PSVECCrossProduct](../src/revolution/MTX/vec.c "[[PSVECCrossProduct]]")); `denom = normal·normal` ([PSVECDotProduct](../src/revolution/MTX/vec.c "[[PSVECDotProduct]]")).
- If `denom > 1e-6f` the directions are not (near-)parallel, and Cramer's rule on a 3x3 determinant built from `delta = axisStart - rayStart`, `axisDir` and `normal` gives `t` (*outRayT) and `s` (*outAxisS); returns 1.
- Near-parallel directions return 0 (no unique intersection).

## Step 2: capsule test — [intersectRayCapsule](../src/auto/text_80198F14.cpp "[[intersectRayCapsule]]")

- The capsule's axis direction and segment center live in the shape's matrix block at +0x18 and +0x24 (`shape+0xC` points at the matrix); the radius is at shape+0x24 and the half-height at shape+0x28.
- [intersectMovingLines](../src/auto/text_80198F14.cpp "[[intersectMovingLines]]") supplies the ray time `t` and axis time `s`; `s` is clamped to ±half-height (so the closest point on the capsule *segment*, not the infinite axis, is used).
- The hit is accepted only if `0 < t < *maxTime` and the squared distance from the ray point to the clamped axis point is below `radius²` ([PSVECSquareDistance](../src/revolution/MTX/vec.c "[[PSVECSquareDistance]]")).
- On a hit, the contact normal (ray point − axis point, normalized, with a floor on the magnitude) is written to `normal`, the hit time replaces `*maxTime`, and the function returns 1; otherwise 0.

## Related

- [initCapsuleShape](../src/auto/text_80198F14.cpp "[[initCapsuleShape]]") builds the shape: it installs the capsule vtable, byte-swaps the radius (+0x24) and half-height (+0x28) floats for file-loaded data, and grows the radius by 3.35 for subtype 0x3EB shapes.
- [debugDrawCapsule](../src/auto/text_80198F14.cpp "[[debugDrawCapsule]]") draws the capsule axis as a yellow debug beam, from `center − axis*extent` to `center + axis*extent`, with the beam width scaling with the radius.
