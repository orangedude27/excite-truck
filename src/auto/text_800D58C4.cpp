// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include "revolution/GX/GXTypes.h"
#include "revolution/GX/GXAttr.h"
#include "revolution/GX/GXGeometry.h"

// Project uses u32 for GX function parameters to match original source
#include "revolution/MTX/mtxtypes.h"
#include "revolution/GX/GXVert.h"
#define M2C_FIELD(expr, T, offset) (*(T)((char *)(expr) + (offset)))

/* Meaningful names for the LinkList.h panic strings used by this file's
 * inlined ut::detail::LinkListImpl checks (the pair at line 0x23d; another
 * copy lives at utLinkListHeader4 / sndChannelNullPtrAssertMsg3). */
#define sLinkListFile lbl_8031F1FC
#define sNullPtrMsg lbl_8031F1D8
struct GetVtxPosResult { f32 x; f32 y; };
struct SelfVtable8020 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void destroy(s32);
};
struct ChildVtable8020 {
    virtual void destroy(s32);
};

namespace nw4hbm {
namespace math {
struct VEC2 { f32 x, y; };
}
namespace lyt {
struct Size { f32 x, y; };
}
namespace ut {
struct Color { u8 r, g, b, a; };
}
namespace lyt {
namespace detail {
struct Vec2 { f32 x, y; };
struct Size { f32 x, y; };
struct Color { u8 r, g, b, a; };
// One entry of TexCoordAry (0x20 bytes): the (s,t) of a quad's four corners.
struct TexCoord { f32 st[8]; };
// Texture coordinates of a picture's entries; Reserve() allocates the array,
// SetSize() puts entries into use and Copy() overwrites them.
class TexCoordAry {
public:
    u8 mSize;              // 0x0: capacity in entries (Reserve allows at most 8)
    u8 mTop;               // 0x1: entries in use
    TexCoord* mpTexCoord;  // 0x4: mSize entries, 0x20 bytes each
};
}
}
}
// nw4r (Nintendo's library) value types its lyt drawing helpers are called with.
namespace nw4r {
namespace math {
struct VEC2 { f32 x, y; };
}
namespace lyt {
struct Size { f32 x, y; };
}
namespace ut {
struct Color { u8 r, g, b, a; };
}
}
struct Data_800D8840 { s32 a; s32 b; f32 c; s32 d; s32 e; };
// nw4hbm::lyt::Material (lyt_material.cpp) keeps the layout of the GX memory block it
// allocates in two words sharing this bit layout: 0x4C is the capacity the block at
// 0x58 was made for (the "mGXMemNum" of the assertions), 0x50 the counts in use.  The
// block starts with tex GXTexObj (0x20 each), then srt texture SRTs (0x14 each), then
// gen tex-coord generators (4 each), then one 4-byte entry per optional state whose
// flag bit is set (channel control, material colour, tev swap, ...; the constructor
// asserts IsChanCtrlCap(), IsMatColorCap(), IsTevSwapCap(), ... before each).
struct MatGXBits_800D8B28 {
    u32 tex : 4;
    u32 srt : 4;
    u32 gen : 4;
    u32 ind : 2;
    u32 e : 3;
    u32 f : 1;
    u32 g : 5;
    u32 h : 1;
    u32 i : 1;
    u32 j : 1;
    u32 k : 1;
    u32 pad : 5;
};
struct MatSRT_800D8B28 { f32 tx, ty, r, sx, sy; };
struct MatV4_800D8B28 { f32 a, b, c, d; };
struct MatColor_800D8B28 { u8 r, g, b, a; };
static inline void MatInitSRT_800D8B28(MatSRT_800D8B28 *p) {
    MatV4_800D8B28 t;
    t.a = 0.0f; t.b = 0.0f; t.c = 1.0f; t.d = 1.0f;
    p->tx = t.a; p->ty = t.a; p->r = t.a; p->sx = t.c; p->sy = t.c;
}
static inline u8 *MatFlagBase_800D8B28(u8 *self) {
    MatGXBits_800D8B28 *c = (MatGXBits_800D8B28 *)(self + 0x4C);
    return *(u8 **)(self + 0x58) + c->srt * 0x14 + (c->gen * 4 + c->tex * 32);
}
struct GetTextureSizeStringBase_800D58C4 { char text[0x500]; };
namespace nw4hbm { namespace lyt {
class ResourceAccessor;
class Layout {
public:
    s32 Build(const void *, ResourceAccessor *);
};
}}
extern "C" const f32 lbl_80560EA8;
#pragma dont_inline InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl
extern "C" char lbl_8032012C[];
extern "C" void GXGetTexObjWidth(void*, int, ...);
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" f32 CosFIdx__Q24nw4r4mathFf(f32);                   /* extern */
extern "C" void *GXGetTexObjHeight(s32 *);                     /* extern */
extern "C" s32 GXGetTexObjMipMap(s32 *, s32);                  /* extern */
extern "C" int GXInitTexObjTlut(s32 *, s32);               /* extern */
extern "C" int GXInitTlutObj(int *, s32, s32, u16);    /* extern */
extern "C" int GXLoadTexMtxImm(int *, s32, int);
extern "C" int GXLoadTexObj(s32 *, u32);
extern "C" int GXLoadTlut(int *, s32);
extern "C" void GXSetAlphaCompare(u32, u8, u8, u32, u8);
extern "C" void GXSetBlendMode(u8, u8, u8, u8);
extern "C" void GXSetChanCtrl(u32, u32, u32, u32, u32, u32, u32);
extern "C" void GXSetChanMatColor_Internal(u32, u8 *, u8, u8, u8);
extern "C" void GXSetIndTexCoordScale(u32, u8, u8);
extern "C" void GXSetIndTexOrder(u32, u8, u8);
extern "C" void GXSetNumChans(u32);
extern "C" void GXSetNumIndStages(u32);
extern "C" void GXSetNumTevStages(u32);
extern "C" void GXSetTevAlphaIn(u32, u32, u32, u32, u32);
extern "C" void GXSetTevAlphaOp(u32, u32, u32, u32, u32, u32);
extern "C" void GXSetTevColorIn(u32, u32, u32, u32, u32);
extern "C" void GXSetTevColorOp(u32, u32, u32, u32, u32, u32);
extern "C" void GXSetTevColorS10(int, u16 *, u16);
extern "C" void GXSetTevDirect(u32);
extern "C" void GXSetTevIndirect(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void GXSetTevKAlphaSel(u32, u32);
extern "C" void GXSetTevKColor(int, u8 *);
extern "C" void GXSetTevKColorSel(u32, u32);
extern "C" void GXSetTevOrder(u32, u32, u32, u32);
extern "C" void GXSetTevSwapMode(u32, u32, u32);
extern "C" void GXSetTevSwapModeTable(u32, u32, u32, u32, u32);
extern "C" f32 SinFIdx__Q24nw4r4mathFf(f32);

extern "C" void searchAnimationLinkList(void *);
extern "C" f32 lbl_80560E8C;
extern "C" f32 lbl_80560E88;
extern "C" f32 lbl_80560E90;
extern "C" f32 lbl_80560E94;
extern "C" int lbl_80565230;
extern "C" s32 fn_80128668(void);
namespace nw4hbm { namespace lyt {
struct DrawInfo;
namespace res { struct Pane; }
class Pane { public: Pane(const res::Pane *); void CalculateMtx(const DrawInfo &); void* FindMaterialByName(const char*, bool); };
struct PaneMtxDispatch {
    virtual void d0(); virtual void d1();
    virtual void Apply(const DrawInfo &);
};
}}
extern "C" void PSMTXConcat(const f32 *, const f32 *, f32 *);
extern "C" void PSMTXScale(f32 *, f32, f32, f32);
extern "C" u32 PSMTXInverse(f32 *, s32, f32);
extern "C" void PSMTXRotTrig(f32 *, void *, f32, f32, f32);
extern "C" f64 lbl_80560EB8;
extern "C" f32 lbl_80560EB4;
extern "C" f32 lbl_80560EAC;
extern "C" f32 lbl_80560EB0;



extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*, void**, void*);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void*, void**);
extern "C" void DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt6detail4SizeQ36nw4hbm2ut5Color(const nw4hbm::math::VEC2 &start, const nw4hbm::lyt::detail::Size &size, const nw4hbm::ut::Color &color);
extern "C" GetVtxPosResult GetVtxPos__Q34nw4r3lyt4PaneCFv(void*);

struct GroupNodeV { virtual ~GroupNodeV(); virtual void f(); };
struct DrawSelfVirt_800D58C4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); };
struct GroupListNode { GroupListNode* next; };
struct GroupList { u32 count; GroupListNode* first; GroupListNode* last; };
struct GroupLayout { void* vtable; u32 unk4; u32 unk8; GroupList children; };
struct Obj_800D7738;
struct Vtbl_800D7738 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct Obj_800D7738 : Vtbl_800D7738 {};
struct Ptr_800D7738 { Obj_800D7738* v; };
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void MEMFreeToAllocator(s32, void* = 0);
extern "C" s32 sHbmTextAllocator;
extern "C" const char lbl_8031F728[];
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" s32 constructAnimTransformBasic(void);
extern "C" int strncmp(const char *, const char *, unsigned int);
struct AlphaColor { u8 r, g, b, a; };
/* Pane+0x28 is the pane's nw4hbm::lyt::Material: Pane::FindMaterialByName compares
 * the name at +4 and returns this very pointer. Its animation virtuals (find link
 * +0x20, enable +0x1C, update +0x28) are declared where each caller uses them. */
struct ResBlockSetTmp { u32 a, b, c, d; };
namespace nw4hbm { namespace lyt {
namespace res { struct Picture; struct TextBox; struct Window; }
struct ResBlockSet { u32 a, b, c, d; };
class Picture { public: Picture(const res::Picture *, const ResBlockSet &); };
class TextBox { public: TextBox(const res::TextBox *, const ResBlockSet &); };
class Window { public: Window(const res::Window *, const ResBlockSet &); };
}}
struct AnimEnableVTable {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
};
struct AnimEnableObject : AnimEnableVTable {};
struct PaneAnimVTable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct PaneAnimObject : PaneAnimVTable {};
struct PaneAnimRet { virtual void f0(); virtual void f1(); virtual void f2(); virtual void* f3(); };
struct StateObject_800D6CA0 { virtual void v0(); virtual void* v1(); virtual void* v2(); };
struct Dummy_800DB1E8 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5();
    virtual void *call();
};
struct ResAccess_800D58C4 {
    virtual void v0();
    virtual void *getRes(u32 type, void *ptr, u32 unk);
};
struct ResFlagView_800D58C4 { u8 pad[0x3C]; u32 flags; };
struct StateNode_800D6CA0 { StateNode_800D6CA0* next; };
static inline bool HasState_800D6CA0(StateNode_800D6CA0 *t, StateNode_800D6CA0 *s) {
    while (t) {
        if (t == s) return true;
        t = t->next;
    }
    return false;
}
extern "C" const char lbl_8031E908[];
extern "C" const char lbl_8031E92C[];
extern "C" s32 gSentinelStateNode;
/* ut::RuntimeTypeInfo accessor: the DynamicCast target type info (inlined at every call site). */
static inline StateNode_800D6CA0 *TypeInfo_800D77DC() { return (StateNode_800D6CA0 *)&gSentinelStateNode; }
static inline bool HasStateY_800D77DC(u8 *obj) {
    StateNode_800D6CA0 *s = (StateNode_800D6CA0 *)&gSentinelStateNode;
    StateNode_800D6CA0 *t = (StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    while (t) {
        if (t == s) return true;
        t = t->next;
    }
    return false;
}
static inline bool HasStateX_800D77DC(u8 *obj) {
    StateNode_800D6CA0 *typeInfo = (StateNode_800D6CA0 *)&gSentinelStateNode;
    StateNode_800D6CA0 *t = (StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    bool derived;
    while (t) {
        if (t == typeInfo) { derived = true; break; }
        t = t->next;
    }
    if (t == 0) derived = false;
    return derived;
}
static inline u8 *DynCastC_800D77DC(u8 *obj) {
    const StateNode_800D6CA0 *typeInfo = TypeInfo_800D77DC();
    bool derived = false;
    const StateNode_800D6CA0 *t = (const StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    while (t) {
        if (t == typeInfo) { derived = true; break; }
        t = t->next;
    }
    return derived ? obj : 0;
}
static inline u8 *DynCastB_800D77DC(u8 *obj) {
    const StateNode_800D6CA0 *typeInfo = TypeInfo_800D77DC();
    const StateNode_800D6CA0 *t = (const StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    while (t) {
        if (t == typeInfo) return obj;
        t = t->next;
    }
    return 0;
}
struct PaneAnimLink {
    PaneAnimLink* next;
    void* unk4;
    PaneAnimObject* animation;
    u16 index;
    u8 disabled;
};
extern "C" const char sAssertFileLinkList[];
extern "C" const char sAssertPNotNull[];

extern "C" char lbl_8031F628[];
extern "C" const char lbl_8031F6C4[];
extern "C" const char lbl_8031F6E8[];
extern "C" void *memcpy(void *, const void *, unsigned int);
struct GroupPaneDispatch_800D58C4 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12();
    virtual void *GetResource(const void *, u32);
};
/* Compare two 16-byte layout names (e.g. group names) for equality. */
/* Compare two 16-byte nw4hbm::lyt resource names (Pane/Group mName, ResName[0x10]) for equality; FindPaneByName and FindGroupByName use it to match names. */ extern "C" s32 resNameEquals(const char *name, const char *other) { return strncmp(name, other, 0x10) == 0; }

/* Compares two layout name strings (up to 0x14 characters) for equality. */
/* Compare two 20-byte material names (Material::mName, ResName[0x14]) for equality; used by Pane/Window::FindMaterialByName. */ extern "C" int materialNameEquals(const char *name, const char *other) { return strncmp(name, other, 0x14) == 0; }

#pragma dont_inline on
/* Returns true if the layout resource header has the big-endian byte-order marker (0xFEFF) and format version 8. */ extern "C" s32 checkLayoutResourceFormat(void* resource) {
    /* Check the byte-order marker (0xFEFF) and version (8) of a layout resource header. */
    s32 result = 0;
    if (*(u16*)((u8*)resource + 4) == 0xFEFF &&
        *(u16*)((u8*)resource + 6) == 8) {
        result = 1;
    }
    return result;
}
#pragma dont_inline reset

#pragma dont_inline isValidLayoutResourceHeader
/* Validate a layout resource header: matching fourCC signature, byte-order marker 0xFEFF and version 8. */ extern "C" s32 isValidLayoutResourceHeader(void* resource, u32 signature) {
    /* Validate a layout resource header: matching fourCC signature, byte-order marker 0xFEFF and version 8. */
    s32 result = 0;
    if (signature == *(u32*)resource &&
        *(u16*)((u8*)resource + 4) == 0xFEFF &&
        *(u16*)((u8*)resource + 6) == 8) {
        result = 1;
    }
    return result;
}

/* Initialize a layout detail::TexCoordAry: no entries in use and no buffer yet. */
/* Initializes a detail::TexCoordAry: no entries in use, no texture-coordinate buffer. */ extern "C" void initTexCoordAry(nw4hbm::lyt::detail::TexCoordAry* texCoords) {
    texCoords->mSize = 0;
    texCoords->mTop = 0;
    texCoords->mpTexCoord = 0;
}

/* Releases the TexCoordAry's owned buffer through the layout allocator and resets its counters. */
extern "C" void freeTexCoordAry(nw4hbm::lyt::detail::TexCoordAry *texCoords) {
    if (texCoords->mpTexCoord != 0) {
        MEMFreeToAllocator(sHbmTextAllocator, texCoords->mpTexCoord);
        texCoords->mpTexCoord = 0;
        texCoords->mSize = 0;
        texCoords->mTop = 0;
    }
}

extern "C" s32 MEMAllocFromAllocator(s32, s32);
extern "C" const char sLytCommonCppFile[];
extern "C" const char lbl_8031F5B8[];
extern "C" const char sTexCoordCapAssertMsg[];
extern "C" void Reserve__Q46nw4hbm3lyt6detail11TexCoordAryFUc(nw4hbm::lyt::detail::TexCoordAry *self, u8 count) {
    /* Ensure capacity for at least count texture-coordinate entries (max 8, 0x20 bytes each).
     * If current capacity is insufficient, frees any existing buffer and allocates a new one. */
    if (count > 8)
        Panic__Q26nw4hbm2dbFPCciPCce(sLytCommonCppFile, 0x5D, lbl_8031F5B8);
    if (self->mSize < count) {
        nw4hbm::lyt::detail::TexCoord *p = self->mpTexCoord;
        if (p != 0) {
            MEMFreeToAllocator(sHbmTextAllocator, p);
            self->mpTexCoord = 0;
            self->mSize = 0;
            self->mTop = 0;
        }
        s32 newp = MEMAllocFromAllocator(sHbmTextAllocator, count << 5);
        self->mpTexCoord = (nw4hbm::lyt::detail::TexCoord *)newp;
        if (newp != 0)
            self->mSize = count;
    }
}

extern "C" f32 lbl_80560E68;  // 0.0f
extern "C" f32 lbl_80560E6C;  // 1.0f
// SetSize's function-local statics: the default corner coordinates and the
// flag saying they have been built. The game's symbols still carry their
// addresses, so the names live here.
extern "C" signed char lbl_8055DDE8;
extern "C" f32 lbl_80407E40[8];
#define sTexCoordReady lbl_8055DDE8
#define sTexCoordTemplate lbl_80407E40
#pragma optimize_for_size on
#pragma unroll off
// Puts `size` entries of the array into use: the array has to be reserved and
// `size` has to fit its capacity, every entry past mTop is filled with the
// default quad texture coordinates (0,0) (1,0) (0,1) (1,1) - built once into
// the function-local static sTexCoordTemplate - and mTop then becomes `size`.
extern "C" void SetSize__Q46nw4hbm3lyt6detail11TexCoordAryFUc(nw4hbm::lyt::detail::TexCoordAry *self, u8 size) {
    if (self->mpTexCoord == 0)
        return;
    if (size > self->mSize)
        return;
    if (sTexCoordReady == 0) {
        sTexCoordTemplate[0] = lbl_80560E68;
        sTexCoordTemplate[1] = lbl_80560E68;
        sTexCoordTemplate[2] = lbl_80560E6C;
        sTexCoordTemplate[3] = lbl_80560E68;
        sTexCoordTemplate[4] = lbl_80560E68;
        sTexCoordTemplate[5] = lbl_80560E6C;
        sTexCoordTemplate[6] = lbl_80560E6C;
        sTexCoordTemplate[7] = lbl_80560E6C;
        sTexCoordReady = 1;
    }
    u8 oldTop = self->mTop;
    f32 t3, s3, t2, s2, t1, s1, t0, s0;
    s0 = sTexCoordTemplate[0];
    t0 = sTexCoordTemplate[1];
    s1 = sTexCoordTemplate[2];
    t1 = sTexCoordTemplate[3];
    s2 = sTexCoordTemplate[4];
    t2 = sTexCoordTemplate[5];
    s3 = sTexCoordTemplate[6];
    t3 = sTexCoordTemplate[7];
    s32 offset = ((s32)oldTop) << 5;
    for (s32 i = oldTop; i < size; ++i) {
        void *coord0 = self->mpTexCoord;
        *(f32 *)((u8 *)coord0 + offset) = s0;
        ((f32 *)((u8 *)coord0 + offset))[1] = t0;
        void *coord1 = self->mpTexCoord;
        f32 *dst2 = (f32 *)((u8 *)coord1 + offset);
        dst2[2] = s1;
        dst2[3] = t1;
        void *coord2 = self->mpTexCoord;
        f32 *dst3 = (f32 *)((u8 *)coord2 + offset);
        dst3[4] = s2;
        dst3[5] = t2;
        void *coord3 = self->mpTexCoord;
        f32 *dst4 = (f32 *)((u8 *)coord3 + offset);
        dst4[6] = s3;
        dst4[7] = t3;
        offset += 0x20;
    }
    self->mTop = size;
}
#pragma unroll reset
#pragma optimize_for_size reset
#pragma push
/* Copy texCoordNum 4-vertex-per-entry texture coords from a resource block into the array, asserting the count fits mCap and raising mTop. */ extern "C" void copyTexCoordAry(nw4hbm::lyt::detail::TexCoordAry *self, const void *pResTexCoord, u8 texCoordNum) {
    if (texCoordNum > self->mSize) {
        Panic__Q26nw4hbm2dbFPCciPCce(sLytCommonCppFile, 0xA1, sTexCoordCapAssertMsg);
    }
    self->mTop = (self->mTop < texCoordNum) ? texCoordNum : self->mTop;
    const nw4hbm::math::VEC2 (*src)[4] = static_cast<const nw4hbm::math::VEC2 (*)[4]>(pResTexCoord);
    for (int j = 0; j < texCoordNum; ++j) {
        for (int i = 0; i < 4; ++i) {
            reinterpret_cast<nw4hbm::math::VEC2 (*)[4]>(self->mpTexCoord)[j][i] = src[j][i];
        }
    }
}
#pragma pop

/* Return nonzero if vertex colors need modulation: alpha is not fully opaque, or
   any of the four vertex color words differs from the opaque-white sentinel. */
extern "C" int IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc(unsigned int *vertexColors, unsigned char alpha) {
    if (alpha != 0xff) return 1;
    if (vertexColors == 0) goto noModulation;
    if ((vertexColors[0] + 0x10000) != 0xffff) goto needsModulation;
    if ((vertexColors[1] + 0x10000) != 0xffff) goto needsModulation;
    if ((vertexColors[2] + 0x10000) != 0xffff) goto needsModulation;
    if ((vertexColors[3] + 0x10000) == 0xffff) goto noModulation;
needsModulation:
    return 1;
noModulation:
    return 0;
}

#pragma push
#pragma dont_inline on
extern "C" void MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(void *dst, void *src, u8 alpha) {
    /* Copy src to dst, scaling the alpha byte by alpha unless alpha is 0xFF. */
    u8 *dstBytes = (u8 *)dst;
    volatile u8 *srcBytes = (volatile u8 *)src;
    u8 b3, b2, b1, b0;
    b0 = srcBytes[0];
    b1 = srcBytes[1];
    b2 = srcBytes[2];
    b3 = srcBytes[3];
    dstBytes[0] = b0;
    dstBytes[1] = b1;
    dstBytes[2] = b2;
    dstBytes[3] = b3;
    if (alpha != 0xFF) {
        u8 srcAlpha = srcBytes[3];
        dstBytes[3] = (u8)((srcAlpha * alpha) / 255);
    }
}
#pragma pop

extern "C" void SetVertexFormat__Q34nw4r3lyt6detailFbUc(bool hasColor, unsigned char texCoordCount) {
    /* Configure the GX vertex format for nw4r layout drawing: always enable
       position (GX_VA_POS, direct); optionally enable color (GX_VA_CLR0), and
       enable texCoordCount texture coordinate sets (GX_VA_TEX0 onward). Then
       set attribute formats for vtxfmt 0: position (1 comp, F32), color
       (RGBA8) if enabled, and each texcoord (2 comp, F32). */
    GXClearVtxDesc();
    GXSetVtxDesc((GXAttr)9, (GXAttrType)1);
    if (hasColor) GXSetVtxDesc((GXAttr)0xB, (GXAttrType)1);
    for (int i = 0; i < texCoordCount; i++) GXSetVtxDesc((GXAttr)(i + 0xD), (GXAttrType)1);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)9, (GXCompCnt)0, (GXCompType)4, (u8)0);
    if (hasColor) GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)0xB, (GXCompCnt)1, (GXCompType)5, (u8)0);
    for (int i = 0; i < texCoordCount; i++) GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)(i + 0xD), (GXCompCnt)1, (GXCompType)4, (u8)0);
}

#pragma scheduling 750
extern "C" void DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5Color(const nw4r::math::VEC2 *pos, const nw4r::lyt::Size *size, unsigned char texCoordCount, const nw4r::math::VEC2 (*texCoords)[4], const nw4r::ut::Color *colors) {
    /* nw4r::lyt::detail::DrawQuad: send the axis-aligned quad whose first corner is
       pos and whose extent is size to the GX FIFO as GX_QUADS in vertex format 0
       (the format SetVertexFormat sets up).  A corner is written as its position,
       the corner's color when colors is not NULL, and texCoordCount texture
       coordinate sets read from texCoords[set][corner].  The four corners go out as
       pos, pos+size.x, pos+size.x+size.y, pos+size.y, and colors[] is read 0, 1, 3,
       2 so that the colors line up with the texcoord corners of TexCoordAry. */
    int i;
    f32 x0, y0;
    GXBegin(GX_QUADS, GX_VTXFMT0, (u16)4);
    // first corner, at pos
    x0 = pos->x;
    y0 = pos->y;
    GXPosition2f32(x0, y0);
    if (colors != 0) GXColor1u32(((const u32 *)colors)[0]);
    for (i = 0; i < texCoordCount; i++)
        GXTexCoord2f32(texCoords[i][0].x, texCoords[i][0].y);
    // second corner, one size.x to the right
    x0 = pos->x + size->x;
    y0 = pos->y;
    GXPosition2f32(x0, y0);
    if (colors != 0) GXColor1u32(((const u32 *)colors)[1]);
    for (i = 0; i < texCoordCount; i++)
        GXTexCoord2f32(texCoords[i][1].x, texCoords[i][1].y);
    // third corner, diagonally opposite the first
    GXPosition2f32(pos->x + size->x, pos->y + size->y);
    if (colors != 0) GXColor1u32(((const u32 *)colors)[3]);
    for (i = 0; i < texCoordCount; i++)
        GXTexCoord2f32(texCoords[i][3].x, texCoords[i][3].y);
    // fourth corner, one size.y up from the first
    x0 = pos->x;
    y0 = pos->y + size->y;
    GXPosition2f32(x0, y0);
    if (colors != 0) GXColor1u32(((const u32 *)colors)[2]);
    for (i = 0; i < texCoordCount; i++)
        GXTexCoord2f32(texCoords[i][2].x, texCoords[i][2].y);
}
#pragma scheduling reset
extern "C" void MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(void*, void*, u8);
#pragma use_lmw_stmw off
extern "C" void DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc(const nw4r::math::VEC2* pos, const nw4r::lyt::Size* size, u8 texCoordCount, const nw4r::math::VEC2 (*texCoords)[4], const nw4r::ut::Color* colors, u8 alpha) {
    /* Draw a quad, optionally multiplying each vertex color's alpha before forwarding. */
    u32 adjustedColors[4];
    adjustedColors[0] = 0xffffffff;
    adjustedColors[1] = 0xffffffff;
    adjustedColors[2] = 0xffffffff;
    adjustedColors[3] = 0xffffffff;
    if (colors != 0) {
        int i = 0;
        const u8* src = (const u8*)colors;
        u8* dst = (u8*)adjustedColors;
        u8 result[4];
        u8 color[4];
        while (i < 4) {
            color[0] = src[0];
            color[1] = src[1];
            color[2] = src[2];
            color[3] = src[3];
            MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(result, color, alpha);
            dst[0] = result[0];
            dst[1] = result[1];
            dst[2] = result[2];
            dst[3] = result[3];
            src += 4;
            dst += 4;
            ++i;
        }
    }
    u32 mask = (u32)(-(u32)colors | (u32)colors);
    mask = (u32)((s32)mask >> 31);
    const nw4r::ut::Color* outColors = (const nw4r::ut::Color*)((u32)adjustedColors & mask);
    DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5Color(pos, size, texCoordCount, texCoords, outColors);
}

extern "C" void GXSetTevOp(u8, u8);
#pragma push
#pragma processor 750
extern "C" void DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color(void *arg0, void *arg1, void *arg2)
{
  GXClearVtxDesc();
  GXSetVtxDesc((GXAttr) 9, (GXAttrType) 1);
  GXSetVtxAttrFmt((GXVtxFmt) 0, (GXAttr) 9, (GXCompCnt) 0, (GXCompType) 4, (u8) 0);
  GXSetNumChans((u32) 1);
  GXSetChanCtrl((u32) 4, (u32) 0, (u32) 0, (u32) 0, (u32) 0, (u32) 0, (u32) 2);
  u8 *color = (u8 *) arg2;
  u8 r = color[0];
  u8 g = color[1];
  u8 b = color[2];
  u8 a = color[3];
  u8 buf[4];
  buf[0] = r;
  buf[1] = g;
  buf[2] = b;
  buf[3] = a;
  GXSetChanMatColor_Internal((u32) 4, buf, b, g, r);
  GXSetNumTexGens((u8) 0);
  GXSetNumTevStages((u32) 1);
  GXSetNumIndStages((u32) 0);
  GXSetTevOrder((u8) 0, (u8) 0xFF, (u8) 0xFF, (u8) 4);
  GXSetTevOp((u8) 0, (u8) 4);
  GXSetTevDirect((u8) 0);
  GXSetTevSwapMode((u8) 0, (u32) 0, (u32) 0);
  GXSetTevSwapModeTable((u32) 0, (u32) 0, (u32) 1, (u32) 2, (u32) 3);
  GXSetAlphaCompare((u32) 7, (u8) 0, (u8) 0, (u32) 7, (u8) 0);
  GXSetBlendMode((u8) 1, (u8) 4, (u8) 5, (u8) 0xF);
  GXSetLineWidth((u8) 6, (u32) 0);
  GXBegin((GXPrimitive) 0xB0, (GXVtxFmt) 0, (u16) 5);
  volatile f32 *fifo = (volatile f32 *) 0xCC008000;
  f32 x0 = *((f32 *) arg0);
  f32 w = *((f32 *) arg1);
  *fifo = x0;
  f32 y0 = *((f32 *) (((u8 *) arg0) + 4));
  f32 x1 = (0, x0 + w);
  f32 h = *((f32 *) (((u8 *) arg1) + 4));
  *fifo = y0;
  f32 y1 = y0 + h;
  *fifo = y0;
  *fifo = x1;
  *fifo = y1;
  *fifo = x1;
  *fifo = x0;
  *fifo = y1;
  *fifo = x0;
  *fifo = y0;
}
#pragma pop
extern "C" void TPLBind(void*);
extern "C" void *TPLGet(void*, u32);
extern "C" void GXInitTexObj(void*, void*, u16, u16, u32, u32, u32, u32);
extern "C" void GXInitTexObjCI(void*, void*, u16, u16, u32, u32, u32, u32, u32);
extern "C" void GXInitTexObjLOD(void*, u32, u32, f32, f32, f32, u32, u32, u32);
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma dont_inline InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl
/* Initialize a GXTexObj from a TPL palette descriptor: bind the palette if its descriptor
 * array is still unrelocated, build the texture with or without a CLUT, enable mipmaps when
 * the header's minLOD and maxLOD differ, then apply the header's LOD/filter settings. */
extern "C" void InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl(void *texObj, void *palette, u32 textureId) {
    u8 *descriptor;
    u8 maxLod;
    u8 minLod;
    u32 lodDifference;
    u32 useMipmap;
    if (*(u32 *)((u8 *)palette + 8) < 0x80000000) {
        TPLBind(palette);
    }
    descriptor = (u8 *)TPLGet(palette, textureId);
    minLod = (*(u8 **)descriptor)[0x21];
    maxLod = (*(u8 **)descriptor)[0x22];
    lodDifference = ((u32)maxLod - (u32)minLod) | ((u32)minLod - (u32)maxLod);
    useMipmap = lodDifference >> 31;
    if (*(u32 *)(descriptor + 4) != 0) {
        u8 *textureHeader = *(u8 **)descriptor;
        GXInitTexObjCI(texObj, *(void **)(textureHeader + 8), *(u16 *)(textureHeader + 2), *(u16 *)textureHeader,
                       *(u32 *)(textureHeader + 4), *(u32 *)(textureHeader + 0xC), *(u32 *)(textureHeader + 0x10),
                       useMipmap, 0);
        ((void (*)(void *, u32))GXGetTexObjWidth)(texObj, *(u32 *)(descriptor + 4));
    } else {
        u8 *textureHeader = *(u8 **)descriptor;
        GXInitTexObj(texObj, *(void **)(textureHeader + 8), *(u16 *)(textureHeader + 2), *(u16 *)textureHeader,
                     *(u32 *)(textureHeader + 4), *(u32 *)(textureHeader + 0xC), *(u32 *)(textureHeader + 0x10),
                     useMipmap);
    }
    u8 *textureHeader = *(u8 **)descriptor;
    GXInitTexObjLOD(texObj, *(u32 *)(textureHeader + 0x14), *(u32 *)(textureHeader + 0x18),
                    (f32)textureHeader[0x21], (f32)textureHeader[0x22], *(f32 *)(textureHeader + 0x1C),
                    0, textureHeader[0x20], 0);
}
extern "C" void* __ct__Q34nw4r3lyt8DrawInfoFv(void* drawInfo) {
    /* nw4r::lyt::DrawInfo constructor: install the vtable, set the embedded 4x3 transform
       matrix (+0x4) to identity, zero the four offset/scale floats (+0x34..+0x40), set the
       three tint floats (+0x44..+0x4C) to 1.0, and clear the flag byte at +0x50. */
    extern char lbl_8031F618[];
    extern void memset(void*, int, unsigned int);
    extern void PSMTXIdentity(void*);
    u8* p = (u8*)drawInfo;
    f32 one = 1.0f;
    f32 zero = 0.0f;
    *(void**)p = lbl_8031F618;
    *(f32*)(p + 0x34) = zero;
    *(f32*)(p + 0x38) = zero;
    *(f32*)(p + 0x3C) = zero;
    *(f32*)(p + 0x40) = zero;
    *(f32*)(p + 0x44) = one;
    *(f32*)(p + 0x48) = one;
    *(f32*)(p + 0x4C) = one;
    memset(p + 0x50, 0, 1);
    PSMTXIdentity(p + 4);
    return drawInfo;
}

/* Deleting destructor (trivial dtor) for an object allocated from memory-ring source 3: when deleteFlag > 0, free the object with MemFreeRing(object, 3); always return the pointer. */ extern "C" s32 freeRingObjectIfDeleting(s32 self, s32 deleteFlag) {
    /* CodeWarrior deleting destructor for an object allocated from memory-ring source 3:
       when the object is being deleted, free its block with MemFreeRing(object, 3)
       (fn_80128668), then return the pointer. */
    extern s32 fn_80128668(void);
    if (self != 0 && deleteFlag > 0) ((void (*)(void *))fn_80128668)((void *)self);
    return self;
}

#pragma push
#pragma use_lmw_stmw off
/* Construct a layout Group: reset its child-pane list and other fields, copy in
 * the group resource, then look up each named child pane and link it into the
 * list. */
extern "C" void *__ct__Q36nw4hbm3lyt5GroupFPCQ46nw4hbm3lyt3res5GroupPQ36nw4hbm3lyt4Pane(void *self, const void *resource, void *pane) {
    #define GROUP_HEAD_OFF    0x10   /* list-head sentinel at self+0x10 */
    #define GROUP_DATA_OFF    0x18   /* copied resource data at self+0x18 */
    #define GROUP_DATA_SIZE   0x10
    #define CHILD_COUNT_OFF   0x18   /* u16 count of child pane names in the resource */
    #define CHILD_NAMES_OFF   0x1C
    #define CHILD_NAME_STEP   0x10
    #define CHILD_NODE_SIZE   0xC

    GroupLayout *group = (GroupLayout *)self;
    register u32 *listHead = (u32 *)((u8 *)self + GROUP_HEAD_OFF);
    register void *childNode;
    register s32 nameOffset;
    register const u8 *childNames;
    register s32 childIndex;
    ((volatile u32 *)listHead)[0] = 0;
    ((volatile u32 *)listHead)[1] = 0;
    group->vtable = lbl_8031F628;
    group->unk4 = 0;
    group->unk8 = 0;
    group->children.count = 0;
    *(volatile u32 **)&group->children.first = listHead;
    *(volatile u32 **)&group->children.last = listHead;
    *(volatile u8 *)((u8 *)self + 0x28) = 0;
    memcpy((u8 *)self + GROUP_DATA_OFF, (const u8 *)resource + 8, GROUP_DATA_SIZE);

    childNames = (const u8 *)resource + CHILD_NAMES_OFF;
    childIndex = 0;
    nameOffset = 0;
    while (childIndex < (s32)*(const u16 *)((const u8 *)resource + CHILD_COUNT_OFF)) {
        void *childPane = ((GroupPaneDispatch_800D58C4 *)pane)->GetResource(childNames + nameOffset, 1);
        if (childPane != 0) {
            s32 nodeAddr = MEMAllocFromAllocator(sHbmTextAllocator, CHILD_NODE_SIZE);
            if (nodeAddr != 0) {
                childNode = (void *)nodeAddr;
                if (nodeAddr != 0) {
                    *(u32 *)childNode = 0;
                    *(u32 *)((u8 *)childNode + 4) = 0;
                }
                *(void **)((u8 *)childNode + 8) = childPane;
                register void *insertPoint = &group->children.first;
                void *insertSlot;
                if (nodeAddr == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6E8, 0x233, lbl_8031F6C4);
                insertSlot = insertPoint;
                Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(&group->children, &insertSlot, childNode);
            }
        }
        nameOffset += CHILD_NAME_STEP;
        childIndex += 1;
    }
    return self;

    #undef GROUP_HEAD_OFF
    #undef GROUP_DATA_OFF
    #undef GROUP_DATA_SIZE
    #undef CHILD_COUNT_OFF
    #undef CHILD_NAMES_OFF
    #undef CHILD_NAME_STEP
    #undef CHILD_NODE_SIZE
}
#pragma pop
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, s32);
// Iterate by reference into single-member structs (see fn_800DB098): MWCC keeps
// the node/end pair in the top callee-saved registers this way.
#pragma push
#pragma opt_common_subs off
extern "C" void* __dt__Q36nw4hbm3lyt5GroupFv(void* self, s32 deleteMode) {
    extern const char lbl_8031E764[];
    extern const char lbl_8031E740[];
    extern const char lbl_8031F718[];
    extern const char lbl_8031F6F4[];
    /* nw4hbm::lyt::Group destructor: reset the group's vtable, unlink and free
       every child-pane link node in its list, destruct the base LinkListImpl,
       and free the group itself when deleteMode > 0. */
    GroupLayout* group = (GroupLayout*)self;
    struct { GroupListNode *v; } nodeH;
    struct { GroupListNode *v; } endH;
    GroupListNode *&node = nodeH.v;
    GroupListNode *&end = endH.v;
    GroupListNode* current;
    if (group != 0) {
        nodeH.v = group->children.first;
        endH.v = (GroupListNode*)&group->children.first;
        group->vtable = lbl_8031F628;
        while (node != end) {
            current = node;
            void* slot;
            node = node->next;
            slot = current;
            Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(&group->children, &slot);
            if (current == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E764, 0x23D, lbl_8031E740);
            if (current == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F718, 0x193, lbl_8031F6F4);
            MEMFreeToAllocator(sHbmTextAllocator, current);
        }
        if (&group->children != 0)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(&group->children, 0);
        if (0 < deleteMode)
            ((void (*)(void*))fn_80128668)(self);
    }
    return self;
}
#pragma pop
#pragma push
#pragma opt_common_subs off
/* nw4hbm::lyt::GroupContainer destructor: unlink and Destroy each group in the list
 * (freeing each unowned group's allocation 4 bytes before the object), destruct the
 * base LinkListImpl, and free the container itself when deleteMode > 0. */
extern "C" void* __dt__Q36nw4hbm3lyt14GroupContainerFv(void* self, s32 deleteMode) {
    extern const char lbl_8031F6B8[];
    extern const char lbl_8031F694[];
    extern const char lbl_8031F688[];
    extern const char lbl_8031F664[];
    struct GroupDispatch { virtual void Destroy(s32); };
    struct GroupObject : GroupDispatch, GroupListNode {};
    GroupList* container = (GroupList*)self;
    struct { GroupListNode *v; } cursorH;
    struct { GroupListNode *v; } sentinelH;
    GroupListNode *&cursor = cursorH.v;
    GroupListNode *&sentinel = sentinelH.v;
    GroupListNode* group;
    if (self != 0) {
        cursorH.v = container->first;
        sentinelH.v = (GroupListNode*)&container->first;
        while (cursor != sentinel) {
            group = cursor;
            void* slot;
            cursor = cursor->next;
            slot = group;
            Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(container, &slot);
            if (group == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6B8, 0x23D, lbl_8031F694);
            if (*(u8*)((char*)group + 0x24) == 0) {
                if (group == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6B8, 0x23D, lbl_8031F694);
                static_cast<GroupObject&>(*group).Destroy(-1);
                if (group == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6B8, 0x23D, lbl_8031F694);
                char* block = (char*)group - 4;
                if (block == 0)
                    Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F688, 0x193, lbl_8031F664);
                MEMFreeToAllocator(sHbmTextAllocator, block);
            }
        }
        if (container != 0)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(container, 0);
        if (deleteMode > 0)
            ((s32 (*)(void*))fn_80128668)(self);
    }
    return self;
}
#pragma pop

extern "C" void AppendGroup__Q36nw4hbm3lyt14GroupContainerFPQ36nw4hbm3lyt5Group(void* groupContainer, void* group) {
    // nw4hbm::lyt::GroupContainer::AppendGroup(Group*): append a Group to this
    // container's intrusive group list (the ut::detail::LinkListImpl at +0x0),
    // inserting at its end() sentinel (+0x4). The node linked in is the Group's
    // own link node at +0x4.
    extern const char lbl_8031F658[]; /* "LinkList.h" */
    extern const char lbl_8031F634[]; /* "NW4HBM:Pointer must not be NULL (p)" */
    register void* endIter;
    void* iterSlot;

    endIter = (char*)groupContainer + 4;
    if (!group) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F658, 0x233, lbl_8031F634);
    }
    iterSlot = endIter;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(groupContainer, &iterSlot, (char*)group + 4);
}

extern "C" void* FindGroupByName__Q36nw4hbm3lyt14GroupContainerFPCc(void* container, const char* name) {
    extern const char lbl_8031F6B8[];
    extern const char lbl_8031F694[];
    extern const char lbl_8031F688[];
    extern const char lbl_8031F664[];
    /* Walk the container's circular group list (head at +4 is the sentinel) and
     * return the child group whose 16-byte name matches, or 0 if none does. */
    u8* base = (u8*)container;
    struct { void *node; } cursor;
    cursor.node = *(void**)(base + 4);
    void *&node = cursor.node;
    struct { void *end; } sentinel;
    sentinel.end = base + 4;
    void *&end = sentinel.end;
    while (node != end) {
        if (node == 0)
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6B8, 0x23D, lbl_8031F694);
        if (((int (*)(const char*, const char*))resNameEquals)((const char*)node + 0x14, name)) {
            if (node == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F6B8, 0x23D, lbl_8031F694);
            void* group = (u8*)node - 4;
            if (group == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F688, 0x193, lbl_8031F664);
            return group;
        }
        node = *(void**)node;
    }
    return 0;
}

extern "C" void fn_800D6CA0(s32, s32);
/* ut::DynamicCast: the target type info is taken before the virtual GetRuntimeTypeInfo call. */
static inline u8 *DynCast_800D77DC(u8 *obj) {
    StateNode_800D6CA0 *typeInfo = (StateNode_800D6CA0 *)&gSentinelStateNode;
    bool derived;
    StateNode_800D6CA0 *t = (StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    while (t) {
        if (t == typeInfo) { derived = true; goto done; }
        t = t->next;
    }
    derived = false;
done:
    return derived ? obj : 0;
}
/* Child-list iterator (ut::LinkList style): node pointer wrapped in a struct. */
struct ChildIter_800D77DC { StateNode_800D6CA0 *node; };
static inline ChildIter_800D77DC ChildBegin_800D77DC(u8 *self) {
    ChildIter_800D77DC it; it.node = ((StateNode_800D6CA0 *)(self + 0x14))->next; return it;
}
static inline ChildIter_800D77DC ChildEnd_800D77DC(u8 *self) {
    ChildIter_800D77DC it; it.node = (StateNode_800D6CA0 *)(self + 0x14); return it;
}
static inline u8 *ChildPane_800D77DC(const ChildIter_800D77DC &it) {
    if (!it.node) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
    u8 *p = (u8 *)it.node - 4;
    if (!p) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E92C, 0x193, lbl_8031E908);
    return p;
}
static inline bool ChildNotEqual_800D77DC(const ChildIter_800D77DC &a, const ChildIter_800D77DC &b) { return a.node != b.node; }
static inline void ChildNext_800D77DC(ChildIter_800D77DC &it) { it.node = it.node->next; }
/* Inline levels of the recursive tag-processor walk (fn_800D6CA0), as the recursion is expanded in fn_800D6CA0/fn_800D77DC. */
static inline void SetTagProcessorCall_800D77DC(u8 *child, s32 arg1) { fn_800D6CA0((s32)child, arg1); }
static inline void SetTagProcessorLevel3_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it)) {
        SetTagProcessorCall_800D77DC(ChildPane_800D77DC(it), arg1);
    }
}
static inline void SetTagProcessorLevel2_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it)) {
        SetTagProcessorLevel3_800D77DC(ChildPane_800D77DC(it), arg1);
    }
}
static inline void SetTagProcessorLevel1_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it)) {
        SetTagProcessorLevel2_800D77DC(ChildPane_800D77DC(it), arg1);
    }
}

static inline void SetTagProcessorChild_800D6CA0(u8 *child, s32 arg1) { fn_800D6CA0((s32)child, arg1); }
/* SetTagProcessorImpl: set the tag processor on a text-box pane, then recurse into its children. */
static inline void SetTagProcessorImpl_800D6CA0(u8 *pane, s32 arg1) {
    u8 *self = pane;
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it)) {
        SetTagProcessorChild_800D6CA0(ChildPane_800D77DC(it), arg1);
    }
}
#pragma push
#pragma inline_depth(5)
extern "C" void fn_800D6CA0(s32 arg0, s32 arg1) {
    u8 *self = (u8 *)arg0;
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it1 = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it1, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it1)) {
        u8 *p1 = ChildPane_800D77DC(it1);
        if (u8 *cast = DynCast_800D77DC(p1)) *(s32 *)(cast + 0xF4) = arg1;
        for (ChildIter_800D77DC it2 = ChildBegin_800D77DC(p1); ChildNotEqual_800D77DC(it2, ChildEnd_800D77DC(p1)); ChildNext_800D77DC(it2)) {
            u8 *p2 = ChildPane_800D77DC(it2);
            if (u8 *cast = DynCast_800D77DC(p2)) *(s32 *)(cast + 0xF4) = arg1;
            ChildIter_800D77DC it3 = ChildBegin_800D77DC(p2);
            ChildIter_800D77DC end3 = ChildEnd_800D77DC(p2);
            for (; ChildNotEqual_800D77DC(it3, end3); ChildNext_800D77DC(it3)) {
                fn_800D6CA0((s32)ChildPane_800D77DC(it3), arg1);
            }
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
extern "C" volatile long long fn_800D6EEC(void *arg0)
{
  extern char lbl_8031F868[];
  volatile u8 *p = (volatile u8 *) arg0;
  f32 f = 0.0f;
  register u32 zero = 0;
  register void *list = (void *) (p + 8);
  register void *vtable = lbl_8031F868;
  *((volatile u32 *) (p + 8)) = zero;
  *((u32 *) (p + 0xC)) = zero;
  *((void * volatile *) p) = vtable;
  *((volatile u32 *) (p + 4)) = zero;
  *((volatile u32 *) (p + 0x10)) = zero;
  *((void * volatile *) (p + 8)) = list;
  *((void * volatile *) (p + 0xC)) = list;
  *((u32 *) (p + 0x14)) = zero;
  *((volatile f32 *) (p + 0x18)) = 0.0f;
  *((volatile f32 *) (p + 0x1C)) = f;
  *((volatile u8 *) (p + 0x20)) = zero;
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma opt_common_subs off
extern "C" void *__dt__Q36nw4hbm3lyt6LayoutFv(void *self, s32 deleteSelf) {
    /* nw4hbm::lyt::Layout::~Layout(): swap in the dead vtable, destroy the group
       container and (non-shared) resource, then walk the node list erasing and
       freeing each layout node before tearing down the list; if the object is a
       delete target, run the final deallocation step. */
    extern char lbl_8031F868[];
    extern const char lbl_8031F920[];
    extern const char lbl_8031F8FC[];
    extern const char lbl_8031F8F0[];
    extern const char lbl_8031F8CC[];
    struct LayoutFields { u32 vtable; GroupList link; };
    struct ResourceDispatch { virtual void Destroy(s32); };
    struct LayoutNodeDispatch { virtual void Destroy(s32); };
    struct LayoutObject : LayoutNodeDispatch, GroupListNode {};
    LayoutFields *layout = (LayoutFields *)self;
    struct { GroupListNode *v; } nodeH;
    struct { GroupListNode *v; } endH;
    GroupListNode *&node = nodeH.v;
    GroupListNode *&end = endH.v;
    GroupListNode *current;
    if (layout != 0) {
        void *container = *(void **)((u8 *)layout + 0x14);
        layout->vtable = (u32)lbl_8031F868;
        if (container != 0) {
            __dt__Q36nw4hbm3lyt14GroupContainerFv(container, -1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)((u8 *)layout + 0x14));
        }
        void *resource = *(void **)((u8 *)layout + 0x10);
        if (resource != 0 && *(u8 *)((u8 *)resource + 0xD0) == 0) {
            ((ResourceDispatch *)resource)->Destroy(-1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void **)((u8 *)layout + 0x10));
        }
        nodeH.v = layout->link.first;
        endH.v = (GroupListNode *)&layout->link.first;
        while (node != end) {
            current = node;
            void *slot;
            node = node->next;
            slot = current;
            Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(&layout->link, &slot);
            if (current == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F920, 0x23D, lbl_8031F8FC);
            static_cast<LayoutObject &>(*current).Destroy(-1);
            if (current == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F920, 0x23D, lbl_8031F8FC);
            char *p = (char *)current - 4;
            if (p == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F8F0, 0x193, lbl_8031F8CC);
            MEMFreeToAllocator(sHbmTextAllocator, p);
        }
        if (&layout->link != 0)
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(&layout->link, 0);
        if (deleteSelf > 0)
            ((void (*)(void *))fn_80128668)(self);
    }
    return self;
}
#pragma pop

extern "C" void *BuildPaneObj__Q36nw4hbm3lyt6LayoutFlPCvRCQ36nw4hbm3lyt11ResBlockSet(u32, const void *, const ResBlockSetTmp *);
extern "C" void AppendChild__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt4Pane(void *, void *);
extern "C" void AppendGroup__Q36nw4hbm3lyt14GroupContainerFPQ36nw4hbm3lyt5Group(void *, void *);
extern "C" void *__ct__Q36nw4hbm3lyt5GroupFPCQ46nw4hbm3lyt3res5GroupPQ36nw4hbm3lyt4Pane(void *, const void *, void *);
#pragma push
#pragma dont_inline on
s32 nw4hbm::lyt::Layout::Build(const void *arg1, nw4hbm::lyt::ResourceAccessor *arg2) {
    const char *msg = lbl_8031F728;
    void *pane, *currentParent, *lastPane;
    s32 groupCreated;
    s32 depth;
    const u8 *block;
    s32 count;
    ResBlockSetTmp blockSet;
    void *container, *rootPane, *groupResult;
    u16 size;
    u32 tag;
    if (sHbmTextAllocator == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(msg, 0xAB, msg + 0x10);
    if (arg1 == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(msg, 0xAC, msg + 0x40);
    if (isValidLayoutResourceHeader((void *)arg1, 0x524C5954) == 0)
        return 0;
    size = *(const u16 *)((const u8 *)arg1 + 6);
    if (size != 8)
        Panic__Q26nw4hbm2dbFPCciPCce(msg, 0xBB, msg + 0x6C,
            (u8)(size >> 8), (u8)size, 0, 8);
    blockSet.a = 0;
    blockSet.b = 0;
    blockSet.c = 0;
    blockSet.d = (u32)arg2;
    currentParent = 0;
    lastPane = 0;
    groupCreated = 0;
    depth = 0;
    count = 0;
    block = (const u8 *)arg1 + *(const u16 *)((const u8 *)arg1 + 0xC);
    while (count < *(const u16 *)((const u8 *)arg1 + 0xE)) {
        tag = *(const u32 *)block;
        switch (tag) {
        case 0x6C797431:
            *(u8 *)((u8 *)this + 0x20) = (*(const u8 *)(block + 8) != 0);
            *(f32 *)((u8 *)this + 0x18) = *(const f32 *)(block + 0xC);
            *(f32 *)((u8 *)this + 0x1C) = *(const f32 *)(block + 0x10);
            break;
        case 0x74786C31: blockSet.a = (u32)block; break;
        case 0x666E6C31: blockSet.b = (u32)block; break;
        case 0x6D617431: blockSet.c = (u32)block; break;
        case 0x776E6431:
        case 0x74787431:
        case 0x70696331:
        case 0x70616E31:
        case 0x626E6431:
            pane = BuildPaneObj__Q36nw4hbm3lyt6LayoutFlPCvRCQ36nw4hbm3lyt11ResBlockSet(
                tag, block, &blockSet);
            if (pane != 0) {
                if (*(void **)((u8 *)this + 0x10) == 0)
                    *(void **)((u8 *)this + 0x10) = pane;
                if (currentParent != 0)
                    AppendChild__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt4Pane(currentParent, pane);
                lastPane = pane;
            }
            break;
        case 0x70617331:
            if (lastPane == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(msg, 0xF9, msg + 0x9C);
            currentParent = lastPane;
            break;
        case 0x70616531:
            lastPane = currentParent;
            currentParent = *(void **)((u8 *)currentParent + 0xC);
            break;
        case 0x67727031:
            if (groupCreated == 0) {
                groupCreated = 1;
                container = (void *)MEMAllocFromAllocator(sHbmTextAllocator, 0xC);
                if (container != 0) {
                    if (container != 0) {
                        *(void **)((u8 *)container + 4) = 0;
                        *(void **)((u8 *)container + 8) = 0;
                        *(void **)container = 0;
                        *(void **)((u8 *)container + 4) = (u8 *)container + 4;
                        *(void **)((u8 *)container + 8) = (u8 *)container + 4;
                    }
                } else {
                    Warning__Q26nw4hbm2dbFPCciPCce(msg, 0x2F, msg + 0xC8);
                    container = 0;
                }
                *(void **)((u8 *)this + 0x14) = container;
            } else if (*(void **)((u8 *)this + 0x14) != 0 && depth == 1) {
                rootPane = *(void **)((u8 *)this + 0x10);
                pane = (void *)MEMAllocFromAllocator(sHbmTextAllocator, 0x2C);
                if (pane != 0) {
                    groupResult = pane;
                    if (pane != 0) {
                        groupResult = __ct__Q36nw4hbm3lyt5GroupFPCQ46nw4hbm3lyt3res5GroupPQ36nw4hbm3lyt4Pane(
                            pane, block, rootPane);
                    }
                } else {
                    groupResult = 0;
                }
                if (groupResult != 0)
                    AppendGroup__Q36nw4hbm3lyt14GroupContainerFPQ36nw4hbm3lyt5Group(
                        *(void **)((u8 *)this + 0x14), groupResult);
            }
            break;
        case 0x67727331: depth += 1; break;
        case 0x67726531: depth -= 1; break;
        }
        ++count;
        block += *(const u32 *)(block + 4);
    }
    return 1;
}
#pragma pop
struct LLHead { char pad[4]; void *list; void *term; };
extern "C" void *CreateAnimTransform__Q36nw4hbm3lyt6LayoutFPCvPQ36nw4hbm3lyt16ResourceAccessor(void * __restrict self, const void *resource, void *accessor) {
    struct Link {
        char pad[4];
        void *list;
        void *term;
        void *endAddr() { return &term; }
        void *listAddr() { return &list; }
    };
    extern const char lbl_8031F8C0[];
    extern const char lbl_8031F89C[];
    const char *msg=lbl_8031F728;
    void *result=0;
    int i;
    char *block;
    if (sHbmTextAllocator==0) Panic__Q26nw4hbm2dbFPCciPCce(msg,0x127,msg+0x10);
    if (resource==0) Panic__Q26nw4hbm2dbFPCciPCce(msg,0x128,msg+0xDC);
    if (checkLayoutResourceFormat((void *)resource)==0) return 0;
    unsigned short count=*(unsigned short *)((char *)resource+6);
    if (count!=8) Panic__Q26nw4hbm2dbFPCciPCce(msg,0x137,msg+0x6C,count>>8,count&0xFF,0,8);
    block=(char *)resource+*(unsigned short *)((char *)resource+0xC);
    for (i=0; i<*(unsigned short *)((char *)resource+0xE); i++) {
        switch (*(int *)block) {
        case 0x70616931: {
            if (result!=0) Panic__Q26nw4hbm2dbFPCciPCce(msg,0x141,msg+0x108);
            int tag=*(int *)resource;
            switch(tag) {
            case 0x524C5450: case 0x524C4D43: case 0x524C414E: case 0x524C5041:
            case 0x524C5643: case 0x524C5453: case 0x524C5649: {
                void *obj=(void *)MEMAllocFromAllocator(sHbmTextAllocator,0x20);
                if (obj) obj=(void *)constructAnimTransformBasic();
                else { Warning__Q26nw4hbm2dbFPCciPCce(msg,0x2F,msg+0xC8); obj=0; }
                if (obj) {
                    ((void (*)(void *,void *,void *))(*(void ***)obj)[3])(obj,block,accessor);
                    result=obj;
                }
                break;
            }
            }
            if (result) {
                Link *l=(Link *)self;
                void *it=l->endAddr();
                if (result==0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F8C0,0x233,lbl_8031F89C);
                Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(l->listAddr(),(void **)&it,(char *)result+4);
            }
            break;
        }
        }
        block+=*(int *)(block+4);
    }
    return result;
}
#pragma dont_inline reset
extern "C" void fn_800D7698(void *holder, int value) {
    // Forward a request (value, flag=1) to virtual slot 0x44 of the layout interface object held at holder+0x10, if one exists.
    struct LayoutIf {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void forward(int, int);
    };
    LayoutIf* target = *(LayoutIf**)((char*)holder + 0x10);
    if (target) target->forward(value, 1);
}

extern "C" void fn_800D76BC(void *holder, int value) {
    // Forward a request (value, flag=1) to virtual slot 0x48 of the interface object held at holder+0x10, if one exists.
    struct LayoutIf {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void forward(int, int);
    };
    LayoutIf* target = *(LayoutIf**)((char*)holder + 0x10);
    if (target) target->forward(value, 1);
}

extern "C" void fn_800D76E0(void *layoutObject) {
    // Forward a zero argument to virtual slot 6 (0x18) of the layout interface object.
    struct LayoutIf {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void invoke(int);
    };
    ((LayoutIf *)layoutObject)->invoke(0);
}

extern "C" void fn_800D76F4(void *holder, int valueA, int valueB) {
    // Forward a three-argument request (values, flag=1) to virtual slot 0x58 of the layout interface object held at holder+0x10, if one exists.
    struct LayoutIf {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8();
        virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17();
        virtual void v18(); virtual void v19();
        virtual void forward(int, int, int);
    };
    LayoutIf* target = *(LayoutIf**)((char*)holder + 0x10);
    if (target) target->forward(valueA, valueB, 1);
}

extern "C" void fn_800D7718(void *holder) {
    // Invoke virtual slot 0x10 on the layout interface object held at holder+0x10, if one exists.
    struct LayoutIf {
        virtual void v0();
        virtual void v1();
        virtual void invoke();
    };
    LayoutIf* target = *(LayoutIf**)((char*)holder + 0x10);
    if (target) target->invoke();
}

extern "C" void fn_800D7738(void *holder) {
    /* Invoke virtual slot 0x14 on the layout interface object held at holder+0x10, if any. */
    struct LayoutIf {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void invoke();
    };
    LayoutIf *target = *(LayoutIf **)((char *)holder + 0x10);
    if (target != 0) target->invoke();
}

extern "C" void fn_800D7758(void *holder) {
    /* Invoke the layout interface's virtual slot 0x1C on the object held at holder+0x10, if any. */
    class LayoutIf {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void invoke();
    };
    LayoutIf *target = *(LayoutIf **)((char *)holder + 0x10);
    if (target != 0) target->invoke();
}

extern "C" void GetLayoutRect__Q34nw4r3lyt6LayoutCFv(void *pOut, void *self)
{
  register u8 *p = (u8 *) self;
  extern f32 lbl_80560E84;
  extern f32 lbl_80560E80;
  if (p[0x20] == 1)
  {
    f32 h = *((f32 *) (&p[0x1C]));
    f32 w = *((f32 *) (&p[0x18]));
    f32 negH = -h;
    f32 s = lbl_80560E84;
    f32 negW = -w;
    f32 left = negW * s;
    f32 top = h * s;
    f32 right = s * w;
    f32 bottom = negH * s;
    *((f32 *) (&((u8 *) pOut)[8])) = right;
    *((f32 *) (&((u8 *) pOut)[4])) = top;
    *((f32 *) (&((u8 *) pOut)[0])) = left;
    *((f32 *) (&((u8 *) pOut)[0xC])) = bottom;
  }
  else
  {
    f32 z = lbl_80560E80;
    f32 w = *((f32 *) (&p[0x18]));
    f32 h = *((f32 *) (&p[0x1C]));
    *((f32 *) (&((u8 *) pOut)[0])) = z;
    *((f32 *) (&((u8 *) pOut)[4])) = z;
    *((f32 *) (&((u8 *) pOut)[8])) = w;
    *((f32 *) (&((u8 *) pOut)[0xC])) = h;
  }
}

extern "C" void fn_800D6CA0(s32, s32);
#pragma push
#pragma inline_depth(6)
static inline u8 *DynCastV2_800D77DC(u8 *obj) {
    StateNode_800D6CA0 *typeInfo = (StateNode_800D6CA0 *)&gSentinelStateNode;
    bool derived;
    StateNode_800D6CA0 *t = (StateNode_800D6CA0 *)((StateObject_800D6CA0 *)obj)->v1();
    while (t) {
        if (t == typeInfo) { derived = true; goto done; }
        t = t->next;
    }
    derived = false;
done:
    return derived ? obj : 0;
}
struct ChildIterV2_800D77DC { StateNode_800D6CA0 *node; };
static inline ChildIterV2_800D77DC ChildBeginV2_800D77DC(u8 *self) {
    ChildIterV2_800D77DC it; it.node = ((StateNode_800D6CA0 *)(self + 0x14))->next; return it;
}
static inline ChildIterV2_800D77DC ChildEndV2_800D77DC(u8 *self) {
    ChildIterV2_800D77DC it; it.node = (StateNode_800D6CA0 *)(self + 0x14); return it;
}
static inline u8 *ChildPaneV2_800D77DC(const ChildIterV2_800D77DC &it) {
    if (!it.node) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
    u8 *p = (u8 *)it.node - 4;
    if (!p) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E92C, 0x193, lbl_8031E908);
    return p;
}
static inline bool ChildNotEqualV2_800D77DC(const ChildIterV2_800D77DC &a, const ChildIterV2_800D77DC &b) { return a.node != b.node; }
static inline void ChildNextV2_800D77DC(ChildIterV2_800D77DC &it) { it.node = it.node->next; }
static inline void SetTagProcessorCallV2_800D77DC(u8 *child, s32 arg1) { fn_800D6CA0((s32)child, arg1); }
static inline void SetTagProcessorLevel3V2_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCastV2_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIterV2_800D77DC it = ChildBeginV2_800D77DC(self); ChildNotEqualV2_800D77DC(it, ChildEndV2_800D77DC(self)); ChildNextV2_800D77DC(it)) {
        SetTagProcessorCallV2_800D77DC(ChildPaneV2_800D77DC(it), arg1);
    }
}
static inline void SetTagProcessorLevel2V2_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCastV2_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIterV2_800D77DC it = ChildBeginV2_800D77DC(self); ChildNotEqualV2_800D77DC(it, ChildEndV2_800D77DC(self)); ChildNextV2_800D77DC(it)) {
        SetTagProcessorLevel3V2_800D77DC(ChildPaneV2_800D77DC(it), arg1);
    }
}
static inline void SetTagProcessorLevel1V2_800D77DC(u8 *self, s32 arg1) {
    if (u8 *cast = DynCastV2_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIterV2_800D77DC it = ChildBeginV2_800D77DC(self); ChildNotEqualV2_800D77DC(it, ChildEndV2_800D77DC(self)); ChildNextV2_800D77DC(it)) {
        SetTagProcessorLevel2V2_800D77DC(ChildPaneV2_800D77DC(it), arg1);
    }
}
#pragma push
extern "C" void fn_800D77DC(void* arg0, s32 arg1, void*) {
    u8 *self = *(u8 **)((u8 *)arg0 + 0x10);
    if (u8 *cast = DynCast_800D77DC(self)) *(s32 *)(cast + 0xF4) = arg1;
    for (ChildIter_800D77DC it1 = ChildBegin_800D77DC(self); ChildNotEqual_800D77DC(it1, ChildEnd_800D77DC(self)); ChildNext_800D77DC(it1)) {
        u8 *p1 = ChildPane_800D77DC(it1);
        if (u8 *cast = DynCast_800D77DC(p1)) *(s32 *)(cast + 0xF4) = arg1;
        for (ChildIter_800D77DC it2 = ChildBegin_800D77DC(p1); ChildNotEqual_800D77DC(it2, ChildEnd_800D77DC(p1)); ChildNext_800D77DC(it2)) {
            u8 *p2 = ChildPane_800D77DC(it2);
            if (u8 *cast = DynCast_800D77DC(p2)) *(s32 *)(cast + 0xF4) = arg1;
            ChildIter_800D77DC it3 = ChildBegin_800D77DC(p2);
            ChildIter_800D77DC end3 = ChildEnd_800D77DC(p2);
            for (; ChildNotEqual_800D77DC(it3, end3); ChildNext_800D77DC(it3)) {
                fn_800D6CA0((s32)ChildPane_800D77DC(it3), arg1);
            }
        }
    }
}
#pragma pop
extern "C" void* __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(void*, const void*);
extern "C" void* __ct__Q36nw4hbm3lyt7PictureFPCQ46nw4hbm3lyt3res7PictureRCQ36nw4hbm3lyt11ResBlockSet(void*, const void*, const void*);
extern "C" void* __ct__Q36nw4hbm3lyt7TextBoxFPCQ46nw4hbm3lyt3res7TextBoxRCQ36nw4hbm3lyt11ResBlockSet(void*, const void*, const void*);
extern "C" void* __ct__Q36nw4hbm3lyt6WindowFPCQ46nw4hbm3lyt3res6WindowRCQ36nw4hbm3lyt11ResBlockSet(void*, const void*, const void*);
extern "C" void* constructBounding(void*, const void*, const void*);
extern "C" const char lbl_8031F728[];
extern "C" const char lbl_8031F854[];
extern "C" void* BuildPaneObj__Q36nw4hbm3lyt6LayoutFlPCvRCQ36nw4hbm3lyt11ResBlockSet(u32 kind, const void* pane, const ResBlockSetTmp* set) {
    void* obj;
    switch (kind) {
    case 0x70616E31:
        obj = (void*)MEMAllocFromAllocator(sHbmTextAllocator, 0xD4);
        if (obj) return new (obj) nw4hbm::lyt::Pane((const nw4hbm::lyt::res::Pane*)pane);
        return 0;
    case 0x70696331: {
        ResBlockSetTmp tmp = *set;
        obj = (void*)MEMAllocFromAllocator(sHbmTextAllocator, 0xEC);
        if (obj) return new (obj) nw4hbm::lyt::Picture((const nw4hbm::lyt::res::Picture*)pane, *(const nw4hbm::lyt::ResBlockSet*)&tmp);
        return 0;
    }
    case 0x74787431: {
        ResBlockSetTmp tmp = *set;
        obj = (void*)MEMAllocFromAllocator(sHbmTextAllocator, 0x100);
        if (obj) return new (obj) nw4hbm::lyt::TextBox((const nw4hbm::lyt::res::TextBox*)pane, *(const nw4hbm::lyt::ResBlockSet*)&tmp);
        return 0;
    }
    case 0x776E6431: {
        ResBlockSetTmp tmp = *set;
        obj = (void*)MEMAllocFromAllocator(sHbmTextAllocator, 0x104);
        if (obj) return new (obj) nw4hbm::lyt::Window((const nw4hbm::lyt::res::Window*)pane, *(const nw4hbm::lyt::ResBlockSet*)&tmp);
        return 0;
    }
    case 0x626E6431: {
        ResBlockSetTmp tmp = *set;
        obj = (void*)MEMAllocFromAllocator(sHbmTextAllocator, 0xD4);
        if (!obj) return 0;
        return constructBounding(obj, pane, &tmp);
    }
    default:
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F728, 0x1F7, lbl_8031F854);
        return 0;
    }
}
#pragma scheduling reset

#pragma push
#pragma scheduling invalid_target
extern "C" void fn_800D7C54(int *arg0, s32 arg1) {
    volatile f32 *in = (volatile f32 *)arg1;
    f32 angle = in[2];
    volatile f32 offsets[2];
    offsets[0] = lbl_80560E88;
    offsets[1] = lbl_80560E88;
    f32 c = CosFIdx__Q24nw4r4mathFf(lbl_80560E8C * angle);
    f32 angle2 = in[2];
    f32 s = SinFIdx__Q24nw4r4mathFf(lbl_80560E8C * angle2);
    f32 x = in[3];
    f32 negS = -s;
    f32 sinX = s * x;
    f32 zero = lbl_80560E90;
    f32 cosX = c * x;
    f32 z = in[4];
    f32 negOffsetX = -offsets[0];
    f32 negOffsetY = -offsets[1];
    f32 sinZ = negS * z;
    f32 tx = in[0];
    f32 cosZ = c * z;
    f32 ty = in[1];
    f32 tx0 = tx + offsets[0];
    f32 ty0 = ty + offsets[1];
    f32 tx1 = tx0 + cosX * negOffsetX;
    f32 ty1 = ty0 + sinX * negOffsetX;
    f32 tx2 = tx1 + sinZ * negOffsetY;
    f32 ty2 = ty1 + cosZ * negOffsetY;

    ((f32 *)arg0)[0] = cosX;
    ((f32 *)arg0)[1] = sinZ;
    ((f32 *)arg0)[2] = zero;
    ((f32 *)arg0)[4] = sinX;
    ((f32 *)arg0)[5] = cosZ;
    ((f32 *)arg0)[6] = zero;
    ((f32 *)arg0)[3] = tx2;
    ((f32 *)arg0)[7] = ty2;
    ((f32 *)arg0)[8] = zero;
    ((f32 *)arg0)[9] = zero;
    ((f32 *)arg0)[10] = lbl_80560E94;
    ((f32 *)arg0)[11] = zero;
}
#pragma pop

extern "C" void GXSetIndTexMtx(f32*, s8);
extern "C" f32 lbl_80560E88;
extern "C" f32 lbl_80560E94;
extern "C" f32 lbl_80560E98;
#pragma push
/* Set an indirect (bump-mapping) texture matrix: first scale the six elements so every
 * |component| falls in [0.5, 1.0), tracking the power-of-two applied as a signed exponent,
 * then forward the matrix and exponent to GXSetIndTexMtx for the given matrix id. */
/* Scales a 2x3 indirect texture matrix into [0.5,1) and forwards it with a power-of-two exponent to GXSetIndTexMtx. */ extern "C" void setIndirectTextureMatrix(void* mtxId, const f32* srcMtx) {
    s8 scaleExp=0;
    f32 m0=srcMtx[0], m1=srcMtx[1], m2=srcMtx[2], m3=srcMtx[3], m4=srcMtx[4], m5=srcMtx[5];
    f32 a0=__fabsf(m0), a1=__fabsf(m1), a2=__fabsf(m2), a3=__fabsf(m3), a4=__fabsf(m4), a5=__fabsf(m5);
    if (a0 >= 1.0f || a1 >= 1.0f || a2 >= 1.0f || a3 >= 1.0f || a4 >= 1.0f || a5 >= 1.0f) {
        for (;;) {
            if (scaleExp >= 0x2E) break;
            a0 *= 0.5f; m0 *= 0.5f; m1 *= 0.5f;
            m2 *= 0.5f; m3 *= 0.5f; m4 *= 0.5f; m5 *= 0.5f;
            a1 *= 0.5f; a2 *= 0.5f; a3 *= 0.5f; a4 *= 0.5f; a5 *= 0.5f;
            scaleExp++;
            if (!(a0 >= 1.0f || a1 >= 1.0f || a2 >= 1.0f || a3 >= 1.0f || a4 >= 1.0f || a5 >= 1.0f)) break;
        }
    } else if (a0 < 0.5f && a1 < 0.5f && a2 < 0.5f && a3 < 0.5f && a4 < 0.5f && a5 < 0.5f) {
        do {
            a0 *= 2.0f; scaleExp--; m0 *= 2.0f; m1 *= 2.0f;
            m2 *= 2.0f; m3 *= 2.0f; m4 *= 2.0f; m5 *= 2.0f;
            a1 *= 2.0f; a2 *= 2.0f; a3 *= 2.0f; a4 *= 2.0f; a5 *= 2.0f;
        } while (a0 < 0.5f && a1 < 0.5f && a2 < 0.5f && a3 < 0.5f && a4 < 0.5f && a5 < 0.5f && scaleExp > -0x11);
    }
    f32 mtx[6] = {m0, m1, m2, m3, m4, m5};
    ((void (*)(void *, f32 *, s8))GXSetIndTexMtx)(mtxId, mtx, scaleExp);
}
#pragma pop

#pragma dont_inline fn_800D7F58
extern "C" f32 fn_800D7F58(f32 *out, const f32 *src) {
    /* Copy a 2D vector into out, returning its X component. */
    f32 x = src[0];
    f32 y = src[1];
    out[0] = x;
    out[1] = y;
    return x;
}

extern "C" void fn_800D7F6C(s32 *pIndex) {
    /* Constructor callback for the s32 index arrays in nw4r::lyt objects: initialise one element to -1 (the "no index" sentinel). */
    *pIndex = -1;
}

#pragma dont_inline fn_800D7F78
extern "C" void fn_800D7F78(void *list) {
    /* Initialize an embedded nw4r::ut::LinkListImpl: clear the node count, then
     * make the sentinel link at +4 point to itself so the list starts empty. */
    s32 *sentinel = (s32 *)((u8 *)list + 4);
    *(s32 *)((u8 *)list + 4) = 0;
    *(s32 *)((u8 *)list + 8) = 0;
    *(s32 *)list = 0;
    *(s32 *)((u8 *)list + 4) = (s32)sentinel;
    *(s32 *)((u8 *)list + 8) = (s32)sentinel;
}

#pragma dont_inline on
#pragma push
#pragma opt_common_subs off
extern "C" void* __ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet(void* this_, const void* res, const void* blockSet) {
    extern void fn_800D7F78(void*);
    extern void* fn_8002F53C(void*, void (*)(s32*), s32 (*)(s32, s32), s32, s32);
    extern void fn_800D7F6C(s32*);
    extern s32 deleteCppObjectElement(s32, s32);
    extern void Init__Q34nw4r3lyt8MaterialFv(void*);
    extern void* fn_800D9584(void*, const void*);
    extern void fn_800D86F0(void*, void*);
    extern void GXInitLightColor_800D8714(void*, void*);
    extern s32 fn_800D8A04(s32, s32);
    extern s32 fn_800D8720(s32*);
    extern s32 fn_800D89FC(s32, s32);
    extern s32 fn_800D872C(s32*);
    extern s32 fn_800D89F4(s32, s32);
    extern s32 fn_800D8738(s32*);
    extern u32 fn_800D89E4(u32, u32);
    extern s32 fn_800D8744(s32*);
    extern s32 fn_800D8750(s32*, u32);
    extern s32 fn_800D875C(s32*, u32);
    extern s32 fn_800D8768(s32*);
    extern s32 fn_800D8774(s32*);
    extern s32 fn_800D8780(s32*);
    extern s32 GetIndTexStageNum(s32*);
    extern s32 fn_800D8798(s32*);
    extern void fn_800D8B28(void*, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    extern void SetTextureNum__Q36nw4hbm3lyt8MaterialFUc(void*, u8);
    extern s32 fn_800D89DC(s32, s32);
    extern s32 fn_800D9328(void*);
    extern s32 fn_800D89D4(s32, s32);
    extern void fn_800D9CBC(void*, u32, void*);
    extern void GXInitTexObjWrapMode(s32*, u32, u32);
    extern s32 fn_800D9330(void*);
    extern void fn_800D7F58(void*, void*);
    extern s32 fn_800D9344(void*);
    extern void SetTexCoordGenNum__Q36nw4hbm3lyt8MaterialFUc(void*, u8);
    extern void fn_800D87A4(void*, void*);
    extern int fn_800D87C8(void*);
    extern s32 fn_800D89CC(s32, s32);
    extern s32 fn_800D9364(void*);
    extern void fn_800D87D4(void*);
    extern int fn_800D87F8(void*);
    extern s32 fn_800D89C4(s32, s32);
    extern s32 fn_800D938C(void*);
    extern void fn_800D8804(void*);
    extern s32 fn_800D8828(void*);
    extern s32 fn_800D89BC(s32, s32);
    extern s32 fn_800D93BC(void*);
    extern void fn_800D8834(void*, void*);
    extern s32 GetIndTexSRTAry__Q36nw4hbm3lyt8MaterialFv(void*);
    extern void fn_800D8840(void*, void*);
    extern void fn_800D9ACC(void*);
    extern s32 fn_800D947C(void*);
    extern s32 fn_800D89B4(s32, s32);
    extern void fn_800D886C(void*, void*);
    extern s32 fn_800D9844(void*);
    extern s32 fn_800D9524(void*);
    extern s32 fn_800D89AC(s32, s32);
    extern void __as__Q34nw4r3lyt8TevStageFRCQ34nw4r3lyt8TevStage(void*, void*);
    extern s32 fn_800D893C(void*);
    extern s32 fn_800D89A4(s32, s32);
    extern s32 fn_800D93F4(void*);
    extern void fn_800D8948(void*);
    extern s32 fn_800D896C(void*);
    extern s32 fn_800D899C(s32, s32);
    extern s32 fn_800D9434(void*);
    extern void fn_800D8978(void*);
    extern void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
    extern char lbl_8031FF08[];
    extern const char lbl_8031F990[];
    u8* self = (u8*)this_;
    const char* strBase = lbl_8031F990;
    const u8* src;
    u8* dst;
    int i;
    s32 texBase;
    s32 off;
    void* texCoordAry;
    void* texCoordSrc;
    s32 texCoordGenAry;
    u32 texNum;
    u32 texCoordNum;
    u32 texCoordGenNum;
    u8 hasA;
    u8 hasB;
    s32 chanA;
    s32 chanB;
    u32 indNum;
    u32 indTexStageNum;
    u32 tevStageNum;
    u32 v0;
    u32 v1;
    s32 texObjAry;
    s32 tableBase;
    u8* entry;
    void* palette;
    void* texCoordDst;
    u8* texCoordCur;
    void* genDst;
    s32 miscDst;
    void* indDst;
    u8* indCur;
    void* texStageDst;
    u8* texStageCur;
    void* tevDst;
    u8* tevCur;
    void* colorDst;
    int j;

    *(void**)self = lbl_8031FF08;
    fn_800D7F78(self + 0x18);
    fn_8002F53C(self + 0x3C, fn_800D7F6C, deleteCppObjectElement, 4, 4);
    Init__Q34nw4r3lyt8MaterialFv(self);
    fn_800D9584(self, res);
    src = (const u8*)res + 0x14;
    dst = self + 0x24;
    i = 0;
    do {
        fn_800D86F0(dst, (void*)src);
        i += 1;
        dst += 8;
        src += 8;
    } while (i < 3);
    src = (const u8*)res + 0x2C;
    dst = self + 0x3C;
    i = 0;
    do {
        GXInitLightColor_800D8714(dst, (void*)src);
        i += 1;
        dst += 4;
        src += 4;
    } while (i < 4);
    texBase = fn_800D8A04((s32)res, 0x40);
    off = (s32)((u8)fn_800D8720((s32*)((const u8*)res + 0x3C)) << 2) + 0x40;
    texCoordSrc = (void*)fn_800D89FC((s32)res, off);
    off += (u8)fn_800D872C((s32*)((const u8*)res + 0x3C)) * 0x14;
    texCoordGenAry = fn_800D89F4((s32)res, off);
    off += (s32)((u8)fn_800D8738((s32*)((const u8*)res + 0x3C)) << 2);
    texNum = fn_800D89E4((u8)fn_800D8720((s32*)((const u8*)res + 0x3C)), 8);
    texCoordNum = fn_800D89E4((u8)fn_800D872C((s32*)((const u8*)res + 0x3C)), 0xA);
    texCoordGenNum = fn_800D89E4((u8)fn_800D8738((s32*)((const u8*)res + 0x3C)), 8);
    v0 = fn_800D8744((s32*)((const u8*)res + 0x3C));
    hasA = (u8)((u8)v0 != 0);
    v1 = fn_800D8750((s32*)((const u8*)res + 0x3C), (u8)v0);
    hasB = (u8)((u8)v1 != 0);
    chanA = fn_800D875C((s32*)((const u8*)res + 0x3C), (u8)v1);
    chanB = fn_800D8768((s32*)((const u8*)res + 0x3C));
    v0 = fn_800D8774((s32*)((const u8*)res + 0x3C));
    indNum = fn_800D89E4((u8)fn_800D8780((s32*)((const u8*)res + 0x3C)), 3);
    indTexStageNum = fn_800D89E4((u8)GetIndTexStageNum((s32*)((const u8*)res + 0x3C)), 4);
    tevStageNum = fn_800D89E4((u8)fn_800D8798((s32*)((const u8*)res + 0x3C)), 0x10);
    fn_800D8B28(self, (u8)texNum, (u8)texCoordNum, (u8)texCoordGenNum, (u8)tevStageNum, chanA, (u8)indTexStageNum, (u8)indNum, hasA, hasB, chanB, v0);
    if (*(s32*)(self + 0x58) != 0) {
        SetTextureNum__Q36nw4hbm3lyt8MaterialFUc(self, (u8)texNum);
        if ((u8)texNum != 0) {
            if (*(void**)blockSet == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x1D5, strBase + 0x14);
            }
            tableBase = fn_800D89DC(*(s32*)blockSet, 0xC);
            texObjAry = fn_800D9328(self);
            i = 0;
            while ((u8)i < (*(u32*)(self + 0x50) >> 28)) {
                entry = (u8*)texBase + ((u8)i << 2);
                if (*(u16*)entry >= *(u16*)((u8*)*(void**)blockSet + 8)) {
                    Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x1DB, strBase + 0x50);
                }
                palette = ((ResAccess_800D58C4*)*(void**)((const u8*)blockSet + 0xC))->getRes(0x74696D67, (void*)fn_800D89D4(tableBase, *(s32*)(tableBase + *(u16*)entry * 8)), 0);
                fn_800D9CBC(self, (u8)i, palette);
                GXInitTexObjWrapMode((s32*)(texObjAry + ((u8)i << 5)), entry[2], entry[3]);
                i += 1;
            }
        }
        texCoordDst = (void*)fn_800D9330(self);
        if ((u8)texCoordNum > ((*(u32*)(self + 0x50) >> 24) & 0xF)) {
            Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x1E6, strBase + 0xA0);
        }
        texCoordCur = (u8*)texCoordSrc;
        i = 0;
        while (i < (u8)texCoordNum) {
            fn_800D7F58(texCoordDst, texCoordSrc);
            *(f32*)((u8*)texCoordDst + 8) = *(f32*)(texCoordCur + 8);
            fn_800D7F58((u8*)texCoordDst + 0xC, (u8*)texCoordSrc + 0xC);
            texCoordSrc = (u8*)texCoordSrc + 0x14;
            texCoordDst = (u8*)texCoordDst + 0x14;
            texCoordCur += 0x14;
            i += 1;
        }
        genDst = (void*)fn_800D9344(self);
        SetTexCoordGenNum__Q36nw4hbm3lyt8MaterialFUc(self, (u8)texCoordGenNum);
        i = 0;
        while (i < ((*(u32*)(self + 0x50) >> 20) & 0xF)) {
            fn_800D87A4(genDst, (void*)texCoordGenAry);
            texCoordGenAry += 4;
            genDst = (u8*)genDst + 4;
            i += 1;
        }
        if (hasA != 0) {
            if (fn_800D87C8(self) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x1F8, strBase + 0xD8);
            }
            miscDst = fn_800D89CC((s32)res, off);
            fn_800D9364(self);
            fn_800D87D4((void*)miscDst);
            off += 4;
        }
        if (hasB != 0) {
            if (fn_800D87F8(self) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x200, strBase + 0x100);
            }
            miscDst = fn_800D89C4((s32)res, off);
            fn_800D938C(self);
            fn_800D8804((void*)miscDst);
            off += 4;
        }
        if (chanA != 0) {
            if (fn_800D8828(self) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x208, strBase + 0x128);
            }
            miscDst = fn_800D89BC((s32)res, off);
            colorDst = (void*)fn_800D93BC(self);
            i = 0;
            while (i < 4) {
                fn_800D8834((u8*)colorDst + i, (u8*)miscDst + i);
                i += 1;
            }
            off += 4;
        }
        if ((u8)indNum != 0) {
            if ((u8)indNum > ((*(u32*)(self + 0x50) >> 18) & 3)) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x214, strBase + 0x150);
            }
            indDst = (void*)GetIndTexSRTAry__Q36nw4hbm3lyt8MaterialFv(self);
            indCur = (u8*)(void*)fn_800D89FC((s32)res, off);
            j = 0;
            while (j < (u8)indNum) {
                fn_800D8840(indDst, indCur);
                indCur += 0x14;
                indDst = (u8*)indDst + 0x14;
                j += 1;
            }
        }
        off += (u8)fn_800D8780((s32*)((const u8*)res + 0x3C)) * 0x14;
        if ((u8)indTexStageNum != 0) {
            fn_800D9ACC(self);
            texStageDst = (void*)fn_800D947C(self);
            texStageCur = (u8*)(void*)fn_800D89B4((s32)res, off);
            j = 0;
            while (j < (u8)indTexStageNum) {
                fn_800D886C(texStageDst, texStageCur);
                texStageCur += 4;
                texStageDst = (u8*)texStageDst + 4;
                j += 1;
            }
        }
        off += (u8)GetIndTexStageNum((s32*)((const u8*)res + 0x3C)) << 2;
        if ((u8)tevStageNum != 0) {
            fn_800D9844(self);
            tevDst = (void*)fn_800D9524(self);
            tevCur = (u8*)(void*)fn_800D89AC((s32)res, off);
            j = 0;
            while (j < (u8)tevStageNum) {
                __as__Q34nw4r3lyt8TevStageFRCQ34nw4r3lyt8TevStage(tevDst, tevCur);
                tevCur += 0x10;
                tevDst = (u8*)tevDst + 0x10;
                j += 1;
            }
        }
        off += (u8)fn_800D8798((s32*)((const u8*)res + 0x3C)) << 4;
        if (chanB != 0) {
            if (fn_800D893C(self) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x238, strBase + 0x18C);
            }
            miscDst = fn_800D89A4((s32)res, off);
            fn_800D93F4(self);
            fn_800D8948((void*)miscDst);
            off += 4;
        }
        if (v0 != 0) {
            if (fn_800D896C(self) == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(strBase, 0x240, strBase + 0x1B8);
            }
            miscDst = fn_800D899C((s32)res, off);
            fn_800D9434(self);
            fn_800D8978((void*)miscDst);
        }
    }
    return this_;
}
#pragma pop
#pragma dont_inline reset

extern "C" void fn_800D86F0(void *dst, void *srcData) {
    /* Copy an 8-byte material record (four s16 fields) from source to destination
       halfword by halfword, as done for each stage while building an nw4r::lyt::Material. */
    s16 half0, half1, half2, half3;
    volatile s16 *src = (volatile s16 *)srcData;
    half0 = src[0];
    half1 = src[1];
    half2 = src[2];
    half3 = src[3];
    ((s16 *)dst)[0] = half0;
    ((s16 *)dst)[1] = half1;
    ((s16 *)dst)[2] = half2;
    ((s16 *)dst)[3] = half3;
}

extern "C" void GXInitLightColor_800D8714(u32 *dst, u32 *src) {
    /* Copy one 32-bit light color word from the source into the destination. */
    *dst = *src;
}

/* Extract the 4-bit texture number (texNum, bits 0..3) from a nw4r lyt material
 * flag word at res+0x3C; callers use it to size and offset the texture array. */
extern "C" s32 fn_800D8720(s32 *flags) {
    return *flags & 0xF;
}

extern "C" s32 fn_800D872C(u32 *flags) {
    /* Read the texture-coordinate count nibble (bits 4-7) of a layout material's flag word. */
    return (*flags >> 4) & 0xF;
}

extern "C" s32 fn_800D8738(u32 *flags) {
    /* Read the texture-coordinate generator count nibble (bits 8-11) of a layout material's flag word. */
    return (*flags >> 8) & 0xF;
}

/* Returns bit 25 of a nw4r lyt material flag word (res+0x3C): the "hasA" flag
 * the material constructor tests to decide whether channel A is present. */
extern "C" s32 fn_800D8744(u32 *flags) {
    return (*flags >> 25) & 1;
}

/* Returns bit 27 of a nw4r lyt material flag word (res+0x3C): the "hasB" flag
 * the material constructor tests to decide whether channel B is present. */
extern "C" u32 fn_800D8750(u32 *flags) {
    return (*flags >> 27) & 1;
}

/* Returns bit 12 of a nw4r lyt material flag word (res+0x3C): the "chanA"
 * channel-A selector the material constructor passes to its setup. */
extern "C" u32 fn_800D875C(u32 *flags) {
    return (*flags >> 12) & 1;
}

/* Returns bit 23 of a nw4r lyt material flag word (res+0x3C): the "chanB"
 * channel-B selector the material constructor passes to its setup. */
extern "C" s32 fn_800D8768(u32 *flags) {
    return ((u32)*flags >> 0x17U) & 1;
}

/* Returns bit 24 of a nw4r lyt material flag word (res+0x3C): an optional 4-byte-state
 * capacity flag the material constructor (fn_800D8B28) passes as its last argument. */
extern "C" s32 fn_800D8774(u32 *flags) {
    return ((u32)*flags >> 0x18U) & 1;
}

/* Extract the indirect-texture count (indTexNum, 2 bits at bit 13) from the
 * nw4r lyt material flag word at res+0x3C. */
extern "C" s32 fn_800D8780(u32 *flags) {
    return (*flags >> 13U) & 3;
}

/* Return the 3-bit indirect-texture-stage count (bits 15..17) of an nw4r lyt material flags word. */
extern "C" s32 GetIndTexStageNum(u32 *flags) {
    return (*flags >> 15U) & 7;
}

/* Number of TEV stages: the 5-bit field at bits 18..22 of the material
 * resource header (also how many 0x10-byte TEV stage entries follow). */
extern "C" s32 fn_800D8798(u32 *resHeader) {
    return (*resHeader >> 18U) & 0x1F;
}

// Copies one RGBA color (used by nw4r lyt material setup) from src into dst.
extern "C" void fn_800D87A4(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

/* Read flag bit 8 of the nw4r::lyt Material's packed flags word at offset 0x4C. */
extern "C" int fn_800D87C8(void *material) {
    return (*(unsigned int*)((char*)material + 0x4c) >> 8) & 1;
}

// Copies one RGBA color (used by nw4r lyt material setup) from src into dst.
extern "C" void fn_800D87D4(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

/* Read flag bit 7 of the nw4r::lyt Material's packed flags word at offset 0x4C. */
extern "C" int fn_800D87F8(void *material) {
    return (*(unsigned int*)((char*)material + 0x4c) >> 7) & 1;
}

// Copies one RGBA color (used by nw4r lyt material setup) from src into dst.
extern "C" void fn_800D8804(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

/* Return flag bit 14 of an nw4r::lyt Material's packed flags word at +0x4C.
   Material setup checks this when the resource declares channel A, before
   copying that channel's trailing color block. */
extern "C" s32 fn_800D8828(void *material) {
    return (*(u32 *)((u8 *)material + 0x4C) >> 14) & 1;
}

/* Copies one byte of an RGBA color (used by nw4r lyt material setup) from src into dst. */
extern "C" void fn_800D8834(u8 *dst, u8 *src) {
    *dst = *src;
}

#pragma push
#pragma scheduling invalid_target
/* Copies one 20-byte IndTexSRT (indirect-texture scale/rotation/translation)
 * record from src into dst. */
extern "C" void fn_800D8840(Data_800D8840 *dst, const Data_800D8840 *src) {
    *dst = *src;
}
#pragma pop
// Copies one RGBA color (used by nw4r lyt material setup) from src into dst.
extern "C" void fn_800D886C(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

#pragma push
#pragma scheduling invalid_target
extern "C" void __as__Q34nw4r3lyt8TevStageFRCQ34nw4r3lyt8TevStage(void *arg0, const void *arg1) {
    u8 *dst = (u8 *)arg0;
    const volatile u8 *src = (const volatile u8 *)arg1;
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15;
    b0 = src[0];
    b1 = src[1];
    b2 = src[2];
    b3 = src[3];
    b4 = src[4];
    b5 = src[5];
    b6 = src[6];
    b7 = src[7];
    b8 = src[8];
    b9 = src[9];
    b10 = src[10];
    b11 = src[11];
    b12 = src[12];
    b13 = src[13];
    b14 = src[14];
    b15 = src[15];
    dst[8] = b8;
    dst[0] = b0;
    dst[1] = b1;
    dst[2] = b2;
    dst[3] = b3;
    dst[4] = b4;
    dst[5] = b5;
    dst[6] = b6;
    dst[7] = b7;
    dst[9] = b9;
    dst[10] = b10;
    dst[11] = b11;
    dst[12] = b12;
    dst[13] = b13;
    dst[14] = b14;
    dst[15] = b15;
}
#pragma pop
/* Return 1 when bit 6 of the material flags at +0x4C is set (channel B present). */
extern "C" s32 fn_800D893C(void *material) {
    return ((u32)*(u32*)((u8*)material + 0x4C) >> 6U) & 1;
}

// Copies the material's B-channel RGBA color from src into dst (nw4r lyt setup).
extern "C" void fn_800D8948(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

extern "C" s32 fn_800D896C(void *material) {
    /* Returns flag bit 5 of the nw4r::lyt material's flags word at +0x4C, checked during material setup before copying its trailing color block. */
    return ((u32)*(u32*)((u8*)material + 0x4C) >> 5U) & 1;
}

// Copies one RGBA color (used by nw4r lyt material setup) from src into dst.
extern "C" void fn_800D8978(GXColor *dst, const GXColor *src) {
    *dst = *src;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D899C(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89A4(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89AC(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89B4(s32 base, s32 offset) {
    return base + offset;
}

extern "C" s32 fn_800D89BC(s32 base, s32 offset) {
    // Returns a pointer into the Material resource at base+offset (used for channel A color data).
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89C4(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89CC(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89D4(s32 base, s32 offset) {
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89DC(s32 base, s32 offset) {
    return base + offset;
}

extern "C" u32 fn_800D89E4(u32 value, u32 limit) {
    /* Clamp a resource count to its maximum: return the smaller of value and limit. */
    if (value > limit) {
        return limit;
    }
    return value;
}

extern "C" s32 fn_800D89F4(s32 base, s32 offset) {
    // Returns a pointer into the Material resource at base+offset (used for the tex-coord gen array).
    return base + offset;
}

/* Compute base + offset as an integer address (used to index resource data). */
extern "C" s32 fn_800D89FC(s32 base, s32 offset) {
    return base + offset;
}

extern "C" s32 fn_800D8A04(s32 base, s32 offset) {
    // Returns a pointer into the Material resource at base+offset (e.g. the texture base at 0x40).
    return base + offset;
}

#pragma scheduling on
extern "C" void Init__Q34nw4r3lyt8MaterialFv(void *arg0) {
    volatile short *defaults = (volatile short *)&lbl_80565230;
    unsigned int v50 = *(unsigned int *)((char *)arg0 + 0x50);
    unsigned int v4c = *(unsigned int *)((char *)arg0 + 0x4c);
    short c0 = defaults[0];
    short c1 = defaults[1];
    short c2 = defaults[2];
    short c3 = defaults[3];
    v4c &= 0x1f;
    v50 &= 0x1f;
    *(short *)((char *)arg0 + 0x24) = c0;
    *(short *)((char *)arg0 + 0x26) = c1;
    *(short *)((char *)arg0 + 0x28) = c2;
    *(short *)((char *)arg0 + 0x2a) = c3;
    *(short *)((char *)arg0 + 0x2c) = 0xff;
    *(short *)((char *)arg0 + 0x2e) = 0xff;
    *(short *)((char *)arg0 + 0x30) = 0xff;
    *(short *)((char *)arg0 + 0x32) = 0xff;
    *(short *)((char *)arg0 + 0x34) = 0xff;
    *(short *)((char *)arg0 + 0x36) = 0xff;
    *(short *)((char *)arg0 + 0x38) = 0xff;
    *(short *)((char *)arg0 + 0x3a) = 0xff;
    *(unsigned int *)((char *)arg0 + 0x4c) = v4c;
    *(unsigned int *)((char *)arg0 + 0x50) = v50;
    *(unsigned char *)((char *)arg0 + 0x54) = 0;
    *(unsigned int *)((char *)arg0 + 0x58) = 0;
}
extern "C" void __array_delete(void *, void *, s32, s32);
extern "C" void deleteCppObjectElement(void);
extern "C" s32 fn_80128668(void);
extern "C" void __dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, s32);
extern "C" void *__dt__Q34nw4r3lyt8MaterialFv(void *this_, s32 deleteFlag) {
    extern char lbl_8031FF08[];
    struct Obj {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
    };
    register void *data;

    /* Destroy nw4r::lyt::Material: run virtual cleanup, free allocator-owned data at +0x58, destroy subobjects, and optionally delete. */
    if (this_ != 0) {
        *(char **)this_ = lbl_8031FF08;
        ((Obj *)this_)->d4();
        data = *(void **)((u8 *)this_ + 0x58);
        if (data != 0) {
            MEMFreeToAllocator(sHbmTextAllocator, data);
            *(void **)((u8 *)this_ + 0x58) = 0;
        }
        __array_delete((u8 *)this_ + 0x3C, (void *)deleteCppObjectElement, 4, 4);
        if ((u8 *)this_ + 0x18 != 0) {
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv((u8 *)this_ + 0x18, 0);
        }
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(this_);
        }
    }
    return this_;
}

extern "C" void fn_800D8B28(void *self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u8 h, u8 i, u8 j, u8 k) {
    extern const char lbl_8031F990[];
    const char *data = &lbl_8031F990[0];
    MatGXBits_800D8B28 *cap = (MatGXBits_800D8B28 *)((u8 *)self + 0x4C);
    MatGXBits_800D8B28 *cnt = (MatGXBits_800D8B28 *)((u8 *)self + 0x50);
    u8 *mem;
    if (a1 > 8) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x295, data + 0x1E4);
    if (a2 > 10) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x296, data + 0x218);
    if (a3 > 8) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x297, data + 0x248);
    if (a4 > 16) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x298, data + 0x284);
    if (a6 > 4) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x299, data + 0x2BC);
    if (a7 > 3) Panic__Q26nw4hbm2dbFPCciPCce(&data[0], 0x29A, data + 0x2F8);
    if (cap->tex < a1 || cap->srt < a2 || cap->gen < a3 || cap->g < a4 || cap->f < a5 ||
        cap->e < a6 || cap->ind < a7 || cap->h < h || cap->i < i || cap->j < j || cap->k < k) {
        if (*(u8 **)((u8 *)self + 0x58) != 0) {
            MEMFreeToAllocator(sHbmTextAllocator, *(u8 **)((u8 *)self + 0x58));
            *(u8 **)((u8 *)self + 0x58) = 0;
            *(u32 *)cap &= 0x1F;
            *(u32 *)cnt &= 0x1F;
        }
        mem = (u8 *)MEMAllocFromAllocator(sHbmTextAllocator,
            (u8)a1 * 32 + (u8)a4 * 16 + (a7 + a2) * 0x14 + (k + i + (a6 + a3) + (j + (a5 + h))) * 4);
        *(u8 **)((u8 *)self + 0x58) = mem;
        if (mem != 0) {
            cap->tex = a1;
            cap->srt = a2;
            cap->gen = a3;
            cap->ind = a7;
            cap->e = a6;
            cap->f = a5;
            cap->g = a4;
            cap->h = h;
            cap->i = i;
            cap->j = j;
            cap->k = k;
            cnt->srt = cap->srt;
            {
                u32 num = cnt->srt;
                MatSRT_800D8B28 *p = (MatSRT_800D8B28 *)(mem + cap->tex * 32);
                for (u32 n = 0; n < num; n++) MatInitSRT_800D8B28(&p[n]);
            }
            cnt->ind = cap->ind;
            {
                u32 num = cnt->ind;
                u8 *b = MatFlagBase_800D8B28((u8 *)self);
                MatSRT_800D8B28 *p = (MatSRT_800D8B28 *)(b + cap->h * 4 + cap->i * 4 + cap->f * 4 + cap->j * 4 + cap->k * 4 + cap->e * 4);
                for (u32 n = 0; n < num; n++) MatInitSRT_800D8B28(&p[n]);
            }
            cnt->h = cap->h;
            if (cnt->h) {
                u32 w = *(u32 *)((u8 *)self + 0x4C);
                u8 *b = *(u8 **)((u8 *)self + 0x58) + ((w >> 0x18) & 0xF) * 0x14;
                u32 o = ((w >> 0x14) & 0xF) * 4 + ((w >> 0x1C) & 0xF) * 32;
                b[o] = 1; b += o; b[1] = 1; b[2] = 0; b[3] = 0;
            }
            cnt->i = cap->i;
            if (cnt->i) {
                u32 w = *(u32 *)((u8 *)self + 0x4C);
                u8 *b = *(u8 **)((u8 *)self + 0x58) + ((w >> 0x18) & 0xF) * 0x14;
                u32 o = ((w >> 0x14) & 0xF) * 4 + ((w >> 0x1C) & 0xF) * 32 + ((w >> 0x17) & 1) * 4;
                *(s32 *)(b + o) = -1;
            }
            cnt->f = cap->f;
            if (cnt->f) {
                u32 w = *(u32 *)((u8 *)self + 0x4C);
                u8 *b = *(u8 **)((u8 *)self + 0x58) + ((w >> 0x18) & 0xF) * 0x14;
                u32 o = ((w >> 0x14) & 0xF) * 4 + ((w >> 0x1C) & 0xF) * 32 + ((w >> 0x18) & 1) * 4 + ((w >> 0x17) & 1) * 4;
                b[o] = 0xE4; b += o; b[1] = 0xC0; b[2] = 0xD5; b[3] = 0xEA;
            }
            cnt->j = cap->j;
            if (cnt->j) {
                u32 w = *(u32 *)((u8 *)self + 0x4C);
                u8 *b = *(u8 **)((u8 *)self + 0x58) + ((w >> 0x18) & 0xF) * 0x14;
                u32 o = ((w >> 0x14) & 0xF) * 4 + ((w >> 0x1C) & 0xF) * 32 + ((w >> 0x1D) & 1) * 4 + ((w >> 0x18) & 1) * 4 + ((w >> 0x17) & 1) * 4;
                b[o] = 0x77; b += o; b[1] = 0; b[2] = 0; b[3] = 0;
            }
            cnt->k = cap->k;
            if (cnt->k) {
                u32 w = *(u32 *)((u8 *)self + 0x4C);
                u8 *b = *(u8 **)((u8 *)self + 0x58) + ((w >> 0x18) & 0xF) * 0x14;
                u32 o = ((w >> 0x14) & 0xF) * 4 + ((w >> 0x1C) & 0xF) * 32 + ((w >> 0x19) & 1) * 4 + ((w >> 0x1D) & 1) * 4 + ((w >> 0x18) & 1) * 4 + ((w >> 0x17) & 1) * 4;
                b[o] = 1; b += o; b[1] = 4; b[2] = 5; b[3] = 0xF;
            }
        }
    }
}

extern "C" s32 fn_800D9328(void *material) {
    /* Return the base address of the Material's GX memory block at +0x58
       (texObj/texSRT/texGen/chanCtrl data), as an integer byte address like
       the sibling accessors fn_800D9330/9344/9364. */
    return *(s32 *)((u8 *)material + 0x58);
}

extern "C" s32 fn_800D9330(void *material) {
    // Return the GX memory block address just past the tex GXTexObj section (tex count * 0x20).
    return *(s32 *)((u8 *)material + 0x58) + ((*(u32 *)((u8 *)material + 0x4C) >> 0x17) & 0x1E0);
}

/* Return (as an integer byte address) the start of the texGen area in the
   material's GX memory block at +0x58: block + texSRTNum*0x14 + texObjBytes,
   sized by the capacity counts at +0x4C. */
extern "C" s32 fn_800D9344(void *self) {
    volatile u32 *pCap = (volatile u32 *)((u8 *)self + 0x4C);
    u32 cap = *pCap;
    s32 block = *(volatile s32 *)((u8 *)self + 0x58);
    u32 texSRTNum = (cap >> 0x18) & 0xF;
    u32 texObjBytes = (cap >> 0x17) & 0x1E0;
    s32 pastSRT = block + texSRTNum * 0x14;
    return pastSRT + texObjBytes;
}

// Address of the material's channel-control entry inside the GX memory block it holds
// at 0x58: the block begins with the texObj GXTexObj (0x20 each), the texSRT texture
// SRTs (0x14 each) and the texGen tex-coord generators (4 each), sized by the capacity
// counts at 0x4C, and the entry follows them.  Returned as an integer, as in the
// sibling accessors; callers use it as a byte pointer.
extern "C" s32 fn_800D9364(void *self) {
    volatile u32 *pCap = (volatile u32 *)((u8 *)self + 0x4C);
    u32 cap = *pCap;
    s32 block = *(volatile s32 *)((u8 *)self + 0x58);
    u32 texSRTNum = (cap >> 0x18) & 0xF;
    u32 texGenBytes = (cap >> 0x12) & 0x3C;
    u32 texObjBytes = (cap >> 0x17) & 0x1E0;
    s32 pastSRT = block + texSRTNum * 0x14;
    s32 genAndTex = texGenBytes + texObjBytes;
    return genAndTex + pastSRT;
}

extern "C" s32 fn_800D938C(void* arg0) {
    volatile u32 *pBits = (volatile u32 *)((u8 *)arg0 + 0x4C);
    volatile s32 *pBase = (volatile s32 *)((u8 *)arg0 + 0x58);
    u32 bits = *pBits;
    s32 base = *pBase;
    u32 high = (bits >> 0x18) & 0xF;
    u32 mid = (bits >> 0x12) & 0x3C;
    u32 scaled = high * 0x14;
    u32 low = (bits >> 0x06) & 4;
    u32 top = (bits >> 0x17) & 0x1E0;
    s32 past = base + scaled;
    s32 gen = mid + top;
    return gen + past + low;
}

extern "C" s32 fn_800D93BC(void *arg0) {
    u32 x = *(u32 *)((u8 *)arg0 + 0x4C);
    s32 y = *(s32 *)((u8 *)arg0 + 0x58);
    s32 a = ((*(u32 *)((u8 *)arg0 + 0x4C)) >> 5) & 4;
    s32 b = ((*(u32 *)((u8 *)arg0 + 0x4C)) >> 6) & 4;
    s32 c = ((*(u32 *)((u8 *)arg0 + 0x4C)) >> 0x12) & 0x3C;
    s32 d = ((*(u32 *)((u8 *)arg0 + 0x4C)) >> 0x17) & 0x1E0;
    return ((((*(u32 *)((u8 *)arg0 + 0x4C)) >> 0x18) & 0xF) * 0x14) + ((a + b) + c) + (d + y);
}

#pragma scheduling off
extern "C" s32 fn_800D93F4(void *arg0) {
    volatile u32 *pCap = (volatile u32 *)((u8 *)arg0 + 0x4C);
    volatile s32 *pBase = (volatile s32 *)((u8 *)arg0 + 0x58);
    u32 x = *pCap;
    s32 y = *pBase;
    u32 a = (x >> 0xC) & 4;
    u32 b = (x >> 5) & 4;
    u32 c = (x >> 6) & 4;
    u32 flags = b + c + a;
    u32 srt = ((x >> 0x18) & 0xF) * 0x14;
    u32 gen = (x >> 0x12) & 0x3C;
    u32 tex = (x >> 0x17) & 0x1E0;
    u32 gt = gen + tex;
    return (s32)((y + flags) + (srt + gt));
}
#pragma scheduling on

extern "C" s32 fn_800D9434(void *arg0) {
    u32 x = *(u32 *)((u8 *)arg0 + 0x4C);
    s32 y = *(s32 *)((u8 *)arg0 + 0x58);
    return ((x >> 23) & 0x1E0) + ((x >> 24) & 1) + ((x >> 24) & 0x10) + y + ((x >> 18) & 0x3C) + ((x >> 4) & 4) + ((x >> 5) & 4) + ((x >> 6) & 4) + ((((x >> 24) & 0xF) * 0x14));
}

extern "C" s32 fn_800D947C(void *arg0)
{
  s32 x = *((volatile s32 *) (((u8 *) arg0) + 0x4C));
  s32 base = *((volatile s32 *) (((u8 *) arg0) + 0x58));
  s32 high = (x >> 24) & (0xF & 0xFFFFFFFFFFFFFFFF);
  s32 low1 = (x >> 4) & 4;
  s32 scaled = high * 0x14;
  s32 low2 = (x >> 6) & 4;
  s32 low3 = (x >> 12) & 4;
  s32 low4 = (x >> 5) & 4;
  s32 mid = (x >> 18) & 0x3C;
  s32 top = ((x & 0xFF) >> 23) & 0x1E0;
  s32 temp;
  
  s32 temp3;
  temp3 = mid + top;
  top = temp3;
  temp = low3 + low4;
  low4 = temp;
  low1 = low1 + low2;
  s32 low5 = (x >> 3) & 4;
  low4 = low4 + low1;
  temp = (scaled & 0xFFu); top = temp + top;
  temp = base + top;
  top = temp;
  low4 = low5 + low4;
  return low4 + top;
}

extern "C" s32 GetIndTexSRTAry__Q36nw4hbm3lyt8MaterialFv(void *arg0) {
    register u32 x = *(u32*)((u8*)arg0 + 0x4C);
    register s32 base = *(s32*)((u8*)arg0 + 0x58);
    register s32 high = (x >> 24) & 0xF;
    register s32 low1 = (x >> 4) & 4;
    register s32 scaled = high * 0x14;
    register s32 low2 = (x >> 6) & 4;
    register s32 low3 = (x >> 12) & 4;
    register s32 low4 = (x >> 5) & 4;
    register s32 mid = (x >> 18) & 0x3C;
    register s32 top = (x >> 23) & 0x1E0;
    register s32 mid2 = (x >> 13) & 0x1C;
    register s32 low5 = (x >> 3) & 4;
    top = mid + top;
    low4 = low3 + low4;
    low1 = low1 + low2;
    scaled = scaled + top;
    low4 = low4 + low1;
    mid2 = mid2 + low5;
    scaled = scaled + low4;
    base = base + mid2;
    return scaled + base;
}

#pragma push
#pragma scheduling invalid_target
extern "C" s32 fn_800D9524(void* arg0) {
    u32 x = *(u32*)((u8*)arg0 + 0x4C);
    s32 base = *(s32*)((u8*)arg0 + 0x58);
    u32 a = (x >> 18) & 3;
    u32 b = (x >> 24) & 0xF;
    u32 c = (x >> 6) & 4;
    u32 d = (x >> 5) & 4;
    u32 e = (x >> 12) & 4;
    u32 f = (x >> 23) & 0x1E0;
    u32 g = (x >> 18) & 0x3C;
    u32 h = (x >> 4) & 4;
    u32 i = (x >> 3) & 4;
    u32 j = (x >> 13) & 0x1C;
    u32 temp;
    temp = (a + b) * 0x14;
    return (temp + c) +
           ((d + e) + ((h + i) + j)) +
           (base + (f + g));
}
#pragma pop
extern "C" char* strncpy(char*, const char*, unsigned int);
/* Copy the 20-byte name at the start of a layout Material resource into the
   Material object's name field at +4. */
extern "C" char* fn_800D9584(char* material, const char* resourceName) {
    return strncpy(material + 4, resourceName, 0x14);
}

extern "C" void SetTextureNum__Q36nw4hbm3lyt8MaterialFUc(void *arg0, u8 arg1) {
    extern const char lbl_8031F990[];
    extern void memset(void *, int, unsigned int);
    const char *data = lbl_8031F990;
    u32 capacity = *(u32 *)((u8 *)arg0 + 0x4C) >> 28;
    if ((u32)arg1 > capacity)
        Panic__Q26nw4hbm2dbFPCciPCce(data, 0x38B, data + 0x330);
    if (arg1 == 0)
        return;
    if (*(u32 *)((u8 *)arg0 + 0x58) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(data, 0x38E, data + 0x360);
    u32 packed = *(u32 *)((u8 *)arg0 + 0x50);
    u8 *texture = (u8 *)*(void **)((u8 *)arg0 + 0x58) + ((packed >> 23) & 0x1E0);
    u32 index = packed >> 28;
    while (index < arg1) {
        memset(texture, 0, 0x20);
        texture += 0x20;
        index++;
    }
    struct TextureCountWord {
        u32 count : 4;
        u32 rest : 28;
    };
    ((TextureCountWord *)((u8 *)arg0 + 0x50))->count = arg1;
}

extern "C" const char lbl_8031F990[];
extern "C" void SetTexCoordGenNum__Q36nw4hbm3lyt8MaterialFUc(void *self, unsigned char count) {
    struct MatBits { u32 a : 8; u32 num : 4; u32 b : 20; };
    u32 *p = (u32 *)self;
    const char *msg = lbl_8031F990;
    if (count > ((p[0x4C / 4] >> 20) & 15))
        Panic__Q26nw4hbm2dbFPCciPCce(msg + 0, 0x39c, msg + 0x38c);
    if (count != 0) {
        if (p[0x58 / 4] == 0)
            Panic__Q26nw4hbm2dbFPCciPCce(msg + 0, 0x39f, msg + 0x360);
        u32 raw = p[0x4C / 4];
        u8 *base = (u8 *)p[0x58 / 4] + ((raw >> 24) & 15) * 20 + ((raw >> 23) & 0x1E0);
        u32 old = (p[0x50 / 4] >> 20) & 15;
        for (; old < count; old++) {
            u8 *t = base + old * 4;
            t[0] = 1; t[1] = 4; t[2] = 0x3C; t[3] = 0;
        }
        ((MatBits *)&p[0x50 / 4])->num = count;
    }
}

struct CountField_800D9844 { u32 rest : 18; u32 cnt : 5; u32 pad : 9; };
struct TevStageMid_800D9844 { u8 v[8]; };
struct TevStageDefault {
    u8 head[4];
    TevStageMid_800D9844 mid;
    u8 tail[4];
    TevStageDefault() {
        head[0] = 0xFF; head[1] = 4; head[2] = 0xFF; head[3] = 0;
        mid.v[0] = 0xFF; mid.v[1] = 0xAF; mid.v[2] = 0; mid.v[3] = 0x61;
        mid.v[4] = 0x77; mid.v[5] = 0x57; mid.v[6] = 0; mid.v[7] = 0x81;
        tail[0] = 0; tail[1] = 0; tail[2] = 0; tail[3] = 0;
    }
    TevStageDefault &operator=(const TevStageMid_800D9844 &o) {
        head[0] = 0xFF; head[1] = 4; head[2] = 0xFF; head[3] = 0;
        mid.v[0] = o.v[0]; mid.v[1] = o.v[1]; mid.v[2] = o.v[2]; mid.v[3] = o.v[3];
        mid.v[4] = o.v[4]; mid.v[5] = o.v[5]; mid.v[6] = o.v[6]; mid.v[7] = o.v[7];
        tail[0] = 0; tail[1] = 0; tail[2] = 0; tail[3] = 0;
        return *this;
    }
};
extern "C" void fn_800D9844(void *arg0, u32 arg1, s32 arg2)
{
  u8 *p = (u8 *) arg0;
  const char *msg = lbl_8031F990;
  if (arg1 > (((*((u32 *) (p + 0x4C))) >> 9) & 0x1F))
  {
    Panic__Q26nw4hbm2dbFPCciPCce(msg, 0x3AD, msg + 0x3C4);
  }
  if (arg1 != 0)
  {
    if (1)
    {
      if ((*((void **) (p + 0x58))) == 0)
      {
        Panic__Q26nw4hbm2dbFPCciPCce(msg, 0x3B0, msg + 0x360);
      }
      u32 fmt = *((u32 *) (p + 0x4C));
      u32 pitch = (((fmt >> 18) & 3) + ((fmt >> 24) & 0xF)) * 0x14;
      u32 x = ((fmt >> 5) & 4) + ((fmt >> 12) & 4);
      u32 y = pitch + ((fmt >> 6) & 4);
      u32 z = ((fmt >> 23) & 0x1E0) + ((fmt >> 18) & 0x3C);
      u32 w = ((fmt >> 4) & 4) + x;
      u32 v = z + y;
      u32 u = ((fmt >> 3) & 4) + w;
      u32 t = ((fmt >> 13) & 0x1C) + u;
      TevStageDefault *stage = (TevStageDefault *) (((*((u8 **) (p + 0x58))) + v) + t);
      u32 count = ((*((u32 *) (p + 0x50))) >> 9) & 0x1F;
      if (count < arg1)
      {
        TevStageDefault def;
        TevStageMid_800D9844 mid = def.mid;
        stage += count;
        for (u32 i = count; i < arg1; i++)
        {
          *stage = mid;
          stage++;
        }

      }
    }
    ((CountField_800D9844 *) (p + 0x50))->cnt = arg1;
  }
}

extern "C" void fn_800D9ACC(void *arg0, u32 arg1)
{
  u8 *p = (u8 *) arg0;
  const char *msg = lbl_8031F990;
  if (arg1 > (((*((u32 *) (p + 0x4C))) >> 15) & 7))
  {
    Panic__Q26nw4hbm2dbFPCciPCce(msg + 0, 0x3BE, msg + 0x3F8);
  }
  if (arg1 != 0)
  {
    if (!(*((void **) (p + 0x58))))
    {
      Panic__Q26nw4hbm2dbFPCciPCce(msg + 0, 0x3C1, msg + 0x360);
    }
    u32 fmt = *((u32 *) (p + 0x4C));
    u32 width = (fmt >> 24) & 15;
    u8 *base = (u8 *) ((width * 0x14) + (((fmt >> 18) & 0x3C) + ((fmt >> 23) & 0x1E0)));
    u32 count = ((*((u32 *) (p + 0x50))) >> 15) & 7;
    base += (((((fmt >> 6) & 4) + ((fmt >> 3) & 4)) + ((fmt >> 12) & 4)) + (((fmt & 0xFFFFu) >> 5) & 4)) + ((fmt >> 4) & 4);
    base += (u32) (*((void **) (p + 0x58)));
    for (u32 i = count; i < arg1; i++)
    {
      base[i * 4] = 0;
      base[(i * 4) + 1] = 0;
      base[(i * 4) + 2] = 0;
      base[(i * 4) + 3] = 0;
    }
    struct CountWord
    {
      u32 before : 14;
      u32 count : 3;
      u32 after : 15;
    };
    ((CountWord *) (p + 0x50))->count = arg1;
  }
}

#pragma dont_inline InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl
extern "C" void InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl(void*, void*, u32);
#pragma dont_inline on
extern "C" void fn_800D9CBC(void* material, u32 texMapIndex, void* tplPalette) {
    /* Initializes a material's GXTexObj from a TPL palette entry, asserting the texture map index is valid. */
    extern const char lbl_8031F990[];
    extern const char lbl_8031FDE8[];
    if (texMapIndex >= (*(u32*)((u8*)material + 0x50) >> 28))
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F990, 0x3f2, lbl_8031FDE8);
    InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl((u8*)*(void**)((u8*)material + 0x58) + ((texMapIndex & 0xff) << 5), tplPalette, 0);
}
#pragma dont_inline reset

extern "C" s32 GXGetTexObjLODAll(void*);
extern "C" s32 GXGetTexObjWrap_Internal(void*);
extern "C" void GXInitTexObjWrapMode(void*,s32,s32);
#pragma dont_inline InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl
extern "C" void InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl(void*,void*,u32);
#pragma dont_inline on
extern "C" void SetTextureNoWrap__Q36nw4hbm3lyt8MaterialFUcP10TPLPalette(void* material, u8 texMapIndex, void* tplPalette) {
    /* Set a material's texture map from a TPL palette without changing its wrap mode. */
    extern const char lbl_8031F990[];
    extern const char lbl_8031FDE8[];
    u32 texMapCount = *(u32*)((char*)material + 0x50) >> 28;
    if (texMapIndex >= texMapCount)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F990, 0x409, lbl_8031FDE8);
    void* texObj = (u8*)*(void**)((char*)material + 0x58) + ((u32)texMapIndex << 5);
    s32 lod = GXGetTexObjLODAll(texObj);
    s32 wrapMode = GXGetTexObjWrap_Internal(texObj);
    InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl(texObj, tplPalette, 0);
    GXInitTexObjWrapMode(texObj, lod, wrapMode);
}
#pragma dont_inline reset

extern "C" void GXGetTexObjWidth(void*, int, ...);
extern "C" void SetTexture__Q36nw4hbm3lyt8MaterialFUcRC9_GXTexObj(void* self, u8 index, const void* tex) {
    extern const char lbl_8031F990[];
    extern const char lbl_8031FDE8[];

    /* Set the GXTexObj at the given texture map index, asserting index is within the material's count. */
    u32 count = *(u32*)((char*)self + 0x50) >> 28;
    if (index >= count) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F990, 0x425, lbl_8031FDE8);
    void* dst = *(void**)((char*)self + 0x58);
    dst = (char*)dst + ((u32)index << 5);
    for (int i=0;i<8;i++) ((u32*)dst)[i] = ((const u32*)tex)[i];
    ((void (*)(void*, int))GXGetTexObjWidth)(dst, 0);
}

extern "C" void SetColorElement__Q36nw4hbm3lyt8MaterialFUls(void *arg0, s32 arg1, s16 arg2) {
    u32 flags;
    u32 info;
    u32 index;
    u32 component;
    u8 *base;
    s32 value;
    s32 byte;
    if (arg1 < 0x10) {
        if (arg1 < 4) {
            if (arg1 < 0) return;
            flags = *(u32 *)((u8 *)arg0 + 0x50);
            if (((flags >> 7) & 1) < 1) return;
            info = *(u32 *)((u8 *)arg0 + 0x4C);
            base = (u8 *)((((info >> 24) & 0xF) * 0x14) + ((info >> 6) & 4)
                + (*(s32 *)((u8 *)arg0 + 0x58) + (((info >> 18) & 0x3C) + ((info >> 23) & 0x1E0))));
            value = arg2 & ~(arg2 >> 31);
            byte = 0xFF;
            if ((s16)value <= 0xFF) byte = value;
            byte &= 0xFF;
            switch (arg1 & 3) {
            case 0: base[0] = byte; return;
            case 1: base[1] = byte; return;
            case 2: base[2] = byte; return;
            case 3: base[3] = byte; return;
            }
        }
        arg1 -= 4;
        component = arg1 & 3;
        index = (u32)arg1 >> 2;
        switch (component) {
        case 0: *(s16 *)((u8 *)arg0 + index * 8 + 0x24) = arg2; return;
        case 1: *(s16 *)((u8 *)arg0 + index * 8 + 0x26) = arg2; return;
        case 2: *(s16 *)((u8 *)arg0 + index * 8 + 0x28) = arg2; return;
        case 3: *(s16 *)((u8 *)arg0 + index * 8 + 0x2A) = arg2; return;
        }
    } else if (arg1 >= 0x20) {
        return;
    } else {
        s32 adjusted = arg1 - 0x10;
        value = arg2 & ~(arg2 >> 31);
        byte = 0xFF;
        if ((s16)value <= 0xFF) byte = value;
        index = (u32)adjusted >> 2;
        component = adjusted & 3;
        switch (component) {
        case 0: *((u8 *)arg0 + index * 4 + 0x3C) = byte; return;
        case 1: *((u8 *)arg0 + index * 4 + 0x3D) = byte; return;
        case 2: *((u8 *)arg0 + index * 4 + 0x3E) = byte; return;
        case 3: *((u8 *)arg0 + index * 4 + 0x3F) = byte; return;
        }
    }
}

#pragma push
#pragma opt_lifetimes off
extern "C" s32 fn_800DA094(void *arg0, register s32 arg1, register u8 arg2) {
    float matrix[3][4];
    struct Fn800DA094TexObj { s32 fields[8]; };
    Fn800DA094TexObj texture;
    float indirectMatrix[6];
    u8 texMatrices[10];
    int palette[3];
    u16 tev1[4];
    u16 tev2[4];
    u16 tev3[4];
    s32 sp30;
    u8 usedIndirect[3];
    s32 sp28;
    u8 alphaColor[4];
    u8 channelColor[4];
    u8 constant0[4];
    u8 constant1[4];
    u8 constant2[4];
    u8 constant3[4];
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r21_3;
    s32 *var_r22_2;
    s32 var_r26;
    s32 var_r21;
    register const char *data = lbl_8031F990;
    register s32 var_r21_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r3_3;
    s32 temp_r3_7;
    s32 temp_r3_9;
    s32 temp_r6;
    s32 temp_r8_2;
    register s32 var_r23_3;
    s32 var_r23_5;
    s32 var_r24;
    register s32 var_r25;
    s32 var_r27_2;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r7;
    u32 temp_r0_10;
    u32 temp_r0_4;
    u32 temp_r3;
    u32 temp_r3_4;
    u32 temp_r3_8;
    u32 temp_r5;
    u32 temp_r7;
    u32 temp_r8;
    u32 temp_r9;
    u32 temp_r9_3;
    u32 temp_r9_4;
    register u32 var_r23;
    register u32 var_r23_6;
    register u32 var_r23_7;
    register u32 var_r24_2;
    u8 *var_r23_4;
    u8 *var_r28_3;
    u8 temp_r0_12;
    u8 temp_r0_3;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r10;
    u8 temp_r28;
    u8 temp_r3_2;
    u8 temp_r3_6;
    u8 temp_r5_5;
    u8 temp_r5_6;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r9_2;
    u8 var_r22_3;
    u8 stage;
    u32 var_r23_2;
    u32 var_r24_3;
    s32 var_r24_4;
    u32 var_r28_2;
    u32 temp_r0_11;
    u32 temp_r0_13;
    u32 temp_r22;
    u32 temp_r3_5;
    u32 temp_r6_2;
    u32 temp_r6_6;
    u32 temp_r6_7;
    u32 temp_r7_2;
    register u8 *var_r21_4;
    register u8 *var_r21_5;
    register u8 *var_r22;
    register u32 var_r27;
    Fn800DA094TexObj *var_r28;

    var_r26 = 1;
    var_r21 = 0;
    GXSetNumChans(1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x4C);
    if ((temp_r3 >> 8U) & 1) {
        temp_r6 = ((temp_r3 >> 0x12U) & 0x3C) + ((temp_r3 >> 0x17U) & 0x1E0);
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r3 >> 0x18U) & 0xF) * 0x14);
        temp_r22 = temp_r6 + temp_r0;
        GXSetChanCtrl(0, 0, 0, *(u8 *)(temp_r6 + temp_r0), 0, 0, 2);
        GXSetChanCtrl(2, 0, 0, M2C_FIELD(temp_r22, u8 *, 1), 0, 0, 2);
        temp_r3_2 = M2C_FIELD(temp_r22, u8 *, 0);
        var_r26 = 1;
        if (((s32) temp_r3_2 != 1) && ((s32) M2C_FIELD(temp_r22, u8 *, 1) != 1)) {
            var_r26 = 0;
        }
        var_r21 = 0;
        if (((s32) temp_r3_2 == 0) || ((s32) M2C_FIELD(temp_r22, u8 *, 1) == 0)) {
            var_r21 = 1;
        }
    } else {
        GXSetChanCtrl(4, 0, 0, 1U, 0, 0, 2);
    }
    var_r25 = 0;
    if (var_r26 != 0) {
        var_r25 = 1;
        if (arg1 == 0) {
            var_r25 = 0;
        }
    }
    if (var_r21 != 0) {
        temp_r5 = M2C_FIELD(arg0, u32 *, 0x4C);
        sp30 = -1;
        if ((temp_r5 >> 7U) & 1) {
            temp_r3_3 = ((temp_r5 >> 6U) & 4) + (((temp_r5 >> 0x18U) & 0xF) * 0x14);
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r5 >> 0x12U) & 0x3C) + ((temp_r5 >> 0x17U) & 0x1E0));
            temp_r6_2 = temp_r3_3 + temp_r0_2;
            ((u8 *)&sp30)[0] = *(u8 *)(temp_r3_3 + temp_r0_2);
            ((u8 *)&sp30)[1] = M2C_FIELD(temp_r6_2, u8 *, 1);
            ((u8 *)&sp30)[2] = M2C_FIELD(temp_r6_2, u8 *, 2);
            ((u8 *)&sp30)[3] = M2C_FIELD(temp_r6_2, u8 *, 3);
        }
        sp28 = (s32) sp30;
        ((void (*)(void *, void *, s32))MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc)(&alphaColor[0], &sp28, arg2);
        ((u8 *)&sp30)[0] = alphaColor[0];
        ((u8 *)&sp30)[1] = alphaColor[1];
        ((u8 *)&sp30)[2] = alphaColor[2];
        ((u8 *)&sp30)[3] = alphaColor[3];
        channelColor[0] = alphaColor[0];
        channelColor[1] = alphaColor[1];
        channelColor[2] = alphaColor[2];
        channelColor[3] = alphaColor[3];
        ((int (*)(int, u8 *))GXSetChanMatColor_Internal)(4, &channelColor[0]);
        var_r25 = var_r25 != 0 || (u32)sp30 != 0xFFFFFFFF;
    }
    var_r24 = 0;
    texMatrices[0] = 0;
    texMatrices[1] = 0;
    texMatrices[2] = 0;
    texMatrices[3] = 0;
    texMatrices[4] = 0;
    texMatrices[5] = 0;
    texMatrices[6] = 0;
    texMatrices[7] = 0;
    texMatrices[8] = 0;
    texMatrices[9] = 0;
    GXSetNumTexGens(((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x14U) & 0xF);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x14U) & 0xF) {
        temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x4C);
        var_r23 = 0U;
        var_r27 = ((temp_r3_4 >> 0x17U) & 0x1E0) + (M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r3_4 >> 0x18U) & 0xF) * 0x14));
        goto loop_30_test;
    loop_30_body:
        if ((s32) M2C_FIELD(var_r27, u8 *, 0) == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F990, 0x508, data + 0x4D0);
        }
        temp_r28 = M2C_FIELD(var_r27, u8 *, 2);
        if ((s32) M2C_FIELD(var_r27, u8 *, 0) == 1) {
            var_r4 = 0;
            if ((temp_r28 == 0x3C) || ((u32) (((u32)temp_r28 - 0x1EU) / 3U) < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x18U) & 0xF))) {
                var_r4 = 1;
            }
            if (var_r4 == 0) {
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F990, 0x50E, data + 0x518);
            }
            if (temp_r28 != 0x3C) {
                var_r24 = 1;
                (&texMatrices[0])[((u32)temp_r28 - 0x1EU) / 3U] = 1;
            }
        }
        GXSetTexCoordGen2((GXTexCoordID)var_r23, (GXTexGenType)M2C_FIELD(var_r27, u8 *, 0), (GXTexGenSrc)M2C_FIELD(var_r27, u8 *, 1), temp_r28, 0, 0x7D);
        var_r27 += 4;
        var_r23 += 1;
    loop_30_test:
        if (var_r23 < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x14U) & 0xF)) goto loop_30_body;
    }
    if (var_r24 != 0) {
        var_r23_2 = 0;
        temp_r21 = M2C_FIELD(arg0, u32 *, 0x58) + (((u32) M2C_FIELD(arg0, u32 *, 0x4C) >> 0x17U) & 0x1E0);
        goto loop_36_check;
    loop_36_body:
        if ((s32) (&texMatrices[0])[(u8)var_r23_2] != 0) {
            fn_800D7C54((int *)matrix, temp_r21 + ((u8)var_r23_2 * 0x14));
            GXLoadTexMtxImm((int *)matrix, ((((u8)var_r23_2 * 4) & 0x3FC) - (u8)var_r23_2) + 0x1E, 1);
        }
        var_r23_2 += 1;
    loop_36_check:
        if ((u8)var_r23_2 < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x18U) & 0xF)) {
            goto loop_36_body;
        }
    }
    if (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x1CU) != 0) {
        var_r28 = (Fn800DA094TexObj *)M2C_FIELD(arg0, u32 *, 0x58);
        var_r23_3 = 0;
        var_r24_2 = 0U;
        goto loop_43_test;
    loop_43_body:
        texture = *(struct Fn800DA094TexObj *)var_r28;
        if ((u32) (((s32 (*)(s32 *))GXGetTexObjMipMap)(&texture.fields[0]) - 8) <= 1U) {
            temp_r3_5 = (u32)GXGetTexObjHeight(&texture.fields[0]);
            if (temp_r3_5 != 0) {
                GXInitTlutObj(&palette[0], M2C_FIELD(temp_r3_5, s32 *, 8), M2C_FIELD(temp_r3_5, s32 *, 4), M2C_FIELD(temp_r3_5, u16 *, 0));
                GXLoadTlut(&palette[0], var_r23_3);
                GXInitTexObjTlut(&texture.fields[0], var_r23_3);
                var_r23_3 += 1;
            }
        }
        GXLoadTexObj(&texture.fields[0], var_r24_2);
        var_r28 += 1;
        var_r24_2 += 1;
    loop_43_test:
        if (var_r24_2 < (u32) ((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x1CU)) goto loop_43_body;
    }
    u16 color1a = M2C_FIELD(arg0, volatile u16 *, 0x24);
    u16 color1b = M2C_FIELD(arg0, volatile u16 *, 0x26);
    tev1[0] = color1a;
    tev1[1] = color1b;
    u16 color1c = M2C_FIELD(arg0, volatile u16 *, 0x28);
    u16 color1d = M2C_FIELD(arg0, volatile u16 *, 0x2A);
    tev1[2] = color1c;
    tev1[3] = color1d;
    ((int (*)(int, u16 *))GXSetTevColorS10)(1, (u16 *)&tev1[0]);
    u16 color2a = M2C_FIELD(arg0, volatile u16 *, 0x2C);
    u16 color2b = M2C_FIELD(arg0, volatile u16 *, 0x2E);
    tev2[0] = color2a;
    tev2[1] = color2b;
    u16 color2c = M2C_FIELD(arg0, volatile u16 *, 0x30);
    u16 color2d = M2C_FIELD(arg0, volatile u16 *, 0x32);
    tev2[2] = color2c;
    tev2[3] = color2d;
    ((int (*)(int, u16 *))GXSetTevColorS10)(2, (u16 *)&tev2[0]);
    u16 color3a = M2C_FIELD(arg0, volatile u16 *, 0x34);
    u16 color3b = M2C_FIELD(arg0, volatile u16 *, 0x36);
    tev3[0] = color3a;
    tev3[1] = color3b;
    u16 color3c = M2C_FIELD(arg0, volatile u16 *, 0x38);
    u16 color3d = M2C_FIELD(arg0, volatile u16 *, 0x3A);
    tev3[2] = color3c;
    tev3[3] = color3d;
    ((int (*)(int, u16 *))GXSetTevColorS10)(3, (u16 *)&tev3[0]);
    constant0[0] = M2C_FIELD(arg0, u8 *, 0x3C);
    constant0[1] = M2C_FIELD(arg0, u8 *, 0x3D);
    constant0[2] = M2C_FIELD(arg0, u8 *, 0x3E);
    constant0[3] = M2C_FIELD(arg0, u8 *, 0x3F);
    GXSetTevKColor(0, &constant0[0]);
    constant1[0] = M2C_FIELD(arg0, u8 *, 0x40);
    constant1[1] = M2C_FIELD(arg0, u8 *, 0x41);
    constant1[2] = M2C_FIELD(arg0, u8 *, 0x42);
    constant1[3] = M2C_FIELD(arg0, u8 *, 0x43);
    GXSetTevKColor(1, &constant1[0]);
    constant2[0] = M2C_FIELD(arg0, u8 *, 0x44);
    constant2[1] = M2C_FIELD(arg0, u8 *, 0x45);
    constant2[2] = M2C_FIELD(arg0, u8 *, 0x46);
    constant2[3] = M2C_FIELD(arg0, u8 *, 0x47);
    GXSetTevKColor(2, &constant2[0]);
    constant3[0] = M2C_FIELD(arg0, u8 *, 0x48);
    constant3[1] = M2C_FIELD(arg0, u8 *, 0x49);
    constant3[2] = M2C_FIELD(arg0, u8 *, 0x4A);
    constant3[3] = M2C_FIELD(arg0, u8 *, 0x4B);
    GXSetTevKColor(3, &constant3[0]);
    temp_r8 = M2C_FIELD(arg0, u32 *, 0x4C);
    if ((temp_r8 >> 0xEU) & 1) {
        {
            u32 count = (temp_r8 >> 0x18U) & 0xF;
            u32 offsetA = (temp_r8 >> 0x12U) & 0x3C;
            u32 offsetB = (temp_r8 >> 0x17U) & 0x1E0;
            u32 groupA = (temp_r8 >> 5U) & 4;
            u32 groupB = (temp_r8 >> 6U) & 4;
            u32 base = M2C_FIELD(arg0, u32 *, 0x58);
            u32 left = count * 0x14 + (offsetA + offsetB);
            u32 right = base + (groupA + groupB);
            var_r21_2 = 0;
            var_r23_4 = (u8 *)(left + right);
        }
        do {
            temp_r0_3 = *var_r23_4;
            GXSetTevSwapModeTable(var_r21_2, temp_r0_3 & 3, (temp_r0_3 >> 2U) & 3, (temp_r0_3 >> 4U) & 3, (temp_r0_3 >> 6U) & 3);
            var_r21_2 += 1;
            var_r23_4 += 1;
        } while (var_r21_2 < 4);
    } else {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapModeTable(1, 0, 0, 0, 3);
        GXSetTevSwapModeTable(2, 1, 1, 1, 3);
        GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    }
    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x50);
    var_r23_5 = 0;
    usedIndirect[0] = 0;
    temp_r3_6 = (temp_r0_4 >> 9U) & 0x1F;
    usedIndirect[1] = 0;
    usedIndirect[2] = 0;
    if (temp_r3_6 != 0) {
        GXSetNumTevStages(temp_r3_6);
        temp_r9 = M2C_FIELD(arg0, u32 *, 0x4C);
        var_r24_3 = 0;
        var_r22 = (u8 *)(((temp_r9 >> 0xDU) & 0x1C) + (((temp_r9 >> 3U) & 4) + (((temp_r9 >> 4U) & 4) + (((temp_r9 >> 5U) & 4) + ((temp_r9 >> 0xCU) & 4)))) + (M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r9 >> 0x17U) & 0x1E0) + ((temp_r9 >> 0x12U) & 0x3C) + (((((temp_r9 >> 0x12U) & 3) + ((temp_r9 >> 0x18U) & 0xF)) * 0x14) + ((temp_r9 >> 6U) & 4)))));
        goto loop_55_test;
    loop_55_body:
        GXSetTevOrder(var_r24_3, M2C_FIELD(var_r22, u8 *, 0), (M2C_FIELD(var_r22, u8 *, 2) & ~0x100) | ((M2C_FIELD(var_r22, u8 *, 3) << 8) & 0x100), M2C_FIELD(var_r22, u8 *, 1));
        temp_r0_5 = M2C_FIELD(var_r22, u8 *, 3);
        GXSetTevSwapMode(var_r24_3, (temp_r0_5 >> 1U) & 3, (temp_r0_5 >> 3U) & 3);
        temp_r0_6 = M2C_FIELD(var_r22, u8 *, 5);
        temp_r5_5 = M2C_FIELD(var_r22, u8 *, 4);
        GXSetTevColorIn(var_r24_3, temp_r5_5 & 0xF, (temp_r5_5 >> 4U) & 0xF, temp_r0_6 & 0xF, (temp_r0_6 >> 4U) & 0xF);
        temp_r6_3 = M2C_FIELD(var_r22, u8 *, 6);
        temp_r0_7 = M2C_FIELD(var_r22, u8 *, 7);
        GXSetTevColorOp(var_r24_3, temp_r6_3 & 0xF, (temp_r6_3 >> 4U) & 3, (temp_r6_3 >> 6U) & 3, temp_r0_7 & 1, (temp_r0_7 >> 1U) & 3);
        GXSetTevKColorSel(var_r24_3, ((u8) M2C_FIELD(var_r22, u8 *, 7) >> 3U) & 0x1F);
        temp_r0_8 = M2C_FIELD(var_r22, u8 *, 9);
        temp_r5_6 = M2C_FIELD(var_r22, u8 *, 8);
        GXSetTevAlphaIn(var_r24_3, temp_r5_6 & 0xF, (temp_r5_6 >> 4U) & 0xF, temp_r0_8 & 0xF, (temp_r0_8 >> 4U) & 0xF);
        temp_r6_4 = M2C_FIELD(var_r22, u8 *, 0xA);
        temp_r0_9 = M2C_FIELD(var_r22, u8 *, 0xB);
        GXSetTevAlphaOp(var_r24_3, temp_r6_4 & 0xF, (temp_r6_4 >> 4U) & 3, (temp_r6_4 >> 6U) & 3, temp_r0_9 & 1, (temp_r0_9 >> 1U) & 3);
        GXSetTevKAlphaSel(var_r24_3, ((u8) M2C_FIELD(var_r22, u8 *, 0xB) >> 3U) & 0x1F);
        temp_r10 = M2C_FIELD(var_r22, u8 *, 0xF);
        temp_r6_5 = M2C_FIELD(var_r22, u8 *, 0xD);
        temp_r9_2 = M2C_FIELD(var_r22, u8 *, 0xE);
        temp_r21_2 = (temp_r6_5 >> 3U) & 0xF;
        sp8 = (temp_r10 >> 3U) & 1;
        spC = (temp_r10 >> 4U) & 3;
        GXSetTevIndirect(var_r24_3, M2C_FIELD(var_r22, u8 *, 0xC), temp_r10 & 3, temp_r6_5 & 7, temp_r21_2, temp_r9_2 & 7, (temp_r9_2 >> 3U) & 7, (temp_r10 >> 2U) & 1, sp8, spC);
        if ((temp_r21_2 >= 1) && (temp_r21_2 <= 3)) {
            var_r23_5 = 1;
            M2C_FIELD(&(&usedIndirect[0])[temp_r21_2], s8 *, -1) = 1;
        }
        var_r22 += 0x10;
        var_r24_3 += 1;
    loop_55_test:
        if (var_r24_3 < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 9U) & 0x1F)) goto loop_55_body;
        var_r25 = 1;
    } else {
        temp_r0_10 = temp_r0_4 >> 0x1CU;
        var_r24_4 = 0;
        if (temp_r0_10 == 0) {
            GXSetTevOrder(0, 0xFF, 0xFF, 4);
            GXSetTevColorIn(0, 0xF, 4, 0xA, 0xF);
            GXSetTevAlphaIn(0, 7, 2, 5, 7);
            var_r25 = 1;
            var_r24_4 = 1;
        } else {
            if (temp_r0_10 == 1) {
                GXSetTevOrder(0, 0, 0, 0xFF);
                GXSetTevColorIn(0, 2, 4, 8, 0xF);
                GXSetTevAlphaIn(0, 1, 2, 4, 7);
                var_r24_4 = 1;
            } else {
                if (temp_r0_10 == 2) {
                    GXSetTevOrder(0, 0, 0, 0xFF);
                    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
                    GXSetTevAlphaIn(0, 7, 7, 7, 4);
                    GXSetTevOrder(1, 1, 1, 0xFF);
                    GXSetTevColorIn(1, 8, 0, 0xE, 0xF);
                    GXSetTevAlphaIn(1, 4, 0, 6, 7);
                    GXSetTevKColorSel(1, M2C_FIELD(data, s32 *, 0x490));
                    GXSetTevKAlphaSel(1, M2C_FIELD(data, s32 *, 0x4B0));
                    var_r24_4 = 2;
                } else {
                    var_r21_3 = (s32 *)(data + 0x490);
                    var_r22_2 = (s32 *)(data + 0x4B0);
                    for (var_r28_2 = 0; var_r28_2 < (u32) ((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x1CU); var_r28_2++) {
                        stage = var_r24_4;
                        GXSetTevOrder(stage, var_r28_2, var_r28_2, 0xFF);
                        var_r7 = 0;
                        if ((s32) var_r28_2 == 0) {
                            var_r7 = 0xF;
                        }
                        var_r27_2 = 0;
                        if ((s32) var_r28_2 == 0) {
                            var_r27_2 = 7;
                        }
                        GXSetTevColorIn(stage, 0xF, 8, 0xE, var_r7);
                        GXSetTevAlphaIn(stage, 7, 4, 6, var_r27_2);
                        GXSetTevKColorSel(stage, *var_r21_3);
                        GXSetTevKAlphaSel(stage, *var_r22_2);
                        var_r24_4 += 1;
                        var_r21_3 += 1;
                        var_r22_2 += 1;
                    }
                }
                var_r5 = 0;
                if (((s16) M2C_FIELD(arg0, volatile u16 *, 0x24) == (s16) M2C_FIELD(&lbl_80565230, s16 *, 0)) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x26) == (s16) M2C_FIELD(&lbl_80565230, s16 *, 2)) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x28) == (s16) M2C_FIELD(&lbl_80565230, s16 *, 4)) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x2A) == (s16) M2C_FIELD(&lbl_80565230, s16 *, 6))) {
                    var_r5 = 1;
                }
                if (var_r5 != 0) {
                    var_r3_2 = 0;
                    if (((s16) M2C_FIELD(arg0, volatile u16 *, 0x2C) == 0xFF) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x2E) == 0xFF) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x30) == 0xFF) && ((s16) M2C_FIELD(arg0, volatile u16 *, 0x32) == 0xFF)) {
                        var_r3_2 = 1;
                    }
                    if (var_r3_2 == 0) {
                        goto block_82;
                    }
                } else {
                block_82:
                    stage = var_r24_4;
                    GXSetTevOrder(stage, 0xFF, 0xFF, 0xFF);
                    GXSetTevColorIn(stage, 2, 4, 0, 0xF);
                    GXSetTevAlphaIn(stage, 1, 2, 0, 7);
                    var_r24_4 += 1;
                }
            }
            if (var_r25 != 0) {
                stage = var_r24_4;
                GXSetTevOrder(stage, 0xFF, 0xFF, 4);
                GXSetTevColorIn(stage, 0xF, 0, 0xA, 0xF);
                GXSetTevAlphaIn(stage, 7, 0, 5, 7);
                var_r24_4 += 1;
            }
        }
        {
            u8 numStages = var_r24_4;
            for (var_r22_3 = 0; var_r22_3 < numStages; var_r22_3++) {
                stage = var_r22_3;
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevDirect(stage);
                GXSetTevSwapMode(stage, 0, 0);
            }
            GXSetNumTevStages(numStages);
        }
    }
    if (var_r23_5 != 0) {
        temp_r9_3 = M2C_FIELD(arg0, u32 *, 0x4C);
        var_r28_3 = &usedIndirect[0];
        var_r23_6 = 0U;
        temp_f30 = lbl_80560E8C;
        var_r21_4 = (u8 *)(((temp_r9_3 >> 0xCU) & 4) + ((temp_r9_3 >> 5U) & 4) + (((temp_r9_3 >> 4U) & 4) + ((temp_r9_3 >> 6U) & 4)) + ((((temp_r9_3 >> 0x18U) & 0xF) * 0x14) + (((temp_r9_3 >> 0x12U) & 0x3C) + ((temp_r9_3 >> 0x17U) & 0x1E0))) + (M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r9_3 >> 0xDU) & 0x1C) + ((temp_r9_3 >> 3U) & 4))));
        goto loop_94_test;
    loop_94_body:
        if ((s32) *var_r28_3 != 0) {
            temp_f31 = CosFIdx__Q24nw4r4mathFf(temp_f30 * M2C_FIELD(var_r21_4, f32 *, 8));
            temp_f1 = SinFIdx__Q24nw4r4mathFf(temp_f30 * M2C_FIELD(var_r21_4, f32 *, 8));
            temp_f2 = -temp_f1;
            indirectMatrix[0] = temp_f31 * M2C_FIELD(var_r21_4, f32 *, 0xC);
            indirectMatrix[1] = temp_f2 * M2C_FIELD(var_r21_4, f32 *, 0x10);
            indirectMatrix[2] = M2C_FIELD(var_r21_4, f32 *, 0);
            indirectMatrix[3] = temp_f1 * M2C_FIELD(var_r21_4, f32 *, 0xC);
            indirectMatrix[4] = temp_f31 * M2C_FIELD(var_r21_4, f32 *, 0x10);
            indirectMatrix[5] = M2C_FIELD(var_r21_4, f32 *, 4);
            #pragma push
            #pragma dont_inline on
            setIndirectTextureMatrix((void *)(var_r23_6 + 1), &indirectMatrix[0]);
            #pragma pop
        }
        var_r28_3 += 1;
        var_r21_4 += 0x14;
        var_r23_6 += 1;
    loop_94_test:
        if (var_r23_6 < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0x12U) & 3)) goto loop_94_body;
    }
    GXSetNumIndStages(((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0xFU) & 7);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0xFU) & 7) {
        temp_r9_4 = M2C_FIELD(arg0, u32 *, 0x4C);
        var_r23_7 = 0U;
        var_r21_5 = (u8 *)(((temp_r9_4 >> 3U) & 4) + (((temp_r9_4 >> 0xCU) & 4) + ((temp_r9_4 >> 5U) & 4) + (((temp_r9_4 >> 4U) & 4) + ((temp_r9_4 >> 6U) & 4))) + (M2C_FIELD(arg0, u32 *, 0x58) + ((((temp_r9_4 >> 0x18U) & 0xF) * 0x14) + (((temp_r9_4 >> 0x12U) & 0x3C) + ((temp_r9_4 >> 0x17U) & 0x1E0)))));
        goto loop_98_test;
    loop_98_body:
        GXSetIndTexOrder(var_r23_7, M2C_FIELD(var_r21_5, u8 *, 0), M2C_FIELD(var_r21_5, u8 *, 1));
        GXSetIndTexCoordScale(var_r23_7, M2C_FIELD(var_r21_5, u8 *, 2), M2C_FIELD(var_r21_5, u8 *, 3));
        var_r21_5 += 4;
        var_r23_7 += 1;
    loop_98_test:
        if (var_r23_7 < (u32) (((u32) M2C_FIELD(arg0, u32 *, 0x50) >> 0xFU) & 7)) goto loop_98_body;
    }
    temp_r7 = M2C_FIELD(arg0, u32 *, 0x4C);
    if ((temp_r7 >> 6U) & 1) {
        temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x58) + (((temp_r7 >> 6U) & 4) + (((temp_r7 >> 0xCU) & 4) + ((temp_r7 >> 5U) & 4)));
        temp_r3_7 = (((temp_r7 >> 0x18U) & 0xF) * 0x14) + (((temp_r7 >> 0x12U) & 0x3C) + ((temp_r7 >> 0x17U) & 0x1E0));
        temp_r6_6 = temp_r3_7 + temp_r0_11;
        temp_r0_12 = *(u8 *)(temp_r3_7 + temp_r0_11);
        GXSetAlphaCompare(temp_r0_12 & 0xF, M2C_FIELD(temp_r6_6, u8 *, 2), M2C_FIELD(temp_r6_6, u8 *, 1), (temp_r0_12 >> 4U) & 0xF, M2C_FIELD(temp_r6_6, u8 *, 3));
    } else {
        GXSetAlphaCompare(7, 0U, 0U, 7, 0U);
    }
    temp_r3_8 = M2C_FIELD(arg0, u32 *, 0x4C);
    if ((temp_r3_8 >> 5U) & 1) {
        temp_r8_2 = (temp_r3_8 >> 4U) & 4;
        temp_r7_2 = M2C_FIELD(arg0, u32 *, 0x58);
        temp_r0_13 = temp_r7_2 + (((temp_r3_8 >> 0xCU) & 4) + ((temp_r3_8 >> 5U) & 4) + (temp_r8_2 + ((temp_r3_8 >> 6U) & 4)));
        temp_r3_9 = (((temp_r3_8 >> 0x18U) & 0xF) * 0x14) + (((temp_r3_8 >> 0x12U) & 0x3C) + ((temp_r3_8 >> 0x17U) & 0x1E0));
        temp_r6_7 = temp_r3_9 + temp_r0_13;
        ((void (*)(u32, u32, u32, u32))GXSetBlendMode)(*(u8 *)(temp_r3_9 + temp_r0_13), M2C_FIELD(temp_r6_7, u8 *, 1), M2C_FIELD(temp_r6_7, u8 *, 2), M2C_FIELD(temp_r6_7, u8 *, 3));
    } else {
        ((void (*)(u32, u32, u32, u32))GXSetBlendMode)(1U, 4U, 5U, 0xFU);
    }
    return (var_r25 != 0) && (var_r26 != 0);
}
#pragma pop
 extern "C" void fn_800DAFA8(void *arg, void *obj) {
    /* C-callable thunk: invoke the virtual method at vtable slot 3 on obj, passing arg. */
    struct Dispatch {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void dispatch(void *);
    };
    ((Dispatch *)obj)->dispatch(arg);
}

#pragma push
#pragma opt_lifetimes off
extern "C" void fn_800DAFC4(void* arg0, u32 arg1) {
    extern const char lbl_8031F1FC[];
    extern const char lbl_8031F1D8[];
    register void* current;
    void* end;
    void* node;
    node = *(void**)((char*)arg0 + 0x1C);
    end = (char*)arg0 + 0x1C;
    while (node != end) {
        current = node;
        node = *(void**)node;
        if (arg1 != 0) {
            if (current == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
            if (*(u32*)((char*)current + 8) != arg1)
                continue;
        }
        {
            void* slot = current;
            Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator((char*)arg0 + 0x18, &slot);
        }
        if (current == 0)
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
        *(u32*)((char*)current + 8) = 0;
        *(u16*)((char*)current + 0xC) = 0;
    }
}
#pragma pop
extern "C" const char lbl_8031F1FC[];
extern "C" const char lbl_8031F1D8[];

extern "C" void fn_800DB084(void *layoutObject) {
    // Forward a zero argument to virtual slot 3 (0x14) of the layout interface object.
    struct LayoutIf {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void invoke(int);
    };
    ((LayoutIf *)layoutObject)->invoke(0);
}

static inline void AssertNode(void* node) {
    if (node == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
}

#pragma push
#pragma use_lmw_stmw off
/* nw4hbm::lyt::Material::Animate: walk the material's animation link list at
 * +0x1C and invoke Animate(index, this) on each active target's callback. */
extern "C" void fn_800DB098(void* material, void* option) {
    struct AnimTarget {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void Animate(u16, void*);
    };
    extern const char lbl_8031F1FC[];
    extern const char lbl_8031F1D8[];
    u8* base = (u8*)material;
    struct { void *node; } cursor;
    cursor.node = *(void**)(base + 0x1C);
    void *&link = cursor.node;
    struct { void *end; } sentinel;
    sentinel.end = base + 0x1C;
    void *&head = sentinel.end;
    while (link != head) {
        if (link == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
        if (*(u8*)((u8*)link + 0xE) == 0) {
            if (link == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
            AnimTarget* animTarget = *(AnimTarget**)((u8*)link + 8);
            if (link == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
            animTarget->Animate(*(u16*)((u8*)link + 0xC), material);
        }
        link = *(void**)link;
    }
}
#pragma pop
extern "C" void AddAnimationLink__Q36nw4hbm3lyt8MaterialFPQ36nw4hbm3lyt13AnimationLink(void* material, void* animLink) {
    // nw4hbm::lyt::Material::AddAnimationLink(AnimationLink*): append an
    // AnimationLink to the material's animation-link list, the
    // ut::detail::LinkListImpl at +0x18, inserting at its end() sentinel
    // (+0x1C).  An AnimationLink is its own ut::LinkNode, so it is linked in
    // as it stands; the link's AnimTransform at +8 is what
    // Material::FindAnimationLink (fn_800DB1E0) later searches the list by.
    extern const char lbl_8031FF54[]; /* "LinkList.h" */
    extern const char lbl_8031FF30[]; /* "NW4HBM:Pointer must not be NULL (p)" */
    register void* endIter = (char*)material + 0x1C;
    void* iterSlot;

    if (animLink == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031FF54, 0x233, lbl_8031FF30);
    }
    iterSlot = endIter;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((char*)material + 0x18, &iterSlot, animLink);
}

extern "C" void fn_800DB1E0(char* material) {
    /* Material::FindAnimationLink thunk: advance from the Material to its
     * animation-link list (ut::detail::LinkListImpl at +0x18) and forward to
     * the circular-list search by animation transform. */
    searchAnimationLinkList(material + 0x18);
}

extern "C" void fn_800DB1E8(void *obj, void *unused, s32 flag) {
    /* Calls virtual slot 6 on obj; if it returns non-null, sets byte +0xE to 1 when flag is 0, else 0. */
    void *target = ((Dummy_800DB1E8 *)obj)->call();
    if (target != 0) {
        u32 leadingZeros = __cntlzw((u32)flag);
        s32 isZero = leadingZeros / 0x20;
        *(s8 *)((u8 *)target + 0xE) = (s8)isZero;
    }
}

extern "C" u16 GXGetTexObjWrapS(void *);
extern "C" u16 GXGetTexObjWrapT(void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma opt_propagation off
extern "C" void GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc(f32 *out, void *material, u8 index) {
    u32 texObj[8];
    u32 count;
    u32 word7, word6, word5, word4, word3, word2, word1, word0;
    f32 defaultValue;
    f32 wrapT;
    u16 wrapS;
    const char *file = (const char *)&lbl_8031F990;

    count = *(u32 *)((u8 *)material + 0x50) >> 28;
    if (index >= count) {
        defaultValue = lbl_80560E90;
        out[0] = defaultValue;
        out[1] = defaultValue;
        return;
    }

    if ((void *)texObj == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)(file + 0), 0x3DC, file + 0x42C);
    }

    count = *(u32 *)((u8 *)material + 0x50) >> 28;
    if (index >= count) {
        Panic__Q26nw4hbm2dbFPCciPCce(file, 0x3DD, file + 0x458);
    }

    u32 *base = (u32 *)*(void **)((u8 *)material + 0x58);
    u32 *src = base + (((u32)index << 5) / 4);
    word0 = ((volatile u32 *)src)[0];
    word1 = ((volatile u32 *)src)[1];
    texObj[0] = word0;
    texObj[1] = word1;
    word2 = ((volatile u32 *)src)[2];
    word3 = ((volatile u32 *)src)[3];
    texObj[2] = word2;
    texObj[3] = word3;
    word4 = ((volatile u32 *)src)[4];
    word5 = ((volatile u32 *)src)[5];
    texObj[4] = word4;
    texObj[5] = word5;
    word6 = ((volatile u32 *)src)[6];
    word7 = ((volatile u32 *)src)[7];
    texObj[6] = word6;
    texObj[7] = word7;

    ((void (*)(void *, int, u32, void *))GXGetTexObjWidth)(texObj, 0, word6, src);
    wrapT = (f32)GXGetTexObjWrapT(texObj);
    wrapS = GXGetTexObjWrapS(texObj);
    out[1] = wrapT;
    out[0] = (f32)wrapS;
}
#pragma opt_propagation reset
extern "C" s32 fn_80128668();
extern "C" void searchAnimationLinkList(void*);
extern "C" s32 fn_800DB398(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree
     * when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

void *__ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(void *pane, const void *resource) {
    /* Construct an nw4hbm::lyt::Pane in place from a res::Pane resource: install
     * the base Pane vtable, clear the flags, make both LinkLists empty (self-
     * pointing sentinel nodes at +0x14 and +0x20), default the size fields to
     * zero, then copy the names and the transform/size floats out of the resource. */
    u32 zero = 0;
    void *childListSentinel = (u8 *)pane + 0x14;
    f32 defaultSize = lbl_80560EA8;
    void *secondListSentinel = (u8 *)pane + 0x20;
    *(volatile u32 *)((u8 *)pane + 0x14) = zero;
    *(volatile u32 *)((u8 *)pane + 0x18) = zero;
    *(volatile u32 *)((u8 *)pane + 0x20) = zero;
    *(volatile u32 *)((u8 *)pane + 0x24) = zero;
    *(volatile u32 *)((u8 *)pane + 4) = zero;
    *(volatile u32 *)((u8 *)pane + 8) = zero;
    *(volatile u32 *)pane = (u32)lbl_8032012C;
    *(u32 *)((u8 *)pane + 0x10) = zero;
    *(void **)((u8 *)pane + 0x14) = childListSentinel;
    *(void **)((u8 *)pane + 0x18) = childListSentinel;
    *(u32 *)((u8 *)pane + 0x1C) = zero;
    *(void **)((u8 *)pane + 0x20) = secondListSentinel;
    *(void **)((u8 *)pane + 0x24) = secondListSentinel;
    *(f32 *)((u8 *)pane + 0x4C) = defaultSize;
    *(f32 *)((u8 *)pane + 0x50) = defaultSize;
    *(u32 *)((u8 *)pane + 0xC) = zero;
    *(u32 *)((u8 *)pane + 0x28) = zero;
    *((u8 *)pane + 0xD0) = (u8)zero;
    *((u8 *)pane + 0xCC) = *((const u8 *)resource + 9);
    strncpy((char *)pane + 0xB4, (const char *)resource + 0xC, 0x10);
    strncpy((char *)pane + 0xC4, (const char *)resource + 0x1C, 8);
    *(f32 *)((u8 *)pane + 0x2C) = *(const f32 *)((const u8 *)resource + 0x24);
    *(f32 *)((u8 *)pane + 0x30) = *(const f32 *)((const u8 *)resource + 0x28);
    *(f32 *)((u8 *)pane + 0x34) = *(const f32 *)((const u8 *)resource + 0x2C);
    *(f32 *)((u8 *)pane + 0x38) = *(const f32 *)((const u8 *)resource + 0x30);
    *(f32 *)((u8 *)pane + 0x3C) = *(const f32 *)((const u8 *)resource + 0x34);
    *(f32 *)((u8 *)pane + 0x40) = *(const f32 *)((const u8 *)resource + 0x38);
    *(f32 *)((u8 *)pane + 0x44) = *(const f32 *)((const u8 *)resource + 0x3C);
    *(f32 *)((u8 *)pane + 0x48) = *(const f32 *)((const u8 *)resource + 0x40);
    *(f32 *)((u8 *)pane + 0x4C) = *(const f32 *)((const u8 *)resource + 0x44);
    *(f32 *)((u8 *)pane + 0x50) = *(const f32 *)((const u8 *)resource + 0x48);
    *((u8 *)pane + 0xCD) = *((const u8 *)resource + 0xA);
    *((u8 *)pane + 0xCE) = *((const u8 *)resource + 0xA);
    *((u8 *)pane + 0xCF) = *((const u8 *)resource + 8);
    return pane;
}

extern "C" const char lbl_8031E908[];
extern "C" const char lbl_8031E92C[];
#pragma push
#pragma opt_common_subs off
extern "C" void *__dt__Q36nw4hbm3lyt4PaneFv(void *self, s32 del) {
    /* nw4hbm::lyt::Pane destructor: restores the base vtable, then unlinks and
     * destroys each child pane of the child list at +0x10 (freeing the child's
     * allocation, whose LinkListNode header sits 4 bytes before the object, when
     * its +0xCC "owned" flag is clear), runs the base +0x50 virtual destructor,
     * frees the attached object at +0x28 when its +0x54 flag is clear, destroys
     * the two LinkListImpl lists at +0x1C and +0x10, and when del > 0 frees this
     * Pane itself through fn_80128668. */
    struct PaneDispatch { virtual void Destroy(s32); };
    struct PaneObject : PaneDispatch, GroupListNode {};
    struct PaneList { u32 count; GroupListNode* first; GroupListNode* last; };
    struct PaneLayout {
        void* vtable;
        u32 pad0, pad1, pad2;
        PaneList childList;
        PaneList secondList;
    };
    PaneLayout* pane = (PaneLayout*)self;
    struct { GroupListNode *v; } nodeH;
    struct { GroupListNode *endV; } endH;
    GroupListNode *&node = nodeH.v;
    GroupListNode *&end = endH.endV;
    GroupListNode* current;
    if (pane != 0) {
        nodeH.v = pane->childList.first;
        endH.endV = (GroupListNode*)&pane->childList.first;
        pane->vtable = lbl_8032012C;
        while (node != end) {
            current = node;
            void* slot;
            node = node->next;
            slot = current;
            Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(&pane->childList, &slot);
            if (current == 0) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            if (*(u8*)((char*)current + 0xCC) == 0) {
                if (current == 0) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
                static_cast<PaneObject&>(*current).Destroy(-1);
                if (current == 0) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
                char* p = (char*)current - 4;
                if (p == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031E92C, 0x193, lbl_8031E908);
                MEMFreeToAllocator(sHbmTextAllocator, p);
            }
        }
        ((SelfVtable8020*)self)->destroy(0);
        void* child = *(void**)((char*)self + 0x28);
        if (child != 0 && *(u8*)((char*)child + 0x54) == 0) {
            ((ChildVtable8020*)child)->destroy(-1);
            MEMFreeToAllocator(sHbmTextAllocator, *(void**)((char*)self + 0x28));
        }
        if (&pane->secondList != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv(&pane->secondList, 0);
        if (&pane->childList != 0) __dt__Q46nw4hbm2ut6detail12LinkListImplFv(&pane->childList, 0);
        if (del > 0) ((void (*)(void*))fn_80128668)(self);
    }
    return self;
}
#pragma pop
extern "C" const char lbl_8031FF90[];
extern "C" const char lbl_80320250[];
extern "C" const char lbl_8032022C[];
extern "C" void AppendChild__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt4Pane(void* arg0, void* arg1) {
    register void* iterator = (u8*)arg0 + 0x14;
    register const char* messages = &lbl_8031FF90[0];
    register void* child = arg1;
    register void* parent = arg0;
    void* slot;
    if (child == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&messages[0], 0xFD, messages + 0x10);
    if (*(void**)((u8*)child + 0xC) != 0)
        Panic__Q26nw4hbm2dbFPCciPCce(&messages[0], 0xFE, messages + 0x3C);
    if (child == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80320250, 0x233, lbl_8032022C);
    slot = iterator;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((u8*)parent + 0x10, &slot, (u8*)child + 4);
    *(void**)((u8*)child + 0xC) = parent;
}

extern "C" void fn_800DB76C(f32 *out, void *self, f32 *arg2) {
    struct VR2 {
        f32 y;
        f32 x;
    };
    f32 c = 0.0f;
    out[0] = c;
    out[1] = c;
    out[2] = c;
    out[3] = c;
    VR2 pos;
    VR2 returned = ((VR2 (*)(void *))GetVtxPos__Q34nw4r3lyt4PaneCFv)(self);
    *(volatile f64 *)&pos = *(volatile f64 *)&returned;
    f32 h = arg2[0xE];
    f32 w = arg2[0x10];
    f32 sw = *(f32 *)((u8 *)self + 0x4C);
    f32 sh = *(f32 *)((u8 *)self + 0x50);
    f32 x = pos.x;
    f32 y = pos.y;
    f32 diff = w - h;
    f32 nx = sw + x;
    f32 ny = y + sh;
    out[0] = x;
    out[1] = y;
    out[2] = nx;
    out[3] = ny;
    BOOL flip = diff < 0.0f;
    if (flip) {
        out[1] = -y;
        out[3] = -ny;
    }
}

extern "C" void storeNotFoundSentinel(s32 *outValue) {
    /* Store the invalid / not-found sentinel (-1) through outValue. */
    *outValue = -1;
}

extern "C" void emptyLayoutNoOpHook(void) {
    /* Empty default hook in the nw4hbm layout code; no action to perform. */
}

/* Returns the requested color element for this pane, or the byte at 0xCD for index 0x10. */
extern "C" u8 GetColorElement__Q36nw4hbm3lyt4PaneCFUl(void* self, u32 index) {
    extern const char lbl_8031FF90[];
    extern const char lbl_80320090[];
    if (index >= 0x11) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031FF90, 0x13F, lbl_80320090);
    struct Obj {
        virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
        virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
        virtual void a8(); virtual void a9(); virtual void a10();
        virtual u8 v11(u32);
    };
    switch (index) {
    case 0x10:
        return *((u8*)self + 0xCD);
    default:
        return ((Obj*)self)->v11(index);
    }
}

/* nw4hbm::lyt::Pane::SetColorElement(u32 idx, u8 value) from lyt_pane.cpp:
 * set one of this pane's animation-target colour elements. An out-of-range
 * index trips the assert; the last element (index 0x10) is the pane's own
 * byte at +0xCD, and indices 0..0xF are delegated to the subclass hook in
 * vtable slot 0x38 (the base Pane hook SetVtxColorElement__Q36nw4hbm3lyt4PaneFUlUc stores nothing). */
extern "C" void SetColorElement__Q36nw4hbm3lyt4PaneFUlUc(void* self, u32 index, u8 color) {
    extern const char lbl_8031FF90[]; /* "lyt_pane.cpp" */
    extern const char lbl_80320090[]; /* "NW4HBM:Failed assertion idx < ANIMTARGET_PANE_COLOR_MAX" */
    #define sAssertFile_pane     lbl_8031FF90
    #define sAssertIdxPaneColor  lbl_80320090
    enum { ANIMTARGET_PANE_COLOR_MAX = 0x11 };
    if (index >= ANIMTARGET_PANE_COLOR_MAX) Panic__Q26nw4hbm2dbFPCciPCce(sAssertFile_pane, 0x14E, sAssertIdxPaneColor);
    struct Pane {
        virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
        virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
        virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
        virtual void setColorElement(u32, u8);
    };
    switch (index) {
    case ANIMTARGET_PANE_COLOR_MAX - 1:
        *((u8*)self + 0xCD) = color; /* the pane's own colour element */
        break;
    default:
        ((Pane*)self)->setColorElement(index, color);
        break;
    }
}

/* Return 0xFF, the default/invalid sentinel used by nw4hbm::lyt panes (color-element indices are 0..0x10). */
extern "C" s32 getNotFoundSentinel(void) { return 0xFF; }

extern "C" void SetVtxColorElement__Q36nw4hbm3lyt4PaneFUlUc(void) {
    /* Base nw4hbm::lyt::Pane virtual color-element setter (vtable slot 12, the
     * target of SetColorElement()'s call for indices 0..0xF): the base class
     * stores nothing, so this override does nothing. Subclasses override it. */
}

#pragma use_lmw_stmw off
extern "C" void* FindPaneByName__Q36nw4hbm3lyt4PaneFPCcb(void* self, const char* name, bool recursive) {
    /* Find a child pane by name (self's own name at +0xB4 is checked first);
       when recursive, search all child panes depth-first through the child list. */
    extern s32 resNameEquals(void*);
    extern const char sAssertFileLinkList[];
    extern const char sAssertPNotNull[];
    if (resNameEquals((u8*)self + 0xB4))
        return self;
    if (recursive) {
        u8* pane = (u8*)self;
        struct { void *node; } cursor;
        cursor.node = *(void**)(pane + 0x14);
        void *&node = cursor.node;
        struct { void *end; } sentinel;
        sentinel.end = pane + 0x14;
        void *&end = sentinel.end;
        while (node != end) {
            if (!node)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            struct PaneVTable {
                virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
                virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
                virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
                virtual void v12(); virtual void* findPane(const char*, bool);
            };
            void* result = ((PaneVTable*)((u8*)node - 4))->findPane(name, true);
            if (result)
                return result;
            node = *(void**)node;
        }
    }
    return 0;
}
extern "C" int materialNameEquals(const char*, const char*);
extern "C" const char sAssertFileLinkList[];
extern "C" const char sAssertPNotNull[];
extern "C" const char lbl_8031F1D8[];
extern "C" const char lbl_8031F1FC[];
/* Find the material with the given name on this pane, optionally searching child panes. */
extern "C" void* FindMaterialByName__Q36nw4hbm3lyt4PaneFPCcb(void* self, const char* name, bool recursive) {
    struct PaneVTable {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13();
        virtual void* find(const char*, bool);
    };
    void* material = *(void**)((u8*)self + 0x28);
    if (material != 0 && ((int (*)(const char*, const char*))materialNameEquals)((const char*)((u8*)material + 4), name))
        return *(void**)((u8*)self + 0x28);
    if (recursive) {
        u8* pane = (u8*)self;
        struct { void *node; } cursor;
        cursor.node = *(void**)(pane + 0x14);
        void *&node = cursor.node;
        struct { void *end; } sentinel;
        sentinel.end = pane + 0x14;
        void *&end = sentinel.end;
        while (node != end) {
            if (!node)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            PaneVTable* child = (PaneVTable*)((u8*)node - 4);
            void* result = child->find(name, true);
            if (result != 0)
                return result;
            node = *(void**)node;
        }
    }
    return 0;
}

void nw4hbm::lyt::Pane::CalculateMtx(const nw4hbm::lyt::DrawInfo &arg1) {
    u8 *pane = (u8 *)this;
    u8 *info = (u8 *)&arg1;
    volatile const u8 *flagInfo = (volatile const u8 *)info;
    u8 scaleByte;
    u32 scaleX, scaleY;
    f32 *sx = (f32 *)&scaleX;
    f32 *sy = (f32 *)&scaleY;
    struct Local {
        f32 mtx10[12];
        f32 mtx40[12];
        f32 mtx70[12];
    } frame;
    union { struct { u32 hi, lo; } words; f64 number; } alphaBits;
    f32 opacity;
    s32 saveBit;
    s32 changeOpacity;
    register u8 *node;

    if ((pane[0xCF] & 1) == 0 && ((flagInfo[0x50] >> 4) & 1) != 0) {
        scaleByte = flagInfo[0x50];
        scaleX = *(volatile u32 *)(pane + 0x44);
        scaleY = *(volatile u32 *)(pane + 0x48);
        if (((scaleByte >> 5) & 1) != 0) {
            if ((pane[0xCF] & 4) != 0) {
                *sx *= *(const f32 *)(info + 0x44);
                *sy *= *(const f32 *)(info + 0x48);
            }
        }
        PSMTXScale(frame.mtx40, *sx, *sy, lbl_80560EAC);
        PSMTXInverse(frame.mtx10, 0x78, lbl_80560EB0 * *(f32 *)(pane + 0x38));
        PSMTXConcat(frame.mtx10, frame.mtx40, frame.mtx70);
        PSMTXInverse(frame.mtx10, 0x79, lbl_80560EB0 * *(f32 *)(pane + 0x3C));
        PSMTXConcat(frame.mtx10, frame.mtx70, frame.mtx40);
        PSMTXInverse(frame.mtx10, 0x7A, lbl_80560EB0 * *(f32 *)(pane + 0x40));
        PSMTXConcat(frame.mtx10, frame.mtx40, frame.mtx70);
        PSMTXRotTrig(frame.mtx70, pane + 0x54, *(f32 *)(pane + 0x2C), *(f32 *)(pane + 0x30), *(f32 *)(pane + 0x34));

        if (*(u8 **)(pane + 0xC) != 0) {
            PSMTXConcat((f32 *)(*(u8 **)(pane + 0xC) + 0x84), (f32 *)(pane + 0x54), (f32 *)(pane + 0x84));
        } else if (((flagInfo[0x50] >> 7) & 1) != 0) {
            *(u32 *)(pane + 0x84) = *(u32 *)(pane + 0x54);
            *(u32 *)(pane + 0x88) = *(u32 *)(pane + 0x58);
            *(u32 *)(pane + 0x8C) = *(u32 *)(pane + 0x5C);
            *(u32 *)(pane + 0x90) = *(u32 *)(pane + 0x60);
            *(u32 *)(pane + 0x94) = *(u32 *)(pane + 0x64);
            *(u32 *)(pane + 0x98) = *(u32 *)(pane + 0x68);
            *(u32 *)(pane + 0x9C) = *(u32 *)(pane + 0x6C);
            *(u32 *)(pane + 0xA0) = *(u32 *)(pane + 0x70);
            *(u32 *)(pane + 0xA4) = *(u32 *)(pane + 0x74);
            *(u32 *)(pane + 0xA8) = *(u32 *)(pane + 0x78);
            *(u32 *)(pane + 0xAC) = *(u32 *)(pane + 0x7C);
            *(u32 *)(pane + 0xB0) = *(u32 *)(pane + 0x80);
        } else {
            PSMTXConcat((f32 *)(info + 4), (f32 *)(pane + 0x54), (f32 *)(pane + 0x84));
        }

        if (((flagInfo[0x50] >> 6) & 1) != 0 && *(u8 **)(pane + 0xC) != 0) {
            alphaBits.words.lo = pane[0xCD];
            alphaBits.words.hi = 0x43300000;
            pane[0xCE] = (u8)((f32)(alphaBits.number - lbl_80560EB8) * *(const f32 *)(info + 0x4C));
        } else {
            pane[0xCE] = pane[0xCD];
        }

        changeOpacity = 0;
        opacity = *(const f32 *)(info + 0x4C);
        {
            u32 bit = (flagInfo[0x50] >> 6) & 1;
            saveBit = (bit | -bit) >> 31;
        }
        if ((pane[0xCF] & 2) != 0 && pane[0xCD] != 0xFF)
            changeOpacity = 1;
        if (changeOpacity != 0) {
            alphaBits.words.hi = 0x43300000;
            info[0x50] |= 0x40;
            alphaBits.words.lo = pane[0xCD];
            *(f32 *)(info + 0x4C) = lbl_80560EB4 * (opacity * (f32)(alphaBits.number - lbl_80560EB8));
        }
        node = *(u8 **)(pane + 0x14);
        while (node != pane + 0x14) {
            if (node == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            ((nw4hbm::lyt::PaneMtxDispatch *)(node - 4))->Apply(arg1);
            node = *(u8 **)node;
        }
        if (changeOpacity) {
            *(f32 *)(info + 0x4C) = opacity;
            info[0x50] = (u8)((info[0x50] & ~0x40) | ((saveBit << 6) & 0x40));
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void Draw__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo(void* self, void* drawInfo) {
    /* Draw this pane when visible, then draw every pane in its child list. */
    extern const char sAssertFileLinkList[];
    extern const char sAssertPNotNull[];
    struct PaneLinkNode { PaneLinkNode* next; PaneLinkNode* prev; };
    struct PaneObj {
        virtual void a0();
        virtual void a1();
        virtual void a2();
        virtual void a3();
        virtual void a4();
        char pad[0x10];
        PaneLinkNode mChildList;
    };
    if (*((u8*)self + 0xCF) & 1) {
        PaneObj* pane = (PaneObj*)self;
        pane->a4();
        struct { PaneLinkNode* node; } cursor;
        cursor.node = pane->mChildList.next;
        PaneLinkNode*& node = cursor.node;
        struct { PaneLinkNode* end; } sentinel;
        sentinel.end = &pane->mChildList;
        PaneLinkNode*& end = sentinel.end;
        while (node != end) {
            if (!node)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            struct Child {
                virtual void a0();
                virtual void a1();
                virtual void a2();
                virtual void Draw(void*);
            };
            ((Child*)((char*)node - 4))->Draw(drawInfo);
            node = node->next;
        }
    }
}
#pragma pop
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void*, void**);
extern "C" void DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color(void*, void*, void*);
extern "C" GetVtxPosResult GetVtxPos__Q34nw4r3lyt4PaneCFv(void*);
/* nw4hbm::lyt::Pane::DrawSelf: when debug draw mode is enabled on a non-root pane, load its matrix and draw a green wireframe outline around its bounds. */
extern "C" void DrawSelf__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo(void* pane, void* drawInfo) {
#define Pane_GetVtxPos GetVtxPos__Q34nw4r3lyt4PaneCFv
#define detail_DrawLine DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color
    if (*(s32*)((u8*)pane + 0xC) != 0 && ((*(u8*)((u8*)drawInfo + 0x50) >> 3) & 1)) {
        ((DrawSelfVirt_800D58C4*)pane)->v22();
        u32 debugColor = 0x00FF00FF;
        GetVtxPosResult vtxPos = Pane_GetVtxPos(pane);
        ((void (*)(void*, void*, void*))detail_DrawLine)(&vtxPos, (u8*)pane + 0x4C, &debugColor);
    }
#undef detail_DrawLine
#undef Pane_GetVtxPos
}

/* Animate a layout pane: first update this pane's own animation via AnimateSelf,
 * then recurse into every child pane unless the pane is hidden and `flags` asks
 * to skip hidden panes. */
extern "C" void Animate__Q36nw4hbm3lyt4PaneFUl(void *self, u32 flags) {
    struct PaneLink { PaneLink *next; PaneLink *prev; };
    struct PaneObj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void Animate(unsigned long);
        virtual void AnimateSelf(unsigned long);
        char pad[0x10];
        PaneLink mChildList;
    };
    PaneObj *pane = (PaneObj *)self;
    pane->AnimateSelf(flags);
    if ((*(u8 *)((u8 *)self + 0xCF) & 1) == 0 && (flags & 1) != 0)
        return;
    struct { PaneLink *node; } cursor;
    cursor.node = pane->mChildList.next;
    PaneLink *&node = cursor.node;
    struct { PaneLink *end; } sentinel;
    sentinel.end = &pane->mChildList;
    PaneLink *&end = sentinel.end;
    while (node != end) {
        extern const char sAssertFileLinkList[];
        extern const char sAssertPNotNull[];
        if (node == 0) {
            Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
        }
        ((PaneObj *)((u8 *)node - 4))->Animate(flags);
        node = node->next;
    }
}

/* Walk this pane's circular animation-link list and invoke each enabled link's
 * animation callback with the pane; then, unless the pane is hidden while
 * `option` asks to skip hidden panes, invoke the update callback at +0x28. */
extern "C" void AnimateSelf__Q36nw4hbm3lyt4PaneFUl(void* self, unsigned long option) {
    struct AnimCallback {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void call(u16, void*);
    };
    struct UpdateCallback {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void call();
    };
    u8* pane = (u8*)self;
    struct { void *node; } cursor;
    cursor.node = *(void**)(pane + 0x20);
    void *&link = cursor.node;
    struct { void *end; } sentinel;
    sentinel.end = pane + 0x20;
    void *&head = sentinel.end;
    while (link != head) {
        if (!link) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
        if (!*(u8*)((u8*)link + 0xE)) {
            if (!link) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
            AnimCallback* animCallback = (AnimCallback*)*(void**)((u8*)link + 8);
            if (!link) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23D, lbl_8031F1D8);
            animCallback->call(*(u16*)((u8*)link + 0xC), self);
        }
        link = *(void**)link;
    }
    if ((*(u8*)(pane + 0xCF) & 1) == 0 && (option & 1)) return;
    UpdateCallback* updateCallback = (UpdateCallback*)*(void**)(pane + 0x28);
    if (updateCallback) updateCallback->call();
}

extern "C" void BindAnimation__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransformb(void* pane, void* animTransform, bool bRecursive) {
    /* Bind an animation transform to this pane, panicking if the transform pointer is null. */
    extern const char lbl_8031FF90[];
    extern const char lbl_803200C8[];
    struct AnimTransform { virtual void v0(); virtual void v1(); virtual void Bind(void*, bool); };
    if (!animTransform) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031FF90, 0x254, lbl_803200C8);
    ((AnimTransform*)animTransform)->Bind(pane, bRecursive);
}

struct PaneLinkNode {
    PaneLinkNode* next;
    PaneLinkNode* prev;
};
struct PaneObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void UnbindAnimation(void* transform, bool flag);
    virtual void v17();
    virtual void UnbindAnimationSelf(void* transform);

    char pad[0x10];
    PaneLinkNode mChildList;
};

extern "C" void UnbindAnimation__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransformb(void* self, void* animTransform, bool recursive) {
    /* Unbind an animation transform from this pane; when recursive, also unbind it from every child pane. */
    PaneObj* pane = (PaneObj*)self;
    pane->UnbindAnimationSelf(animTransform);
    if (recursive) {
        struct { PaneLinkNode* node; } cursor;
        cursor.node = pane->mChildList.next;
        PaneLinkNode*& node = cursor.node;
        struct { PaneLinkNode* end; } sentinel;
        sentinel.end = &pane->mChildList;
        PaneLinkNode*& end = sentinel.end;
        while (node != end) {
            if (!node) {
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            }
            ((PaneObj*)((char*)node - 4))->UnbindAnimation(animTransform, recursive);
            node = node->next;
        }
    }
}

extern "C" void unbindAnimationThunk(void* pane, void* flag) {
    /* Virtual dispatch thunk: forward to vtable slot 16 (Pane::UnbindAnimation) with a null transform and the caller's flag. */
    struct UnbindPane {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void UnbindAnimation(int transform, void* recursive);
    };
    ((UnbindPane*)pane)->UnbindAnimation(0, flag);
}

#pragma push
#pragma opt_propagation off
extern "C" void UnbindAnimationSelf__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(void* pane, u32 anim) {
    extern const char lbl_8031F1FC[];
    extern const char lbl_8031F1D8[];
    extern void Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(void*, void**);
    struct AnimList { u32 count; void* first; void* last; };
    struct PaneView {
        char pad0[0x1c];
        AnimList animList;
        void* animation;
    };
    PaneView* p = (PaneView*)pane;
    void* current;
    void* animation = p->animation;
    if (animation != 0) {
        struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
        ((V*)animation)->d();
    }
    struct { void* node; } cursor;
    struct { void* end; } sentinel;
    cursor.node = p->animList.first;
    void*& node = cursor.node;
    sentinel.end = &p->animList.first;
    void*& end = sentinel.end;
    while (node != end) {
        current = cursor.node;
        node = *(void**)node;
        if (anim != 0) {
            if (current == 0) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23d, lbl_8031F1D8);
            if (*(u32*)((char*)current + 8) != anim) continue;
        }
        {
          void* slot = current;
          Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator(&p->animList, &slot);
        }
        if (!current) Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031F1FC, 0x23d, lbl_8031F1D8);
        *(u32*)((char*)current + 8) = 0;
        *(u16*)((char*)current + 0xc) = 0;
    }
}
#pragma pop
extern "C" void AddAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimationLink(void* pane, void* animLink) {
    // Append an AnimationLink to the pane's animation-link list (+0x1C), inserting before end (+0x20).
    extern const char lbl_8031FF90[]; /* "lyt_pane.cpp" */
    extern const char lbl_803200F8[]; /* "NW4HBM:Pointer must not be NULL (pAnimationLink)" */
    extern const char lbl_8031FF54[]; /* "LinkList.h" */
    extern const char lbl_8031FF30[]; /* "NW4HBM:Pointer must not be NULL (p)" */
    register void* endIter;
    void* iterSlot;

    if (!animLink) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031FF90, 0x289, lbl_803200F8);
    }
    endIter = (char*)pane + 0x20;
    if (!animLink) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_8031FF54, 0x233, lbl_8031FF30);
    }
    iterSlot = endIter;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((char*)pane + 0x1C, &iterSlot, animLink);
}

extern "C" void* FindAnimationLink__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransform(void* pane, void* pAnimTransform) {
    /* nw4hbm::lyt::Pane::FindAnimationLink(AnimTransform*): the AnimationLink that
     * binds this pane to a running animation. Searched first in the pane's own
     * animation-link list (Pane+0x1C, entries keyed by their AnimTransform at +8),
     * then in the pane's material (Pane+0x28); NULL when the pane is not bound. */
    struct Material {
        virtual void unknown0x08();
        virtual void unknown0x0C();
        virtual void unknown0x10();
        virtual void unknown0x14();
        virtual void unknown0x18();
        virtual void unknown0x1C();
        virtual void* FindAnimationLink(void* pAnimTransform);
    };
    void* link = ((void*(*)(void*, void*))searchAnimationLinkList)((u8*)pane + 0x1C, pAnimTransform);
    if (link != 0) return link;
    Material* material = *(Material**)((u8*)pane + 0x28);
    if (material != 0) {
        void* materialLink = material->FindAnimationLink(pAnimTransform);
        if (materialLink != 0) return materialLink;
    }
    return 0;
}

extern "C" void SetAnimationEnable__Q36nw4hbm3lyt4PaneFPQ36nw4hbm3lyt13AnimTransformbb(void *self, void *animTransform, u32 enable, u32 recursive) {
    /* Enable/disable an animation transform on this pane: store the disabled flag on its animation link, call the material's setEnable slot, and recurse into child panes via setRecursive. */
    struct AnimEnableDispatch {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual void setEnable(void *, u32);
        virtual void d8();
        virtual void d9();
        virtual void d10();
        virtual void d11();
        virtual void d12();
        virtual void d13();
        virtual void d14();
        virtual void d15();
        virtual void d16();
        virtual void d17();
        virtual void d18();
        virtual void d19();
       virtual void setRecursive(void *, u32, u32);
    };
    void *animLink = ((void *(*)(void *))searchAnimationLinkList)((u8 *)self + 0x1C);
    if (animLink != 0) {
        u32 leadingZeros = __cntlzw((u32)enable);
        s32 disabled = leadingZeros / 0x20;
        *(s8*)((u8*)animLink + 0xE) = (s8)disabled;
    }
    AnimEnableDispatch *material = (AnimEnableDispatch *)*(void **)((u8 *)self + 0x28);
    if (material != 0)
        material->setEnable(animTransform, enable);
    if (recursive) {
        PaneObj* pane = (PaneObj*)self;
        struct { PaneLinkNode* node; } cursor;
        cursor.node = pane->mChildList.next;
        PaneLinkNode*& node = cursor.node;
        struct { PaneLinkNode* end; } sentinel;
        sentinel.end = &pane->mChildList;
        PaneLinkNode*& end = sentinel.end;
        while (node != end) {
            if (!node)
                Panic__Q26nw4hbm2dbFPCciPCce(sAssertFileLinkList, 0x23D, sAssertPNotNull);
            ((AnimEnableDispatch*)((char*)node - 4))->setRecursive(animTransform, enable, recursive);
            node = node->next;
        }
    }
}

extern "C" int fcmpgt(f32, f32);
extern "C" void PSMTXConcat(const f32*, const f32*, f32*);
extern "C" void PSMTXCopy(const f32*, f32*);
extern "C" void GXLoadPosMtxImm(const f32*, u32);
extern "C" void GXSetCurrentMtx(u32);
namespace nw4r { namespace lyt {
struct DrawInfo;
struct Pane {
    void LoadMtx(const DrawInfo& info);
};
}}
#pragma push
#pragma optimize_for_size on
void nw4r::lyt::Pane::LoadMtx(const nw4r::lyt::DrawInfo& info) {
    const u8* infoBytes = (const u8*)&info;
    u8* paneBytes = (u8*)this;
    /* Build this pane's position matrix: concatenate the draw info's view matrix
     * with the pane matrix when the flag at +0x50 is set, otherwise use the pane
     * matrix as-is. Negate the Y column for an inverted scale, then load it. */
    float localMtx[12];
    float* outMtx;
    if ((infoBytes[0x50] >> 7) & 1) {
        PSMTXConcat((const f32*)(infoBytes + 4), (const f32*)(paneBytes + 0x84), localMtx);
        int flip = (*(const f32*)(infoBytes + 0x40) - *(const f32*)(infoBytes + 0x38)) < lbl_80560EA8;
        if (flip) {
            localMtx[1] = -localMtx[1];
            localMtx[5] = -localMtx[5];
            localMtx[9] = -localMtx[9];
        }
        outMtx = localMtx;
    } else {
        int flip = (*(const f32*)(infoBytes + 0x40) - *(const f32*)(infoBytes + 0x38)) < lbl_80560EA8;
        if (flip) {
            PSMTXCopy((const f32*)(paneBytes + 0x84), localMtx);
            localMtx[1] = -localMtx[1];
            localMtx[5] = -localMtx[5];
            localMtx[9] = -localMtx[9];
            outMtx = localMtx;
        } else {
            outMtx = (float*)(paneBytes + 0x84);
        }
    }
    GXLoadPosMtxImm(outMtx, 0);
    GXSetCurrentMtx(0);
}
#pragma pop
extern "C" f32 lbl_80560EC0;
#pragma peephole off
extern "C" GetVtxPosResult GetVtxPos__Q34nw4r3lyt4PaneCFv(void* self) {
    u8 n = *(u8*)((u8*)self + 0xCC);
    s32 r = n % 3;
    GetVtxPosResult result;
    result.x = 0.0f;
    result.y = 0.0f;
    switch (r) {
    case 0:
    default:
        result.x = 0.0f;
        break;
    case 1:
        result.x = -*(f32*)((u8*)self + 0x4C) * lbl_80560EC0;
        break;
    case 2:
        result.x = -*(f32*)((u8*)self + 0x4C);
        break;
    }
    s32 q = n / 3;
    switch (n / 3) {
    case 0:
    default:
        result.y = 0.0f;
        break;
    case 1:
        result.y = -*(f32*)((u8*)self + 0x50) * lbl_80560EC0;
        break;
    case 2:
        result.y = -*(f32*)((u8*)self + 0x50);
        break;
    }
    return result;
}
/* Returns the 32-bit word held at offset 0x28 of a layout object. */
extern "C" s32 getPaneMaterial(void *object) {
    return *(s32 *)((u8 *)object + 0x28);
}
struct GetTextureSizeMaterial { u8 pad[0x50]; u32 textureCount; u8 pad54[4]; void* textureObjects; };