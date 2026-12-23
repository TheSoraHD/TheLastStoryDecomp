// The 8-byte float pair copies are psq_l/psq_st in the original: Vec2_unk copies through __Vec2Copy
// (math/Vec.h, approved paired-single helper).
#include "atn/LayerPostFx.h"
#include "atn/GraphicsDevice.h"
#include "atn/RenderManager.h"

// inferred: unknown callees and globals (automatic names)
struct RenderObj {
    virtual ~RenderObj(); // inferred: 0x08: the real object (atn/IRender.h) starts with its virtual destructor
    virtual void vf0C();
    virtual void vf10(void* arg);
};
struct RenderNode {
    RenderObj* mObj;   // 0x00
    void* m04;
    RenderNode* mNext; // 0x08
};

#include "atn/PostFxManager.h"
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

namespace atn {

LayerPostFx::LayerPostFx() : IRenderLayer("PostFX") {}

void LayerPostFx::vf14(void* arg) {
    void* p = atn::RenderManager::instance_;
    for (RenderNode* node = (RenderNode*)arg; node != 0; node = node->mNext) {
        lbl_8087EF8C->fn_800A9788();
        node->mObj->vf10(p);
        lbl_8087EF8C->fn_800A9794();
    }
}

void LayerPostFx::vf1C() {
    Vec2_unk zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    // inferred: the save is a direct paired-single copy (assigning through Vec2_unk::operator= swaps r4/r5)
    __Vec2Copy(&mSaved.x, &lbl_8087EEE0->mOffset.x);
    lbl_8087EEE0->mOffset = zero;
    lbl_8087EEE0->fn_80071E04();
    lbl_8087EEE0->fn_80076174(0);
    atn::RenderManager::instance_->fn_800C0590(0, 0x13);
}

void LayerPostFx::vf20() {
    lbl_8087EEE0->mOffset = mSaved;
    lbl_8087EEE0->fn_80076174(1);
}

void LayerPostFx::vf10(void*) {}

LayerPostFx::~LayerPostFx() {}

} // namespace atn
