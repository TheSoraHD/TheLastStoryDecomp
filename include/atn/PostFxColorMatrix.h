#ifndef ATN_POSTFXCOLORMATRIX_H
#define ATN_POSTFXCOLORMATRIX_H

#include "atn/IPostFx.h"
#include "atn/ColorMatrixParam_unk.h"

namespace atn {
class Scene;
}

typedef ColorMatrixParam_unk ColorMatrix_unk;

namespace atn {

class PostFxColorMatrix : public IPostFx {
public:
    PostFxColorMatrix();
    virtual ~PostFxColorMatrix() {}
    virtual void vf10(RenderManager* view);
    void fn_800AA8DC();
    void fn_800AAE20();

    ColorMatrix_unk mCurrent; // 0x04
    ColorMatrix_unk mFrom;    // 0x54
    ColorMatrix_unk mTo;      // 0xA4
    atn::Scene* mOwner;       // 0xF4: inferred: scene whose matrix is shown
    float mTime;              // 0xF8
};

} // namespace atn

#endif
