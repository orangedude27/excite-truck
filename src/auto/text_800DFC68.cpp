#include <types.h>
#define M2C_FIELD(p, T, o) (*(T*)((u8*)(p) + (o)))
extern "C" void GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(f32 *, void *, u8);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" const char sWindowFrameLayoutTable[];
extern "C" f32 sLytZeroFloat;
extern "C" const f64 sIntToDoubleMagic;
extern "C" const f64 sIntToDoubleMagicR;
extern "C" s32 IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(void *, u8);
extern "C" void SetVertexFormat__Q34nw4r3lyt6detailFbUc(s32, u8);
extern "C" void DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(f32 *, f32 *, u8, f32 (*)[], s32, u8);
namespace nw4r {
namespace math { struct VEC2 { f32 x, y; }; }
namespace lyt {
    struct WindowFrameSize { f32 unk0, unk4, unk8, unkC; };
    struct Window {
        void DrawContent(const nw4r::math::VEC2 &, const WindowFrameSize &, u8);
    };
}
}
namespace nw4hbm { namespace lyt {
    struct AnimTransform;   /* one running animation; panes and materials hold links to it */
    class Material;
    struct Window {
        struct Link { Link* next; Link* prev; };
        u8 unk_0[0x14];
        Link children;
        u8 unk_20[0xC];
        void* material;
        u8 unk_2C[0xA2];
        u8 alpha;      /* 0xCE: pane alpha, passed to DrawQuad */
        u8 flags;      /* 0xCF: bit 0 keeps the children from being animated */
        u8 unk_D0[0x2C];
        /* One border piece of the window's frame: how its material is used and
         * the material itself (padded to a word pair, the game steps entries by 8). */
        struct Frame { u8 type; Material* material; };
        Frame* materials;   /* 0xFC: materialCount frame materials */
        u8 materialCount;   /* 0x100: number of frame materials */
        void* FindMaterialByName(const char*, bool);
        void* FindAnimationLink(AnimTransform*);
    };
} }
namespace nw4hbm { namespace ut {
    /* One RGBA color: four bytes, read as a word when taken whole. */
    struct Color { u8 b0, b1, b2, b3; };
} }
namespace nw4hbm { namespace lyt {
    namespace res { struct Material; }
    struct ResBlockSet { u32 a, b, c, d; };
    class Material {
    public:
        Material(const res::Material *, const ResBlockSet &);
        u8 pad[0x5C];
    };
} }
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" unsigned int lytSharedObjectSentinel;
extern void UnbindAnimationSelf__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(void*, void*);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" const char sAssertFileCommon2[];
extern "C" const char sAssertIdxAnimTargetVtxColor2[];
extern "C" const char lbl_80320C14[];
extern "C" const char lbl_80320C60[];
#define sAssertFile_lyt_window lbl_80320C14 /* __FILE__ of these panes' asserts */
#define sAssertIdxVtxColor lbl_80320C60 /* "NW4HBM:Failed assertion idx < VERTEXCOLOR_NUM" */
extern "C" const char lbl_80320CC8[];
#define sAssertFrameIdxLtMax lbl_80320CC8 /* "NW4HBM:Failed assertion frameIdx < WINDOWFRAME_MAX" */
enum { WINDOWFRAME_MAX = 8 };  /* border materials one window frame can carry */
enum { VERTEXCOLOR_NUM = 4 };  /* corner colors a pane's vertex array carries */
extern "C" const char lbl_803204B0[];
extern "C" const char lbl_80320474[];
#define sAssertFile_common lbl_803204B0 /* __FILE__ of the vertex-color element asserts */
#define sAssertIdxAnimTargetVtxColor lbl_80320474 /* "NW4HBM:Failed assertion idx < ANIMTARGET_VERTEXCOLOR_MAX" */
/* the four corner colors seen as their 4x4 bytes, which is how an animation
 * target addresses a single channel of one */
enum { ANIMTARGET_VERTEXCOLOR_MAX = VERTEXCOLOR_NUM * 4 };
extern void* FindAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(void*, void*);
extern "C" const char sAssertFileLinkList[];
extern "C" const char sAssertPNotNull[];
extern "C" int materialNameEquals(const char*, const char*);
extern "C" int sHbmTextAllocator;
extern "C" const char vtblWindow[];
extern "C" void MEMFreeToAllocator(int, void*);
extern "C" void freeTexCoordAry(void*);
extern "C" void __array_delete(void*, void*, int, int);
extern "C" void deleteCppObjectElement(void);
extern "C" void __dt__Q36nw4hbm3lyt4PaneFv(void*, int);
extern "C" void fn_80128668(void*);
extern "C" void *__ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(void *, void *);
extern "C" void fn_8002F53C(void *, void *, void *, int, int);
extern "C" void initTexCoordAry(void *);
extern "C" void fn_800D7F6C(void);
extern "C" void Reserve__Q46nw4hbm3lyt6detail11TexCoordAryFUc(void *, u8);
extern "C" void copyTexCoordAry(void *, void *, u8);
extern "C" void *MEMAllocFromAllocator(int, int);
extern "C" void *__ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(void *, void *, void *);
extern "C" const char sAssertPMaterialListNotNull[];
extern "C" void *__ct__Q36nw4hbm3lyt6WindowFPCQ46nw4hbm3lyt3res6WindowRCQ36nw4hbm3lyt11ResBlockSet(u8 *self, u8 *res, u8 *set)
{
  u8 *arr;
  u8 cnt;
  u8 *table;
  u8 *data;
  u8 *m;
  u32 matRes;
  f32 f0;
  f32 f1;
  f32 f2;
  f32 f3;
  int w2;
  int w0;
  int w1;
  u8 n;
  int w3;
  int set8;
  __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(self, res);
  *((const char **) self) = vtblWindow;
  arr = self + 0xE4;
  fn_8002F53C(arr, (void *) fn_800D7F6C, (void *) deleteCppObjectElement, 4, 4);
  initTexCoordAry(arr - (-0x10));
  set8 = *((int *) (set + 8));
  f3 = *((f32 *) (res + 0x4C));
  f2 = *((f32 *) (res + 0x50));
  f1 = *((f32 *) (res + 0x54));
  f0 = *((f32 *) (res + 0x58));
  *((f32 *) (self + 0xD4)) = f3;
  *((f32 *) (self + 0xD8)) = f2;
  *((f32 *) (self + 0xDC)) = f1;
  *((f32 *) (self + 0xE0)) = f0;
  if (set8 == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(lbl_80320C14, 0xC1, sAssertPMaterialListNotNull);
  }
  table = (u8 *) ((*((int *) (set + 8))) + 0xC);
  data = res + (*((int *) (res + 0x60)));
  n = data[0x12];
  w0 = *((int *) data);
  w1 = *((int *) (data + 4));
  w2 = *((int *) (data + 8));
  w3 = *((int *) (data + 0xC));
  *((int *) (self + 0xE4)) = w0;
  *((int *) (self + 0xE8)) = w1;
  *((int *) (self + 0xEC)) = w2;
  *((int *) (self + 0xF0)) = w3;
  if (n != 0)
  {
    cnt = 8;
    if (n <= 8)
    {
      cnt = n;
    }
    Reserve__Q46nw4hbm3lyt6detail11TexCoordAryFUc(self + 0xF4, cnt);
    if ((*((u8 *) (self + 0xF4))) != 0)
    {
      copyTexCoordAry(self + 0xF4, data + 0x14, cnt);
    }
  }
  m = (u8 *) MEMAllocFromAllocator(sHbmTextAllocator, 0x5C);
  if (m != 0)
  {
    matRes = (*((int *) (set + 8))) + (*((int *) (table + ((*((u16 *) (data + 0x10))) * 4))));
    if (m != 0)
    {
      m = (u8 *) __ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(m, (void *) matRes, set);
    }
    *((u8 **) (self + 0x28)) = m;
  }
  {
    int numMat = res[0x5C];
    *((u8 *) (self + 0x100)) = 0;
    *((int *) (self + 0xFC)) = 0;
    if (numMat != (0 & 0xFFFFFFFFFFFFFFFFu))
    {
      int off;
      u8 *a = (u8 *) MEMAllocFromAllocator(sHbmTextAllocator, ((u8) numMat) << 3);
      *((u8 **) (self + 0xFC)) = a;
      if (a != 0)
      {
        int i;
        int *p;
        *((u8 *) (self + 0x100)) = res[0x5C];
        p = (int *) (res + (*((int *) (res + 0x64))));
        for (i = 0, off = 0; i < (*((u8 *) (self + 0x100))); i++, off += 8, p++)
        {
          u8 *entry = res + (*p);
          *((u8 *) ((*((u8 **) (self + 0xFC))) + off)) = entry[2];
          *((int *) (((*((u8 **) (self + 0xFC))) + off) + 4)) = 0;
          m = (u8 *) MEMAllocFromAllocator(sHbmTextAllocator, 0x5C);
          if (m != 0)
          {
            matRes = (*((int *) (set + 8))) + (*((int *) (table + ((*((u16 *) entry)) * 4))));
            if (1)
            {
              if (m != 0)
              {
                m = (u8 *) __ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(m, (void *) matRes, set);
              }
              *((u8 **) (((*((u8 **) (self + 0xFC))) + off) + 4)) = m;
            }
          }
        }

      }
    }
  }
  return self;
}

extern "C" void* __dt__Q36nw4hbm3lyt6WindowFv(void* self, int shouldDelete) {
    /* Destroys a nw4hbm::lyt::Window: tear down child entries/pane, run member destructors, chain to Pane, and optionally free. */
    struct LocalObj { virtual void destroy(int); };
    int offset;
    int count;
    int hasEntries;
    LocalObj *pane;
    char *window = (char *)self;

    if (self != 0) {
        hasEntries = *(int *)(window + 0xFC);
        *(void **)self = (void *)vtblWindow;
        if (hasEntries != 0) {
            count = 0;
            offset = 0;
            while (count < *(u8 *)(window + 0x100)) {
                pane = *(LocalObj **)(*(char **)(window + 0xFC) + offset + 4);
                pane->destroy(-1);
                MEMFreeToAllocator(sHbmTextAllocator, *(void **)(*(char **)(window + 0xFC) + offset + 4));
                offset += 8;
                count++;
            }
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)(window + 0xFC));
        }

        pane = *(LocalObj **)(window + 0x28);
        if (pane != 0 && *((u8 *)pane + 0x54) == 0) {
            pane->destroy(-1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)(window + 0x28));
            *(void **)(window + 0x28) = 0;
        }
        freeTexCoordAry(window + 0xF4);
        if (window + 0xE4 != 0)
            __array_delete(window + 0xE4, (void *)deleteCppObjectElement, 4, 4);
        __dt__Q36nw4hbm3lyt4PaneFv(self, 0);
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

#pragma use_lmw_stmw off
void* nw4hbm::lyt::Window::FindMaterialByName(const char* name, bool searchChildren) {
    /* Find a material by 0x14-byte name: check this window's material, then its frame materials, then child panes if requested. */
    struct Pane {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual void* FindMaterialByName(const char*, bool);
    };
    u8* pane = (u8*)this;
    int offset;
    int i;
    if (*(void**)(pane + 0x28) != 0 && materialNameEquals((char*)*(void**)(pane + 0x28) + 4, name) != 0)
        return *(void**)(pane + 0x28);
    i = 0;
    offset = 0;
    while (i < *(u8*)(pane + 0x100)) {
        void* candidate = *(void**)(*(u8**)(pane + 0xFC) + offset + 4);
        if (materialNameEquals((char*)candidate + 4, name) != 0)
            return *(void**)(*(u8**)(pane + 0xFC) + i * 8 + 4);
        offset += 8;
        i++;
    }
    if (searchChildren) {
        struct { void *node; } cursor;
        cursor.node = *(void**)(pane + 0x14);
        void *&node = cursor.node;
        struct { void *end; } sentinel;
        sentinel.end = pane + 0x14;
        void *&end = sentinel.end;
        while (node != end) {
            if (node == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            void* result = ((Pane*)((u8*)node - 4))->FindMaterialByName(name, true);
            if (result != 0)
                return result;
            node = *(void**)node;
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset

/* nw4hbm::lyt::Window::FindAnimationLink(AnimTransform*): look for the animation
 * link of pAnim - first in this window's own bindings (the Pane part), then in
 * each of its frame materials; the first material holding a link for pAnim wins. */
void* nw4hbm::lyt::Window::FindAnimationLink(AnimTransform* pAnim) {
    void* result = FindAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(this, pAnim);
    if (result != 0) return result;
    struct FrameMaterial {   /* nw4hbm::lyt::Material: only its animation virtual, at vtable+0x20 */
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual void* FindAnimationLink(AnimTransform* pAnim);
    };
    int offset;
    int count;
    count = 0;
    offset = 0;
    while (count < materialCount) {
        FrameMaterial* pMaterial = *(FrameMaterial**)((u8*)materials + offset + 4);
        result = pMaterial->FindAnimationLink(pAnim);
        if (result != 0) return result;
        offset += 8;
        count++;
    }
    return 0;
}

extern "C" void SetAnimationEnable__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransformbb(void* self, void* anim, bool enable, bool recursive);
#pragma use_lmw_stmw off
/* Enables or disables an animation on each child pane in the window's list, then forwards to Pane. */
extern "C" void SetAnimationEnable__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransformbb(void* self, void* anim, bool enable, bool recursive) {
    struct DummyPane {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6();
        virtual void SetAnimationEnable(void* anim, bool enable);
    };
    int childOffset;
    int childIndex;
    childIndex = 0;
    childOffset = 0;
    while (childIndex < *((unsigned char*)self + 0x100)) {
        DummyPane* childPane = *(DummyPane**)(*(unsigned char**)((unsigned char*)self + 0xFC) + childOffset + 4);
        childPane->SetAnimationEnable(anim, enable);
        childOffset += 8;
        childIndex++;
    }
    SetAnimationEnable__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransformbb(self, anim, enable, recursive);
}
#pragma use_lmw_stmw reset

namespace nw4hbm { namespace lyt {
    /* Picture pane: the last of its members are the four corner colors of the
     * quad it draws, indexed by the vertex-color accessors below. */
    struct Picture {
        u8 unk_0[0xE4];
        nw4hbm::ut::Color vtxColor[VERTEXCOLOR_NUM]; /* 0xE4 */
    };
} }

/* Gets one of the picture's four vertex colors (0xE4-based variant), asserting the index is in range. */
extern "C" void GetVtxColor__Q36nw4hbm3lyt7PictureCFUl_800E0238(unsigned char* out, const void* self, unsigned long idx) {
    if (idx >= 4) Panic__Q26nw4hbm2dbFPCciPCce(lbl_80320C14, 0x168, lbl_80320C60);
    const unsigned char* p = (const unsigned char*)((unsigned long)self + idx * 4 + 0xE4);
    out[0] = p[0]; out[1] = p[1]; out[2] = p[2]; out[3] = p[3];
}

/* nw4hbm::lyt::Picture::SetVtxColor(u32, const nw4hbm::ut::Color&): store one of
 * the picture's four corner colors, asserting the index is in range. */
extern "C" void SetVtxColor__Q36nw4hbm3lyt7PictureFUlQ36nw4hbm2ut5Color_800E02C4(nw4hbm::lyt::Picture* self, u32 idx, const nw4hbm::ut::Color* color) {
    if (idx >= VERTEXCOLOR_NUM) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFile_lyt_window, 0x173, sAssertIdxVtxColor);
    nw4hbm::ut::Color* p = &self->vtxColor[idx];
    p->b0 = color->b0; p->b1 = color->b1; p->b2 = color->b2; p->b3 = color->b3;
}

/* nw4hbm::lyt::Picture::GetVtxColorElement(u32): return one byte of the picture's 16 vertex-color bytes (4 colors x 4 channels at 0xE4), asserting the index is in range. */
extern "C" unsigned char GetVtxColorElement__Q36nw4hbm3lyt7PictureCFUl_800E0350(void* self, unsigned long idx) {
    if (idx >= 0x10) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileCommon2, 0xC7, sAssertIdxAnimTargetVtxColor2);
    unsigned long hi = idx & ~3UL;
    unsigned long lo = idx & 3;
    unsigned char* p = (unsigned char*)((unsigned long)self + hi);
    return p[lo + 0xE4];
}

/* nw4hbm::lyt::Picture::SetVtxColorElement(u32, u8): store one channel of the
 * picture's corner colors -- the four Color members at 0xE4 seen as the 16
 * bytes an animation target indexes -- asserting the index is in range. */
extern "C" void SetVtxColorElement__Q36nw4hbm3lyt7PictureFUlUc_800E03BC(nw4hbm::lyt::Picture* self, u32 idx, u8 color) {
    if (idx >= ANIMTARGET_VERTEXCOLOR_MAX) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFile_common, 0xD4, sAssertIdxAnimTargetVtxColor);
    u32 hi = idx & ~3;
    u32 lo = idx & 3;
    u8* p = (u8*)((u32)self + hi);
    p[lo + 0xE4] = color;
}

extern "C" void GetFrameSize__Q36nw4hbm3lyt6WindowFUcPCQ46nw4hbm3lyt6Window5Frame(f64* out, void* self, u8 a, u32 b);
extern "C" u64 GetVtxPos__Q34nw4r3lyt4PaneCFv(void* self);
/* nw4hbm::lyt::Window::DrawSelf(const DrawInfo&): load the pane's matrix and
 * draw the window's background quad plus its frame border at the pane's corner,
 * picking the border routine that fits the number of frame materials (1, 4, 8). */
/* Duplicate copy of Window::DrawSelf in an ORPHAN file (not a registered build
 * unit). Renamed so rename_symbol only rewrites the registered unit copies and
 * never triggers a build of this orphan's .o (which has no ninja target). */
extern "C" void dupWindowDrawSelf(nw4hbm::lyt::Window* window) {
    struct WindowV {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
        virtual void LoadMtx(); /* 0x60 Pane::LoadMtx(rInfo): the DrawInfo is still in r4 */
        virtual void v64();
        virtual void v68();
        virtual void DrawContent(double*, double*, unsigned char); /* 0x6C */
        virtual void DrawFrame1(double*, unsigned int, double*, unsigned char); /* 0x70 */
        virtual void DrawFrame4(double*, unsigned int, double*, unsigned char); /* 0x74 */
        virtual void DrawFrame8(double*, unsigned int, double*, unsigned char); /* 0x78 */
    };
    struct Scratch {
        u64 vtxPosWords; /* GetVtxPos() hands back its VEC2 as two words... */
        f64 pos;         /* ...re-read here as the one VEC2 the draws take */
        f64 size[2];     /* WindowFrameSize: the border sizes GetFrameSize returns */
        f64 drawn[2];    /* a copy of it, handed to DrawContent and the frame draws */
    };
    Scratch s;
    ((WindowV*)window)->LoadMtx();
    GetFrameSize__Q36nw4hbm3lyt6WindowFUcPCQ46nw4hbm3lyt6Window5Frame(s.size, window, window->materialCount, (u32)window->materials);
    s.drawn[0] = s.size[0];
    s.drawn[1] = s.size[1];
    s.vtxPosWords = GetVtxPos__Q34nw4r3lyt4PaneCFv(window);
    s.pos = *(f64*)&s.vtxPosWords;
    ((WindowV*)window)->DrawContent(&s.pos, s.drawn, window->alpha);
    switch (window->materialCount) {
    case 1:
        ((WindowV*)window)->DrawFrame1(&s.pos, (u32)window->materials, s.drawn, window->alpha);
        break;
    case 4:
        ((WindowV*)window)->DrawFrame4(&s.pos, (u32)window->materials, s.drawn, window->alpha);
        break;
    case 8:
        ((WindowV*)window)->DrawFrame8(&s.pos, (u32)window->materials, s.drawn, window->alpha);
        break;
    }
}

/* Animate the base Pane, and unless this window is invisible and `option`
 * requests skipping invisible panes, animate each of its frame materials. */
extern "C" void AnimateSelf__Q36nw4hbm3lyt6WindowFUl(nw4hbm::lyt::Window* window, unsigned long option) {
    extern void AnimateSelf__Q36nw4hbm3lyt4PaneFUl(void*, unsigned long);
    struct FrameMaterial {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4();
        virtual void Animate();
    };
    int offset;
    int frameIndex;
    AnimateSelf__Q36nw4hbm3lyt4PaneFUl(window, option);
    if ((window->flags & 1) || !(option & 1)) {
        frameIndex = 0;
        offset = 0;
        while (frameIndex < window->materialCount) {
            FrameMaterial* material = *(FrameMaterial**)((u8*)window->materials + offset + 4);
            material->Animate();
            offset += 8;
            frameIndex++;
        }
    }
}

/* Unbind an animation transform from this window and from each of its child panes, then from the base pane. */
extern "C" void UnbindAnimationSelf__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransform(void* self, void* anim) {
    int offset = 0, count = 0;
    while (count < *((unsigned char*)self + 0x100)) {
        struct Pane {
            virtual void v0(); virtual void v1(); virtual void v2();
            virtual void UnbindAnimationSelf(void* anim);
        };
        Pane* pane = *(Pane**)(*(unsigned char**)((unsigned char*)self + 0xFC) + offset + 4);
        pane->UnbindAnimationSelf(anim);
        offset += 8;
        count++;
    }
    UnbindAnimationSelf__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(self, anim);
}

void nw4r::lyt::Window::DrawContent(const nw4r::math::VEC2 &arg1, const nw4r::lyt::WindowFrameSize &arg2, u8 arg3) {
    struct MaterialVTable {
        virtual void v0();
        virtual s32 draw(s32, u8);
    };
    u8 *self = (u8 *)this;
    const f32 *pos = (const f32 *)&arg1;
    const f32 *frame = (const f32 *)&arg2;
    s32 modulate;
    void *vtxColor;
    s32 useVtxColor;
    f32 quad[4];
    register f32 t0, t1, t2, t3, t4, t5, t6;
    // 1
    s32 texture;
    u8 format;
    modulate = IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(self + 0xE4, arg3);
    useVtxColor = ((MaterialVTable *)*(void **)(self + 0x28))->draw(modulate, arg3);
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(useVtxColor, self[0xF5]);
    if (useVtxColor)
        vtxColor = self + 0xE4;
    else
        vtxColor = 0;
    t1 = *(f32 *)(self + 0x50);
    t6 = frame[2];
    t0 = *(f32 *)(self + 0x4C);
    t4 = frame[0];
    t2 = *(f32 *)(self + 0xDC);
    t3 = t1 - t6;
    t1 = t0 - t4;
    t0 = *(f32 *)(self + 0xD4);
    t5 = t2 + t3;
    t3 = frame[3];
    texture = *(s32 *)(self + 0xF8);
    t2 = t0 + t1;
    t1 = frame[1];
    t5 = t5 - t3;
    t3 = *(f32 *)(self + 0xE0);
    t1 = t2 - t1;
    t0 = *(f32 *)(self + 0xD8);
    t3 = t3 + t5;
    format = self[0xF5];
    t2 = t0 + t1;
    t1 = pos[1];
    quad[1] = t3;
    t0 = pos[0];
    t3 = t1 + t6;
    quad[0] = t2;
    t1 = t0 + t4;
    t2 = *(f32 *)(self + 0xDC);
    t0 = *(f32 *)(self + 0xD4);
    t2 = t3 - t2;
    t0 = t1 - t0;
    quad[3] = t2;
    quad[2] = t0;
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(
        &quad[2], &quad[0], format,
        (f32 (*)[])texture, (s32)vtxColor, arg3);
}

extern "C" void DrawFrame__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(void* arg0, f32* arg1, void* arg2, void* arg3, u8 arg4) {
    struct MaterialVTable { virtual void fn0(); virtual s32 fn1(s32, u8); };
    s32 mod = IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(0, arg4);
    s32 m = ((struct MaterialVTable*)M2C_FIELD(arg2, void*, 4))->fn1(mod, arg4);
    f32 tex[2];
    f32 pos[2];
    f32 size[2];
    f32 buf[8];
    s32 sp108[4];
    sp108[0] = -1; sp108[1] = -1; sp108[2] = -1; sp108[3] = -1;
    tex[0] = sLytZeroFloat; tex[1] = sLytZeroFloat;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(m, 1);
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(tex, M2C_FIELD(arg2, void*, 4), 0);
    pos[0] = arg1[0]; pos[1] = arg1[1];
    size[0] = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 4);
    size[1] = M2C_FIELD(arg3, f32, 8);
    buf[0] = 0; buf[1] = 0; buf[2] = 0; buf[3] = 0; buf[4] = 0; buf[5] = 0; buf[6] = 0; buf[7] = 0;
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(pos, size, 1, (f32(*)[])buf, (s32)sp108 & ((s32)(-m | m) >> 31), arg4);
    pos[0] = arg1[0] + M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 4);
    pos[1] = arg1[1];
    size[0] = M2C_FIELD(arg3, f32, 4);
    size[1] = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 12);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(pos, size, 1, (f32(*)[])buf, (s32)sp108 & ((s32)(-m | m) >> 31), arg4);
    pos[0] = arg1[0] + M2C_FIELD(arg3, f32, 0);
    pos[1] = arg1[1] + M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 12);
    size[0] = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 0);
    size[1] = M2C_FIELD(arg3, f32, 12);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(pos, size, 1, (f32(*)[])buf, (s32)sp108 & ((s32)(-m | m) >> 31), arg4);
    pos[0] = arg1[0];
    pos[1] = arg1[1] + M2C_FIELD(arg3, f32, 8);
    size[0] = M2C_FIELD(arg3, f32, 0);
    size[1] = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 8);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(pos, size, 1, (f32(*)[])buf, (s32)sp108 & ((s32)(-m | m) >> 31), arg4);
}

#pragma push
#pragma scheduling on
extern "C" void DrawFrame4__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(const void *arg0, const f32 *arg1, const void *arg2, const void *arg3, u8 arg4) {
    struct MaterialVTable { virtual void fn0(); virtual s32 fn1(s32, u8); };
    const u8 *frameTable;
    s32 magic2;
    s32 tmpA;
    s32 magic1;
    s32 sp108[4];
    f32 spBuffer[8];
    volatile f32 posY;
    volatile f32 posX;
    volatile f32 sizeY;
    volatile f32 sizeX;
    volatile f32 tex1y;
    volatile f32 tex1x;
    volatile f32 tex2y;
    volatile f32 tex2x;
    volatile f32 tex3y;
    volatile f32 tex3x;
    volatile f32 tex4y;
    volatile f32 tex4x;
    volatile f32 c1y;
    volatile f32 c1x;
    volatile f32 dup2y;
    volatile f32 dup2x;
    volatile f32 c2y;
    volatile f32 c2x;
    volatile f32 dup3y;
    volatile f32 dup3x;
    volatile f32 c3y;
    volatile f32 c3x;
    volatile f32 dup4y;
    volatile f32 dup4x;
    volatile f32 c4y;
    volatile f32 c4x;
    s32 mod;
    s32 m1, m2, m3, m4;
    u8 idx1, idx2, idx3, idx4;
    const u8 *e1, *e2, *e3, *e4;

    magic1 = 0x43300000; magic2 = 0x43300000;
    sp108[0] = -1; sp108[1] = -1; sp108[2] = -1; sp108[3] = -1;
    sizeX = sLytZeroFloat; sizeY = sLytZeroFloat;
    frameTable = (const u8 *)sWindowFrameLayoutTable;
    mod = IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(0, arg4);

    m1 = ((MaterialVTable *)M2C_FIELD(arg2, void *, 4))->fn1(mod, arg4);
    posX = arg1[0]; posY = arg1[1];
    sizeX = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 4);
    sizeY = M2C_FIELD(arg3, f32, 8);
    idx1 = M2C_FIELD(arg2, u8, 0);
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&tex1x, M2C_FIELD(arg2, void *, 4), 0);
    if (idx1 >= 6U) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    e1 = frameTable + (idx1 * 10);
    c1x = tex1x; c1y = tex1y;
    {
        u8 p = e1[9]; u8 q = e1[8];
        u8 ep = e1[p]; u8 eq = e1[q];
        s32 w = M2C_FIELD(e1 + q, u8, 2) - eq;
        s32 dp = M2C_FIELD(e1 + p, u8, 4) - ep;
        f32 fw = (f32)w;
        tmpA = (s32)eq; f32 vq = (f32)eq;
        tmpA = (s32)ep; f32 vp = (f32)ep;
        f32 f4 = sizeX / (fw * (&c1x)[q]);
        f32 fd = sizeY / ((f32)dp * (&c1x)[p]);
        f32 s1 = vp + f4;
        f32 s2 = vp + fd;
        (spBuffer + 0)[q] = vq; (spBuffer + 4)[q] = vq;
        (spBuffer + 0)[p] = fw; (spBuffer + 2)[p] = fw;
        (spBuffer + 2)[q] = s1; (spBuffer + 6)[q] = s1;
        (spBuffer + 4)[p] = s2; (spBuffer + 6)[p] = s2;
        SetVertexFormat__Q34nw4r3lyt6detailFbUc(m1, 1);
        DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&posX, (f32 *)&sizeX, 1, (f32 (*)[])spBuffer, (s32)&sp108 & ((s32)(-m1 | m1) >> 31), arg4);
    }

    m2 = ((MaterialVTable *)M2C_FIELD(arg2, void *, 0xC))->fn1(mod, arg4);
    posX = arg1[0] + M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 4);
    posY = arg1[1];
    dup2x = posX; dup2y = posY;
    sizeX = M2C_FIELD(arg3, f32, 4);
    sizeY = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 12);
    idx2 = M2C_FIELD(arg2, u8, 8);
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&tex2x, M2C_FIELD(arg2, void *, 0xC), 0);
    if (idx2 >= 6U) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    e2 = frameTable + (idx2 * 10);
    c2x = tex2x; c2y = tex2y;
    {
        u8 p = e2[9]; u8 q = e2[8];
        u8 a = M2C_FIELD(e2 + p, u8, 2);
        u8 b = M2C_FIELD(e2 + q, u8, 2);
        u8 eq = e2[q];
        u8 c = M2C_FIELD(e2 + p, u8, 6);
        f32 fa = (f32)a;
        tmpA = (s32)b; f32 fb = (f32)b;
        f32 f4 = sizeX / ((f32)(eq - b) * (&c2x)[q]);
        f32 fd = sizeY / ((f32)(c - a) * (&c2x)[p]);
        f32 s1 = fa + f4;
        f32 s2 = fa + fd;
        (spBuffer + 2)[q] = fb; (spBuffer + 6)[q] = fb;
        (spBuffer + 0)[p] = fa; (spBuffer + 2)[p] = fa;
        (spBuffer + 0)[q] = s1; (spBuffer + 4)[q] = s1;
        (spBuffer + 4)[p] = s2; (spBuffer + 6)[p] = s2;
        SetVertexFormat__Q34nw4r3lyt6detailFbUc(m2, 1);
        DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&posX, (f32 *)&sizeX, 1, (f32 (*)[])spBuffer, (s32)&sp108 & ((s32)(-m2 | m2) >> 31), arg4);
    }

    m3 = ((MaterialVTable *)M2C_FIELD(arg2, void *, 0x1C))->fn1(mod, arg4);
    posX = arg1[0] + M2C_FIELD(arg3, f32, 0);
    posY = arg1[1] + M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 12);
    dup3x = posX; dup3y = posY;
    sizeX = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 0);
    sizeY = M2C_FIELD(arg3, f32, 12);
    idx3 = M2C_FIELD(arg2, u8, 0x18);
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&tex3x, M2C_FIELD(arg2, void *, 0x1C), 0);
    if (idx3 >= 6U) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    e3 = frameTable + (idx3 * 10);
    c3x = tex3x; c3y = tex3y;
    {
        u8 p = e3[9]; u8 q = e3[8];
        u8 e6 = M2C_FIELD(e3 + p, u8, 6);
        u8 f6 = M2C_FIELD(e3 + q, u8, 6);
        u8 g4 = M2C_FIELD(e3 + q, u8, 4);
        u8 h2 = M2C_FIELD(e3 + p, u8, 2);
        f32 fe6 = (f32)e6;
        tmpA = (s32)f6; f32 ff6 = (f32)f6;
        f32 f4 = sizeX / ((f32)(g4 - f6) * (&c3x)[q]);
        f32 fd = sizeY / ((f32)(h2 - e6) * (&c3x)[p]);
        f32 s1 = fe6 + f4;
        f32 s2 = fe6 + fd;
        (spBuffer + 0)[q] = s1; (spBuffer + 4)[q] = s1;
        (spBuffer + 2)[q] = ff6; (spBuffer + 6)[q] = ff6;
        (spBuffer + 0)[p] = s2; (spBuffer + 2)[p] = s2;
        (spBuffer + 4)[p] = fe6; (spBuffer + 6)[p] = fe6;
        SetVertexFormat__Q34nw4r3lyt6detailFbUc(m3, 1);
        DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&posX, (f32 *)&sizeX, 1, (f32 (*)[])spBuffer, (s32)&sp108 & ((s32)(-m3 | m3) >> 31), arg4);
    }

    m4 = ((MaterialVTable *)M2C_FIELD(arg2, void *, 0x14))->fn1(mod, arg4);
    posX = arg1[0];
    posY = arg1[1] + M2C_FIELD(arg3, f32, 8);
    dup4x = posX; dup4y = posY;
    sizeX = M2C_FIELD(arg3, f32, 0);
    sizeY = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 8);
    idx4 = M2C_FIELD(arg2, u8, 0x10);
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&tex4x, M2C_FIELD(arg2, void *, 0x14), 0);
    if (idx4 >= 6U) Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    e4 = frameTable + (idx4 * 10);
    c4x = tex4x; c4y = tex4y;
    {
        u8 p = e4[9]; u8 q = e4[8];
        u8 ep = e4[p];
        u8 ep4 = M2C_FIELD(e4 + p, u8, 4);
        u8 eq4 = M2C_FIELD(e4 + q, u8, 4);
        u8 eq6 = M2C_FIELD(e4 + q, u8, 6);
        f32 fep4 = (f32)ep4;
        tmpA = (s32)eq4; f32 feq4 = (f32)eq4;
        f32 f4 = sizeX / ((f32)(eq6 - eq4) * (&c4x)[q]);
        f32 fd = sizeY / ((f32)(ep - ep4) * (&c4x)[p]);
        f32 s1 = feq4 + f4;
        f32 s2 = fep4 + fd;
        (spBuffer + 0)[q] = feq4; (spBuffer + 4)[q] = feq4;
        (spBuffer + 2)[q] = s1; (spBuffer + 6)[q] = s1;
        (spBuffer + 0)[p] = s2; (spBuffer + 2)[p] = s2;
        (spBuffer + 4)[p] = fep4; (spBuffer + 6)[p] = fep4;
        SetVertexFormat__Q34nw4r3lyt6detailFbUc(m4, 1);
        DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&posX, (f32 *)&sizeX, 1, (f32 (*)[])spBuffer, (s32)&sp108 & ((s32)(-m4 | m4) >> 31), arg4);
    }
}
#pragma pop
extern "C" s32 IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(void *, u8);
extern "C" void GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(f32 *, void *, u8);
extern "C" void SetVertexFormat__Q34nw4r3lyt6detailFbUc(s32, u8);
extern "C" void DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(f32 *, f32 *, u8, f32 (*)[], s32, u8);
extern "C" const char sWindowFrameLayoutTable[];
extern "C" f32 sLytZeroFloat;
#pragma push
#pragma scheduling on
extern "C" void DrawFrame8__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(
    void *arg0,
    f32 *arg1,
    void *arg2,
    void *arg3,
    u8 arg4
) {
    struct MaterialVTable {
        virtual void fn0();
        virtual s32 fn1(s32, u8);
    };
    const u8 *frameTable;
    s32 sp13C;
    s32 sp138;
    s32 sp108[4];
    volatile f32 sp104;
    volatile f32 sp100;
    volatile f32 spFC;
    volatile f32 spF8;
    volatile f32 spF4;
    volatile f32 spF0;
    volatile f32 spE4;
    volatile f32 spEC;
    volatile f32 spE8;
    volatile f32 spE0;
    volatile f32 spCC, spB4, sp9C, sp84, sp6C, sp54;
    volatile f32 spDC;
    volatile f32 spD8;
    volatile f32 spD4;
    volatile f32 spD0;
    volatile f32 spC8;
    volatile f32 spC4;
    volatile f32 spC0;
    volatile f32 spBC;
    volatile f32 spB8;
    volatile f32 spB0;
    volatile f32 spAC;
    volatile f32 spA8;
    volatile f32 spA4;
    volatile f32 spA0;
    volatile f32 sp98;
    volatile f32 sp94;
    volatile f32 sp90;
    volatile f32 sp8C;
    volatile f32 sp88;
    volatile f32 sp80;
    volatile f32 sp7C;
    volatile f32 sp78;
    volatile f32 sp74;
    volatile f32 sp70;
    volatile f32 sp68;
    volatile f32 sp64;
    volatile f32 sp60;
    volatile f32 sp5C;
    volatile f32 sp58;
    volatile f32 sp50;
    volatile f32 sp4C;
    volatile f32 sp48;
    volatile f32 sp44;
    volatile f32 sp40;
    volatile f32 sp3C;
    volatile f32 sp38;
    volatile f32 sp34;
    volatile f32 sp30;
    volatile f32 sp2C;
    volatile f32 sp28;
    volatile f32 sp24;
    volatile f32 sp20;
    volatile f32 sp1C;
    volatile f32 sp18;
    volatile f32 sp14;
    volatile f32 sp10;
    volatile f32 spC;
    volatile f32 sp8;
    f32 spBuffer[8];
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_15;
    f32 temp_f0_16;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_19;
    f32 temp_f1_20;
    f32 temp_f1_21;
    f32 temp_f1_22;
    f32 temp_f1_23;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_13;
    f32 temp_f2_14;
    f32 temp_f2_15;
    f32 temp_f2_16;
    f32 temp_f2_17;
    f32 temp_f2_18;
    f32 temp_f2_19;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f6_8;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f7_6;
    f32 temp_f7_7;
    f32 temp_f7_8;
    s32 temp_r3;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r23_4;
    s32 temp_r23_5;
    s32 temp_r23_6;
    s32 temp_r23_7;
    s32 temp_r23_8;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r10;
    u8 temp_r10_2;
    u8 temp_r10_4;
    u8 temp_r10_6;
    u8 temp_r11;
    u8 temp_r11_2;
    u8 temp_r11_3;
    u8 temp_r11_4;
    u8 temp_r24;
    register s32 temp_r26;
    register s32 temp_r26_2;
    register s32 temp_r26_3;
    register s32 temp_r26_4;
    register s32 temp_r26_5;
    register s32 temp_r26_6;
    register s32 temp_r26_7;
    u8 temp_r3_3;
    u8 temp_r3_5;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r4_6;
    u8 temp_r4_7;
    u8 temp_r4_8;
    u8 temp_r5_3;
    u8 temp_r5_4;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r7_4;
    u8 temp_r8;
    u8 temp_r8_2;
    u8 temp_r8_7;
    u8 temp_r8_8;
    void *temp_r3_11;
    void *temp_r3_14;
    void *temp_r3_16;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    const u8 *temp_r10_3;
    const u8 *temp_r10_5;
    const u8 *temp_r3_10;
    const u8 *temp_r3_12;
    const u8 *temp_r3_13;
    const u8 *temp_r3_15;
    const u8 *temp_r3_17;
    const u8 *temp_r3_9;
    const u8 *temp_r4;
    const u8 *temp_r4_2;
    const u8 *temp_r5;
    const u8 *temp_r5_2;
    const u8 *temp_r8_3;
    const u8 *temp_r8_4;
    const u8 *temp_r8_5;
    const u8 *temp_r8_6;

    sp138 = 0x43300000;
    sp108[0] = -1;
    sp108[1] = -1;
    sp108[2] = -1;
    sp108[3] = -1;
    sp100 = sLytZeroFloat;
    sp104 = sLytZeroFloat;
    frameTable = (const u8 *)sWindowFrameLayoutTable;
    temp_r3 = IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(0, arg4);
    temp_r3_2 = M2C_FIELD(arg2, void *, 4);
    temp_r23 = ((MaterialVTable *)temp_r3_2)->fn1(temp_r3, arg4);
    temp_f1 = M2C_FIELD(arg3, f32, 8);
    temp_f0 = M2C_FIELD(arg3, f32, 0);
    spFC = temp_f1;
    temp_r26 = M2C_FIELD(arg2, u8, 0);
    spF8 = temp_f0;
    sp100 = temp_f0;
    sp104 = temp_f1;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&spF0, M2C_FIELD(arg2, void *, 4), 0);
    if (temp_r26 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r4 = frameTable + (temp_r26 * 0xA);
    sp40 = spF0;
    temp_r0 = *(const volatile u8 *)(temp_r4 + 9);
    temp_r3_3 = *(const volatile u8 *)(temp_r4 + 8);
    temp_r8 = *(temp_r4 + temp_r0);
    temp_r10 = *(temp_r4 + temp_r3_3);
    temp_f6 = (f32) temp_r8;
    sp44 = spF4;
    temp_f4 = sp100 / ((f32) (M2C_FIELD((temp_r4 + temp_r3_3), u8, 2) - temp_r10) * (&sp40)[temp_r3_3]);
    sp13C = (s32) temp_r10;
    sp13C = (s32) temp_r8;
    temp_f7 = (f32) temp_r10;
    ((spBuffer + 4))[temp_r3_3] = temp_f7;
    ((spBuffer + 0))[temp_r3_3] = temp_f7;
    ((spBuffer + 2))[temp_r0] = temp_f6;
    ((spBuffer + 0))[temp_r0] = temp_f6;
    temp_f2 = (f32) temp_r10 + temp_f4;
    temp_f1_2 = (f32) temp_r8;
    ((spBuffer + 2))[temp_r3_3] = temp_f2;
    temp_f0_2 = temp_f1_2 + (sp104 / ((f32) (M2C_FIELD((temp_r4 + temp_r0), u8, 4) - temp_r8) * (&sp40)[temp_r0]));
    ((spBuffer + 6))[temp_r3_3] = temp_f2;
    ((spBuffer + 4))[temp_r0] = temp_f0_2;
    ((spBuffer + 6))[temp_r0] = temp_f0_2;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23, 1);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(arg1, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) sp108 & ((s32) (-temp_r23 | temp_r23) >> 0x1F), arg4);
    temp_r3_4 = M2C_FIELD(arg2, void *, 0x34);
    temp_r23_2 = ((MaterialVTable *)temp_r3_4)->fn1(temp_r3, arg4);
    temp_f2_2 = M2C_FIELD(arg3, f32, 8);
    temp_f1_3 = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 0);
    spEC = temp_f2_2;
    temp_r26_2 = M2C_FIELD(arg2, u8, 0x30);
    temp_f0_3 = temp_f1_3 - M2C_FIELD(arg3, f32, 4);
    sp104 = temp_f2_2;
    spE8 = temp_f0_3;
    sp100 = temp_f0_3;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&spE0, M2C_FIELD(arg2, void *, 0x34), 0);
    if (temp_r26_2 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r4_2 = frameTable + (temp_r26_2 * 0xA);
    sp38 = spE0;
    temp_r0_2 = *(const volatile u8 *)(temp_r4_2 + 9);
    temp_r3_5 = *(const volatile u8 *)(temp_r4_2 + 8);
    temp_r8_2 = *(temp_r4_2 + temp_r0_2);
    temp_r10_2 = *(temp_r4_2 + temp_r3_5);
    temp_f6_2 = (f32) temp_r8_2;
    sp3C = spE4;
    temp_f4_2 = sp100 / ((f32) (M2C_FIELD((temp_r4_2 + temp_r3_5), u8, 2) - temp_r10_2) * (&sp38)[temp_r3_5]);
    sp13C = (s32) temp_r10_2;
    sp13C = (s32) temp_r8_2;
    temp_f7_2 = (f32) temp_r10_2;
    ((spBuffer + 4))[temp_r3_5] = temp_f7_2;
    ((spBuffer + 0))[temp_r3_5] = temp_f7_2;
    ((spBuffer + 2))[temp_r0_2] = temp_f6_2;
    ((spBuffer + 0))[temp_r0_2] = temp_f6_2;
    temp_f2_3 = (f32) temp_r10_2 + temp_f4_2;
    temp_f1_4 = (f32) temp_r8_2;
    ((spBuffer + 2))[temp_r3_5] = temp_f2_3;
    temp_f0_4 = temp_f1_4 + (sp104 / ((f32) (M2C_FIELD((temp_r4_2 + temp_r0_2), u8, 4) - temp_r8_2) * (&sp38)[temp_r0_2]));
    ((spBuffer + 6))[temp_r3_5] = temp_f2_3;
    ((spBuffer + 4))[temp_r0_2] = temp_f0_4;
    ((spBuffer + 6))[temp_r0_2] = temp_f0_4;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_2, 1);
    temp_f1_5 = M2C_FIELD(arg1, f32, 0);
    temp_f2_4 = M2C_FIELD(arg1, f32, 4);
    spDC = temp_f2_4;
    spD8 = temp_f1_5 + M2C_FIELD(arg3, f32, 0);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&spD8, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_2 | temp_r23_2) >> 0x1F), arg4);
    temp_r3_6 = M2C_FIELD(arg2, void *, 0xC);
    temp_f1_6 = M2C_FIELD(arg3, f32, 8);
    temp_r23_3 = ((MaterialVTable *)temp_r3_6)->fn1(temp_r3, arg4);
    temp_f0_5 = M2C_FIELD(arg3, f32, 4);
    spD4 = temp_f1_6;
    temp_r26_3 = M2C_FIELD(arg2, u8, 8);
    spD0 = temp_f0_5;
    sp100 = temp_f0_5;
    sp104 = temp_f1_6;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&spC8, M2C_FIELD(arg2, void *, 0xC), 0);
    if (temp_r26_3 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r5 = frameTable + (temp_r26_3 * 0xA);
    sp30 = spC8;
    temp_r0_3 = *(const volatile u8 *)(temp_r5 + 9);
    temp_r4_3 = *(const volatile u8 *)(temp_r5 + 8);
    temp_r8_3 = temp_r5 + temp_r0_3;
    temp_r7 = M2C_FIELD(temp_r8_3, u8, 2);
    temp_r11 = M2C_FIELD((temp_r5 + temp_r4_3), u8, 2);
    temp_f6_3 = (f32) temp_r7;
    sp34 = spCC;
    temp_f4_3 = sp100 / ((f32) (*(temp_r5 + temp_r4_3) - temp_r11) * (&sp30)[temp_r4_3]);
    sp13C = (s32) temp_r11;
    sp13C = (s32) temp_r7;
    temp_f7_3 = (f32) temp_r11;
    ((spBuffer + 6))[temp_r4_3] = temp_f7_3;
    ((spBuffer + 2))[temp_r4_3] = temp_f7_3;
    ((spBuffer + 0))[temp_r0_3] = temp_f6_3;
    ((spBuffer + 2))[temp_r0_3] = temp_f6_3;
    temp_f2_5 = (f32) temp_r11 + temp_f4_3;
    temp_f1_7 = (f32) temp_r7;
    ((spBuffer + 0))[temp_r4_3] = temp_f2_5;
    temp_f0_6 = temp_f1_7 + (sp104 / ((f32) (M2C_FIELD(temp_r8_3, u8, 6) - temp_r7) * (&sp30)[temp_r0_3]));
    ((spBuffer + 4))[temp_r4_3] = temp_f2_5;
    ((spBuffer + 6))[temp_r0_3] = temp_f0_6;
    ((spBuffer + 4))[temp_r0_3] = temp_f0_6;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_3, 1);
    temp_f2_6 = M2C_FIELD(arg1, f32, 4);
    temp_f1_8 = M2C_FIELD(arg1, f32, 0) + M2C_FIELD(arg0, f32, 0x4C);
    spC4 = temp_f2_6;
    spC0 = temp_f1_8 - M2C_FIELD(arg3, f32, 4);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&spC0, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_3 | temp_r23_3) >> 0x1F), arg4);
    temp_r3_7 = M2C_FIELD(arg2, void *, 0x2C);
    temp_r23_4 = ((MaterialVTable *)temp_r3_7)->fn1(temp_r3, arg4);
    temp_f2_7 = M2C_FIELD(arg3, f32, 4);
    temp_f1_9 = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 8);
    spB8 = temp_f2_7;
    temp_r26_4 = M2C_FIELD(arg2, u8, 0x28);
    temp_f0_7 = temp_f1_9 - M2C_FIELD(arg3, f32, 0xC);
    sp100 = temp_f2_7;
    spBC = temp_f0_7;
    sp104 = temp_f0_7;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&spB0, M2C_FIELD(arg2, void *, 0x2C), 0);
    if (temp_r26_4 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r5_2 = frameTable + (temp_r26_4 * 0xA);
    sp28 = spB0;
    temp_r0_4 = *(const volatile u8 *)(temp_r5_2 + 9);
    temp_r4_4 = *(const volatile u8 *)(temp_r5_2 + 8);
    temp_r8_4 = temp_r5_2 + temp_r0_4;
    temp_r7_2 = M2C_FIELD(temp_r8_4, u8, 2);
    temp_r11_2 = M2C_FIELD((temp_r5_2 + temp_r4_4), u8, 2);
    temp_f6_4 = (f32) temp_r7_2;
    sp2C = spB4;
    temp_f4_4 = sp100 / ((f32) (*(temp_r5_2 + temp_r4_4) - temp_r11_2) * (&sp28)[temp_r4_4]);
    sp13C = (s32) temp_r11_2;
    sp13C = (s32) temp_r7_2;
    temp_f7_4 = (f32) temp_r11_2;
    ((spBuffer + 6))[temp_r4_4] = temp_f7_4;
    ((spBuffer + 2))[temp_r4_4] = temp_f7_4;
    ((spBuffer + 0))[temp_r0_4] = temp_f6_4;
    ((spBuffer + 2))[temp_r0_4] = temp_f6_4;
    temp_f2_8 = (f32) temp_r11_2 + temp_f4_4;
    temp_f1_10 = (f32) temp_r7_2;
    ((spBuffer + 0))[temp_r4_4] = temp_f2_8;
    temp_f0_8 = temp_f1_10 + (sp104 / ((f32) (M2C_FIELD(temp_r8_4, u8, 6) - temp_r7_2) * (&sp28)[temp_r0_4]));
    ((spBuffer + 4))[temp_r4_4] = temp_f2_8;
    ((spBuffer + 6))[temp_r0_4] = temp_f0_8;
    ((spBuffer + 4))[temp_r0_4] = temp_f0_8;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_4, 1);
    temp_f3 = M2C_FIELD(arg1, f32, 4);
    temp_f1_11 = M2C_FIELD(arg1, f32, 0) + M2C_FIELD(arg0, f32, 0x4C);
    temp_f2_9 = temp_f3 + M2C_FIELD(arg3, f32, 8);
    spAC = temp_f2_9;
    spA8 = temp_f1_11 - M2C_FIELD(arg3, f32, 4);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&spA8, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_4 | temp_r23_4) >> 0x1F), arg4);
    temp_r3_8 = M2C_FIELD(arg2, void *, 0x1C);
    temp_f1_12 = M2C_FIELD(arg3, f32, 0xC);
    temp_r23_5 = ((MaterialVTable *)temp_r3_8)->fn1(temp_r3, arg4);
    temp_f0_9 = M2C_FIELD(arg3, f32, 4);
    spA4 = temp_f1_12;
    temp_r26_5 = M2C_FIELD(arg2, u8, 0x18);
    spA0 = temp_f0_9;
    sp100 = temp_f0_9;
    sp104 = temp_f1_12;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&sp98, M2C_FIELD(arg2, void *, 0x1C), 0);
    if (temp_r26_5 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r3_9 = frameTable + (temp_r26_5 * 0xA);
    sp20 = sp98;
    temp_r0_5 = *(const volatile u8 *)(temp_r3_9 + 9);
    temp_r4_5 = *(const volatile u8 *)(temp_r3_9 + 8);
    temp_r8_5 = temp_r3_9 + temp_r0_5;
    temp_r3_10 = temp_r3_9 + temp_r4_5;
    temp_r7_3 = M2C_FIELD(temp_r8_5, u8, 6);
    temp_r11_3 = M2C_FIELD(temp_r3_10, u8, 6);
    temp_f6_5 = (f32) temp_r7_3;
    sp24 = sp9C;
    temp_f4_5 = sp100 / ((f32) (M2C_FIELD(temp_r3_10, u8, 4) - temp_r11_3) * (&sp20)[temp_r4_5]);
    sp13C = (s32) temp_r11_3;
    sp13C = (s32) temp_r7_3;
    temp_f7_5 = (f32) temp_r11_3;
    ((spBuffer + 2))[temp_r4_5] = temp_f7_5;
    ((spBuffer + 6))[temp_r4_5] = temp_f7_5;
    ((spBuffer + 4))[temp_r0_5] = temp_f6_5;
    ((spBuffer + 6))[temp_r0_5] = temp_f6_5;
    temp_f2_10 = (f32) temp_r11_3 + temp_f4_5;
    temp_f1_13 = (f32) temp_r7_3;
    ((spBuffer + 4))[temp_r4_5] = temp_f2_10;
    temp_f0_10 = temp_f1_13 + (sp104 / ((f32) (M2C_FIELD(temp_r8_5, u8, 2) - temp_r7_3) * (&sp20)[temp_r0_5]));
    ((spBuffer + 0))[temp_r4_5] = temp_f2_10;
    ((spBuffer + 2))[temp_r0_5] = temp_f0_10;
    ((spBuffer + 0))[temp_r0_5] = temp_f0_10;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_5, 1);
    temp_f3_2 = M2C_FIELD(arg1, f32, 4) + M2C_FIELD(arg0, f32, 0x50);
    temp_f1_14 = M2C_FIELD(arg1, f32, 0) + M2C_FIELD(arg0, f32, 0x4C);
    temp_f2_11 = temp_f3_2 - M2C_FIELD(arg3, f32, 0xC);
    sp94 = temp_f2_11;
    sp90 = temp_f1_14 - M2C_FIELD(arg3, f32, 4);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&sp90, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_5 | temp_r23_5) >> 0x1F), arg4);
    temp_r3_11 = M2C_FIELD(arg2, void *, 0x3C);
    temp_r23_6 = ((MaterialVTable *)temp_r3_11)->fn1(temp_r3, arg4);
    temp_f2_12 = M2C_FIELD(arg3, f32, 0xC);
    temp_f1_15 = M2C_FIELD(arg0, f32, 0x4C) - M2C_FIELD(arg3, f32, 0);
    sp8C = temp_f2_12;
    temp_r26_6 = M2C_FIELD(arg2, u8, 0x38);
    temp_f0_11 = temp_f1_15 - M2C_FIELD(arg3, f32, 4);
    sp104 = temp_f2_12;
    sp88 = temp_f0_11;
    sp100 = temp_f0_11;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&sp80, M2C_FIELD(arg2, void *, 0x3C), 0);
    if (temp_r26_6 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r3_12 = frameTable + (temp_r26_6 * 0xA);
    sp18 = sp80;
    temp_r0_6 = *(const volatile u8 *)(temp_r3_12 + 9);
    temp_r4_6 = *(const volatile u8 *)(temp_r3_12 + 8);
    temp_r8_6 = temp_r3_12 + temp_r0_6;
    temp_r3_13 = temp_r3_12 + temp_r4_6;
    temp_r7_4 = M2C_FIELD(temp_r8_6, u8, 6);
    temp_r11_4 = M2C_FIELD(temp_r3_13, u8, 6);
    temp_f6_6 = (f32) temp_r7_4;
    sp1C = sp84;
    temp_f4_6 = sp100 / ((f32) (M2C_FIELD(temp_r3_13, u8, 4) - temp_r11_4) * (&sp18)[temp_r4_6]);
    sp13C = (s32) temp_r11_4;
    sp13C = (s32) temp_r7_4;
    temp_f7_6 = (f32) temp_r11_4;
    ((spBuffer + 2))[temp_r4_6] = temp_f7_6;
    ((spBuffer + 6))[temp_r4_6] = temp_f7_6;
    ((spBuffer + 4))[temp_r0_6] = temp_f6_6;
    ((spBuffer + 6))[temp_r0_6] = temp_f6_6;
    temp_f2_13 = (f32) temp_r11_4 + temp_f4_6;
    temp_f1_16 = (f32) temp_r7_4;
    ((spBuffer + 4))[temp_r4_6] = temp_f2_13;
    temp_f0_12 = temp_f1_16 + (sp104 / ((f32) (M2C_FIELD(temp_r8_6, u8, 2) - temp_r7_4) * (&sp18)[temp_r0_6]));
    ((spBuffer + 0))[temp_r4_6] = temp_f2_13;
    ((spBuffer + 2))[temp_r0_6] = temp_f0_12;
    ((spBuffer + 0))[temp_r0_6] = temp_f0_12;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_6, 1);
    temp_f3_3 = M2C_FIELD(arg1, f32, 4) + M2C_FIELD(arg0, f32, 0x50);
    temp_f1_17 = M2C_FIELD(arg1, f32, 0);
    temp_f2_14 = temp_f3_3 - M2C_FIELD(arg3, f32, 0xC);
    sp78 = temp_f1_17 + M2C_FIELD(arg3, f32, 0);
    sp7C = temp_f2_14;
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&sp78, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_6 | temp_r23_6) >> 0x1F), arg4);
    temp_r3_14 = M2C_FIELD(arg2, void *, 0x14);
    temp_f1_18 = M2C_FIELD(arg3, f32, 0xC);
    temp_r23_7 = ((MaterialVTable *)temp_r3_14)->fn1(temp_r3, arg4);
    temp_f0_13 = M2C_FIELD(arg3, f32, 0);
    sp74 = temp_f1_18;
    temp_r26_7 = M2C_FIELD(arg2, u8, 0x10);
    sp70 = temp_f0_13;
    sp100 = temp_f0_13;
    sp104 = temp_f1_18;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&sp68, M2C_FIELD(arg2, void *, 0x14), 0);
    if (temp_r26_7 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r10_3 = frameTable + (temp_r26_7 * 0xA);
    sp14 = sp6C;
    temp_r4_7 = *(const volatile u8 *)(temp_r10_3 + 9);
    temp_r5_3 = *(const volatile u8 *)(temp_r10_3 + 8);
    temp_r8_7 = M2C_FIELD((temp_r10_3 + temp_r4_7), u8, 4);
    temp_r3_15 = temp_r10_3 + temp_r5_3;
    temp_r10_4 = M2C_FIELD(temp_r3_15, u8, 4);
    temp_f6_7 = (f32) temp_r8_7;
    sp10 = sp68;
    temp_f7_7 = (f32) temp_r10_4;
    ((spBuffer + 0))[temp_r5_3] = temp_f7_7;
    temp_f3_4 = sp100 / ((f32) (M2C_FIELD(temp_r3_15, u8, 6) - temp_r10_4) * (&sp10)[temp_r5_3]);
    ((spBuffer + 4))[temp_r5_3] = temp_f7_7;
    ((spBuffer + 6))[temp_r4_7] = temp_f6_7;
    temp_f4_7 = (f32) temp_r10_4;
    ((spBuffer + 4))[temp_r4_7] = temp_f6_7;
    temp_f2_15 = (f32) temp_r8_7;
    temp_f1_19 = temp_f4_7 + temp_f3_4;
    temp_f0_14 = temp_f2_15 + (sp104 / ((f32) (*(temp_r10_3 + temp_r4_7) - temp_r8_7) * (&sp10)[temp_r4_7]));
    ((spBuffer + 6))[temp_r5_3] = temp_f1_19;
    ((spBuffer + 2))[temp_r5_3] = temp_f1_19;
    ((spBuffer + 0))[temp_r4_7] = temp_f0_14;
    ((spBuffer + 2))[temp_r4_7] = temp_f0_14;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_7, 1);
    temp_f2_16 = M2C_FIELD(arg1, f32, 0);
    temp_f1_20 = M2C_FIELD(arg1, f32, 4) + M2C_FIELD(arg0, f32, 0x50);
    sp60 = temp_f2_16;
    sp64 = temp_f1_20 - M2C_FIELD(arg3, f32, 0xC);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&sp60, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_7 | temp_r23_7) >> 0x1F), arg4);
    temp_r3_16 = M2C_FIELD(arg2, void *, 0x24);
    temp_r23_8 = ((MaterialVTable *)temp_r3_16)->fn1(temp_r3, arg4);
    temp_f2_17 = M2C_FIELD(arg3, f32, 0);
    temp_f1_21 = M2C_FIELD(arg0, f32, 0x50) - M2C_FIELD(arg3, f32, 8);
    sp58 = temp_f2_17;
    temp_r24 = M2C_FIELD(arg2, u8, 0x20);
    temp_f0_15 = temp_f1_21 - M2C_FIELD(arg3, f32, 0xC);
    sp100 = temp_f2_17;
    sp5C = temp_f0_15;
    sp104 = temp_f0_15;
    GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc((f32 *)&sp50, M2C_FIELD(arg2, void *, 0x24), 0);
    if (temp_r24 >= 6U) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(frameTable + 0x3C), 0x32, (const char *)(frameTable + 0xB8));
    }
    temp_r10_5 = frameTable + (temp_r24 * 0xA);
    spC = sp54;
    temp_r4_8 = *(const volatile u8 *)(temp_r10_5 + 9);
    temp_r5_4 = *(const volatile u8 *)(temp_r10_5 + 8);
    temp_r8_8 = M2C_FIELD((temp_r10_5 + temp_r4_8), u8, 4);
    temp_r3_17 = temp_r10_5 + temp_r5_4;
    temp_r10_6 = M2C_FIELD(temp_r3_17, u8, 4);
    temp_f6_8 = (f32) temp_r8_8;
    sp8 = sp50;
    temp_f7_8 = (f32) temp_r10_6;
    ((spBuffer + 0))[temp_r5_4] = temp_f7_8;
    temp_f3_5 = sp100 / ((f32) (M2C_FIELD(temp_r3_17, u8, 6) - temp_r10_6) * (&sp8)[temp_r5_4]);
    ((spBuffer + 4))[temp_r5_4] = temp_f7_8;
    ((spBuffer + 6))[temp_r4_8] = temp_f6_8;
    temp_f4_8 = (f32) temp_r10_6;
    ((spBuffer + 4))[temp_r4_8] = temp_f6_8;
    temp_f2_18 = (f32) temp_r8_8;
    temp_f1_22 = temp_f4_8 + temp_f3_5;
    temp_f0_16 = temp_f2_18 + (sp104 / ((f32) (*(temp_r10_5 + temp_r4_8) - temp_r8_8) * (&sp8)[temp_r4_8]));
    ((spBuffer + 6))[temp_r5_4] = temp_f1_22;
    ((spBuffer + 2))[temp_r5_4] = temp_f1_22;
    ((spBuffer + 0))[temp_r4_8] = temp_f0_16;
    ((spBuffer + 2))[temp_r4_8] = temp_f0_16;
    SetVertexFormat__Q34nw4r3lyt6detailFbUc(temp_r23_8, 1);
    temp_f1_23 = M2C_FIELD(arg1, f32, 4);
    temp_f2_19 = M2C_FIELD(arg1, f32, 0);
    sp48 = temp_f2_19;
    sp4C = temp_f1_23 + M2C_FIELD(arg3, f32, 8);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc((f32 *)&sp48, (f32 *)&sp100, 1, (f32 (*)[]) (spBuffer + 0), (s32) &sp108 & ((s32) (-temp_r23_8 | temp_r23_8) >> 0x1F), arg4);
}

#pragma push
#pragma processor 750
/* Fill a window's four frame-border sizes from its frame materials: type 1
 * repeats the first material's texture width/height, types 4 and 8 combine the
 * first and fourth materials. */
extern "C" void GetFrameSize__Q36nw4hbm3lyt6WindowFUcPCQ46nw4hbm3lyt6Window5Frame(f64* outSize, void* window, u8 frameType, u32 frames) {
    f32 sizes[6];
    f32 texSize[6];
    *(int*)&sizes[0] = 0;
    *(int*)&sizes[1] = 0;
    *(int*)&sizes[2] = 0;
    *(int*)&sizes[3] = 0;
    switch (frameType) {
    case 1:
        GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(&texSize[4], (void*)(*(u32*)((u8*)frames + 4)), 0);
        sizes[0] = texSize[4];
        sizes[2] = texSize[5];
        sizes[1] = texSize[4];
        sizes[3] = texSize[5];
        break;
    case 4:
    case 8:
        GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(&texSize[2], (void*)(*(u32*)((u8*)frames + 4)), 0);
        sizes[0] = texSize[2];
        sizes[2] = texSize[3];
        GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(&texSize[0], (void*)(*(u32*)((u8*)frames + 0x1C)), 0);
        texSize[2] = texSize[0];
        texSize[3] = texSize[1];
        sizes[1] = texSize[0];
        sizes[3] = texSize[1];
        break;
    }
    *(u32*)outSize = *(u32*)&sizes[0];
    *(u32*)((char*)outSize + 4) = *(u32*)&sizes[1];
    *(u32*)((char*)outSize + 8) = *(u32*)&sizes[2];
    *(u32*)((char*)outSize + 12) = *(u32*)&sizes[3];
}
#pragma pop
/* nw4hbm::lyt::Window::GetFrameMaterial(u32) const: the material this window draws
 * one of its frame pieces with, or NULL when it has none at that index. */
extern "C" nw4hbm::lyt::Material* GetFrameMaterial__Q36nw4hbm3lyt6WindowCFUl(const nw4hbm::lyt::Window* window, u32 frameIdx) {
    if (frameIdx >= WINDOWFRAME_MAX) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFile_lyt_window, 0x292, sAssertFrameIdxLtMax);
    if (frameIdx >= window->materialCount) return NULL;
    return window->materials[frameIdx].material;
}

/* C-linkage adapter: call virtual slot 23 (dispatch) of the object's vtable. */
extern "C" void callVirtualSlot23(void* self) {
    struct VTable23 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
        virtual void d20(); virtual void dispatch();
    };
    ((VTable23*)self)->dispatch();
}

extern "C" unsigned int* getLytSharedObjectSentinel(void) {
    /* Return the address of the layout subsystem's shared singleton object. */
#define sLytSharedObject lytSharedObjectSentinel
    extern unsigned int sLytSharedObject;
    return &sLytSharedObject;
#undef sLytSharedObject
}
struct DrawContentMaterial { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*, int, u8); };
