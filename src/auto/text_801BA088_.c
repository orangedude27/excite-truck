// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_805627A8;
extern float lbl_805627B0;
extern float fn_8002B0A0(double);
extern float fn_8002B0B0(double);
extern float lbl_805627AC;
extern float lbl_805627B4;
extern float lbl_805627B8;
extern float lbl_805627D4;
extern float lbl_805627D8;
extern float lbl_80562800;
extern float lbl_80562804;
extern float lbl_80562810;
extern float lbl_805627FC;
extern float lbl_805627F4;
extern float lbl_805627F8;
extern float lbl_80562818;
extern float lbl_8056281C;
extern float lbl_8056280C;
extern float lbl_8056282C;
extern float lbl_80562814;
extern float lbl_805627C0;
extern float lbl_805627C4;
extern float lbl_805627C8;
extern float lbl_805627CC;
extern float lbl_805627EC;
extern float lbl_80562808;
extern float lbl_80562828;
extern float lbl_80562830;
extern float lbl_80562834;
extern float lbl_805627BC;
extern float lbl_805627D0;
extern float lbl_805627DC;
extern float lbl_805627E0;
extern float lbl_805627E4;
extern float lbl_805627E8;
extern float lbl_805627F0;
extern float lbl_80562820;
extern float lbl_80562824;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma paired_single off
void fn_801BA088(float *base, int arg1, int arg2, short arg3, int arg_sp0)
{
  typedef struct 
  {
    float x;
    float y;
    float z;
    float w;
  } Vec4;
  Vec4 *vecs = (Vec4 *) base;
  short count;
  int i9 = arg1 + 9;
  int i10 = arg1 + 10;
  Vec4 *p9 = &vecs[i9];
  Vec4 *p10 = &vecs[i10];
  float zero = lbl_805627A8;
  float scaleIn = zero + lbl_805627B0;
  float one = zero + lbl_805627AC;
  float f28_zero = zero + zero;
  double d_one = (double) lbl_805627AC;
  float c_b4 = zero + lbl_805627B4;
  float c_d8 = zero + lbl_805627D8;
  double c_800 = zero + lbl_80562800;
  float c_b8 = zero + lbl_805627B8;
  double c_804 = zero + lbl_80562804;
  double c_810 = zero + lbl_80562810;
  float c_d4 = lbl_805627D4;
  float dt = c_b4 * c_b8;
  float h = ((float) d_one) * dt;
  float c_f4 = zero + lbl_805627F4;
  float c_f8 = zero + lbl_805627F8;
  double c_fc = zero + lbl_805627FC;
  double c_808 = zero + lbl_80562808;
  float c_80c = zero + lbl_8056280C;
  float c_818 = zero + lbl_80562818;
  float c_81c = zero + lbl_8056281C;
  float c_814 = zero + lbl_80562814;
  double c_bc = zero + lbl_805627BC;
  double grav = zero + (float) c_bc;
  float c_c0 = zero + lbl_805627C0;
  float c_c4 = zero + lbl_805627C4;
  float c_c8 = zero + lbl_805627C8;
  float c_cc = zero + lbl_805627CC;
  float c_d0 = zero + lbl_805627D0;
  float c_dc = zero + lbl_805627DC;
  float c_e0 = zero + lbl_805627E0;
  float c_e4 = zero + lbl_805627E4;
  float c_e8 = zero + lbl_805627E8;
  float c_ec = zero + lbl_805627EC;
  float c_f0 = zero + lbl_805627F0;
  float c_820 = zero + lbl_80562820;
  float c_824 = zero + lbl_80562824;
  float c_828 = zero + lbl_80562828;
  float c_82c = zero + lbl_8056282C;
  float c_830 = zero + lbl_80562830;
  float c_834 = zero + lbl_80562834;
  float c_800_s = zero + (float) c_800;
  float c_zero_s = zero + f28_zero;
  float c_804_s = one * (float) c_804;
  double c_808_804 = (float) c_808 * (float) c_804;
  float c_810_s = zero + (float) c_810;
  float c_78 = lbl_805627AC * one;
  float c_zero_d = ((float) d_one) - ((float) d_one);
  Vec4 *p_a0 = &vecs[arg1];
  Vec4 *p_a1 = &vecs[arg1 + 1];
  Vec4 *p_a2 = &vecs[arg1 + 2];
  Vec4 *p_a3 = &vecs[arg1 + 3];
  Vec4 *p_a4 = &vecs[arg1 + 4];
  Vec4 *p_a5 = &vecs[arg1 + 5];
  Vec4 *p_a6 = &vecs[arg1 + 6];
  Vec4 *p_a8 = &vecs[arg1 + 8];
  Vec4 *p_b0 = &vecs[arg2];
  Vec4 *p_b1 = &vecs[arg2 + 1];
  Vec4 *p_b2 = &vecs[arg2 + 2];
  Vec4 *p_b3 = &vecs[arg2 + 3];
  Vec4 *p_b8 = &vecs[arg2 + 8];
  Vec4 *p_b25 = &vecs[arg2 + 0x19];
  Vec4 *p_b26 = &vecs[arg2 + 0x1A];
  Vec4 *p_c4 = &vecs[arg3 + 4];
  Vec4 *p_c5 = &vecs[arg3 + 5];
  Vec4 *p_c6 = &vecs[arg3 + 6];
  Vec4 *p_c7 = &vecs[arg3 + 7];
  Vec4 *p_c8 = &vecs[arg3 + 8];
  Vec4 *p_c9 = &vecs[arg3 + 9];
  Vec4 *p_c10 = &vecs[arg3 + 0xA];
  Vec4 *p_c12 = &vecs[arg3 + 0xC];
  Vec4 *p_c13 = &vecs[arg3 + 0xD];
  Vec4 *p_c14 = &vecs[arg3 + 0xE];
  Vec4 *p_c15 = &vecs[arg3 + 0xF];
  Vec4 *p_c16 = &vecs[arg3 + 0x10];
  Vec4 *p_c17 = &vecs[arg3 + 0x11];
  Vec4 *p_c18 = &vecs[arg3 + 0x12];
  Vec4 *p_c19 = &vecs[arg3 + 0x13];
  Vec4 *p_c21 = &vecs[arg3 + 0x15];
  Vec4 *p_c22 = &vecs[arg3 + 0x16];
  Vec4 *p_c23 = &vecs[arg3 + 0x17];
  float scaleOut;
  (void) arg_sp0;
  (void) c_zero_d;
  p9->x *= scaleIn;
  p9->y *= scaleIn;
  p9->z *= scaleIn;
  p10->x *= scaleIn;
  p10->y *= scaleIn;
  p10->z *= scaleIn;
  for (count = 0xC; count != 0; count--)
  {
    Vec4 pos;
    Vec4 rot0;
    Vec4 rot1;
    Vec4 rot2;
    Vec4 quat;
    Vec4 vel;
    Vec4 angVel;
    Vec4 invI;
    Vec4 force;
    Vec4 torque;
    float invMass;
    Vec4 linearAcceleration;
    Vec4 b25;
    Vec4 forceAcc;
    Vec4 torqueAcc;
    Vec4 s1730;
    Vec4 s1710;
    Vec4 s16F0;
    Vec4 s16D0;
    Vec4 s16B0;
    Vec4 s1690;
    Vec4 s1590;
    Vec4 s1300;
    Vec4 s1000;
    Vec4 tempV;
    float speed;
    float drag;
    Vec4 orientationStep;
    float invNorm;
    Vec4 matrixQuaternion;
    Vec4 quaternionSquares;
    Vec4 bodyAngularAcceleration;
    Vec4 angularAcceleration;
    Vec4 orientationRate;
    float v141c;
    float v1480;
    float v1370;
    short w;
    short idx22;
    short idx21;
    short idx20;
    short idx19;
    short idx18;
    short idx17;
    quat.x = p_a4->x;
    quat.y = p_a4->y;
    quat.z = p_a4->z;
    quat.w = p_a4->w;
    pos.x = p_a0->x;
    pos.y = p_a0->y;
    pos.z = p_a0->z;
    pos.w = p_a0->w;
    rot0.x = p_a1->x;
    rot0.y = p_a1->y;
    rot0.z = p_a1->z;
    rot0.w = p_a1->w;
    vel.x = p_a5->x;
    vel.y = p_a5->y;
    vel.z = p_a5->z;
    vel.w = p_a5->w;
    angVel.x = p_a6->x;
    angVel.y = p_a6->y;
    angVel.z = p_a6->z;
    angVel.w = p_a6->w;
    rot1.x = p_a2->x;
    rot1.y = p_a2->y;
    rot1.z = p_a2->z;
    rot1.w = p_a2->w;
    invI.w = p_a8->w;
    force.x = p9->x;
    force.y = p9->y;
    force.z = p9->z;
    force.w = p9->w;
    rot2.x = p_a3->x;
    rot2.y = p_a3->y;
    rot2.z = p_a3->z;
    rot2.w = p_a3->w;
    torque.x = p10->x;
    torque.y = p10->y;
    torque.z = p10->z;
    torque.w = p10->w;
    invMass = invI.w;
    {
      Vec4 massForceAndGravityRight;
      massForceAndGravityRight.x = invMass;
      massForceAndGravityRight.y = (float) grav;
      massForceAndGravityRight.z = invMass;
      linearAcceleration.x = (force.x) * massForceAndGravityRight.x;
      linearAcceleration.y = ((force.y * invMass)) - massForceAndGravityRight.y;
      linearAcceleration.z = (force.z) * massForceAndGravityRight.z;
    }
    idx22 = arg3;
    idx21 = (short) (arg2 + 0x11);
    idx20 = (short) (arg2 + 0x15);
    idx19 = (short) (arg2 + 4);
    idx18 = (short) (arg2 + 9);
    idx17 = (short) (arg2 + 0xD);
    {
      Vec4 upper;
      Vec4 lower;
      upper.x = vel.x < c_c0 ? vel.x : c_c0;
      upper.y = vel.y < c_c0 ? vel.y : c_c0;
      upper.z = vel.z < c_c0 ? vel.z : c_c0;
      lower.x = upper.x > c_c4 ? upper.x : c_c4;
      lower.y = upper.y > c_c4 ? upper.y : c_c4;
      lower.z = upper.z > c_c4 ? upper.z : c_c4;
      vel.x = lower.x;
      vel.y = lower.y;
      vel.z = lower.z;
    }
    {
      Vec4 upper;
      Vec4 lower;
      upper.x = angVel.x < c_c8 ? angVel.x : c_c8;
      upper.y = angVel.y < c_c8 ? angVel.y : c_c8;
      upper.z = angVel.z < c_c8 ? angVel.z : c_c8;
      lower.x = upper.x > c_cc ? upper.x : c_cc;
      lower.y = upper.y > c_cc ? upper.y : c_cc;
      lower.z = upper.z > c_cc ? upper.z : c_cc;
      angVel.x = lower.x;
      angVel.y = lower.y;
      angVel.z = lower.z;
    }
    vel.x += linearAcceleration.x * h;
    vel.y += linearAcceleration.y * h;
    vel.z += linearAcceleration.z * h;
    invI.x = p_a8->x;
    invI.y = p_a8->y;
    invI.z = p_a8->z;
    bodyAngularAcceleration.z = invI.z * (((rot2.z * torque.z) + (rot2.x * torque.x)) + (rot2.y * torque.y));
    bodyAngularAcceleration.x = invI.x * (((rot0.x * torque.x) + (rot0.y * torque.y)) + (rot0.z * torque.z));
    bodyAngularAcceleration.y = invI.y * (((rot1.y * torque.y) + (rot1.z * torque.z)) + (rot1.x * torque.x));
    angularAcceleration.x = ((rot0.x * bodyAngularAcceleration.x) + (rot1.x * bodyAngularAcceleration.y)) + (rot2.x * bodyAngularAcceleration.z);
    angularAcceleration.y = ((rot0.y * bodyAngularAcceleration.x) + (rot1.y * bodyAngularAcceleration.y)) + (rot2.y * bodyAngularAcceleration.z);
    angularAcceleration.z = ((rot0.z * bodyAngularAcceleration.x) + (rot1.z * bodyAngularAcceleration.y)) + (rot2.z * bodyAngularAcceleration.z);
    angVel.x += angularAcceleration.x * h;
    angVel.y += angularAcceleration.y * h;
    angVel.z += angularAcceleration.z * h;
    pos.x += vel.x * h;
    pos.y += vel.y * h;
    pos.z += vel.z * h;
    {
      float hw_x = angVel.x * c_d0;
      float hw_y = angVel.y * c_d0;
      float hw_z = angVel.z * c_d0;
      float hw_w = ((float) d_one) * f28_zero;
      orientationRate.x = (((quat.y * hw_z) + (quat.x * hw_w)) + (hw_x * quat.w)) - (hw_y * quat.z);
      orientationRate.y = (((quat.z * hw_x) + (quat.y * hw_w)) + (hw_y * quat.w)) - (hw_z * quat.x);
      orientationRate.z = (((quat.x * hw_y) + (quat.z * hw_w)) + (hw_z * quat.w)) - (hw_x * quat.y);
      orientationRate.w = (((quat.w * hw_w) - (quat.z * hw_z)) - (((float) d_one) * (quat.y * hw_y))) - (((float) d_one) * (quat.x * hw_x));
      orientationStep.x = quat.x - (orientationRate.x * h);
      orientationStep.y = quat.y - (orientationRate.y * h);
      orientationStep.z = quat.z - (orientationRate.z * h);
      orientationStep.w = quat.w - (orientationRate.w * h);
      invNorm = ((float) d_one) / fn_8002B0B0((double) ((((orientationStep.x * orientationStep.x) + (orientationStep.y * orientationStep.y)) + (orientationStep.z * orientationStep.z)) + (orientationStep.w * orientationStep.w)));
      quat.x = orientationStep.x * invNorm;
      quat.y = orientationStep.y * invNorm;
      quat.z = orientationStep.z * invNorm;
      quat.w = orientationStep.w * invNorm;
    }
    matrixQuaternion.x = quat.x * c_d4;
    matrixQuaternion.y = quat.y * c_d4;
    matrixQuaternion.z = quat.z * c_d4;
    matrixQuaternion.w = quat.w * c_d4;
    quaternionSquares.x = quat.x * quat.x;
    quaternionSquares.x += quaternionSquares.x;
    quaternionSquares.y = quat.y * quat.y;
    quaternionSquares.y += quaternionSquares.y;
    quaternionSquares.z = quat.z * quat.z;
    quaternionSquares.z += quaternionSquares.z;
    rot0.x = (one - (one * quaternionSquares.y)) - (one * quaternionSquares.z);
    rot0.y = (matrixQuaternion.x * matrixQuaternion.y) - (matrixQuaternion.z * matrixQuaternion.w);
    rot0.z = zero + ((matrixQuaternion.z * matrixQuaternion.x) + (matrixQuaternion.y * matrixQuaternion.w));
    rot1.x = (matrixQuaternion.x * matrixQuaternion.y) + (matrixQuaternion.z * matrixQuaternion.w);
    rot1.y = (one - (one * quaternionSquares.x)) - (one * quaternionSquares.z);
    rot1.z = (matrixQuaternion.y * matrixQuaternion.z) - (matrixQuaternion.x * matrixQuaternion.w);
    rot2.x = (matrixQuaternion.z * matrixQuaternion.x) - (matrixQuaternion.y * matrixQuaternion.w);
    rot2.y = zero + ((matrixQuaternion.y * matrixQuaternion.z) + (matrixQuaternion.x * matrixQuaternion.w));
    rot2.z = (one - (one * quaternionSquares.x)) - (one * quaternionSquares.y);
    p_a5->x = vel.x; p_a5->y = vel.y; p_a5->z = vel.z;
    p_a0->x = pos.x; p_a0->y = pos.y; p_a0->z = pos.z;
    p_a6->x = angVel.x; p_a6->y = angVel.y; p_a6->z = angVel.z;
    p_a4->x = quat.x;
    p_a4->y = quat.y;
    p_a4->z = quat.z;
    p_a4->w = quat.w;
    p_a1->x = rot0.x; p_a1->y = rot0.y; p_a1->z = rot0.z;
    p_a2->x = rot1.x; p_a2->y = rot1.y; p_a2->z = rot1.z;
    p_a3->x = rot2.x; p_a3->y = rot2.y; p_a3->z = rot2.z;
    p9->x = zero; p9->y = zero; p9->z = zero;
    p10->x = zero; p10->y = zero; p10->z = zero;
    b25.x = p_b25->x;
    b25.y = p_b25->y;
    b25.z = p_b25->z;
    b25.w = p_b25->w;
    forceAcc.x = zero;
    forceAcc.y = zero;
    forceAcc.z = zero;
    torqueAcc.x = zero;
    torqueAcc.y = zero;
    torqueAcc.z = zero;
    pos.x = p_a0->x;
    pos.y = p_a0->y;
    pos.z = p_a0->z;
    pos.w = p_a0->w;
    s1730.x = p_c8->x;
    s1730.y = p_c8->y;
    s1730.z = p_c8->z;
    s1730.w = p_c8->w;
    s1710.x = p_c9->x;
    s1710.y = p_c9->y;
    s1710.z = p_c9->z;
    s1710.w = p_c9->w;
    s16F0.x = p_c7->x;
    s16F0.y = p_c7->y;
    s16F0.z = p_c7->z;
    s16F0.w = p_c7->w;
    s16D0.x = p_b3->x;
    s16D0.y = p_b3->y;
    s16D0.z = p_b3->z;
    s16D0.w = p_b3->w;
    s16B0.x = p_b2->x;
    s16B0.y = p_b2->y;
    s16B0.z = p_b2->z;
    s16B0.w = p_b2->w;
    s1690.x = p_b0->x;
    s1690.y = p_b0->y;
    s1690.z = p_b0->z;
    s1690.w = p_b0->w;
    vel.x = p_a5->x;
    vel.y = p_a5->y;
    vel.z = p_a5->z;
    vel.w = p_a5->w;
    speed = zero + fn_8002B0B0((double) (((vel.x * vel.x) + (vel.y * vel.y)) + (vel.z * vel.z)));
    drag = speed * p_c6->x;
    forceAcc.x -= vel.x * drag;
    forceAcc.y -= vel.y * drag;
    forceAcc.z -= vel.z * drag;
    s1590.x = (p_c18->x * b25.x) + p_c19->x;
    s1590.z = (p_c18->z * b25.x) + p_c19->z;
    s1590.y = (p_c18->y * b25.x) + p_c19->y;
    s1590.w = (p_c18->w * b25.x) + p_c19->w;
    {
      Vec4 c21;
      float s_w;
      float m;
      c21.x = p_c21->x;
      c21.y = p_c21->y;
      c21.z = p_c21->z;
      c21.w = p_c21->w;
      s_w = b25.w;
      m = ((((c21.y * (s16D0.y * s_w)) + (c21.x * (s16D0.x * s_w))) + ((c21.w * (s16D0.w * s_w)) + (c21.z * (s16D0.z * s_w)))) - p_b8->x) * one;
      m = m < one ? m : one;
      m = m > c_d8 ? m : c_d8;
      v1480 = m;
    }
    v141c = fn_8002B0A0((double) (b25.w * c_e0));
    v141c = v141c < c_78 ? v141c : c_78;
    {
      float scale_f;
      float k;
      Vec4 c21;
      scale_f = v1480 * (c_dc * (v141c * b25.z));
      k = scale_f * (b25.w * c_d8);
      c21.x = p_c21->x;
      c21.y = p_c21->y;
      c21.z = p_c21->z;
      c21.w = p_c21->w;
      v1370 = zero + ((p_b8->w * c_e4) + scale_f);
      s1300.x = c21.x * k;
      s1300.y = c21.y * k;
      s1300.z = c21.z * k;
      s1300.w = c21.w * k;
      p_b8->x += v1370 * (h * c_e8);
      p_b8->y = zero + (((c21.y * (s16D0.y * s16F0.y)) + (c21.x * (s16D0.x * s16F0.x))) + ((c21.w * (s16D0.w * s16F0.w)) + (c21.z * (s16D0.z * s16F0.z))));
    }
    {
      Vec4 cl;
      Vec4 c22;
      Vec4 b26;
      float d32;
      c22.x = p_c22->x;
      c22.y = p_c22->y;
      c22.z = p_c22->z;
      c22.w = p_c22->w;
      b26.x = p_b26->x;
      b26.y = p_b26->y;
      b26.z = p_b26->z;
      b26.w = p_b26->w;
      cl.x = s16D0.x * c_ec; cl.y = s16D0.y * c_ec; cl.z = s16D0.z * c_ec; cl.w = s16D0.w * c_ec;
      cl.x = cl.x < one ? cl.x : one;
      cl.y = cl.y < one ? cl.y : one;
      cl.z = cl.z < one ? cl.z : one;
      cl.w = cl.w < one ? cl.w : one;
      cl.x = cl.x > c_d8 ? cl.x : c_d8;
      cl.y = cl.y > c_d8 ? cl.y : c_d8;
      cl.z = cl.z > c_d8 ? cl.z : c_d8;
      cl.w = cl.w > c_d8 ? cl.w : c_d8;
      s1300.x -= (cl.x * c22.x) * b26.x;
      s1300.y -= (cl.y * c22.y) * b26.y;
      s1300.z -= (cl.z * c22.z) * b26.z;
      s1300.w -= (cl.w * c22.w) * b26.w;
      d32 = (s16D0.w - s16D0.z) * p_c23->x;
      s1300.z += d32;
      s1300.w -= d32;
    }
    {
      Vec4 cl;
      Vec4 absV;
      Vec4 posPart;
      Vec4 negPart;
      Vec4 c12;
      Vec4 c13;
      Vec4 c14;
      Vec4 c15;
      Vec4 c16;
      Vec4 c17;
      c12.x = p_c12->x;
      c12.y = p_c12->y;
      c12.z = p_c12->z;
      c12.w = p_c12->w;
      c13.x = p_c13->x;
      c13.y = p_c13->y;
      c13.z = p_c13->z;
      c13.w = p_c13->w;
      c14.x = p_c14->x;
      c14.y = p_c14->y;
      c14.z = p_c14->z;
      c14.w = p_c14->w;
      c15.x = p_c15->x;
      c15.y = p_c15->y;
      c15.z = p_c15->z;
      c15.w = p_c15->w;
      c16.x = p_c16->x;
      c16.y = p_c16->y;
      c16.z = p_c16->z;
      c16.w = p_c16->w;
      c17.x = p_c17->x;
      c17.y = p_c17->y;
      c17.z = p_c17->z;
      c17.w = p_c17->w;
      cl.x = s16B0.x * c_f0; cl.y = s16B0.y * c_f0; cl.z = s16B0.z * c_f0; cl.w = s16B0.w * c_f0;
      cl.x = cl.x < one ? cl.x : one;
      cl.y = cl.y < one ? cl.y : one;
      cl.z = cl.z < one ? cl.z : one;
      cl.w = cl.w < one ? cl.w : one;
      cl.x = cl.x > c_d8 ? cl.x : c_d8;
      cl.y = cl.y > c_d8 ? cl.y : c_d8;
      cl.z = cl.z > c_d8 ? cl.z : c_d8;
      cl.w = cl.w > c_d8 ? cl.w : c_d8;
      absV.x = fn_8002B0A0((double) cl.x) * c_d8;
      absV.y = fn_8002B0A0((double) cl.y) * c_d8;
      absV.z = fn_8002B0A0((double) cl.z) * c_d8;
      absV.w = fn_8002B0A0((double) cl.w) * c_d8;
      s1000.x = s1690.x * (c12.x * c_d8);
      s1000.y = s1690.y * (c12.y * c_d8);
      s1000.z = s1690.z * (c12.z * c_d8);
      s1000.w = s1690.w * (c12.w * c_d8);
      posPart.x = absV.x;
      posPart.y = absV.y;
      posPart.z = absV.z;
      posPart.w = absV.w;
      posPart.x = posPart.x > f28_zero ? posPart.x : f28_zero;
      posPart.y = posPart.y > f28_zero ? posPart.y : f28_zero;
      posPart.z = posPart.z > f28_zero ? posPart.z : f28_zero;
      posPart.w = posPart.w > f28_zero ? posPart.w : f28_zero;
      negPart.x = absV.x;
      negPart.y = absV.y;
      negPart.z = absV.z;
      negPart.w = absV.w;
      negPart.x = negPart.x < f28_zero ? negPart.x : f28_zero;
      negPart.y = negPart.y < f28_zero ? negPart.y : f28_zero;
      negPart.z = negPart.z < f28_zero ? negPart.z : f28_zero;
      negPart.w = negPart.w < f28_zero ? negPart.w : f28_zero;
      s1000.x -= s16B0.x * ((c13.x * posPart.x) - (c14.x * negPart.x));
      s1000.y -= s16B0.y * ((c13.y * posPart.y) - (c14.y * negPart.y));
      s1000.z -= s16B0.z * ((c13.z * posPart.z) - (c14.z * negPart.z));
      s1000.w -= s16B0.w * ((c13.w * posPart.w) - (c14.w * negPart.w));
      tempV.x = s1690.x - c16.x;
      tempV.y = s1690.y - c16.y;
      tempV.z = s1690.z - c16.z;
      tempV.w = s1690.w - c16.w;
      tempV.x = tempV.x > f28_zero ? tempV.x : f28_zero;
      tempV.y = tempV.y > f28_zero ? tempV.y : f28_zero;
      tempV.z = tempV.z > f28_zero ? tempV.z : f28_zero;
      tempV.w = tempV.w > f28_zero ? tempV.w : f28_zero;
      s1000.x -= tempV.x * c17.x;
      s1000.y -= tempV.y * c17.y;
      s1000.z -= tempV.z * c17.z;
      s1000.w -= tempV.w * c17.w;
      {
        float diff01 = (s1690.y - s1690.x) * c15.x;
        float diff23 = (s1690.w - s1690.z) * c15.z;
        float unused1 = (s1690.z - s1690.y) * c15.y;
        float unused2 = (s1690.x - s1690.w) * c15.w;
        (void) unused1;
        (void) unused2;
        s1000.x += diff01;
        s1000.y -= diff01;
        s1000.z += diff23;
        s1000.w -= diff23;
      }
    }
    w = 4;
    while (w != 0)
    {
      Vec4 u;
      Vec4 gp;
      Vec4 gn;
      Vec4 tv_prev;
      Vec4 vca;
      Vec4 worldContact;
      Vec4 bodyArm;
      Vec4 wheelVelocity;
      Vec4 wheelAxis;
      float dnorm;
      float pen;
      Vec4 groundContact;
      float contactX;
      float contactY;
      float contactZ;
      Vec4 rollingVelocity;
      float depth;
      float d_blend;
      float norm_vel;
      float fn_val;
      float nx;
      float ny;
      float nz;
      float ds;
      float nds;
      Vec4 lateralSlip;
      float var12;
      Vec4 integratedSlip;
      float v18;
      float v4;
      float scale3;
      Vec4 scaledSlip;
      float mag;
      float t2;
      float t1;
      float mag2;
      float p1;
      float p2;
      float blend;
      float bw;
      float mu;
      float gain;
      Vec4 frictionDirection;
      float lh;
      Vec4 frictionForce;
      Vec4 contactForce;
      float flong;
      Vec4 chassisForce;
      float cp_off;
      Vec4 attachmentPoint;
      Vec4 attachmentArm;
      --w;
      u.x = vecs[idx22].x;
      u.y = vecs[idx22].y;
      u.z = vecs[idx22].z;
      u.w = vecs[idx22].w;
      {
        Vec4 contactLocationLeft;
        Vec4 contactLocationRight;
        {
          Vec4 contactLocationFirstLeft;
          Vec4 contactLocationFirstRight;
          contactLocationFirstLeft.x = ((rot0.x * u.x) + (rot1.x * u.y));
          contactLocationFirstLeft.y = ((rot0.y * u.x) + (rot1.y * u.y));
          contactLocationFirstLeft.z = ((rot0.z * u.x) + (rot1.z * u.y));
          contactLocationFirstRight.x = (rot2.x * u.z);
          contactLocationFirstRight.y = (rot2.y * u.z);
          contactLocationFirstRight.z = (rot2.z * u.z);
          contactLocationLeft.x = contactLocationFirstLeft.x + contactLocationFirstRight.x;
          contactLocationLeft.y = contactLocationFirstLeft.y + contactLocationFirstRight.y;
          contactLocationLeft.z = contactLocationFirstLeft.z + contactLocationFirstRight.z;
        }
        {
          Vec4 contactLocationSecondLeft;
          Vec4 contactLocationSecondRight;
          contactLocationSecondLeft.x = pos.x;
          contactLocationSecondLeft.y = pos.y;
          contactLocationSecondLeft.z = pos.z;
          contactLocationSecondRight.x = (rot1.x * s1690.x);
          contactLocationSecondRight.y = (rot1.y * s1690.x);
          contactLocationSecondRight.z = (rot1.z * s1690.x);
          contactLocationRight.x = contactLocationSecondLeft.x + contactLocationSecondRight.x;
          contactLocationRight.y = contactLocationSecondLeft.y + contactLocationSecondRight.y;
          contactLocationRight.z = contactLocationSecondLeft.z + contactLocationSecondRight.z;
        }
        worldContact.x = contactLocationLeft.x + contactLocationRight.x;
        worldContact.y = contactLocationLeft.y + contactLocationRight.y;
        worldContact.z = contactLocationLeft.z + contactLocationRight.z;
      }
      bodyArm.x = worldContact.x - pos.x;
      bodyArm.y = worldContact.y - pos.y;
      bodyArm.z = worldContact.z - pos.z;
      {
        Vec4 contactVelocityLeft;
        Vec4 contactVelocityRight;
        {
          Vec4 contactVelocityFirstLeft;
          Vec4 contactVelocityFirstRight;
          contactVelocityFirstLeft.x = vel.x;
          contactVelocityFirstLeft.y = vel.y;
          contactVelocityFirstLeft.z = vel.z;
          contactVelocityFirstRight.x = ((angVel.y * bodyArm.z) - (angVel.z * bodyArm.y));
          contactVelocityFirstRight.y = ((angVel.z * bodyArm.x) - (angVel.x * bodyArm.z));
          contactVelocityFirstRight.z = ((angVel.x * bodyArm.y) - (angVel.y * bodyArm.x));
          contactVelocityLeft.x = contactVelocityFirstLeft.x + contactVelocityFirstRight.x;
          contactVelocityLeft.y = contactVelocityFirstLeft.y + contactVelocityFirstRight.y;
          contactVelocityLeft.z = contactVelocityFirstLeft.z + contactVelocityFirstRight.z;
        }
        {
          Vec4 contactVelocitySecondLeft;
          Vec4 contactVelocitySecondRight;
          contactVelocitySecondLeft.x = rot1.x;
          contactVelocitySecondLeft.y = rot1.y;
          contactVelocitySecondLeft.z = rot1.z;
          contactVelocitySecondRight.x = s16B0.x;
          contactVelocitySecondRight.y = s16B0.x;
          contactVelocitySecondRight.z = s16B0.x;
          contactVelocityRight.x = contactVelocitySecondLeft.x * contactVelocitySecondRight.x;
          contactVelocityRight.y = contactVelocitySecondLeft.y * contactVelocitySecondRight.y;
          contactVelocityRight.z = contactVelocitySecondLeft.z * contactVelocitySecondRight.z;
        }
        wheelVelocity.x = contactVelocityLeft.x + contactVelocityRight.x;
        wheelVelocity.y = contactVelocityLeft.y + contactVelocityRight.y;
        wheelVelocity.z = contactVelocityLeft.z + contactVelocityRight.z;
      }
      {
        Vec4 wheelAxisOffsetLeft;
        Vec4 wheelAxisOffsetRight;
        wheelAxisOffsetLeft.x = rot0.x;
        wheelAxisOffsetLeft.y = rot0.y;
        wheelAxisOffsetLeft.z = rot0.z;
        {
          Vec4 wheelAxisOffsetSecondLeft;
          Vec4 wheelAxisOffsetSecondRight;
          wheelAxisOffsetSecondLeft.x = rot2.x;
          wheelAxisOffsetSecondLeft.y = rot2.y;
          wheelAxisOffsetSecondLeft.z = rot2.z;
          wheelAxisOffsetSecondRight.x = s1590.x;
          wheelAxisOffsetSecondRight.y = s1590.x;
          wheelAxisOffsetSecondRight.z = s1590.x;
          wheelAxisOffsetRight.x = wheelAxisOffsetSecondLeft.x * wheelAxisOffsetSecondRight.x;
          wheelAxisOffsetRight.y = wheelAxisOffsetSecondLeft.y * wheelAxisOffsetSecondRight.y;
          wheelAxisOffsetRight.z = wheelAxisOffsetSecondLeft.z * wheelAxisOffsetSecondRight.z;
        }
        wheelAxis.z = wheelAxisOffsetLeft.z - wheelAxisOffsetRight.z;
        wheelAxis.x = wheelAxisOffsetLeft.x - wheelAxisOffsetRight.x;
        wheelAxis.y = wheelAxisOffsetLeft.y - wheelAxisOffsetRight.y;
      }
      dnorm = ((float) d_one) / fn_8002B0B0((double) (((wheelAxis.x * wheelAxis.x) + (wheelAxis.y * wheelAxis.y)) + (wheelAxis.z * wheelAxis.z)));
      wheelAxis.x *= dnorm;
      wheelAxis.y *= dnorm;
      wheelAxis.z *= dnorm;
      gp.x = vecs[idx20].x;
      gp.y = vecs[idx20].y;
      gp.z = vecs[idx20].z;
      gp.w = vecs[idx20].w;
      gn.x = vecs[idx21].x;
      gn.y = vecs[idx21].y;
      gn.z = vecs[idx21].z;
      gn.w = vecs[idx21].w;
      {
        float unclamped;
        unclamped = ((gn.x * (worldContact.x - gp.x)) + (gn.y * (worldContact.y - gp.y))) + (gn.z * (worldContact.z - gp.z));
        pen = unclamped < c_f4 ? unclamped : c_f4;
        pen = pen > c_f8 ? pen : c_f8;
      }
      {
        Vec4 groundProjectionLeft;
        Vec4 groundProjectionRight;
        groundProjectionLeft.x = worldContact.x;
        groundProjectionLeft.y = worldContact.y;
        groundProjectionLeft.z = worldContact.z;
        {
          Vec4 groundProjectionSecondLeft;
          Vec4 groundProjectionSecondRight;
          groundProjectionSecondLeft.x = gn.x;
          groundProjectionSecondLeft.y = gn.y;
          groundProjectionSecondLeft.z = gn.z;
          groundProjectionSecondRight.x = pen;
          groundProjectionSecondRight.y = pen;
          groundProjectionSecondRight.z = pen;
          groundProjectionRight.x = groundProjectionSecondLeft.x * groundProjectionSecondRight.x;
          groundProjectionRight.y = groundProjectionSecondLeft.y * groundProjectionSecondRight.y;
          groundProjectionRight.z = groundProjectionSecondLeft.z * groundProjectionSecondRight.z;
        }
        groundContact.y = groundProjectionLeft.y - groundProjectionRight.y;
        groundContact.x = groundProjectionLeft.x - groundProjectionRight.x;
        groundContact.z = groundProjectionLeft.z - groundProjectionRight.z;
      }
      contactX = groundContact.x - worldContact.x;
      contactY = groundContact.y - worldContact.y;
      contactZ = groundContact.z - worldContact.z;
      depth = s16F0.x + (((gn.x * contactX) + (gn.y * contactY)) + (gn.z * contactZ));
      if (f28_zero > depth)
      {
        depth = f28_zero;
      }
      depth = zero + depth;
      d_blend = zero + (depth * (float) c_fc);
      if (one < d_blend)
      {
        d_blend = one;
      }
      d_blend = zero + d_blend;
      norm_vel = ((gn.x * wheelVelocity.x) + (gn.y * wheelVelocity.y)) + (gn.z * wheelVelocity.z);
      {
        float unclamped;
        unclamped = (depth * s1730.x) - (norm_vel * (s1710.x * d_blend));
        fn_val = unclamped < c_800_s ? unclamped : c_800_s;
        fn_val = fn_val > c_zero_s ? fn_val : c_zero_s;
      }
      nx = gn.x * fn_val;
      ny = gn.y * fn_val;
      nz = gn.z * fn_val;
      ds = s16D0.x;
      {
        float ddx = wheelAxis.x * ds;
        float ddy = wheelAxis.y * ds;
        float ddz = wheelAxis.z * ds;
        {
          Vec4 wheelRotationLeft;
          Vec4 wheelRotationRight;
          wheelRotationLeft.x = wheelVelocity.x;
          wheelRotationLeft.y = wheelVelocity.y;
          wheelRotationLeft.z = wheelVelocity.z;
          {
            Vec4 wheelRotationSecondLeft;
            Vec4 wheelRotationSecondRight;
            wheelRotationSecondLeft.x = (ddy * contactZ);
            wheelRotationSecondLeft.y = (ddz * contactX);
            wheelRotationSecondLeft.z = (ddx * contactY);
            wheelRotationSecondRight.x = (contactY * ddz);
            wheelRotationSecondRight.y = (contactZ * ddx);
            wheelRotationSecondRight.z = (contactX * ddy);
            wheelRotationRight.x = wheelRotationSecondLeft.x - wheelRotationSecondRight.x;
            wheelRotationRight.y = wheelRotationSecondLeft.y - wheelRotationSecondRight.y;
            wheelRotationRight.z = wheelRotationSecondLeft.z - wheelRotationSecondRight.z;
          }
          rollingVelocity.x = wheelRotationLeft.x + wheelRotationRight.x;
          rollingVelocity.y = wheelRotationLeft.y + wheelRotationRight.y;
          rollingVelocity.z = wheelRotationLeft.z + wheelRotationRight.z;
        }
      }
      nds = ((gn.x * rollingVelocity.x) + (gn.y * rollingVelocity.y)) + (gn.z * rollingVelocity.z);
      {
        Vec4 wheelSlipLeft;
        Vec4 wheelSlipRight;
        wheelSlipLeft.x = rollingVelocity.x;
        wheelSlipLeft.y = rollingVelocity.y;
        wheelSlipLeft.z = rollingVelocity.z;
        {
          Vec4 wheelSlipSecondLeft;
          Vec4 wheelSlipSecondRight;
          wheelSlipSecondLeft.x = gn.x;
          wheelSlipSecondLeft.y = gn.y;
          wheelSlipSecondLeft.z = gn.z;
          wheelSlipSecondRight.x = nds;
          wheelSlipSecondRight.y = nds;
          wheelSlipSecondRight.z = nds;
          wheelSlipRight.x = wheelSlipSecondLeft.x * wheelSlipSecondRight.x;
          wheelSlipRight.y = wheelSlipSecondLeft.y * wheelSlipSecondRight.y;
          wheelSlipRight.z = wheelSlipSecondLeft.z * wheelSlipSecondRight.z;
        }
        lateralSlip.x = wheelSlipLeft.x - wheelSlipRight.x;
        lateralSlip.y = wheelSlipLeft.y - wheelSlipRight.y;
        lateralSlip.z = wheelSlipLeft.z - wheelSlipRight.z;
      }
      tv_prev.x = vecs[idx18].x;
      tv_prev.y = vecs[idx18].y;
      tv_prev.z = vecs[idx18].z;
      tv_prev.w = vecs[idx18].w;
      {
        float unclamped;
        unclamped = fn_8002B0A0((double) (s16D0.x * contactY));
        var12 = unclamped > c_804_s ? unclamped : c_804_s;
      }
      {
        Vec4 slipAdvanceLeft;
        Vec4 slipAdvanceRight;
        slipAdvanceLeft.x = (tv_prev.x + (((lateralSlip.x - (tv_prev.x * var12)) * (float) c_808_804) * h));
        slipAdvanceLeft.y = (tv_prev.y + (((lateralSlip.y - (tv_prev.y * var12)) * (float) c_808_804) * h));
        slipAdvanceLeft.z = (tv_prev.z + (((lateralSlip.z - (tv_prev.z * var12)) * (float) c_808_804) * h));
        slipAdvanceRight.x = d_blend;
        slipAdvanceRight.y = d_blend;
        slipAdvanceRight.z = d_blend;
        integratedSlip.x = slipAdvanceLeft.x * slipAdvanceRight.x;
        integratedSlip.y = slipAdvanceLeft.y * slipAdvanceRight.y;
        integratedSlip.z = slipAdvanceLeft.z * slipAdvanceRight.z;
      }
      vecs[idx18].x = integratedSlip.x;
      vecs[idx18].y = integratedSlip.y;
      vecs[idx18].z = integratedSlip.z;
      vca.x = p_c10->x;
      vca.y = p_c10->y;
      vca.z = p_c10->z;
      vca.w = p_c10->w;
      {
        float unclamped;
        unclamped = vca.x + (vca.y * fn_val);
        v18 = unclamped > c_80c ? unclamped : c_80c;
      }
      v18 = zero + v18;
      {
        float unclamped;
        unclamped = fn_val * v18;
        v4 = unclamped > c_810_s ? unclamped : c_810_s;
      }
      scale3 = zero + ((vca.z + (vca.w * fn_val)) / v4);
      {
        Vec4 slipScaleLeft;
        Vec4 slipScaleRight;
        slipScaleLeft.x = integratedSlip.x;
        slipScaleLeft.y = integratedSlip.y;
        slipScaleLeft.z = integratedSlip.z;
        slipScaleRight.x = scale3;
        slipScaleRight.y = scale3;
        slipScaleRight.z = scale3;
        scaledSlip.z = slipScaleLeft.z * slipScaleRight.z;
        scaledSlip.x = slipScaleLeft.x * slipScaleRight.x;
        scaledSlip.y = slipScaleLeft.y * slipScaleRight.y;
      }
      {
        float unclamped;
        unclamped = zero + fn_8002B0B0((double) (((scaledSlip.x * scaledSlip.x) + (scaledSlip.y * scaledSlip.y)) + (scaledSlip.z * scaledSlip.z)));
        mag = unclamped > c_814 ? unclamped : c_814;
      }
      vecs[idx18].w = ((float) d_one) * mag;
      t2 = zero + (one / mag);
      t1 = zero + t2;
      mag2 = mag * mag;
      p1 = zero + ((mag2 * (mag * c_818)) + ((mag2 * c_81c) + (mag * c_820)));
      p2 = zero + ((c_824 * (t1 * t1)) + ((c_828 * t1) + c_82c));
      {
        float unclamped;
        unclamped = c_830 * (mag - c_834);
        blend = unclamped < one ? unclamped : one;
        blend = blend > f28_zero ? blend : f28_zero;
      }
      bw = ((float) d_one) * blend;
      mu = zero + ((bw * p1) + ((one - bw) * p2));
      gain = mu * t1;
      {
        Vec4 frictionScaleLeft;
        Vec4 frictionScaleRight;
        frictionScaleLeft.x = scaledSlip.x;
        frictionScaleLeft.y = scaledSlip.y;
        frictionScaleLeft.z = scaledSlip.z;
        frictionScaleRight.x = gain;
        frictionScaleRight.y = gain;
        frictionScaleRight.z = gain;
        frictionDirection.x = frictionScaleLeft.x * frictionScaleRight.x;
        frictionDirection.y = frictionScaleLeft.y * frictionScaleRight.y;
        frictionDirection.z = frictionScaleLeft.z * frictionScaleRight.z;
      }
      lh = fn_val * v18;
      {
        Vec4 tireFrictionLeft;
        Vec4 tireFrictionRight;
        tireFrictionLeft.x = zero;
        tireFrictionLeft.y = zero;
        tireFrictionLeft.z = zero;
        tireFrictionRight.x = (frictionDirection.x * lh);
        tireFrictionRight.y = (frictionDirection.y * lh);
        tireFrictionRight.z = (frictionDirection.z * lh);
        frictionForce.y = tireFrictionLeft.y - tireFrictionRight.y;
        frictionForce.z = tireFrictionLeft.z - tireFrictionRight.z;
        frictionForce.x = tireFrictionLeft.x - tireFrictionRight.x;
      }
      {
        Vec4 contactReactionLeft;
        Vec4 contactReactionRight;
        contactReactionLeft.x = nx;
        contactReactionLeft.y = ny;
        contactReactionLeft.z = nz;
        contactReactionRight.x = frictionForce.x;
        contactReactionRight.y = frictionForce.y;
        contactReactionRight.z = frictionForce.z;
        contactForce.x = contactReactionLeft.x + contactReactionRight.x;
        contactForce.y = contactReactionLeft.y + contactReactionRight.y;
        contactForce.z = contactReactionLeft.z + contactReactionRight.z;
      }
      vecs[idx17].x = contactForce.x;
      vecs[idx17].y = contactForce.y;
      vecs[idx17].z = contactForce.z;
      {
        float qfx = (contactY * frictionForce.z) - (frictionForce.y * contactZ);
        float qfy = (contactZ * frictionForce.x) - (frictionForce.z * contactX);
        float qfz = (contactX * frictionForce.y) - (frictionForce.x * contactY);
        s1300.x += ((qfx * wheelAxis.x) + (qfy * wheelAxis.y)) + (qfz * wheelAxis.z);
      }
      flong = ((contactForce.x * rot1.x) + (contactForce.y * rot1.y)) + (contactForce.z * rot1.z);
      {
        Vec4 forceProjectionLeft;
        Vec4 forceProjectionRight;
        forceProjectionLeft.x = (contactForce.x - (rot1.x * flong));
        forceProjectionLeft.y = (contactForce.y - (rot1.y * flong));
        forceProjectionLeft.z = (contactForce.z - (rot1.z * flong));
        forceProjectionRight.x = (rot1.x * s1000.x);
        forceProjectionRight.y = (rot1.y * s1000.x);
        forceProjectionRight.z = (rot1.z * s1000.x);
        chassisForce.x = forceProjectionLeft.x - forceProjectionRight.x;
        chassisForce.y = forceProjectionLeft.y - forceProjectionRight.y;
        chassisForce.z = forceProjectionLeft.z - forceProjectionRight.z;
      }
      s1000.x += flong;
      cp_off = p_c6->w + (((contactX * rot1.x) + (contactY * rot1.y)) + (contactZ * rot1.z));
      {
        Vec4 attachmentPositionLeft;
        Vec4 attachmentPositionRight;
        attachmentPositionLeft.x = worldContact.x;
        attachmentPositionLeft.y = worldContact.y;
        attachmentPositionLeft.z = worldContact.z;
        attachmentPositionRight.x = (rot1.x * cp_off);
        attachmentPositionRight.y = (rot1.y * cp_off);
        attachmentPositionRight.z = (rot1.z * cp_off);
        attachmentPoint.y = attachmentPositionLeft.y + attachmentPositionRight.y;
        attachmentPoint.z = attachmentPositionLeft.z + attachmentPositionRight.z;
        attachmentPoint.x = attachmentPositionLeft.x + attachmentPositionRight.x;
      }
      forceAcc.x += chassisForce.x;
      forceAcc.y += chassisForce.y;
      forceAcc.z += chassisForce.z;
      attachmentArm.x = attachmentPoint.x - pos.x;
      attachmentArm.y = attachmentPoint.y - pos.y;
      attachmentArm.z = attachmentPoint.z - pos.z;
      torqueAcc.x += (attachmentArm.y * chassisForce.z) - (chassisForce.y * attachmentArm.z);
      torqueAcc.y += (attachmentArm.z * chassisForce.x) - (chassisForce.z * attachmentArm.x);
      torqueAcc.z += (attachmentArm.x * chassisForce.y) - (chassisForce.x * attachmentArm.y);
      vecs[idx19].x = worldContact.x;
      vecs[idx19].y = worldContact.y;
      vecs[idx19].z = worldContact.z;
      {
        Vec4 rotated;
        rotated.x = s1730.y;
        rotated.y = s1730.z;
        rotated.z = s1730.w;
        rotated.w = s1730.x;
        s1730.x = rotated.x;
        s1730.y = rotated.y;
        s1730.z = rotated.z;
        s1730.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s1710.y;
        rotated.y = s1710.z;
        rotated.z = s1710.w;
        rotated.w = s1710.x;
        s1710.x = rotated.x;
        s1710.y = rotated.y;
        s1710.z = rotated.z;
        s1710.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s16F0.y;
        rotated.y = s16F0.z;
        rotated.z = s16F0.w;
        rotated.w = s16F0.x;
        s16F0.x = rotated.x;
        s16F0.y = rotated.y;
        s16F0.z = rotated.z;
        s16F0.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s16D0.y;
        rotated.y = s16D0.z;
        rotated.z = s16D0.w;
        rotated.w = s16D0.x;
        s16D0.x = rotated.x;
        s16D0.y = rotated.y;
        s16D0.z = rotated.z;
        s16D0.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s16B0.y;
        rotated.y = s16B0.z;
        rotated.z = s16B0.w;
        rotated.w = s16B0.x;
        s16B0.x = rotated.x;
        s16B0.y = rotated.y;
        s16B0.z = rotated.z;
        s16B0.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s1690.y;
        rotated.y = s1690.z;
        rotated.z = s1690.w;
        rotated.w = s1690.x;
        s1690.x = rotated.x;
        s1690.y = rotated.y;
        s1690.z = rotated.z;
        s1690.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s1590.y;
        rotated.y = s1590.z;
        rotated.z = s1590.w;
        rotated.w = s1590.x;
        s1590.x = rotated.x;
        s1590.y = rotated.y;
        s1590.z = rotated.z;
        s1590.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s1300.y;
        rotated.y = s1300.z;
        rotated.z = s1300.w;
        rotated.w = s1300.x;
        s1300.x = rotated.x;
        s1300.y = rotated.y;
        s1300.z = rotated.z;
        s1300.w = rotated.w;
      }
      {
        Vec4 rotated;
        rotated.x = s1000.y;
        rotated.y = s1000.z;
        rotated.z = s1000.w;
        rotated.w = s1000.x;
        s1000.x = rotated.x;
        s1000.y = rotated.y;
        s1000.z = rotated.z;
        s1000.w = rotated.w;
      }
      idx22++;
      idx21++;
      idx20++;
      idx19++;
      idx18++;
      idx17++;
    }

    s16B0.x += s1000.x * (p_c4->x * h);
    s16B0.y += s1000.y * (p_c4->y * h);
    s16B0.z += s1000.z * (p_c4->z * h);
    s16B0.w += s1000.w * (p_c4->w * h);
    s16D0.x += s1300.x * (p_c5->x * h);
    s16D0.y += s1300.y * (p_c5->y * h);
    s16D0.z += s1300.z * (p_c5->z * h);
    s16D0.w += s1300.w * (p_c5->w * h);
    s1690.x += s16B0.x * h;
    s1690.y += s16B0.y * h;
    s1690.z += s16B0.z * h;
    s1690.w += s16B0.w * h;
    p_b1->x += s16D0.x * h;
    p_b1->y += s16D0.y * h;
    p_b1->z += s16D0.z * h;
    p_b1->w += s16D0.w * h;
    p_b2->x = s16B0.x;
    p_b2->y = s16B0.y;
    p_b2->z = s16B0.z;
    p_b2->w = s16B0.w;
    p_b3->x = s16D0.x;
    p_b3->y = s16D0.y;
    p_b3->z = s16D0.z;
    p_b3->w = s16D0.w;
    p_b0->x = s1690.x;
    p_b0->y = s1690.y;
    p_b0->z = s1690.z;
    p_b0->w = s1690.w;
    p9->x = forceAcc.x; p9->y = forceAcc.y; p9->z = forceAcc.z;
    p10->x = torqueAcc.x; p10->y = torqueAcc.y; p10->z = torqueAcc.z;
  }

  scaleOut = zero + lbl_805627B8;
  {
    Vec4 forceOut;
    Vec4 torqueOut;
    forceOut.z = p9->z;
    forceOut.x = p9->x;
    forceOut.y = p9->y;
    p9->x = forceOut.x * scaleOut;
    p9->y = forceOut.y * scaleOut;
    p9->z = forceOut.z * scaleOut;
    torqueOut.x = p10->x;
    torqueOut.y = p10->y;
    torqueOut.z = p10->z;
    p10->x = torqueOut.x * scaleOut;
    p10->y = torqueOut.y * scaleOut;
    p10->z = torqueOut.z * scaleOut;
  }
}
#pragma pop
