# Boat Models on the Stage

The stage's boats are animated as a batch once per frame by [animateBoatModels](../src/auto/text_802C2298_.c "[[animateBoatModels]]").

A global list (`boatModelList`) holds a small header — a pointer to the records, a `count`, and a `capacity` — with 32 `BoatModel` records inline behind it. Each record is a `modelId` (a handle of the boat's MRModel instance), a `Vec3 pos` (where the boat sits on the stage), and a `float angle` heading. The sibling helpers [loadBoatModels](../src/auto/text_802C2298_.c "[[loadBoatModels]]") and [destroyBoatModels](../src/auto/text_802C2298_.c "[[destroyBoatModels]]") build and tear down this list.

Per frame, for every boat:

1. A 3×4 instance transform (9 rotation floats, then a position) starts as identity rotation at the origin.
2. The heading plus the current game time drive two waves:
   - vertical bob: `0.5f + 0.6f * sin(pi * (angle + time))`, added to the transform's y;
   - roll: 6 degrees of roll per half sine cycle, `0.017453292f * 6 * sin(0.5 * pi * (angle + time))` in radians, used as both the x and z Euler angles.
3. The Euler angles are turned into a 3×3 matrix by [buildEulerRotationMatrix](../src/auto/text_80013BD0_.c "[[buildEulerRotationMatrix]]") (Y, then X, then Z, each multiplied in with [mat33Mul](../src/auto/text_80013BD0_.c "[[mat33Mul]]")) and post-multiplied into the transform.
4. The boat's `pos` (plus the bob) is added to the transform position, and the matrix is pushed to the instance with `MRModel_SetInstanceTransform(modelId, matrix)`.

All the trigonometry runs through MSL's [sin](../src/auto/text_8002B0D8_.c "[[sin]]").
