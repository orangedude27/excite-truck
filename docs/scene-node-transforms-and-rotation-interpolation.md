# Scene node transforms and rotation interpolation

The scene graph nodes in this unit carry a **local matrix** at `+0x3C` (12 floats: a 3x3 rotation in `[0..8]`, then translation in `[9..11]`), a **world matrix** at `+0x70` and **world position** at `+0x94`, plus saved previous values at `+0xA0`. [updateNodeTransform](../src/auto/text_80179D08_.c "[[updateNodeTransform]]") recomputes a node's world transform from its local matrix and then walks children (child pointers at `+0x14`, count at `+0x28`, gated by vtable queries at `+0x40`/`+0x44`); [refreshNodeWorldTransform](../src/auto/text_80179D08_.c "[[refreshNodeWorldTransform]]") is a one-line tail-call wrapper for it.

**Animation of a node's rotation** is done by [fn\_8017A028](../src/auto/text_80179D08_.c "[[fn_8017A028]]"), which takes two keyframe records `p` and `q` (each: three 16-bit Euler-style angles plus 12 floats copied into a `Transform { f32 rot[9]; f32 pos[3]; }`):

1. Each `u16` angle is decoded as `angle = -2π + (value / 65535) * 4π` (the constants are `0.0f` and `12.5664f` = 4π in `.sdata2`), clamped to `[0,1]` first.
2. The three decoded Euler angles `(vx, vy, vz)` are treated as an **axis-angle vector**: its magnitude is the rotation angle and its direction the axis; [fn\_8017A028](../src/auto/text_80179D08_.c "[[fn_8017A028]]") builds the rotation matrix with Rodrigues' formula (`sin(mag)`, `cos(mag)`, identity matrix when `mag < 0.0001`).
3. The two matrices are blended by [lerpRotationMatrix](../src/auto/text_80179D08_.c "[[lerpRotationMatrix]]") with the `angle` parameter as the lerp factor: all 12 floats are linearly interpolated into the node's local matrix, then the three basis rows are re-orthonormalized — each row normalized with `PSVECNormalize`, then `up = forward × side`, both renormalized, `forward = side × up` (`PSVECCrossProduct`) — so the lerped result stays a valid rotation matrix. The lerped translation rows (`+9..+11`) are kept unchanged.
4. Finally `updateNodeTransform` is called on the node.

Note the quirk: linear interpolation of rotations is not a true slerp, hence the explicit re-orthonormalization step in [lerpRotationMatrix](../src/auto/text_80179D08_.c "[[lerpRotationMatrix]]").
