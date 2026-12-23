#include "atn/GraphicsDevice.h"
#include "atn/AABB_unk.h"
#include "atn/GXDecl.h"
#include "atn/Camera_unk.h"
#include "math/Vec.h"
#include "atn/RenderSetting_unk.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/LayerShadow.h"


extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" double ceil(double x);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void C_MTXLookAt(Mtx m, const atn::Vector3* eye, const atn::Vector3* up, const atn::Vector3* target);
extern "C" void PSMTXMultVecArray(const Mtx m, const atn::Vector3* src, atn::Vector3* dst,
                            unsigned long n); // inferred: PSMTXMultVecArray
extern "C" void GXSetViewport(float x, float y, float w, float h, float n, float f);
extern "C" void GXSetColorUpdate(unsigned char enable);

// inferred: registers a debug toggle `name` bound to `flag` (see atn/Layer3D.h)

// render settings (atn/RenderSetting_unk.cpp)
extern "C" atn::RenderConfig* lbl_8087EFA8;



extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
extern "C" unsigned char lbl_8087EFB0; // inferred: z pre-pass active

// inferred: debug drawing

// inferred: box helpers of atn/Geometry_unk.cpp

// inferred: texture matrix of a projection (atn/TextureDraw_unk.cpp)
extern "C" void fn_800D5E18(float m[3][4], float t, float b, float l, float r, float scaleS, float scaleT,
                            float transS, float transT);

#include "atn/PostFxManager.h"


// inferred: object of the render list; vf14 returns nonzero (and its bounds) when it casts a shadow
struct ShadowObj_unk {
    virtual ~ShadowObj_unk(); // inferred: 0x08: the real object (atn/IRender.h) starts with its virtual destructor
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14(const atn::Matrix3x4* view, const atn::Vector3* pos, const Frustum_unk* frustum,
                     atn::AABB_unk* bounds);
};
struct ShadowNode_unk {
    ShadowObj_unk* mObj;
    float m04;
    ShadowNode_unk* mNext;
};

// inferred: float color (as in game/ColliAttrManager.cpp); names invented
struct ShadowColorF_unk {
    ShadowColorF_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    ShadowColorF_unk(unsigned int argb) {
        r = (1.0f / 255.0f) * (float)((argb >> 16) & 0xFF);
        g = (1.0f / 255.0f) * (float)((argb >> 8) & 0xFF);
        b = (1.0f / 255.0f) * (float)(argb & 0xFF);
        a = (1.0f / 255.0f) * (float)(argb >> 24);
    }
    GXColor ToGX_unk() const {
        GXColor c;
        c.r = r * 255.0f;
        c.g = g * 255.0f;
        c.b = b * 255.0f;
        c.a = a * 255.0f;
        return c;
    }
    float r, g, b, a;
};

// inferred: product of two matrices by value; name invented
static inline atn::Matrix3x4 MtxMul_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 r;
    PSMTXConcat(a.m, b.m, r.m);
    return r;
}

// inferred: scale of row 1 of the depth matrix (last value of the .sdata2 of the unit; name invented)
static const float kDepthScale_unk = 256.0f;

// inferred: matrix from view space depth to [0, 1] (row 0) and to [0, scale] (row 1); name invented
inline void DepthMtx_unk(atn::Matrix3x4* m, float n, float range, float scale) {
    memset(m, 0, sizeof(*m));
    m->m[0][2] = -1.0f / range;
    m->m[0][3] = -n / range;
    m->m[1][2] = m->m[0][2] * scale;
    m->m[1][3] = m->m[0][3] * scale;
    m->m[2][3] = 1.0f;
}
// inferred: the same from the near and far planes (the arguments go by reference: the original copies them before
// the first store); names invented
inline void PlanesDepthMtx_unk(atn::Matrix3x4* const& m, const float& n, const float& f, const float& scale) {
    DepthMtx_unk(m, n, f - n, scale);
}
inline void LightDepthMtx_unk(atn::Matrix3x4* const& m, const float& n, const float& f, const float& scale) {
    PlanesDepthMtx_unk(m, n, f, scale);
}

// inferred: ceilf of MSL (float wrapper of ceil)
inline float Ceil_unk(float x) {
    return ceil(x);
}

// inferred: rounds down / up to a multiple of step; names invented
inline int SnapDown_unk(int x, float step) {
    if (x < 0) {
        return x - (-x % (int)step != 0 ? (int)step - -x % (int)step : 0);
    }
    return x - x % (int)step;
}
inline int SnapUp_unk(int x, float step) {
    if (x < 0) {
        return x + -x % (int)step;
    }
    // inferred: the remainder is tested in a local and computed again for the padding
    int r = x % (int)step;
    return x + (r != 0 ? (int)step - x % (int)step : 0);
}

// inferred: box of the 8 corners of `box` transformed by `m` (as in game/MapPartsLocatorSet.cpp)
static inline atn::AABB_unk TransformBox_unk(const Mtx m, const atn::AABB_unk* box) {
    float maxZ = box->mMax.z;
    float maxY = box->mMax.y;
    float maxX = box->mMax.x;
    float minX = box->mMin.x;
    float minY = box->mMin.y;
    float minZ = box->mMin.z;
    atn::Vector3 corners[8];
    corners[0] = atn::Vector3(maxX, maxY, maxZ);
    corners[1] = atn::Vector3(minX, maxY, maxZ);
    corners[2] = atn::Vector3(maxX, minY, maxZ);
    corners[3] = atn::Vector3(minX, minY, maxZ);
    corners[4] = atn::Vector3(maxX, maxY, minZ);
    corners[5] = atn::Vector3(minX, maxY, minZ);
    corners[6] = atn::Vector3(maxX, minY, minZ);
    corners[7] = atn::Vector3(minX, minY, minZ);
    PSMTXMultVecArray(m, corners, corners, 8);
    atn::Vector3 max(corners[0]);
    atn::Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[1].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[2].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[3].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[4].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[5].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[6].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[7].x);
    return atn::AABB_unk(min, max);
}

namespace atn {


LayerShadow::LayerShadow() : Layer3D("Shadow") {}

// inferred: box snapped outwards to a grid of `step` units
AABB_unk LayerShadow::fn_800B6C70(float step, const AABB_unk& box) {
    int minX = (int)Ceil_unk(box.mMin.x);
    int minY = (int)Ceil_unk(box.mMin.y);
    int minZ = (int)Ceil_unk(box.mMin.z);
    int maxX = (int)Ceil_unk(box.mMax.x);
    int maxY = (int)Ceil_unk(box.mMax.y);
    int maxZ = (int)Ceil_unk(box.mMax.z);
    minX = SnapDown_unk(minX, step);
    minY = SnapDown_unk(minY, step);
    minZ = SnapDown_unk(minZ, step);
    maxX = SnapUp_unk(maxX, step);
    maxY = SnapUp_unk(maxY, step);
    maxZ = SnapUp_unk(maxZ, step);
    AABB_unk r;
    r.mMin.x = minX;
    r.mMin.y = minY;
    r.mMin.z = minZ;
    r.mMax.x = maxX;
    r.mMax.y = maxY;
    r.mMax.z = maxZ;
    return r;
}

// inferred: orthographic light camera looking along `dir` that covers `box`
// NONMATCHING: 82.01% - the original has one more saved GPR and 0x10 more stack (corner temporaries
// start at 0x30), so most registers and stack offsets differ
// inferred: the render camera written through a reference accessor (with the member written directly
// the frustum copy of Camera_unk::operator= gets its base and loop pointers swapped)
static inline Camera_unk& CameraRef_unk(atn::RenderManager* view) { return view->mCamera; }

Camera_unk LayerShadow::fn_800B7090(const AABB_unk& box, const Vector3& dir) {
    Vector3 center = (box.mMax + box.mMin) * 0.5f;
    float t = 0.0f;
    box.fn_8006FAB0(&t, &center, &dir);
    Camera_unk cam(atn::RenderManager::instance_->mCamera);
    cam.mProjType = 1;
    Vector3 eye = center + dir * (2.0f * t);
    Vector3 target(center);
    Vector3 up(0.0f, 1.0f, 0.0f);
    if ((float)__fabs(PSVECDotProduct(&dir, &Vector3(0.0f, 1.0f, 0.0f))) > 0.99f) {
        up = Vector3(0.0f, 0.0f, 1.0f);
        if ((float)__fabs(PSVECDotProduct(&dir, &Vector3(0.0f, 0.0f, 1.0f))) > 0.99f) {
            up = Vector3(1.0f, 0.0f, 0.0f);
        }
    }
    cam.mUp = up;
    cam.mPos = eye;
    cam.mTarget = target;
    Mtx view;
    C_MTXLookAt(view, &eye, &up, &target);
    AABB_unk b = TransformBox_unk(view, &box);
    cam.mTop = b.mMax.y;
    cam.mBottom = b.mMin.y;
    cam.mLeft = b.mMin.x;
    cam.mRight = b.mMax.x;
    Vector3 d = (cam.mTarget - cam.mPos).GetNormalize();
    cam.mPos = eye + d * -b.mMax.z;
    cam.mNear = 0.0f;
    cam.mFar = 0.0f + (b.mMax.z - b.mMin.z);
    cam.fn_8004B378();
    return cam;
}

// NONMATCHING: 22.90% (logica comparada con audit/emu.py 2026-12-23) - over the inline budget: the camera copies, the frustum copy and the vector
// helpers are called out of line (weak copies), while the original inlines all of them
void LayerShadow::vf10(void* arg) {
    if (arg == 0) {
        atn::RenderManager::instance_->AddRender(0, 3, 0.0f);
    }
    mCamera = atn::RenderManager::instance_->mCamera;
    atn::RenderConfig* s = lbl_8087EFA8;
    Vector3 dir(-s->m104.mDir.x, -s->m104.mDir.y, -s->m104.mDir.z);
    atn::Scene* light = atn::RenderManager::instance_->fn_800C1424();
    if (light->mShadowSet != 0) {
        dir = Vector3(-light->mShadow.mDir.x, -light->mShadow.mDir.y, -light->mShadow.mDir.z);
    }
    if (dir.IsZero_unk()) {
        dir = Vector3(1.0f, -1.0f, 1.0f).GetNormalize();
    }
    dir.Normalize_unk();
    AABB_unk total(Vector3(1e16f, 1e16f, 1e16f), Vector3(-1e16f, -1e16f, -1e16f));
    Frustum_unk frustum(mCamera.mFrustum);
    Matrix3x4 view(mCamera.mView);
    Vector3 pos(mCamera.mPos);
    for (ShadowNode_unk* node = (ShadowNode_unk*)arg; node != 0; node = node->mNext) {
        AABB_unk b(Vector3(1e16f, 1e16f, 1e16f), Vector3(-1e16f, -1e16f, -1e16f));
        if (node->mObj != 0 && node->mObj->vf14(&view, &pos, &frustum, &b)) {
            if (lbl_8087EFA8->m12C != 0) {
                b.fn_8006FE08(0xFF0000FF);
            }
            total = total.Merge_unk(b);
        } else {
            node->mObj = 0;
        }
    }
    AABB_unk fbox(frustum.mBounds.mMin, frustum.mBounds.mMax);
    s = lbl_8087EFA8;
    if (s->m140 != 0) {
        if (s->m138 != 0) {
            if (total.fn_8006FDD8() > 1.0f) {
                mBox = total;
            } else {
                mBox = fbox;
            }
        } else {
            mBox.mMin = Vector3(s->m174, s->m16C, s->m164);
            mBox.mMax = Vector3(lbl_8087EFA8->m170, lbl_8087EFA8->m168, lbl_8087EFA8->m160);
        }
    }
    if (lbl_8087EFA8->m17C != 0) {
        mBox = fn_800B6C70((int)lbl_8087EFA8->m180, mBox);
    }
    float margin = lbl_8087EFA8->m190;
    Vector3 m(margin, margin, margin);
    mBox.mMin -= m;
    mBox.mMax += m;
    mLightCamera = fn_800B7090(mBox, dir);
    atn::RenderManager::instance_->mShadowCamera = mLightCamera;
    if (lbl_8087EFA8->m12C != 0) {
        mBox.fn_8006FE08(0xFFFFFF00);
        lbl_8087EEB0->fn_80063764(mLightCamera.mPos, mLightCamera.mTarget, 0.0f, 0xFFFF0000);
        Vector3 to = mLightCamera.mPos + (mLightCamera.mTarget - mLightCamera.mPos) * 0.25f;
        lbl_8087EEB0->fn_800638B0(0.0f, 2.0f, mLightCamera.mPos, to, 0xFFFF0000);
        float scale = 1.0f;
        float n = -mLightCamera.mNear;
        float f = -mLightCamera.mFar;
        float top = mLightCamera.mTop;
        float bottom = mLightCamera.mBottom;
        float left = mLightCamera.mLeft;
        float right = mLightCamera.mRight;
        Vector3 corners[8] = {
            Vector3(left, top, n),
            Vector3(right, top, n),
            Vector3(right, bottom, n),
            Vector3(left, bottom, n),
            Vector3(scale * left, scale * top, f),
            Vector3(scale * right, scale * top, f),
            Vector3(scale * right, scale * bottom, f),
            Vector3(scale * left, scale * bottom, f),
        };
        for (int i = 0; i < 8; i++) {
            PSMTXMultVec(mLightCamera.mInvView.m, &corners[i], &corners[i]);
        }
        lbl_8087EEB0->fn_80063764(corners[0], corners[1], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[1], corners[2], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[2], corners[3], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[3], corners[0], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[4], corners[5], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[5], corners[6], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[6], corners[7], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[7], corners[4], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[0], corners[4], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[1], corners[5], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[2], corners[6], 0.0f, 0xFF00FF00);
        lbl_8087EEB0->fn_80063764(corners[3], corners[7], 0.0f, 0xFF00FF00);
    }
}

// NONMATCHING: 89.27% (logica comparada con audit/emu.py 2026-12-23) - registers and scheduling of the clear color conversion (the camera written
// through CameraRef_unk: 86.69 -> 89.27)
void LayerShadow::vf1C() {
    atn::RenderConfig* s = lbl_8087EFA8;
    int w = s->m158;
    int h = s->m15C;
    lbl_8087EFB0 = 1;
    mImage = lbl_8087EF8C->fn_800A96AC(w, h, 4);
    GXInitTexObj(&mTex, mImage, w, h, 4, 0, 0, 0);
    GXInitTexObjLOD(&mTex, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXInitTexObj(&mDepthTex, atn::RenderManager::instance_->m79C, w, h, 3, 0, 0, 0);
    GXInitTexObjLOD(&mDepthTex, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    CameraRef_unk(atn::RenderManager::instance_) = mLightCamera;
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    rs->fn_80071E04();
    rs->fn_80076760(6, 2);
    rs->fn_80071D74(mLightCamera.mProj.m);
    rs->fn_80076760(8, 1);
    rs->fn_80076760(9, 2);
    rs->fn_80076760(10, 1);
    GXSetViewport(0.0f, 0.0f, lbl_8087EFA8->m158, lbl_8087EFA8->m15C, 0.0f, 1.0f);
    ShadowColorF_unk clear(lbl_8087EEE0->mClearColor);
    ShadowColorF_unk black(0.0f, 0.0f, 0.0f, 1.0f);
    GXColor black8 = black.ToGX_unk();
    GXColor clear8 = clear.ToGX_unk();
    GXSetCopyClear(black8, 0xFFFFFF);
    CopyHalf_unk(w, h);
    GXSetCopyClear(clear8, 0xFFFFFF);
}

static inline int ConfigW_unk() {
    return lbl_8087EFA8->m158;
}

static inline int ConfigH_unk() {
    return lbl_8087EFA8->m15C;
}

static inline float GetTop_unk(const Camera_unk* c) { return c->mTop; }
static inline float GetBottom_unk(const Camera_unk* c) { return c->mBottom; }
static inline float GetLeft_unk(const Camera_unk* c) { return c->mLeft; }
static inline float GetRight_unk(const Camera_unk* c) { return c->mRight; }

// inferred: accessors (names invented)
static inline void SetCamera_unk(atn::RenderManager* view, const Camera_unk& c) {
    CameraRef_unk(view) = c;
}

static inline int ConfigDepth_unk() {
    return lbl_8087EFA8->m134;
}

void LayerShadow::vf20() {
    int w = ConfigW_unk();
    int h = ConfigH_unk();
    int width, height, y;
    if (ConfigDepth_unk() == 0) {
        void* depth = atn::RenderManager::instance_->m79C;
        GXSetTexCopySrc(0, 0, w, h);
        GXSetTexCopyDst(w, h, 0x13, 0);
        GXCopyTex(depth, 0);
        GXInitTexObj(&mDepthTex, depth, w, h, 3, 0, 0, 0);
    }
    CopyHalf_unk(w, h);
    GXInitTexObj(&mTex, mImage, w / 2, h / 2, 4, 0, 0, 0);
    GXPixModeSync();
    lbl_8087EFB0 = 0;
    lbl_8087EEE0->fn_80075DEC();
    GXSetColorUpdate(1);
    SetCamera_unk(atn::RenderManager::instance_, mCamera);
    if (lbl_8087EFA8->m12C != 0) {
        atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
        height = rs->mHeight;
        width = rs->mWidth;
        y = height - height / 4;
        lbl_8087EEB0->fn_8005DF90(-1, &mDepthTex, 0, (float)(width - width / 4) - 16.0f, (float)y - 32.0f, 0.0f, (float)width / 4.0f, (float)height / 4.0f);
        lbl_8087EEB0->fn_8005DF90(-1, &mTex, 0, 16.0f, (float)y - 32.0f, 0.0f, (float)width / 4.0f, (float)height / 4.0f);
    }
    Matrix3x4 tex;
    tex.SetIdentity();
    fn_800D5E18(tex.m, GetTop_unk(&mLightCamera), GetBottom_unk(&mLightCamera), GetLeft_unk(&mLightCamera), GetRight_unk(&mLightCamera), 0.5f,
                -0.5f, 0.5f, 0.5f);
    Matrix3x4 depth;
    LightDepthMtx_unk(&depth, mLightCamera.mNear, mLightCamera.mFar, kDepthScale_unk);
    mDepthMtx = MtxMul_unk(depth, MtxMul_unk(mLightCamera.mView, mCamera.mInvView));
    mTexMtx = MtxMul_unk(tex, MtxMul_unk(mLightCamera.mView, mCamera.mInvView));
}

LayerShadow::~LayerShadow() {}

} // namespace atn
