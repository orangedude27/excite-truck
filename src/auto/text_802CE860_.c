// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int endMeshPass();
extern int beginMeshPass(int);
/* Tail-call beginMeshPass with the index converted to a word byte offset (index * 4); the callee ignores the argument. */
void canDrawParticles(int index) { beginMeshPass(index * 4); }

/* Finish the particle system's dynamic mesh pass: flush the accumulated
 * vertex/index buffers and drop the mesh mode back to idle (endMeshPass). */
void endParticleDraw(void) { endMeshPass(); }

extern void *DrawList_getCurrentMatrix(void);
extern int addMeshVertex(int, int, float, float, float, float, float);
extern float lbl_80564F70, lbl_80564F74, lbl_80564F78, lbl_80564F7C;
extern float lbl_802FAC60[];
#pragma push
#pragma cplusplus on
#pragma scheduling 603
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void *DrawList_getCurrentMatrix(void);
extern "C" int addMeshVertex(int, int, float, float, float, float, float);
extern "C" void drawBillboardParticle(void *arg0, int arg1, float scale, float x0, float y0, float z0)
{
    struct Vec3 {
        float x, y, z;
        Vec3() {}
        Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
        void addScaled(const Vec3 &v, float s) {
            x += v.x * s;
            y += v.y * s;
            z += v.z * s;
        }
    };
    struct Mtx34 {
        Vec3 right;
        Vec3 up;
        Vec3 fwd;
        Vec3 pos;
    };
    const Mtx34 *m0 = (const Mtx34 *)DrawList_getCurrentMatrix();
    const Mtx34 *m1 = (const Mtx34 *)DrawList_getCurrentMatrix();
    Vec3 center(x0, y0, z0);
    float signs[3] = { 1.0f, -1.0f, -1.0f };
    int i;
    for (i = 0; i < 4; i++) {
        float u = (i & 1) ? 1.0f : 0.0f;
        float v = (i & 2) ? 1.0f : 0.0f;
        float dx = 2.0f * u - 1.0f;
        float q = scale * (dx * signs[arg1 & 1]);
        Vec3 pos = center;
        pos.addScaled(m0->right, q);
        float dy = 1.0f + -2.0f * v;
        float t = scale * (dy * signs[arg1 & 2]);
        pos.addScaled(m1->up, t);
        if (addMeshVertex((int)arg0, i >= 2, pos.x, pos.y, pos.z, u, v) != 0) {
            break;
        }
    }
}
#pragma cplusplus off
#pragma pop
