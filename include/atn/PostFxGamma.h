#ifndef ATN_POSTFXGAMMA_H
#define ATN_POSTFXGAMMA_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"
#include "atn/Texture_unk.h"
#include "atn/RenderSetting_unk.h"

namespace atn {

class PostFxGamma : public IPostFx {
public:
    PostFxGamma();
    virtual ~PostFxGamma() {}
    virtual void vf10(RenderManager* view);
    void fn_800AD340();
    void fn_800AD484();
    void fn_800AD648();

    GammaParams_unk mParams;  // 0x004
    GXTexObj mTex[8];         // 0x038: inferred: copies of the frame, smaller each time
    Texture_unk mAverage;     // 0x138: inferred: 1x1 average luminance
    int mNumFrames;           // 0x168: inferred: frames in mFrames
    int mFrame;               // 0x16C: inferred: next entry of mFrames
    Texture_unk mFrames[8];   // 0x170: inferred: luminance of the last frames
    Texture_unk mLut;         // 0x2F0: inferred: 64x1 lookup table of this frame
    Texture_unk mRamp;        // 0x320: inferred: 64x8 gamma ramps
};

} // namespace atn

#endif
