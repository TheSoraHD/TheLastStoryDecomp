// atn/PostFxBloom.cpp: efecto de post-proceso de resplandor (bloom).
#include "atn/PostFx.h"
#include "atn/GraphicsDevice.h"
#include "atn/PostFxBloom.h"
#include "math/Vec.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/RenderSetting_unk.h"

extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);

extern "C" atn::RenderConfig* lbl_8087EFA8;

// inferred: translation matrix by value (names invented)
static inline atn::Matrix3x4 MakeTrans_unk(const atn::Vector3& v) {
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, v.x, v.y, v.z);
    return m;
}

// inferred: directional blur pass: draws `src` five times with offsets of (dx, dy) and copies the
// result to `dst`
extern "C" void fn_800A981C(GXTexObj* src, void* dst, int width, int height, int format, const float* weights,
                            int forward, float dx, float dy) {
    float defWeights[5] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    GXInvalidateTexAll();
    lbl_8087EEE0->fn_80075F58(0, 0, width, height);
    if (weights == 0) {
        weights = defWeights;
    }
    int ksel[5] = {0x10, 0x14, 0x18, 0x1C, 0x11};
    float sum = 0.0f;
    for (int i = 0; i < 5; i++) {
        sum += weights[i];
    }
    float inv = 1.0f / sum;
    GXColor k0 = {(unsigned char)(255.0f * weights[0] * inv), (unsigned char)(255.0f * weights[1] * inv),
                  (unsigned char)(255.0f * weights[2] * inv), (unsigned char)(255.0f * weights[3] * inv)};
    GXColor k1 = {0, 0, 0, 0};
    k1.r = (unsigned char)(255.0f * weights[4] * inv);
    {
        // inferred: by-value copies of the colors for GXSetTevKColor (k1 first: its copy goes below k0's)
        GXColor c1 = k1;
        GXColor c0 = k0;
        GXSetTevKColor(0, c0);
        GXSetTevKColor(1, c1);
    }
    GXSetNumTevStages(5);
    GXSetNumChans(1);
    GXSetNumIndStages(0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTexGens(5);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 4, 0x27, 0, 0x7D);
    GXSetTexCoordGen2(4, 1, 4, 0x2A, 0, 0x7D);
    dx /= width;
    dy /= height;
    if (forward != 0) {
        atn::Matrix3x4 m0;
        m0.SetIdentity();
        atn::Matrix3x4 m1 = MakeTrans_unk(atn::Vector3(dx, dy, 0.0f));
        atn::Matrix3x4 m2 = MakeTrans_unk(atn::Vector3(2.0f * dx, 2.0f * dy, 0.0f));
        atn::Matrix3x4 m3 = MakeTrans_unk(atn::Vector3(3.0f * dx, 3.0f * dy, 0.0f));
        atn::Matrix3x4 m4 = MakeTrans_unk(atn::Vector3(4.0f * dx, 4.0f * dy, 0.0f));
        GXLoadTexMtxImm(m0.m, 0x1E, 1);
        GXLoadTexMtxImm(m1.m, 0x21, 1);
        GXLoadTexMtxImm(m2.m, 0x24, 1);
        GXLoadTexMtxImm(m3.m, 0x27, 1);
        GXLoadTexMtxImm(m4.m, 0x2A, 1);
    } else {
        atn::Matrix3x4 m0;
        m0.SetIdentity();
        atn::Matrix3x4 m1 = MakeTrans_unk(atn::Vector3(-dx, -dy, 0.0f));
        atn::Matrix3x4 m2 = MakeTrans_unk(atn::Vector3(-2.0f * dx, -2.0f * dy, 0.0f));
        atn::Matrix3x4 m3 = MakeTrans_unk(atn::Vector3(dx, dy, 0.0f));
        atn::Matrix3x4 m4 = MakeTrans_unk(atn::Vector3(2.0f * dx, 2.0f * dy, 0.0f));
        GXLoadTexMtxImm(m0.m, 0x1E, 1);
        GXLoadTexMtxImm(m1.m, 0x21, 1);
        GXLoadTexMtxImm(m2.m, 0x24, 1);
        GXLoadTexMtxImm(m3.m, 0x27, 1);
        GXLoadTexMtxImm(m4.m, 0x2A, 1);
    }
    lbl_8087EEE0->fn_800763FC(src, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    for (int i = 0; i < 5; i++) {
        if (i > 0) {
            GXSetTevColorIn(i, 0xF, 8, 0xE, 0);
        } else {
            GXSetTevColorIn(i, 0xF, 8, 0xE, 0xF);
        }
        GXSetTevKColorSel(i, ksel[i]);
        GXSetTevColorOp(i, 0, 0, 0, i == 4, 0);
        GXSetTevSwapMode(i, 0, 0);
        GXSetTevOrder(i, i, 0, 0xFF);
        GXSetTevDirect(i);
    }
    GXSetBlendMode(0, 4, 1, 3);
    atn::RenderManager::instance_->fn_800BFB70();
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, format, 0);
    GXCopyTex(dst, 0);
    GXPixModeSync();
    GXInvalidateTexAll();
}

namespace atn {


PostFxBloom::PostFxBloom() {}

// inferred: the brightness passes read the bloom parameters through one reference; names invented
static inline BloomParam_unk& BloomOf_unk(RenderConfig* c) { return c->m054; }
// inferred: 0-1 color to 0-255; name invented
static inline GXColor BloomKColor_unk(const atn::Color& c) {
    GXColor color = {(unsigned char)(255.0f * c.r), (unsigned char)(255.0f * c.g), (unsigned char)(255.0f * c.b),
                     (unsigned char)(255.0f * c.a)};
    return color;
}
// inferred: as in atn/Layer2DBlur.cpp (the sizes are read after the sin/cos call of each argument)
static inline float CosF_unk(float x) { return cos(x); }
static inline float SinF_unk(float x) { return sin(x); }
static inline float BlurWidth_unk(const atn::RenderConfig* r) { return r->m054.mBlurWidth; }
static inline float BlurHeight_unk(const atn::RenderConfig* r) { return r->m054.mBlurHeight; }

void PostFxBloom::vf10(RenderManager* view) {
    int fullW = lbl_8087EEE0->mWidth;
    int fullH = lbl_8087EEE0->mHeight;
    int h2;
    int w2;
    void* image0;
    void* image1;
    int w;
    int h;
    int div = 1 << lbl_8087EFA8->m054.mSize;
    w = fullW / div;
    h = fullH / div;
    image0 = lbl_8087EF8C->fn_800A96AC(w, h, 6);
    GXInitTexObj(&m04, image0, w, h, 6, 0, 0, 0);
    GXInitTexObjLOD(&m04, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    image1 = lbl_8087EF8C->fn_800A96AC(w, h, 6);
    GXInitTexObj(&m24, image1, w, h, 6, 0, 0, 0);
    GXInitTexObjLOD(&m24, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    int halfH;
    int halfW;
    GXTexObj half;
    void* image2;
    halfH = fullH / 2;
    halfW = fullW / 2;
    image2 = lbl_8087EF8C->fn_800A96AC(halfW, halfH, 6);
    GXInitTexObj(&half, image2, halfW, halfH, 6, 0, 0, 0);
    GXInitTexObjLOD(&half, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    h2 = h * 2;
    w2 = w * 2;
    GXTexObj save;
    void* image3 = lbl_8087EF8C->fn_800A96AC(w2, h2, 6);
    GXInitTexObj(&save, image3, w2, h2, 6, 0, 0, 0);
    // inferred: saves the corner of the frame buffer that the passes draw over
    GXSetTexCopySrc(0, 0, (unsigned short)w * 2, (unsigned short)h * 2);
    GXSetTexCopyDst((unsigned short)w * 2, (unsigned short)h * 2, 6, 0);
    GXCopyTex(image3, 0);
    // inferred: half size copy of the frame buffer
    GXSetTexCopySrc(0, 0, fullW, fullH);
    GXSetTexCopyDst((unsigned short)fullW / 2, (unsigned short)fullH / 2, 6, 1);
    GXCopyTex(image2, 0);
    GXPixModeSync();
    // inferred: scales it down to w x h
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetBlendMode(0, 1, 0, 3);
    lbl_8087EEE0->fn_800763FC(&half, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOp(0, 3);
    GXSetTevOrder(0, 0, 0, 0xFF);
    lbl_8087EEE0->fn_80075F58(0, 0, w2, h2);
    atn::RenderManager::instance_->fn_800BFB70();
    GXSetTexCopySrc(0, 0, (unsigned short)w * 2, (unsigned short)h * 2);
    GXSetTexCopyDst(w, h, 6, 1);
    GXCopyTex(image0, 1);
    GXPixModeSync();
    // inferred: brightness threshold passes
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetBlendMode(0, 1, 0, 3);
    lbl_8087EEE0->fn_800763FC(&m04, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOp(0, 3);
    GXSetTevOrder(0, 0, 0, 0xFF);
    lbl_8087EEE0->fn_80075F58(0, 0, w, h);
    atn::RenderManager::instance_->fn_800BFB70();
    BloomParam_unk& bloom = BloomOf_unk(lbl_8087EFA8);
    for (int i = 0; i < 3; i++) {
        GXSetTevColorIn(0, 0xF, 8, 0xE, 0xF);
        GXSetTevColorOp(0, 0, bloom.mBias[i], bloom.mScale[i], 1, 0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevOrder(0, 0, 0, 0xFF);
        GXSetTevKColorSel(0, 0xC);
        GXSetTevDirect(0);
        GXColor color = BloomKColor_unk(bloom.mColor[i]);
        GXSetTevKColor(0, color);
        GXSetBlendMode(1, 2, 0, 3);
        atn::RenderManager::instance_->fn_800BFB70();
    }
    GXSetBlendMode(0, 1, 0, 3);
    GXSetTexCopySrc(0, 0, w, h);
    GXSetTexCopyDst(w, h, 6, 0);
    GXCopyTex(image1, 0);
    GXPixModeSync();
    // inferred: blur in two directions
    {
        float* const& kernel = lbl_8087EFA8->m054.mKernel.m;
        fn_800A981C(&m24, image0, w, h, 6, kernel, 0,
                    CosF_unk(lbl_8087EFA8->m054.mBlurAngle) * BlurWidth_unk(lbl_8087EFA8),
                    -SinF_unk(lbl_8087EFA8->m054.mBlurAngle) * BlurWidth_unk(lbl_8087EFA8));
    }
    {
        float* const& kernel = lbl_8087EFA8->m054.mKernel.m;
        fn_800A981C(&m04, image0, w, h, 6, kernel, 0,
                    -SinF_unk(lbl_8087EFA8->m054.mBlurAngle) * BlurHeight_unk(lbl_8087EFA8),
                    CosF_unk(lbl_8087EFA8->m054.mBlurAngle) * BlurHeight_unk(lbl_8087EFA8));
    }
    // inferred: restores the saved corner
    GXSetBlendMode(0, 1, 0, 3);
    GXSetNumTexGens(1);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    lbl_8087EEE0->fn_800763FC(&save, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetChanCtrl(4, 0, 1, 1, 1, 0, 2);
    GXSetTevDirect(0);
    lbl_8087EEE0->fn_80075F58(0, 0, w2, h2);
    atn::RenderManager::instance_->fn_800BFB70();
    lbl_8087EEE0->fn_80075DEC();
    // inferred: adds the bloom to the frame buffer
    GXSetBlendMode(1, 1, 1, 3);
    float intensity = lbl_8087EFA8->m054.mStrengthScale;
    atn::Color color(intensity, intensity, intensity, 1.0f);
    lbl_8087EEE0->fn_800763FC(&m04, 0);
    for (int i = 1; i <= lbl_8087EFA8->m054.mStrength; i++) {
        atn::RenderManager::instance_->fn_800BFC18(color, 0.0f, 0.0f);
    }
    GXSetBlendMode(0, 1, 0, 3);
    if (lbl_8087EFA8->m054.mDebug != 0) {
        lbl_8087EEB0->fn_8005DF90(-1, &m24, 0, 16.0f, 16.0f, 0.0f, fullW / 3.0f, fullH / 3.0f);
        lbl_8087EEB0->fn_8005DF90(-1, &m04, 0, 16.0f, 32.0f + fullH / 3.0f, 0.0f, fullW / 3.0f, fullH / 3.0f);
    }
}

} // namespace atn
