#include "atn/AABBTree.h"
#include "atn/ReleaseAssert_unk.h"
#include "atn/Camera_unk.h"
#include "atn/AABB_unk.h"
#include "atn/Memory.h"
#include "atn/RenderManager.h"
#include "atn/RenderSetting_unk.h"

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render settings

namespace atn {

AABBTree::AABBTree() {}

AABBTree::~AABBTree() {}

AABBTree::Handle AABBTree::fn_80045A24(const AABB_unk* box) {
    return Handle(this, mRoot->fn_80045D7C(box, 0));
}

// inferred: frustum as the argument of the visibility walk, converted from its own type; name invented
static inline void* TestArg_unk(void* const& frustum) {
    return frustum;
}

// codegen: the pointer reaches the first test through a copy that the register allocator merges (r24): the original sets up
// `mr r3, r24` (0x80045AB0) one instruction later than `addi r4, r27, 0x1c` (0x80045AAC), and the other way round in the test
// of the children (0x80045AF8)
void AABBTree::vf18(RenderManager* view) {
    int* visible = mVisible.mData;
    if (lbl_8087EFA8->m1D4 != 0) {
        memset(visible, 0, mVisible.mSize);
        Frustum_unk* frustum = &atn::RenderManager::instance_->mCamera.mFrustum;
        void* arg;
        void*& ref = arg;
        ref = TestArg_unk(frustum);
        mRoot->fn_80045C88(arg, visible);
    } else {
        memset(visible, 1, mVisible.mSize);
    }
}

AABBTree::Node::~Node() {
    for (int i = 0; i < 4; i++) {
        delete mChildren[i];
    }
}

void AABBTree::Node::fn_80045C88(void* frustum, int* visible) {
    RELEASE_ASSERT_UNK; // codegen: keeps the recursive inlining to one level, as in the original
    int vis = ((const Frustum_unk*)frustum)->fn_800502A8(&mBounds.mMin);
    visible[mIndex] = vis;
    if (vis != 0) {
        vis = atn::RenderManager::instance_->fn_800C0A50(&mBounds);
    }
    for (int i = 0; i < 4; i++) {
        if (mChildren[i] != 0 && vis != 0) {
            mChildren[i]->fn_80045C88(frustum, visible);
        }
    }
}

// codegen: center of the box through an interpolation (the one of `mid` in fn_80045D7C has one more inlined level than
// the others); names invented
static inline Vector3 LerpPoint_unk(const Vector3& a, const Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline Vector3 CenterOf_unk(const AABB_unk& box) {
    return LerpPoint_unk(box.mMin, box.mMax, 0.5f);
}

AABBTree::Node* AABBTree::Node::fn_80045D7C(const AABB_unk* box, int depth) {
    mBounds = mBounds.Merge_unk(*box);
    if (depth == 10) {
        return this;
    }
    Vector3 mid = CenterOf_unk(mArea);
    Vector3 offset = box->mMax - mid;
    AABB_unk areas[4];
    int count = 0;
    int index = -1;
    for (int i = 0; i < 4; i++) {
        AABB_unk& area = areas[i];
        switch (i) {
        case 0:
            area.mMin = mid;
            area.mMin.y = mArea.mMin.y;
            area.mMax = mArea.mMax;
            break;
        case 1:
            area.mMin.x = mArea.mMin.x;
            area.mMin.z = mid.z;
            area.mMin.y = mArea.mMin.y;
            area.mMax.x = mid.x;
            area.mMax.z = mArea.mMax.z;
            area.mMax.y = mArea.mMax.y;
            break;
        case 2:
            area.mMin = mArea.mMin;
            area.mMax = mid;
            area.mMax.y = mArea.mMax.y;
            break;
        case 3:
            area.mMin.x = mid.x;
            area.mMin.z = mArea.mMin.z;
            area.mMin.y = mArea.mMin.y;
            area.mMax.x = mArea.mMax.x;
            area.mMax.z = mid.z;
            area.mMax.y = mArea.mMax.y;
            break;
        }
        if (area.fn_80070A70(box)) {
            index = i;
            count++;
        }
    }
    if (count > 1) {
        return this;
    }
    if (mChildren[index] == 0) {
        AABB_unk& area = areas[index];
        Vector3 areaCenter = area.GetCenter_unk();
        Vector3 boxCenter = box->GetCenter_unk();
        mChildren[index] = new ((MemoryTag)6, "", "", 0) Node(area);
    }
    return mChildren[index]->fn_80045D7C(box, depth + 1);
}

} // namespace atn
