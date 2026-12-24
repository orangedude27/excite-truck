// nw4hbm::lyt::Layout - the root object of a layout resource. It owns the pane tree,
// the group container and the animation transform list, builds them from the data
// blocks of a binary layout file, and forwards drawing/animation to the root pane.
#include "revolution/hbm/nw4hbm/lyt/layout.h"

#include "revolution/hbm/nw4hbm/lyt/bounding.h"
#include "revolution/hbm/nw4hbm/lyt/picture.h"
#include "revolution/hbm/nw4hbm/lyt/textBox.h"
#include "revolution/hbm/nw4hbm/lyt/window.h"

#include <new.h>

#define CONVERT_OFFSET_TO_PTR(type_, ptr_, offset_) reinterpret_cast<type_*>(reinterpret_cast<u32>(ptr_) + offset_)

namespace nw4hbm {
namespace lyt {

// Storage for Layout's static allocator; the application installs one before loading resources.
MEMAllocator* Layout::mspAllocator;

} // namespace lyt
} // namespace nw4hbm

namespace {
// These helpers are file-local but belong to nw4hbm::lyt, so pull both scopes in.
using namespace nw4hbm;
using namespace nw4hbm::lyt;

// Placement-new helpers: every layout object is carved out of the memory that the
// layout's MEM allocator hands out, so no heap is used here. The variadic overloads
// (one and two parameters) mirror the constructors of the pane/resource subclasses.
template <class T> T* CreateObject() {
    void* pMem = Layout::AllocMemory(sizeof(T));

    if (pMem) {
        return new (pMem) T();
    } else {
        NW4HBMWarningMessage_Line(47, "can't alloc memory.");
        return NULL;
    }
}

template <class T, typename Param1> T* CreateObject(Param1 p1) {
    void* pMem = Layout::AllocMemory(sizeof(T));

    if (pMem) {
        return new (pMem) T(p1);
    } else {
        return NULL;
    }
}

template <class T, typename Param1, typename Param2> T* CreateObject(Param1 p1, Param2 p2) {
    void* pMem = Layout::AllocMemory(sizeof(T));

    if (pMem) {
        return new (pMem) T(p1, p2);
    } else {
        return NULL;
    }
}

void SetTagProcessorImpl(Pane* pPane, ut::TagProcessorBase<wchar_t>* pTagProcessor) {
    if (TextBox* pTextBox = ut::DynamicCast<TextBox*>(pPane)) {
        pTextBox->SetTagProcessor(pTagProcessor);
    }

    for (PaneList::Iterator it = pPane->GetChildList().GetBeginIter(); it != pPane->GetChildList().GetEndIter(); ++it) {
        SetTagProcessorImpl(&(*it), pTagProcessor);
    }
}

} // unnamed namespace

namespace nw4hbm {
namespace lyt {

Layout::Layout() :
    mpRootPane(NULL),
    mpGroupContainer(NULL),
    mLayoutSize(0.0f, 0.0f),
    mOriginType(0) {}

// Free the group container, the root pane tree (unless the caller owns it) and every
// animation transform; all of them were allocated through the layout's allocator.
Layout::~Layout() {
    if (mpGroupContainer) {
        mpGroupContainer->~GroupContainer();
        FreeMemory(mpGroupContainer);
    }

    if (mpRootPane && !mpRootPane->IsUserAllocated()) {
        mpRootPane->~Pane();
        FreeMemory(mpRootPane);
    }

    for (AnimTransformList::Iterator it = mAnimTransList.GetBeginIter(); it != mAnimTransList.GetEndIter();) {
        AnimTransformList::Iterator currIt = it++;

        mAnimTransList.Erase(currIt);
        currIt->~AnimTransform();
        FreeMemory(&*currIt);
    }
}

// Builds the layout tree from an in-memory lyt1 binary: walks the data blocks, sets the
// origin type and layout size, records the texture/font/material lists, builds each pane
// and nests it by pane-start/end blocks, and fills the group container.
bool Layout::Build(const void* lytResBuf, ResourceAccessor* pResAcsr) {
    NW4HBMAssertPointerNonnull_Line(mspAllocator, 171);
    NW4HBMAssertPointerNonnull_Line(lytResBuf, 172);

    const res::BinaryFileHeader* fileHead = static_cast<const res::BinaryFileHeader*>(lytResBuf);

    if (!detail::TestFileHeader(*fileHead, res::FILE_HEADER_SIGNATURE_LAYOUT)) {
        return false;
    }

    if (fileHead->version != 8) {
        NW4HBMPanicMessage_Line(187, "Version check faild ('%d.%d' must be '%d.%d').", (fileHead->version >> 8) & 0xFF,
                                fileHead->version & 0xFF, 0, 8);
    }

    ResBlockSet resBlockSet = {};
    resBlockSet.pResAccessor = pResAcsr;

    Pane* pParentPane = NULL;
    Pane* pLastPane = NULL;
    bool bReadRootGroup = false;
    int groupNestLevel = 0;
    void* dataPtr = CONVERT_OFFSET_TO_PTR(void, lytResBuf, fileHead->headerSize);

    for (int i = 0; i < fileHead->dataBlocks; i++) {
        res::DataBlockHeader* pDataBlockHead = static_cast<res::DataBlockHeader*>(dataPtr);

        switch (detail::GetSignatureInt(pDataBlockHead->kind)) {
            case 'lyt1': {
                res::Layout* pResLyt = static_cast<res::Layout*>(dataPtr);

                // Origin type 0 anchors the layout at its top-left corner, 1 at its
                // centre (see GetLayoutRect).
                mOriginType = pResLyt->originType != 0;
                mLayoutSize = pResLyt->layoutSize;
            }

            break;

            // Resource list blocks: remembered in the set handed to every pane built below.
            case 'txl1':
                resBlockSet.pTextureList = static_cast<res::TextureList*>(dataPtr);
                break;

            case 'fnl1':
                resBlockSet.pFontList = static_cast<res::FontList*>(dataPtr);
                break;

            case 'mat1':
                resBlockSet.pMaterialList = static_cast<res::MaterialList*>(dataPtr);
                break;

            // Pane blocks: build the pane, keep the first one as the root, and attach the
            // rest to the parent opened by the surrounding 'pas1'.
            case 'pan1':
            case 'bnd1':
            case 'pic1':
            case 'txt1':
            case 'wnd1':
                if (Pane* pPane = BuildPaneObj(detail::GetSignatureInt(pDataBlockHead->kind), dataPtr, resBlockSet)) {
                    if (!mpRootPane) {
                        mpRootPane = pPane;
                    }

                    if (pParentPane) {
                        pParentPane->AppendChild(pPane);
                    }

                    pLastPane = pPane;
                }

                break;

            // 'pas1' opens a child-pane range: the pane blocks that follow are appended
            // to the most recent pane as its children.
            case 'pas1':
                NW4HBMAssertPointerNonnull_Line(pLastPane, 249);
                pParentPane = pLastPane;
                break;

            // 'pae1' closes that range and returns to the enclosing pane.
            case 'pae1':
                pLastPane = pParentPane;
                pParentPane = pLastPane->GetParent();
                break;

            case 'grp1':
                if (!bReadRootGroup) {
                    // First group block only marks the container; the groups themselves
                    // are the grp1 blocks nested one level inside 'grs1'/'gre1'.
                    bReadRootGroup = true;
                    mpGroupContainer = CreateObject<GroupContainer>();
                } else if (mpGroupContainer && groupNestLevel == 1) {
                    if (Group* pGroup =
                            CreateObject<Group>(reinterpret_cast<const res::Group*>(pDataBlockHead), mpRootPane)) {
                        mpGroupContainer->AppendGroup(pGroup);
                    }
                }
                break;

            // 'grs1'/'gre1' bracket one nesting level of group blocks; only the outermost
            // level holds real groups, deeper levels describe groups inside groups.
            case 'grs1':
                groupNestLevel++;
                break;

            case 'gre1':
                groupNestLevel--;
                break;
        }

        dataPtr = CONVERT_OFFSET_TO_PTR(void, dataPtr, pDataBlockHead->size);
    }

    return true;
}

// Parse an animation resource buffer: validate the file header and walk its data blocks,
// creating an AnimTransformBasic for a recognized 'pai1' animation and registering it in
// the layout's transform list.
AnimTransform* Layout::CreateAnimTransform(const void* anmResBuf, ResourceAccessor* pResAcsr) {
    NW4HBMAssertPointerNonnull_Line(mspAllocator, 295);
    NW4HBMAssertPointerNonnull_Line(anmResBuf, 296);

    const res::BinaryFileHeader* pFileHead = static_cast<const res::BinaryFileHeader*>(anmResBuf);

    if (!detail::TestFileHeader(*pFileHead)) {
        return NULL;
    }

    if (pFileHead->version != 8) {
        NW4HBMPanicMessage_Line(311, "Version check faild ('%d.%d' must be '%d.%d').", (pFileHead->version >> 8) & 0xFF,
                                pFileHead->version & 0xFF, 0, 8);
    }

    const res::AnimationBlock* pInfoBlock = NULL;
    const res::DataBlockHeader* pDataBlockHead =
        detail::ConvertOffsToPtr<res::DataBlockHeader>(pFileHead, pFileHead->headerSize);

    AnimTransform* ret = NULL;

    for (int i = 0; i < pFileHead->dataBlocks; i++) {
        switch (detail::GetSignatureInt(pDataBlockHead->kind)) {
            case 'pai1':
                NW4HBMAssert_Line(ret == 0, 321);

                // Only the animation kinds this class can drive are accepted: 'RLAN'
                // (the legacy pane/material animation set) plus the individual info types.
                switch (detail::GetSignatureInt(pFileHead->signature)) {
                    case 'RLAN':
                    case res::AnimationInfo::ANIM_INFO_PANE_PAIN_SRT:
                    case res::AnimationInfo::ANIM_INFO_PANE_VISIBILITY:
                    case res::AnimationInfo::ANIM_INFO_PANE_VERTEX_COLOR:
                    case res::AnimationInfo::ANIM_INFO_MATERIAL_COLOR:
                    case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_SRT:
                    case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_PATTERN:
                        if (AnimTransformBasic* pAnimTrans = CreateObject<AnimTransformBasic>()) {
                            pInfoBlock = reinterpret_cast<const res::AnimationBlock*>(pDataBlockHead);

                            pAnimTrans->SetResource(pInfoBlock, pResAcsr);
                            ret = pAnimTrans;
                        }
                }

                if (ret) {
                    mAnimTransList.PushBack(ret);
                }
        }

        pDataBlockHead = detail::ConvertOffsToPtr<res::DataBlockHeader>(pDataBlockHead, pDataBlockHead->size);
    }

    return ret;
}

// Bind pAnimTrans to the root pane's subtree when this layout has one.
void Layout::BindAnimation(AnimTransform* pAnimTrans) {
    if (mpRootPane) {
        mpRootPane->BindAnimation(pAnimTrans, true);
    }
}

// Remove pAnimTransform from the root pane's subtree.
void Layout::UnbindAnimation(AnimTransform* pAnimTransform) {
    if (mpRootPane) {
        mpRootPane->UnbindAnimation(pAnimTransform, true);
    }
}

// Unbind every animation transform from the root pane's subtree.
void Layout::UnbindAllAnimation() {
    UnbindAnimation(NULL);
}

// Enable or disable one animation transform over the root pane's whole subtree.
void Layout::SetAnimationEnable(AnimTransform* pAnimTransform, bool bEnable) {
    if (mpRootPane) {
        mpRootPane->SetAnimationEnable(pAnimTransform, bEnable, true);
    }
}

// Recalculate the layout's model-view matrix for the root pane's subtree.
void Layout::CalculateMtx(const DrawInfo& drawInfo) {
    if (mpRootPane) {
        mpRootPane->CalculateMtx(drawInfo);
    }
}

// Draw the layout's root pane subtree with the given draw state.
void Layout::Draw(const DrawInfo& drawInfo) {
    if (mpRootPane) {
        mpRootPane->Draw(drawInfo);
    }
}

// Advance the animation of the layout's root pane subtree.
void Layout::Animate(u32 option) {
    if (mpRootPane) {
        mpRootPane->Animate(option);
    }
}

// Return the layout's rectangle in layout coordinates: origin type 1 (origin at the
// centre) yields a rectangle centred on (0,0); otherwise the rectangle starts at (0,0)
// and spans the layout size.
const ut::Rect Layout::GetLayoutRect() const {
    if (mOriginType == 1) {
        return ut::Rect(-mLayoutSize.width / 2.0f, mLayoutSize.height / 2.0f, mLayoutSize.width / 2.0f,
                        -mLayoutSize.height / 2.0f);
    } else {
        return ut::Rect(0.0f, 0.0f, mLayoutSize.width, mLayoutSize.height);
    }
}

// Install pTagProcessor on every pane of the layout, for escape-code handling in text.
void Layout::SetTagProcessor(ut::TagProcessorBase<wchar_t>* pTagProcessor) {
    SetTagProcessorImpl(mpRootPane, pTagProcessor);
}

// Create the Pane subclass a pane data block asks for; an unknown object signature is a
// fatal error (the resource does not belong to this build of the library).
Pane* Layout::BuildPaneObj(s32 kind, const void* dataPtr, const ResBlockSet& resBlockSet) {
    Pane* pPane;

    switch (kind) {
        case res::OBJECT_SIGNATURE_PANE: {
            const res::Pane* pResPane = static_cast<const res::Pane*>(dataPtr);

            pPane = CreateObject<Pane>(pResPane);
            break;
        }

        case res::OBJECT_SIGNATURE_PICTURE: {
            const res::Picture* pResPic = static_cast<const res::Picture*>(dataPtr);

            pPane = CreateObject<Picture>(pResPic, resBlockSet);
            break;
        }

        case res::OBJECT_SIGNATURE_TEXT_BOX: {
            const res::TextBox* pResTextBox = static_cast<const res::TextBox*>(dataPtr);

            pPane = CreateObject<TextBox>(pResTextBox, resBlockSet);
            break;
        }

        case res::OBJECT_SIGNATURE_WINDOW: {
            const res::Window* pResWindow = static_cast<const res::Window*>(dataPtr);

            pPane = CreateObject<Window>(pResWindow, resBlockSet);
            break;
        }

        case res::OBJECT_SIGNATURE_BOUNDING: {
            const res::Bounding* pResBounding = static_cast<const res::Bounding*>(dataPtr);

            pPane = CreateObject<Bounding>(pResBounding, resBlockSet);
            break;
        }

        default:
            NW4HBMPanicMessage_Line(503, "unknown data type");
            pPane = NULL;
            break;
    }

    return pPane;
}

} // namespace lyt
} // namespace nw4hbm
