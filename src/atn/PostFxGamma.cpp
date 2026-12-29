// atn/PostFxGamma.cpp: gamma (tone) post effect: averages the luminance of the last frames on a 1x1
// texture and maps the frame through a gamma ramp chosen by that luminance.
#include "atn/PostFx.h"
#include "atn/GraphicsDevice.h"
#include "atn/PostFxGamma.h"
#include "atn/Texture_unk.h"
#include "math/Vec.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/RenderSetting_unk.h"

extern "C" double pow(double x, double y);
extern "C" unsigned int GXGetTexObjFmt(const GXTexObj* obj);
extern "C" void GXSetIndTexOrder(int stage, int coord, int map);
extern "C" void GXSetIndTexCoordScale(int stage, int scaleS, int scaleT);
extern "C" void GXSetIndTexMtx(int id, const float offset[2][3], signed char scaleExp);
extern "C" void GXSetTevIndirect(int stage, int indStage, int format, int biasSel, int matrixSel, int wrapS, int wrapT,
                                 unsigned char addPrev, unsigned char utcLod, int alphaSel);


extern "C" atn::RenderConfig* lbl_8087EFA8;


extern "C" void fn_800C0D4C(void* image, int format, int width, int height); // inferred: converts to texture tiles

// inferred: scales an indirect matrix until its values are below 1 (exp gets the scale exponent)
extern "C" void fn_800ACFC8(float m[2][3], int* exp);

// inferred: limits of the ramp values (writable globals in .sdata; names invented)
// inferred: in .sdata in the original (zero data of .sdata needs explicit_zero_data, approved 2026-11-19)
#pragma push
#pragma explicit_zero_data on
float gGammaRampMin_unk = 0.0f;
#pragma pop
float gGammaRampMax_unk = 1.0f;

#define GAMMA_MIN(a, b) ((a) < (b) ? (a) : (b))
#define GAMMA_MAX(a, b) ((a) > (b) ? (a) : (b))

// inferred: integer log2 (name invented)
inline int Log2_unk(int v) {
    int r = 0;
    const int b[] = {0x2, 0xC, 0xF0, 0xFF00, 0xFFFF0000};
    const int s[] = {1, 2, 4, 8, 16};
    for (int i = 4; i >= 0; i--) {
        if (v & b[i]) {
            v >>= s[i];
            r |= s[i];
        }
    }
    return r;
}

// inferred: largest power of two not above v (name invented)
inline int Pow2Floor_unk(int v) {
    return 1 << Log2_unk(v);
}

// inferred: float color (names invented)
struct GammaColor_unk {
    GammaColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};

inline GXColor ToGXColor_unk(const GammaColor_unk& c) {
    GXColor r;
    r.r = 255.0f * c.r;
    r.g = 255.0f * c.g;
    r.b = 255.0f * c.b;
    r.a = 255.0f * c.a;
    return r;
}

// inferred: max that returns a reference (std::max)
static inline const float& MaxRef_unk(const float& a, const float& b) {
    return a < b ? b : a;
}

extern "C" void fn_800ACFC8(float m[2][3], int* exp) {
    *exp = 0;
    int first = 1;
    int again;
    do {
        float mx = m[0][0];
        again = 0;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                mx = MaxRef_unk(mx, m[i][j]);
            }
        }
        if (atn::Abs_unk(mx) >= 1.0f) {
            again = 1;
            for (int i = 0; i < 2; i++) {
                for (int j = 0; j < 3; j++) {
                    m[i][j] *= 0.5f;
                }
            }
            if (!first) {
                (*exp)++;
            }
            first = 0;
        }
    } while (again);
}

namespace atn {


PostFxGamma::PostFxGamma() : mNumFrames(0), mFrame(0) {
    mAverage.fn_800D5B58(1, 1, 1, 1, "AverageLum");
    GXInitTexObjLOD(&mAverage.mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    for (int i = 0; i < 8; i++) {
        mFrames[i].fn_800D5B58(1, 1, 1, 1, "LumFrame");
        GXInitTexObjLOD(&mFrames[i].mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    mLut.fn_800D5B58(0x40, 1, 1, 1, "GammaLut");
    GXInitTexObjLOD(&mLut.mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    mRamp.fn_800D5B58(0x40, 8, 1, 1, "GammaRamp");
    GXInitTexObjLOD(&mRamp.mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    mParams = lbl_8087EFA8->m3DC;
    fn_800AD484();
}

// inferred: rebuilds the ramps when the parameters change
// codegen: the gamma of the settings is read at a byte offset (i * 4): the original advances that offset (r5) before
// the pointer to mParams (r6) and the counter (r10) at the end of the unrolled loop; an index gives it last
void PostFxGamma::fn_800AD340() {
    const GammaParams_unk* p;
    atn::RenderConfig& config = *lbl_8087EFA8;
    p = &config.m3DC;
    int changed = 0;
    for (int i = 0; i < 8; i++) {
        changed = changed || mParams.mGamma[i] != *(const float*)((const char*)p->mGamma + i * 4);
    }
    if (changed) {
        mParams = config.m3DC;
        fn_800AD484();
    }
}

// inferred: conversion of an image with the size and format of its texture object
static inline void ConvertImage_unk(void* image, const GXTexObj* obj) {
    int width;
    int height = GXGetTexObjHeight(obj);
    width = GXGetTexObjWidth(obj);
    fn_800C0D4C(image, GXGetTexObjFmt(obj), width, height);
}
// codegen: builds the ramp texture (one row per exponent)
// codegen: noinline: the original calls it with bl
__declspec(noinline) void PostFxGamma::fn_800AD484() {
    unsigned char* data = (unsigned char*)mRamp.mImage;
    for (int y = 0; y < GXGetTexObjHeight(&mRamp.mObj); y++) {
        for (int x = 0; x < GXGetTexObjWidth(&mRamp.mObj); x++) {
            float v = (float)x / 63.0f;
            float r = v / GAMMA_MAX((float)pow(v, mParams.mGamma[y]), 0.001f) / 4.0f;
            float c = r < gGammaRampMin_unk ? gGammaRampMin_unk : (r > gGammaRampMax_unk ? gGammaRampMax_unk : r);
            data[y * 0x40 + x] = 255.0f * c;
        }
    }
    ConvertImage_unk(data, &mRamp.mObj);
}

// inferred: average of the luminance of the last frames into mAverage
void PostFxGamma::fn_800AD648() {
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(8);
    GXSetNumChans(0);
    GXSetNumTevStages(8);
    GXSetNumIndStages(0);
    GammaColor_unk color(0.125f, 0.125f, 0.125f, 0.125f);
    GXSetTevKColor(0, ToGXColor_unk(color));
    for (int i = 0; i < 8; i++) {
        lbl_8087EEE0->fn_800763FC(&mFrames[(i + mFrame) % 8].mObj, i);
        if (i > 0) {
            GXSetTevColorIn(i, 0xF, 0xE, 8, 0);
        } else {
            GXSetTevColorIn(i, 0xF, 0xE, 8, 0xF);
        }
        GXSetTevKColorSel(i, 0xC);
        GXSetTevColorOp(i, 0, 0, 0, 1, 0);
        GXSetTevOrder(i, 0, i, 0xFF);
        GXSetTevDirect(i);
    }
    lbl_8087EEE0->fn_80075F58(0, 0, 1, 1);
    atn::RenderManager::instance_->fn_800BFB70();
    GXPixModeSync();
    GXSetTexCopySrc(0, 0, 1, 1);
    GXSetTexCopyDst(1, 1, 0x28, 0);
    GXCopyTex(mAverage.mImage, 1);
}

void PostFxGamma::vf10(RenderManager* view) {
    if (lbl_8087EFA8->m3DC.mEnable == 0) {
        return;
    }
    GXPixModeSync();
    atn::RenderManager::instance_->fn_800C0508(0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 1, 2, 3);
    GXSetTevSwapModeTable(2, 0, 1, 2, 3);
    GXSetTevSwapModeTable(3, 0, 1, 2, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
    int fullW = lbl_8087EEE0->mWidth;
    int fullH = lbl_8087EEE0->mHeight;
    GXTexObj* tex;
    int count = 0;
    GXSetBlendMode(0, 4, 1, 3);
    int w = fullW / 2;
    int h = fullH / 2;
    if (mParams.mDepth > 0.0f) {
        GXSetNumTexGens(1);
        GXSetNumChans(0);
        GXSetNumTevStages(1);
        GXSetNumIndStages(0);
        GXSetTevOp(0, 3);
        GXSetTevOrder(0, 0, 0, 0xFF);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevDirect(0);
        lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m74C.mObj, 0);
        lbl_8087EEE0->fn_80075F58(0, 0, w * 2, h * 2);
        atn::RenderManager::instance_->fn_800BFB70();
        GXPixModeSync();
    }
    GXSetTexCopySrc(0, 0, w * 2, h * 2);
    GXSetTexCopyDst(w, h, 1, 1);
    void* images[8];
    images[0] = lbl_8087EF8C->fn_800A96AC(w, h, 1);
    tex = mTex;
    GXInitTexObj(tex, images[0], w, h, 1, 0, 0, 0);
    GXInitTexObjLOD(tex, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXCopyTex(images[0], 1);

    int size = GAMMA_MIN(1 << Log2_unk(w), 1 << Log2_unk(h));
    void** image;
    GXTexObj* obj;
    int sw = size;
    int sh = size;
    obj = tex;
    image = images;
    while (sw >= GXGetTexObjWidth(&mAverage.mObj)) {
        image++;
        obj++;
        count++;
        int cw = GAMMA_MIN(sw, sh);
        GXPixModeSync();
        GXInvalidateTexAll();
        GXSetNumTexGens(1);
        GXSetNumChans(0);
        GXSetNumTevStages(1);
        GXSetNumIndStages(0);
        GXSetTevOp(0, 3);
        GXSetTevOrder(0, 0, 0, 0xFF);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevDirect(0);
        lbl_8087EEE0->fn_80075F58(0, 0, cw * 2, sh * 2);
        atn::RenderManager::instance_->fn_800BFB70();
        GXPixModeSync();
        GXSetTexCopySrc(0, 0, (unsigned short)cw * 2, (unsigned short)sh * 2);
        GXSetTexCopyDst(cw, sh, 0x28, 1);
        if (GXGetTexObjWidth(&mAverage.mObj) >= cw) {
            GXCopyTex(mFrames[mFrame++].mImage, 1);
            mNumFrames = GAMMA_MIN(mFrame, 8);
            mFrame = mFrame % 8;
            break;
        }
        *image = lbl_8087EF8C->fn_800A96AC(cw, sh, 1);
        GXCopyTex(*image, 1);
        GXInitTexObj(obj, *image, cw, sh, 1, 0, 0, 0);
        GXInitTexObjLOD(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        lbl_8087EEE0->fn_800763FC(obj, 0);
        cw >>= 2;
        sh >>= 2;
        sw = GAMMA_MAX(1, cw);
        sh = GAMMA_MAX(1, sh);
    }
    GXPixModeSync();
    GXInvalidateTexAll();
    fn_800AD648();

    GXSetNumTexGens(2);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetBlendMode(0, 1, 0, 3);
    lbl_8087EEE0->fn_800763FC(&mRamp.mObj, 0);
    lbl_8087EEE0->fn_800763FC(&mAverage.mObj, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOp(0, 3);
    GXSetTevOrder(0, 0, 0, 0xFF);
    Matrix3x4 m;
    m.SetIdentity();
    m.m[1][1] = 0.0f;
    GXLoadTexMtxImm(m.m, 0x1E, 1);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndirect(0, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    float ind[2][3];
    ind[0][0] = 0.0f;
    ind[0][1] = 0.0f;
    ind[0][2] = 0.0f;
    ind[1][0] = mParams.mIndX;
    ind[1][1] = 0.0f;
    ind[1][2] = 0.0f;
    int exp = 0;
    fn_800ACFC8(ind, &exp);
    GXSetIndTexMtx(1, ind, exp);
    lbl_8087EEE0->fn_80075F58(0, 0, 0x40, 1);
    atn::RenderManager::instance_->fn_800BFB70();
    GXPixModeSync();
    GXSetTexCopySrc(0, 0, 0x40, 1);
    GXSetTexCopyDst(0x40, 1, 0x28, 0);
    GXCopyTex(mLut.mImage, 1);
    GXPixModeSync();
    GXInvalidateTexAll();

    GXSetNumTexGens(3);
    GXSetNumChans(0);
    GXSetNumTevStages(2);
    GXSetBlendMode(0, 1, 0, 3);
    lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m74C.mObj, 0);
    lbl_8087EEE0->fn_800763FC(&mLut.mObj, 1);
    lbl_8087EEE0->fn_800763FC(mTex, 2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    Matrix3x4 m2;
    m2.SetIdentity();
    m2.m[0][0] = 0.0f;
    m2.m[1][1] = 0.0f;
    GXLoadTexMtxImm(m2.m, 0x1E, 1);
    GXSetTevOp(0, 3);
    GXSetTevDirect(0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorIn(1, 0xF, 0, 8, 0xF);
    GXSetTevColorOp(1, 0, 0, 2, 1, 0);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(0, 2, 2);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndirect(1, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    float ind2[2][3];
    ind2[0][0] = mParams.mIndY;
    ind2[0][1] = 0.0f;
    ind2[0][2] = 0.0f;
    ind2[1][0] = 0.0f;
    ind2[1][1] = 0.0f;
    ind2[1][2] = 0.0f;
    int exp2 = 0;
    fn_800ACFC8(ind2, &exp2);
    GXSetIndTexMtx(1, ind2, exp2);
    lbl_8087EEE0->fn_80075DEC();
    GXSetBlendMode(0, 4, 1, 3);
    atn::RenderManager::instance_->fn_800BFB70();

    if (lbl_8087EFA8->m3DC.mDebug != 0) {
        float x = 8.0f;
        for (int i = 0; i < count; i++) {
            lbl_8087EEB0->fn_8005DF90(-1, tex, 0, x, 16.0f, 0.0f, 64.0f, 64.0f);
            x += 72.0f;
            tex++;
        }
        lbl_8087EEB0->fn_8005DF90(-1, &mAverage.mObj, 0, 8.0f, (float)fullH - 96.0f, 0.0f, 64.0f, 64.0f);
        lbl_8087EEB0->fn_8005DF90(-1, &mRamp.mObj, 0, 80.0f, (float)fullH - 96.0f, 0.0f, 64.0f, 64.0f);
        lbl_8087EEB0->fn_8005DF90(-1, &mLut.mObj, 0, 152.0f, (float)fullH - 96.0f, 0.0f, 64.0f, 8.0f);
    }
}

} // namespace atn
