#ifndef ATN_POSTFXGODRAY_H
#define ATN_POSTFXGODRAY_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"
#include "atn/Texture_unk.h"
#include "atn/ColorMatrixParam_unk.h"
#include "atn/RenderSetting_unk.h"
#include "math/Vec.h"

// inferred: float color (names invented)
struct GodRayColor_unk {
    GodRayColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};

namespace atn {

class PostFxGodRay : public IPostFx {
public:
    PostFxGodRay();
    virtual ~PostFxGodRay() {}
    virtual void vf10(RenderManager* view);
    int fn_800AEF4C();
    void fn_800AEF68();

    GodRayParam_unk* mParams; // 0x04
    GXTexObj m08;              // 0x08
    GodRayColor_unk mColor;    // 0x28: inferred: current color (follows mParams->mColor)
    Texture_unk mRamp;         // 0x38: inferred: depth ramp
    float m68;
    Vector2_unk mScreen;       // 0x6C: inferred: screen position of the light (0-1)
    float mIntensity;          // 0x74
};

} // namespace atn

#endif
