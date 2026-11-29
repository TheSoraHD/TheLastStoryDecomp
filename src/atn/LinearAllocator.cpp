#include "atn/Task.h"
#include "atn/MemoryManager.h"
#include "atn/Texture_unk.h"
#include "atn/Memory.h"
#include "atn/RenderManager.h"
#include "atn/IRender.h"
#include "atn/LinearAllocator.h"
#include "atn/PostFxManager.h"

// The real file defines atn::PostFxManager (RTTI name at 0x80732AC8), a task that owns the
// post effects and a linear allocator for their temporary textures.

#include "atn/RenderSetting_unk.h"
extern "C" atn::RenderConfig* lbl_8087EFA8;
// inferred: allocates from a memory manager
extern "C" unsigned long GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format,
                                            unsigned char mipmap, unsigned char maxLod);
extern "C" void DCInvalidateRange(void* addr, unsigned long size);

extern "C" {
unsigned long lbl_8087EF88;       // inferred: largest use of the temporary buffer
atn::PostFxManager* lbl_8087EF8C; // inferred: instance
}

namespace atn {

PostFxManager* PostFxManager::fn_800A8FF0(Task* parent) {
    lbl_8087EF8C = new ((MemoryTag)6, "", "", 0) PostFxManager(parent);
    return lbl_8087EF8C;
}

int PostFxManager::vf0C() {
    return fn_800D3FA4();
}

void PostFxManager::vf10() {}

void PostFxManager::vf14() {
    mGodRay.fn_800AEF68();
    mColorMatrix.fn_800AA8DC();
    mGamma.fn_800AD340();
    mRain.fn_800B1598();
    fn_800A9558();
}

// note: not inline, its literals are in @stringBase0 (the out-of-line copy is removed by the linker)
PostFxManager::PostFxManager(Task* parent)
    : Task(parent), mAlloc(atn::MemoryManager::Instance()->AllocFromMem2(0x8CA00, 0x20, (MemoryTag)6, "", "", 0, 0), 0x8CA00), m778(0xE) {}

PostFxManager::~PostFxManager() {}

void PostFxManager::fn_800A9558() {
    if (lbl_8087EFA8->m054.mEnabled != 0) {
        float alpha = lbl_8087EFA8->m238;
        atn::RenderManager::instance_->AddRender(&mBloom, m778, alpha);
    }
    if (mGodRay.fn_800AEF4C() != 0) {
        atn::RenderManager::instance_->AddRender(&mGodRay, 0xE, 0.0f);
    }
    if (lbl_8087EFA8->mDof.mEnabled != 0) {
        float alpha = lbl_8087EFA8->m23C;
        atn::RenderManager::instance_->AddRender(&mDof, 0xE, alpha);
    }
    atn::RenderManager::instance_->AddRender(&mMotionBlur, 0xE, 0.0f);
    if (lbl_8087EFA8->m324.mEnabled != 0) {
        atn::RenderManager::instance_->AddRender(&mColorMatrix, m778, (float)mColorMatrix.mCurrent.mPriority);
    }
    atn::RenderManager::instance_->AddRender(&mGamma, 0xE, lbl_8087EFA8->m3DC.mDepth);
    if (mRain.fn_800B0A48() != 0) {
        atn::RenderManager::instance_->AddRender(&mRain, 0xE, 0.0f);
    }
    if (lbl_8087EFA8->m374.mEnabled != 0) {
        atn::RenderManager::instance_->AddRender(&mDamage, 0xE, 0.0f);
    }
    mAlloc.mUsed = 0;
}

void* PostFxManager::fn_800A96AC(int width, int height, int format) {
    unsigned long size = GXGetTexBufferSize(width, height, format, 0, 0);
    void* p = mAlloc.vf0C(size, 0x20, 6, "TempPostFxTexture");
    DCInvalidateRange(p, size);
    return p;
}

void* LinearAllocator::vf0C(unsigned long size, unsigned long align, int heap, const char* name) {
    unsigned long pad = mUsed % align;
    if (pad != 0) {
        pad = align - pad;
    }
    if (size > mSize - (mUsed + pad)) {
        return 0;
    }
    mUsed += pad;
    void* p = (unsigned char*)mBase + mUsed;
    mUsed += size;
    return p;
}

void PostFxManager::fn_800A9788() {
    mAlloc.mUsed = 0;
}

void PostFxManager::fn_800A9794() {
    // note: with the casts MWCC does not fold size - (size - used)
    unsigned long used = mAlloc.mSize - (unsigned long)((int)mAlloc.mSize - (int)mAlloc.mUsed);
    if (lbl_8087EF88 > used) {
        used = lbl_8087EF88;
    }
    lbl_8087EF88 = used;
    mAlloc.mUsed = 0;
}

void PostFxManager::fn_800A97C4() {
    mColorMatrix.fn_800AAE20();
    mRain.fn_800B1554();
}

} // namespace atn
