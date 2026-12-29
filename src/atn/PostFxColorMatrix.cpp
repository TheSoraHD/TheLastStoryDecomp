// atn/PostFxColorMatrix.cpp: efecto de post-proceso de matriz de color (transicion suave entre matrices
// de color y desaturacion).
#include "atn/RenderSetting_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/PostFx.h"
#include "atn/PostFxColorMatrix.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Lerp_unk.h"
#include "atn/Helpers_unk.h"

// inferred: rows of the color matrix (atn::Vector4_unk; operators in atn/Vector4_unk.h)
typedef atn::Vector4_unk ColorVec4_unk;


// codegen: clamp limits (0.0f, 1.0f) of the time and of the four components, kept as globals in .sdata.
// The original keeps the zeros in .sdata, which MWCC only does with explicit_zero_data (approved exception,
// only around the zero definitions; without it they go to .sbss).
extern "C" {
#pragma push
#pragma explicit_zero_data on
float lbl_8087D828 = 0.0f;
#pragma pop
float lbl_8087D82C = 1.0f;
#pragma push
#pragma explicit_zero_data on
float lbl_8087D830 = 0.0f;
#pragma pop
float lbl_8087D834 = 1.0f;
#pragma push
#pragma explicit_zero_data on
float lbl_8087D838 = 0.0f;
#pragma pop
float lbl_8087D83C = 1.0f;
#pragma push
#pragma explicit_zero_data on
float lbl_8087D840 = 0.0f;
#pragma pop
float lbl_8087D844 = 1.0f;
#pragma push
#pragma explicit_zero_data on
float lbl_8087D848 = 0.0f;
#pragma pop
float lbl_8087D84C = 1.0f;
}

#define CM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CM_MAX(a, b) ((a) > (b) ? (a) : (b))

namespace atn {


PostFxColorMatrix::PostFxColorMatrix() : mOwner(0), mTime(0.0f) {}

// codegen: "1.0f - s" and "1.0f - k" written in the loops (hoisted by the compiler) and the gray vector built
// from lum[i] directly give the FPR allocation and scheduling of the original
void PostFxColorMatrix::fn_800AA8DC() {
    atn::Scene* owner = atn::RenderManager::instance_->fn_800C1424();
    ColorMatrix_unk* src = owner->mColorMatrixSet != 0 ? &owner->mColorMatrix : &lbl_8087EFA8->m324;
    mTime += 0.05f;
    if (mTime >= 1.0f) {
        mOwner = 0;
    }
    mTime = mTime < lbl_8087D828 ? lbl_8087D828 : (mTime > lbl_8087D82C ? lbl_8087D82C : mTime);
    if (mOwner == 0 || lbl_8087EFA8->m324.mEnabled == 0) {
        mTime = 0.0f;
        mOwner = owner;
        mCurrent = *src;
        mTo = mCurrent;
        mFrom = mTo;
    }
    if (mOwner != owner) {
        mTime = 0.0f;
        mOwner = owner;
        mFrom = mCurrent;
    }
    mTo = *src;
    float t = mTime;
    float t2 = t * t;
    float s = 3.0f * t2 - 2.0f * (t * t2);
    for (int i = 0; i < 4; i++) {
        mCurrent.mRows[i] = mFrom.mRows[i] * (1.0f - s) + mTo.mRows[i] * s;
    }
    ColorMatrixParam_unk* p = &lbl_8087EFA8->m324; // inferred: desaturation of the color matrix settings
    if (p->mMono != 0) {
        float g = CM_MAX(0.0f, CM_MIN(1.0f, p->mMonoRate));
        float g2 = g * g;
        float k = 3.0f * g2 - 2.0f * (g * g2);
        float lumScale = CM_MAX(1.0f, p->mMonoRate);
        float lum[4] = {0.298912f * lumScale, 0.586611f * lumScale, 0.114478f * lumScale};
        for (int i = 0; i < 4; i++) {
            ColorVec4_unk gray(lum[i], lum[i], lum[i], lum[i]);
            mCurrent.mRows[i] = mCurrent.mRows[i] * CM_MAX(0.0f, 1.0f - k) + gray * k;
        }
    }
}

void PostFxColorMatrix::fn_800AAE20() {
    mOwner = 0;
}

// inferred: color with the rgb of a row of the matrix and the alpha `a`; name invented
static inline void SetRow_unk(Color4f_unk& c, const ColorVec4_unk& v, float a) {
    c.r = v.x;
    c.g = v.y;
    c.b = v.z;
    c.a = a;
}
static inline GXColor ToGXColorF_unk(const Color4f_unk& v) {
    GXColor c = {(unsigned char)(255.0f * v.r), (unsigned char)(255.0f * v.g), (unsigned char)(255.0f * v.b),
                 (unsigned char)(255.0f * v.a)};
    return c;
}

// inferred: the 8-bit color back to floats, component by component
static inline Color4f_unk FromGXColor_unk(const GXColor& b) {
    const float max = 255.0f;
    Color4f_unk c;
    c.r = b.r / max;
    c.g = b.g / max;
    c.b = b.b / max;
    c.a = b.a / max;
    return c;
}

// inferred: a component plus the bias of the last color (the TEV stage subtracts it)
static inline float AddBias_unk(float v) {
    return 0.5f + v;
}

static inline Color4f_unk BiasColor_unk(const ColorVec4_unk& v) {
    Color4f_unk c;
    c.r = AddBias_unk(v.x);
    c.g = AddBias_unk(v.y);
    c.b = AddBias_unk(v.z);
    c.a = AddBias_unk(v.w);
    return c;
}

// inferred: color with the rgb of `c` and the alpha `a`
static inline Color4f_unk MakeColor_unk(const Color4f_unk& c, float a) {
    return Color4f_unk(c.r, c.g, c.b, a);
}

// inferred: 8-bit color of a column
static inline GXColor QuantizeColumn_unk(const Color4f_unk& c) {
    return ToGXColorF_unk(MakeColor_unk(c, c.a));
}

void PostFxColorMatrix::vf10(RenderManager* view) {
    atn::RenderManager::instance_->fn_800C0508(1);
    GXInvalidateTexAll();
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(4);
    GXSetNumIndStages(0);
    lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m74C.mObj, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    // inferred: columns of the matrix (rgb rows transposed, alpha 0)
    float zero = 0.0f;
    Color4f_unk cols[4];
    for (int i = 0; i < 4; i++) {
        SetRow_unk(cols[i], mCurrent.mRows[i], zero);
    }
    int scale = 0;
    for (int i = 0; i < 3; i++) {
        Color4f_unk c(cols[i].r, cols[i].g, cols[i].b, cols[i].a);
#define CM_SCALE(v)                         \
    if ((v) > 2.0f) {                       \
        scale = CM_MAX(scale, 2);           \
    } else if ((v) > 1.0f) {                \
        scale = CM_MAX(scale, 1);           \
    }
        CM_SCALE(c.r)
        CM_SCALE(c.g)
        CM_SCALE(c.b)
        CM_SCALE(c.a)
#undef CM_SCALE
    }
    float inv = 1.0f / (1 << scale);
    Color4f_unk k[4];
    for (int i = 0; i < 3; i++) {
        Color4f_unk c(cols[i].r, cols[i].g, cols[i].b, cols[i].a);
        c.r = ClampF_unk(c.r * inv, lbl_8087D830, lbl_8087D834);
        c.g = ClampF_unk(c.g * inv, lbl_8087D838, lbl_8087D83C);
        c.b = ClampF_unk(c.b * inv, lbl_8087D840, lbl_8087D844);
        c.a = ClampF_unk(c.a * inv, lbl_8087D848, lbl_8087D84C);
        GXColor b = QuantizeColumn_unk(c);
        k[i] = FromGXColor_unk(b);
    }
    Color4f_unk bias = BiasColor_unk(mCurrent.mRows[3]);
    k[3] = bias;
    GXSetTevKColor(0, ToGXColorF_unk(k[0]));
    GXSetTevKColor(1, ToGXColorF_unk(k[1]));
    GXSetTevKColor(2, ToGXColorF_unk(k[2]));
    GXSetTevKColor(3, ToGXColorF_unk(k[3]));
    GXSetTevSwapModeTable(0, 0, 0, 0, 0);
    GXSetTevSwapModeTable(1, 1, 1, 1, 1);
    GXSetTevSwapModeTable(2, 2, 2, 2, 2);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevColorIn(0, 0xF, 0xE, 8, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetTevSwapMode(1, 1, 1);
    GXSetTevKColorSel(1, 0xD);
    GXSetTevColorIn(1, 0xF, 0xE, 8, 0);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevOrder(1, 0, 0, 0xFF);
    GXSetTevDirect(1);
    GXSetTevSwapMode(2, 2, 2);
    GXSetTevKColorSel(2, 0xE);
    GXSetTevColorIn(2, 0xF, 0xE, 8, 0);
    GXSetTevColorOp(2, 0, 0, scale, 1, 0);
    GXSetTevOrder(2, 0, 0, 0xFF);
    GXSetTevDirect(2);
    GXSetTevKColorSel(3, 0xF);
    GXSetTevColorIn(3, 0xE, 0xF, 0xF, 0);
    GXSetTevColorOp(3, 0, 2, 0, 1, 0);
    GXSetTevOrder(3, 0xFF, 0xFF, 0xFF);
    GXSetTevDirect(3);
    GXSetBlendMode(0, 4, 1, 3);
    atn::RenderManager::instance_->fn_800BFB70();
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 1, 2, 3);
    GXSetTevSwapModeTable(2, 0, 1, 2, 3);
    GXSetTevSwapModeTable(3, 0, 1, 2, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
}

} // namespace atn
