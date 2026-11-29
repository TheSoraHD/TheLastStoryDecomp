#ifndef ATN_POSTFXMOTIONBLUR_H
#define ATN_POSTFXMOTIONBLUR_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"

namespace atn {

class PostFxMotionBlur : public IPostFx {
public:
    PostFxMotionBlur();
    virtual ~PostFxMotionBlur() {}
    virtual void vf10(RenderManager* view);
    void fn_800AFEBC(int div);

    GXTexObj mTex[4];  // 0x04: inferred: ring of the last frames
    void* mImages[4];  // 0x84
    int mIndex;        // 0x94: inferred: last frame written (-1: none)
    int mCount;        // 0x98: inferred: number of older frames
    float m9C;         // 0x9C: inferred: weight curve exponents
    float mA0;
    int mA4;           // 0xA4: inferred: last enabled flag
    float mA8;         // 0xA8: inferred: fade factor
    int mDiv;          // 0xAC: inferred: size divisor of the textures
};

} // namespace atn

#endif
