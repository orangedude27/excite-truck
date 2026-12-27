// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma processor gekko
#pragma paired off
#pragma paired_single off
extern double sin(double);
extern double fabs(double);
extern double __fabs(double);
extern double mslSqrt(float);
extern double atan2Thunk(float, float);
extern const float slerpZeroConst;
extern const float slerpMinusOneConst;
extern const float slerpOneConst;
extern float s_floatEpsilon[];
#define s_floatEpsilon s_floatEpsilon[0]

#pragma push
#pragma scheduling 603
#pragma processor 750
/** Spherical linear interpolation between two quaternions: out = slerp(a, b, t).
    Takes the shortest path (negates a when the dot product is negative), interpolates
    with atan2/sin (falling back to a when the quaternions are nearly parallel), and
    renormalizes the result.  Used for the camera's move rotation blending
    (slerpMoveRotation, slerpCameraMoveRotation) and other rotation mixes. */
void slerpQuat(float *out, float *a, const float *b, float t)
{
  float qa[4];
  float qb[4];
  float s;
  float d;
  float ang;
  float w;
  float u;

  d = a[3] * b[3] + a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  if (d < slerpZeroConst)
  {
    d = -d;
    a[0] = a[0] * slerpMinusOneConst;
    a[1] = a[1] * slerpMinusOneConst;
    a[2] = a[2] * slerpMinusOneConst;
    a[3] = a[3] * slerpMinusOneConst;
  }
  {
    float tmp = (float)__fabs(slerpOneConst - d * d);
    s = mslSqrt(tmp);
  }
  if ((float)__fabs(s) < s_floatEpsilon)
  {
    float a3 = a[3];
    float a2 = a[2];
    float a1 = a[1];
    float a0 = a[0];
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
    return;
  }
  ang = atan2Thunk(s, d);
  s = slerpOneConst / s;
  w = (float)sin((slerpOneConst - t) * ang);
  w = s * w;
  u = (float)sin(t * ang);
  u = s * u;
  qa[0] = a[0] * w;
  qa[1] = a[1] * w;
  qa[2] = a[2] * w;
  qa[3] = a[3] * w;
  qb[0] = b[0] * u;
  qb[1] = b[1] * u;
  qb[2] = b[2] * u;
  qb[3] = b[3] * u;
  out[0] = qa[0] + qb[0];
  out[1] = qa[1] + qb[1];
  out[2] = qa[2] + qb[2];
  out[3] = qa[3] + qb[3];
  s = out[3] * out[3] + out[2] * out[2] + out[1] * out[1] + out[0] * out[0];
  if (!((float)__fabs(s) <= s_floatEpsilon))
  {
    s = slerpOneConst / (float)mslSqrt(s);
    out[0] = out[0] * s;
    out[1] = out[1] * s;
    out[2] = out[2] * s;
    out[3] = out[3] * s;
  }
}
#pragma pop
