// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* One body's motion along a single axis: where it is, how fast, and how that
 * speed is changing. A MotionPair holds the two of them whose *relative* motion
 * is the quadratic (target.position - self.position)
 *                      + (target.velocity - self.velocity) * t
 *                      + 0.5 * (target.acceleration - self.acceleration) * t * t
 * whose zero crossing solveMotionCrossingTime solves for (the AI uses it for a truck
 * closing on the truck ahead: gap, speed and the speed controller's own rate). */
typedef struct Motion1D {
    /* 0x0 */ float position;
    /* 0x4 */ float velocity;
    /* 0x8 */ float acceleration;
} Motion1D;

typedef struct MotionPair {
    /* 0x00 */ Motion1D self;
    /* 0x0C */ Motion1D target;
} MotionPair;

#define motion_is_zero motionIsZero /* |x| <= 10 * 2^-24 */
#define motion_sqrt    mslSqrt /* MSL sqrt() */

#define ZERO        lbl_805613B8 /* 0.0f */
#define HALF        lbl_805613C0 /* 0.5f */
#define FOUR        lbl_805613C4 /* 4.0f */
#define TWO         lbl_805613C8 /* 2.0f */
#define NO_CROSSING lbl_805613CC /* -1.0f: no crossing time ahead */

extern int motionStateCode;
extern float s_floatEpsilon[];
extern float kMotionEpsilonScale;
extern const float lbl_805613B8;
void classifyMotionCrossingClamped();
#pragma dont_inline on
/* Return nonzero when a*b is negative, i.e. the two values have opposite signs (opposite_signs in the motion-crossing solver). */
/* Return nonzero when x*y is negative, i.e. the two values have opposite signs. */ int oppositeSigns(float x, float y) {
    return (x * y) < ZERO;
}
#pragma dont_inline reset

#pragma dont_inline on
/* Near-zero test for the motion-crossing solver (motion_is_zero): true when
 * |value| is within the small tolerance 10 * s_floatEpsilon[0]. */
/* Near-zero test for the motion-crossing solver: true when |value| is within the small tolerance 10 * s_floatEpsilon[0]. */ int motionIsZero(float value) {
    return (float)__fabs((double)value) <= kMotionEpsilonScale * s_floatEpsilon[0];
}
#pragma dont_inline reset

extern float lbl_805613C0;
extern float lbl_805613C8;
extern float lbl_805613D0;
extern float lbl_805613C4, lbl_805613CC;
extern double mslSqrt(float);
extern double fabs(double);
#pragma push
#pragma scheduling invalid_target
extern double __fabs(double);
#pragma push
#pragma scheduling invalid_target
#pragma push
#pragma processor 750
/* Solves a MotionPair's relative motion for the time its position crosses zero:
 * con + lin * t + quad * t * t == 0, con/lin/quad being the differences of the
 * two Motion1Ds' position, velocity and acceleration (quad = half the
 * acceleration difference). Returns 1 with *out_time on the crossing ahead: the
 * far root when the two straddle zero, the near one when both lie ahead, and
 * NO_CROSSING when neither does. Returns 0 otherwise, and when the quadratic
 * never reaches zero writes how far it falls short into *out_distance. */
int solveMotionCrossingTime(MotionPair *motion, float *out_time, float *out_distance) {
    float quad;
    float lin;
    float con;
    float discriminant;
    float roots[2];
    float term;
    float selfAccel;
    float targetAccel;
    float accelDelta;
    float fourQuad;
    if (out_distance != 0)
        *out_distance = ZERO;
    selfAccel = motion->self.acceleration;
    targetAccel = motion->target.acceleration;
    accelDelta = targetAccel - selfAccel;
    quad = accelDelta * HALF;
    lin = motion->target.velocity - motion->self.velocity;
    con = motion->target.position - motion->self.position;
    if (motion_is_zero(quad) == 0) {
        fourQuad = FOUR * quad;
        discriminant = lin * lin - fourQuad * con;
        if (discriminant >= ZERO) {
            roots[0] = ((-lin) + ((float)motion_sqrt(discriminant))) / (TWO * quad);
            roots[1] = ((-lin) - ((float)motion_sqrt(discriminant))) / (TWO * quad);
            if (oppositeSigns(roots[0], roots[1]) != 0) {
                float hi = roots[1];
                float lo = roots[0];
                *out_time = (lo > hi) ? (lo) : (hi);
            } else if (roots[0] >= ZERO) {
                float hi = roots[1];
                float lo = roots[0];
                *out_time = (lo < hi) ? (lo) : (hi);
            } else {
                *out_time = NO_CROSSING;
            }
            if ((*out_time) >= ZERO)
                return 1;
        } else if (out_distance != 0) {
            float absQuad;
            term = ((-lin) > ZERO) ? (-lin) : (ZERO);
            absQuad = (float)__fabs((double)quad);
            term = (term + lin) * (TWO * absQuad);
            *out_distance = ((term * term) - discriminant) / (TWO * con);
        }
    }
    return 0;
}
#pragma push
#pragma scheduling on
/* Classify a MotionPair's relative motion and report how (or whether) the two
 * meet: solve the quadratic crossing when both position and acceleration differ
 * (state -5 with a crossing time / -4 with a shortfall distance), fall back to
 * the linear estimate when the acceleration difference vanishes (state -2/-3),
 * or report no crossing (state -1).  The state code goes to motionStateCode
 * (lbl_8055E100); the return value is the crossing time, the shortfall
 * distance, or 0. */
float classifyMotionCrossing(const void *arg0) {
    const MotionPair *m = (const MotionPair *)arg0;
    float returnValue;
    float crossingTime;
    float shortfall;
    float relVelAtCrossing;
    float relVel;
    float relPos;
    float relVelSq;
    float targetPos;
    float var_f31;
    float var_f4;
    int linearState;
    if (motion_is_zero(m->target.position - m->self.position) == 0) {
        float b = m->self.acceleration;
        float a = m->target.acceleration;
        if (motion_is_zero(a - b) == 0) {
            if (solveMotionCrossingTime((MotionPair *)arg0, &crossingTime, &shortfall) != 0) {
                float pos14 = m->target.acceleration;
                var_f4 = crossingTime;
                relVelAtCrossing = (m->target.velocity + (var_f4 * pos14)) - m->self.velocity;
                var_f4 = (var_f4 > lbl_805613D0) ? var_f4 : lbl_805613D0;
                var_f31 = relVelAtCrossing / var_f4;
                motionStateCode = -5;
            } else {
                var_f31 = shortfall;
                motionStateCode = -4;
            }
        } else {
            relPos = m->target.position - m->self.position;
            relVel = m->target.velocity - m->self.velocity;
            relVelSq = relVel * relVel;
            var_f31 = relVelSq / (TWO * relPos);
            if (oppositeSigns(relVel, relPos) != 0) {
                var_f31 = -var_f31;
            }
            targetPos = m->target.position;
            relPos = targetPos - m->self.position;
            relVel = m->target.velocity - m->self.velocity;
            {
                int result = oppositeSigns(relVel, relPos);
                linearState = -2;
                if (result != 0)
                    linearState = -3;
            }
            motionStateCode = linearState;
        }
    } else {
        var_f31 = ZERO;
        motionStateCode = -1;
    }
    return var_f31;
}
#pragma pop
/* Classify a MotionPair's relative motion. When the target is moving forward but
 * braking, and it comes to rest before the motion crosses, classify the pair with
 * the target clamped at its rest position, zero velocity and zero acceleration,
 * offsetting the state code by +6; otherwise classify the pair unchanged. */
void classifyMotionCrossingClamped(const void *motionArg)
{
  extern int motionStateCode;
  float crossingTime;
  union U
  {
    struct 
    {
      int selfPosition;
      int selfVelocity;
      int selfAcceleration;
      float targetPosition;
      float targetVelocity;
      float targetAcceleration;
    } s;
    double _a;
  } clampedPair;
  register float velocity;
  register float acceleration;
  register float stopTime;
  register float stopTimeSq;
  register float stopPosition;
  register float travel;
  if ((*((const float *) (((const char *) motionArg) + 0x10))) > 0.0f)
  {
    float accel;
    accel = *((const float *) (((const char *) motionArg) + 0x14));
    if (accel < 0.0f)
    {
      if (solveMotionCrossingTime((MotionPair *) motionArg, &crossingTime, 0))
      {
        velocity = *((const float *) (((const char *) motionArg) + 0x10));
        acceleration = *((const float *) (((const char *) motionArg) + 0x14));
        stopTime = (-velocity) / acceleration;
        if (stopTime <= crossingTime)
        {
          stopTimeSq = stopTime * stopTime;
          travel = stopTime * velocity;
          stopPosition = *((const float *) (((const char *) motionArg) + 0xC));
          stopPosition += travel;
          stopPosition += (0.5f * acceleration) * stopTimeSq;
          ((int *) (&clampedPair))[0] = ((const int *) motionArg)[0];
          ((int *) (&clampedPair))[1] = ((const int *) motionArg)[1];
          ((int *) (&clampedPair))[2] = ((const int *) motionArg)[2];
          ((int *) (&clampedPair))[3] = ((const int *) motionArg)[3];
          ((int *) (&clampedPair))[4] = ((const int *) motionArg)[4];
          ((int *) (&clampedPair))[5] = ((const int *) motionArg)[5];
          clampedPair.s.targetPosition = stopPosition;
                      clampedPair.s.targetAcceleration = ZERO;
            clampedPair.s.targetVelocity = ZERO;
          classifyMotionCrossing(&clampedPair);
          motionStateCode += 6;
          return;
        }
      }
    }
  }
  classifyMotionCrossing((void *) motionArg);
}
void classifyMotionPair(MotionPair *motion) {
    /* Seeds the motion status code to -6 so classifyMotionCrossingClamped's success path (+6) yields 0; failures set a negative code. */
#define s_motionState motionStateCode
    s_motionState = -6;
#undef s_motionState
    classifyMotionCrossingClamped(motion);
}
