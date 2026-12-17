// atn/PostFxGodRay.cpp: light shaft post effect (radial blur of the bright parts of the frame from the
// screen position of the light).
#include "atn/PostFx.h"
#include "atn/GraphicsDevice.h"
#include "atn/PostFxGodRay.h"
#include "math/VecAssign_unk.h"
#include "atn/Texture_unk.h"
#include "atn/LoadHandle.h"
#include "atn/Sphere.h"
#include "math/Vec.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/RenderSetting_unk.h"

extern "C" void GXSetIndTexOrder(int stage, int coord, int map);
extern "C" void GXSetIndTexCoordScale(int stage, int scaleS, int scaleT);
extern "C" void GXSetIndTexMtx(int id, const float offset[2][3], signed char scaleExp);
extern "C" void GXSetTevIndWarp(int stage, int indStage, unsigned char signedOffset, unsigned char replaceMode,
                                int matrix);
extern "C" unsigned int GXGetTexObjFmt(const GXTexObj* obj);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
extern "C" void PSMTXTranspose(const Mtx src, Mtx dst);
extern "C" unsigned int PSMTXInverse(const Mtx src, Mtx inv);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);



extern "C" atn::RenderConfig* lbl_8087EFA8;



extern "C" void fn_800C0D4C(void* image, int format, int width, int height); // inferred: converts to texture tiles
extern "C" void fn_800A981C(GXTexObj* src, void* dst, int width, int height, int format, const float* weights,
                            int forward, float dx, float dy);

using namespace atn;

// inferred: limits of the debug rectangle and the indirect matrix of the final pass (writable globals in
// .sdata; names invented)
// inferred: in .sdata in the original (zero data of .sdata needs explicit_zero_data, approved 2026-11-19)
#pragma push
#pragma explicit_zero_data on
float gGodRayRectMinX_unk = 0.0f;
float gGodRayRectMinY_unk = 0.0f;
float gGodRayRectMaxX_unk = 0.0f;
float gGodRayRectMaxY_unk = 0.0f;
#pragma pop
float gGodRayIndScale_unk = 0.5f;
int gGodRayIndExp_unk = 1;

// inferred: max that returns a reference (std::max)
static inline const float& MaxRef_unk(const float& a, const float& b) {
    return a < b ? b : a;
}

// inferred: the texture is ready (name invented)
inline bool IsLoaded_unk(Texture_unk& tex) {
    return tex.mImage != 0 ||
           (tex.fn_800D59B8() == 0 && ((LoadHandle*)&tex.m20)->fn_80473EFC() == 3);
}

// inferred: one radial blur pass of src into dst around (cx, cy)
extern "C" void fn_800AE568(GXTexObj* src, void* dst, int w, int h, int fmt, float cx, float cy, float dx, float dy,
                            float scale) {
    static Texture_unk sRadial;
    if (!IsLoaded_unk(sRadial)) {
        sRadial.fn_800D594C("common/radial.texture");
    }
    GXInvalidateTexAll();
    float iw = 1.0f / w;
    float ih = 1.0f / h;
    GXSetNumTevStages(4);
    GXSetNumChans(1);
    GXSetNumIndStages(3);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndWarp(1, 0, 1, 0, 1);
    GXSetIndTexOrder(1, 1, 1);
    GXSetIndTexCoordScale(1, 0, 0);
    GXSetTevIndWarp(2, 1, 1, 0, 2);
    GXSetIndTexOrder(2, 1, 1);
    GXSetIndTexCoordScale(2, 0, 0);
    GXSetTevIndWarp(3, 2, 1, 0, 3);
 
    for (int i = 0; i < 3; i++) {
        float m[2][3];
        m[0][0] = (i + 1) * (iw * dx);
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = (i + 1) * (ih * dy);
        m[1][2] = 0.0f;
        int exp = 0;
        bool first = true;
        bool again;
        do {
            again = false;
            float mx = m[0][0];
            for (int k = 0; k < 2; k++) {
                for (int j = 0; j < 3; j++) {
                    mx = MaxRef_unk(mx, m[k][j]);
                }
            }
            if (mx >= 1.0f || mx < -1.0f) {
                for (int k = 0; k < 2; k++) {
                    for (int j = 0; j < 3; j++) {
                        m[k][j] *= 0.5f;
                    }
                }
                again = true;
                if (!first) {
                    exp++;
                }
                first = false;
            }
        } while (again);
        GXSetIndTexMtx(i + 1, m, exp);
    }
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
    Matrix3x4 id;
    id.SetIdentity();
    Matrix3x4 sm;
    Vector3 s(scale, scale, 1.0f);
    PSMTXScale(sm.m, s.x, s.y, s.z);
    sm.m[0][3] = 0.5f - cx * scale;
    sm.m[1][3] = 0.5f - cy * scale;
    sm.m[2][3] = 0.0f;
    GXLoadTexMtxImm(id.m, 0x1E, 1);
    GXLoadTexMtxImm(sm.m, 0x21, 1);
    lbl_8087EEE0->fn_800763FC(src, 0);
    lbl_8087EEE0->fn_800763FC(&sRadial.mObj, 1);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    static const GXColor kColor = {0x3F, 0x3F, 0x3F, 0x3F};
    GXSetTevKColor(0, kColor);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetTevKColorSel(1, 0xC);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevColorIn(1, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(1, 0, 0, 0, 0, 0);
    GXSetTevOrder(1, 0, 0, 0xFF);
    GXSetTevKColorSel(2, 0xC);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevColorIn(2, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(2, 0, 0, 0, 0, 0);
    GXSetTevOrder(2, 0, 0, 0xFF);
    GXSetTevKColorSel(3, 0xC);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevColorIn(3, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(3, 0, 0, 0, 0, 0);
    GXSetTevOrder(3, 0, 0, 0xFF);
    GXSetBlendMode(0, 4, 1, 3);
    lbl_8087EEE0->fn_80075F58(0, 0, w, h);
    atn::RenderManager::instance_->fn_800BFB70();
    GXSetTexCopySrc(0, 0, w, h);
    GXSetTexCopyDst(w, h, fmt, 0);
    GXCopyTex(dst, 0);
    GXPixModeSync();
    GXInvalidateTexAll();
    GXSetTevDirect(1);
    GXSetTevDirect(2);
    GXSetTevDirect(3);
}

// inferred: a plain texture object (the sizes as int; name invented)
static inline void InitTex_unk(GXTexObj* obj, void* image, int w, int h, int fmt) {
    GXInitTexObj(obj, image, w, h, fmt, 0, 0, 0);
}
// inferred: size and format of a texture (names invented)
static inline int TexW_unk(const Texture_unk* t) {
    return GXGetTexObjWidth(&t->mObj);
}
static inline int TexH_unk(const Texture_unk* t) {
    return GXGetTexObjHeight(&t->mObj);
}
static inline int TexF_unk(const Texture_unk* t) {
    return GXGetTexObjFmt(&t->mObj);
}
// inferred: clears the ramp texture (the last texel is white); the float is not used
extern "C" void fn_800AECD4(Texture_unk* tex, float value) {
    unsigned char* data = (unsigned char*)tex->mImage;
    int h = TexH_unk(tex);
    int w = TexW_unk(tex);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            data[y * w + x] = 0;
        }
    }
    data[w * h - 1] = 0xFF;
    fn_800C0D4C(tex->mImage, TexF_unk(tex), TexW_unk(tex), TexH_unk(tex));
    InitTex_unk(&tex->mObj, tex->mImage, TexW_unk(tex), TexH_unk(tex),
                TexF_unk(tex));
    GXInitTexObjLOD(&tex->mObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}


// inferred: scaled color (the intensity is loaded before the components, 0x800AFB84); in this file so that
// the other units that include atn/PostFxGodRay.h keep their numbering
inline GodRayColor_unk operator*(const GodRayColor_unk& c, float s) {
    return GodRayColor_unk(c.r * s, c.g * s, c.b * s, c.a * s);
}

inline GXColor ToGXColor_unk(const GodRayColor_unk& c) {
    GXColor r;
    r.r = 255.0f * c.r;
    r.g = 255.0f * c.g;
    r.b = 255.0f * c.b;
    r.a = 255.0f * c.a;
    return r;
}

// inferred: name invented
inline bool IsZero2_unk(const Vector3& v) {
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}

namespace atn {


PostFxGodRay::PostFxGodRay()
    : mParams(0), mColor(0.0f, 0.0f, 0.0f, 0.0f), m68(0.0f), mScreen(0.5f, 0.5f), mIntensity(0.0f) {
    mRamp.fn_800D5B58(0x100, 0x100, 1, 1, "DoFDepthRamp");
    fn_800AECD4(&mRamp, m68);
    mParams = &lbl_8087EFA8->m264;
}

int PostFxGodRay::fn_800AEF4C() {
    return mParams != 0 ? mParams->mEnabled : 0;
}

// inferred: direction of a camera and position on the screen in [0, 1] (names invented)
static inline Vector3 CameraDir_unk(const atn::Camera& cam) {
    return (cam.mTarget - cam.mPos).GetNormalize();
}
static inline Vector2_unk ScreenRate_unk(const Vector3& s, float w, float h) {
    Vector2_unk r;
    r.x = s.x / w;
    r.y = s.y / h;
    return r;
}
// inferred: updates the center and the intensity of the rays from the mode
void PostFxGodRay::fn_800AEF68() {
    atn::RenderManager* rm = atn::RenderManager::instance_;
    mParams = &lbl_8087EFA8->m264;
    atn::Scene* o = rm->fn_800C1424();
    if (o->mGodRaySet != 0) {
        mParams = &o->mGodRay;
    }
    int iw = lbl_8087EEE0->mWidth;
    int ih = lbl_8087EEE0->mHeight;
    float fw = iw;
    float fh = ih;
    GodRayParam_unk* p = mParams;
    atn::RenderManager* fb;
    switch (p->mMode) {
    case 0: {
        Vector3 pos(p->mPos);
        if (p->mDirectional) {
            Vector3 dir(p->mPos);
            if (IsZero2_unk(dir)) {
                VecAssign_unk(dir, Vector3(0.0f, 1.0f, 0.0f));
            }
            VecAssign_unk(pos, atn::RenderManager::instance_->mCamera.mPos + dir.GetNormalize() * 800.0f);
        }
        Sphere sph;
        sph.mCenter = pos;
        sph.mRadius = p->mRadius;
        Vector3 scr = atn::RenderManager::instance_->GetScreenPosition(pos);
        mScreen = ScreenRate_unk(scr, fw, fh);
        fb = atn::RenderManager::instance_;
        Vector3 a = (pos - fb->mCamera.mPos).GetNormalize();
        Vector3 c = CameraDir_unk(atn::RenderManager::instance_->mCamera).GetNormalize();
        float d = PSVECDotProduct(&a, &c);
        if (d < 0.01) {
            mIntensity = 0.0f;
        } else {
            mIntensity = d;
            if (p->mDebug != 0) {
                float x0 = scr.x - sph.mRadius;
                x0 = x0 < gGodRayRectMinX_unk ? gGodRayRectMinX_unk : (x0 > fw ? fw : x0);
                float y0 = scr.y - sph.mRadius;
                y0 = y0 < gGodRayRectMinY_unk ? gGodRayRectMinY_unk : (y0 > fh ? fh : y0);
                float x1 = scr.x + sph.mRadius;
                x1 = x1 < gGodRayRectMaxX_unk ? gGodRayRectMaxX_unk : (x1 > fw ? fw : x1);
                float y1 = scr.y + sph.mRadius;
                y1 = y1 < gGodRayRectMaxY_unk ? gGodRayRectMaxY_unk : (y1 > fh ? fh : y1);
                lbl_8087EEB0->fn_800610A4(0xFFFF0000, x0, y0, 0.0f, x1 - x0, y1 - y0);
            }
        }
        break;
    }
    case 1: {
        mIntensity = 1.0f;
        Vector3 dir(p->mPos);
        if (IsZero2_unk(dir)) {
            VecAssign_unk(dir, Vector3(0.0f, 1.0f, 0.0f));
        }
        dir.Normalize_unk();
        Matrix3x4 m = atn::RenderManager::instance_->mCamera.mView.GetRotation_unk();
        PSMTXInverse(m.m, m.m);
        PSMTXTranspose(m.m, m.m);
        Vector3 v(dir);
        PSMTXMultVec(m.m, &v, &v);
        mScreen = Vector2_unk(v.x, v.y);
        break;
    }
    case 2: {
        mIntensity = 1.0f;
        Vector3 dir(p->mPos);
        if (IsZero2_unk(dir)) {
            VecAssign_unk(dir, Vector3(0.5f, 0.5f, 0.0f));
        }
        mScreen = Vector2_unk(dir.x, dir.y);
        break;
    }
    }
}

// the K color is mColor * mIntensity (the intensity is loaded before the components)
void PostFxGodRay::vf10(RenderManager* view) {
    int fullW;
    int fullH;
    GXSetZMode(0, 3, 0);
    GodRayParam_unk* p = mParams;
    void* image0;
    if (mIntensity < 0.05f) {
        return;
    }
    GXInvalidateTexAll();
    int w;
    int h;
    int fmt = 1;
    int copyFmt = 0x28;
    fullW = lbl_8087EEE0->mWidth;
    fullH = lbl_8087EEE0->mHeight;
    w = fullW >> p->m08;
    h = fullH >> p->m08;
    if (p->mUseColor) {
        fmt = 4;
        copyFmt = 4;
    }
    image0 = lbl_8087EF8C->fn_800A96AC(w, h, fmt);
    GXInitTexObj(&m08, image0, w, h, fmt, 0, 0, 0);
    GXInitTexObjLOD(&m08, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    void* image1 = lbl_8087EF8C->fn_800A96AC(w, h, fmt);
    GXTexObj tmp;
    GXInitTexObj(&tmp, image1, w, h, fmt, 0, 0, 0);
    GXInitTexObjLOD(&tmp, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    atn::RenderManager::instance_->fn_800C0508(1);
    if (p->mUseColor) {
        GXSetNumTevStages(2);
        GXSetNumTexGens(3);
        GXSetNumChans(1);
        GXSetNumIndStages(1);
        lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m74C.mObj, 2);
        GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    } else {
        GXSetNumTevStages(1);
        GXSetNumTexGens(2);
        GXSetNumChans(1);
        GXSetNumIndStages(1);
    }
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    lbl_8087EEE0->fn_800763FC(&mRamp.mObj, 0);
    lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m77C, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndWarp(0, 0, 0, 1, 1);
    float ind[2][3];
    ind[0][0] = gGodRayIndScale_unk;
    ind[0][1] = 0.0f;
    ind[0][2] = 0.0f;
    ind[1][0] = 0.0f;
    ind[1][1] = gGodRayIndScale_unk;
    ind[1][2] = 0.0f;
    GXSetIndTexMtx(1, ind, gGodRayIndExp_unk);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevSwapMode(0, 0, 0);
    if (p->mUseColor) {
        GXSetTevColorIn(1, 0xF, 8, 0, 0xF);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevOrder(1, 2, 2, 0xFF);
        GXSetTevSwapMode(1, 0, 0);
    }
    GXSetBlendMode(0, 4, 1, 3);
    if (p->m08 > 0) {
        lbl_8087EEE0->fn_80075F58(0, 0, w * 2, h * 2);
    } else {
        lbl_8087EEE0->fn_80075F58(0, 0, w, h);
    }
    atn::RenderManager::instance_->fn_800BFB70();
    if (p->m08 > 0) {
        GXSetTexCopySrc(0, 0, w * 2, h * 2);
        GXSetTexCopyDst(w, h, copyFmt, 1);
    } else {
        GXSetTexCopySrc(0, 0, w, h);
        GXSetTexCopyDst(w, h, copyFmt, 0);
    }
    GXCopyTex(image0, 1);
    GXPixModeSync();
    lbl_8087EEE0->fn_80075DEC();
    fn_800A981C(&m08, image1, w, h, copyFmt, 0, 0, 1.0f, 0.0f);
    fn_800A981C(&tmp, image0, w, h, copyFmt, 0, 0, 0.0f, 1.0f);
    if (p->mMode == 0 || p->mMode == 2) {
        for (int i = 0; i < p->mIterations; i++) {
            fn_800AE568(&m08, image0, w, h, copyFmt, mScreen.x, mScreen.y, p->mBlurWidth, p->mBlurHeight, p->mRadialScale);
        }
    } else if (p->mMode == 1) {
        for (int i = 0; i < p->mIterations; i++) {
            fn_800A981C(&m08, image0, w, h, copyFmt, 0, 1, mScreen.x * p->mBlurWidth, mScreen.y * p->mBlurHeight);
        }
    }
    GXSetNumTexGens(2);
    GXSetNumChans(0);
    GXSetNumTevStages(2);
    GXSetNumIndStages(0);
    float d0 = p->mColor.r - mColor.r;
    float d1 = p->mColor.g - mColor.g;
    float d2 = p->mColor.b - mColor.b;
    float d3 = p->mColor.a - mColor.a;
    float rate = 0.06666667f;
    float eps = 0.0019607844f;
    if (Abs_unk(d0) > eps) {
        mColor.r = d0 * rate + mColor.r;
    } else {
        mColor.r = p->mColor.r;
    }
    if (Abs_unk(d1) > eps) {
        mColor.g = d1 * rate + mColor.g;
    } else {
        mColor.g = p->mColor.g;
    }
    if (Abs_unk(d2) > eps) {
        mColor.b = d2 * rate + mColor.b;
    } else {
        mColor.b = p->mColor.b;
    }
    if (Abs_unk(d3) > eps) {
        mColor.a = d3 * rate + mColor.a;
    } else {
        mColor.a = p->mColor.a;
    }
    GXSetTevKColor(0, ToGXColor_unk(mColor * mIntensity));
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetTevKColorSel(1, 0xC);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xF, 8, 0xE, 0);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevDirect(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    lbl_8087EEE0->fn_800763FC(&atn::RenderManager::instance_->m74C.mObj, 0);
    lbl_8087EEE0->fn_800763FC(&m08, 1);
    GXSetBlendMode(0, 4, 1, 3);
    lbl_8087EEE0->fn_80075F58(0, 0, fullW, fullH);
    atn::RenderManager::instance_->fn_800BFB70();
    if (lbl_8087EFA8->m264.mDebug != 0) {
        lbl_8087EEB0->fn_8005DF90(-1, &atn::RenderManager::instance_->m77C, 0, 16.0f, 16.0f, 0.0f, (float)fullW / 3.0f, (float)fullH / 3.0f);
        lbl_8087EEB0->fn_8005DF90(-1, &m08, 0, 16.0f, 32.0f + (float)fullH / 3.0f, 0.0f, (float)fullW / 3.0f, (float)fullH / 3.0f);
    }
}

} // namespace atn
