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
#include "math/VecAssign_unk.h"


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
    operator GXColor() const { return ToGX_unk(); }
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

// inferred: one corner of a box (as in atn/AABBTransform_unk.h); name invented
inline atn::Vector3 Corner_unk(const float& x, const float& y, const float& z) {
    return atn::Vector3(x, y, z);
}

// inferred: box of the 8 corners of `box` transformed by `m` (as in game/MapPartsLocatorSet.cpp)
static inline atn::AABB_unk TransformBox_unk(const Mtx m, const atn::AABB_unk* box) {
    atn::Vector3 corners[8];
    corners[0] = Corner_unk(box->mMax.x, box->mMax.y, box->mMax.z);
    corners[1] = Corner_unk(box->mMin.x, box->mMax.y, box->mMax.z);
    corners[2] = Corner_unk(box->mMax.x, box->mMin.y, box->mMax.z);
    corners[3] = Corner_unk(box->mMin.x, box->mMin.y, box->mMax.z);
    corners[4] = Corner_unk(box->mMax.x, box->mMax.y, box->mMin.z);
    corners[5] = Corner_unk(box->mMin.x, box->mMax.y, box->mMin.z);
    corners[6] = Corner_unk(box->mMax.x, box->mMin.y, box->mMin.z);
    corners[7] = Corner_unk(box->mMin.x, box->mMin.y, box->mMin.z);
    PSMTXMultVecArray(m, corners, corners, 8);
    atn::Vector3 max(corners[0]);
    atn::Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &corners[1].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[2].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[3].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[4].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[5].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[6].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[7].x, &min.x, &max.x);
    atn::AABB_unk r;
    r.mMin = min;
    r.mMax = max;
    return r;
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
// inferred: the render camera written through a reference accessor (with the member written directly
// the frustum copy of Camera_unk::operator= gets its base and loop pointers swapped)
static inline Camera_unk& CameraRef_unk(atn::RenderManager* view) { return view->mCamera; }

// inferred: accessors: with the camera read through both, the copy of it is scheduled as in the original; names invented
static inline atn::RenderManager* View_unk() { return atn::RenderManager::instance_; }
static inline const Camera_unk& CameraOf_unk(const atn::RenderManager* view) { return view->mCamera; }

// inferred: vector times a length; name invented
static inline Vector3 Scaled_unk(const Vector3& v, float k) { return v * k; }

// inferred: middle of two points from their sum; name invented
static inline Vector3 HalfOf_unk(const Vector3& sum) {
    float half = 0.5f;
    return Scaled_unk(sum, half);
}

// inferred: direction from the position to the target; name invented
static inline Vector3 LookDir_unk(const Camera_unk& camera) { return (camera.mTarget - camera.mPos).GetNormalize(); }

Camera_unk LayerShadow::fn_800B7090(const AABB_unk& box, const Vector3& dir) {
    Vector3 center = HalfOf_unk(box.mMax + box.mMin);
    float t = 0.0f;
    box.fn_8006FAB0(&t, &center, &dir);
    Camera_unk cam(CameraOf_unk(View_unk()));
    cam.mProjType = 1;
    Vector3 eye = center + Scaled_unk(dir, 2.0f * t);
    Vector3 target;
    VecAssign_unk(target, center);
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
    float top = b.mMax.y, bottom = b.mMin.y, left = b.mMin.x, right = b.mMax.x;
    cam.mTop = top;
    cam.mBottom = bottom;
    cam.mLeft = left;
    cam.mRight = right;
    float back = -b.mMax.z;
    Vector3 pos = eye + LookDir_unk(cam) * back;
    cam.mPos = pos;
    float nearZ = 0.0f;
    cam.mNear = nearZ;
    cam.mFar = nearZ + (b.mMax.z - b.mMin.z);
    cam.fn_8004B378();
    return cam;
}

// inferred: camera written through an accessor (names invented)
static inline void SetCam_unk(Camera_unk& d, const Camera_unk& s) { d = s; }
static inline Camera_unk& ShadowCam_unk(atn::RenderManager* view) { return view->mShadowCamera; }

// NONMATCHING: 97.09% - registers and scheduling of the debug drawing (est 25, raw 227). It fits the inline budget
// without filler: the vectors are written by components instead of with the constructor of Vector3
void LayerShadow::vf10(void* arg) {
    if (arg == 0) {
        atn::RenderManager::instance_->AddRender(0, 3, 0.0f);
    }
    mCamera = CameraOf_unk(View_unk());
    atn::RenderConfig* s = lbl_8087EFA8;
    Vector3 dir(-s->m104.mDir.x, -s->m104.mDir.y, -s->m104.mDir.z);
    atn::Scene* light = atn::RenderManager::instance_->fn_800C1424();
    if (light->mShadowSet != 0) {
        dir = Vector3(-light->mShadow.mDir.x, -light->mShadow.mDir.y, -light->mShadow.mDir.z);
    }
    if (dir.IsZero_unk()) {
        Vector3 d;
        d.x = 1.0f;
        d.y = -1.0f;
        d.z = 1.0f;
        Vector3 e(d);
        PSVECNormalize(&e, &e);
        dir = e;
    }
    dir.Normalize_unk();
    Vector3 total_lo;
    total_lo.x = 1e16f;
    total_lo.y = 1e16f;
    total_lo.z = 1e16f;
    Vector3 total_hi;
    total_hi.x = -1e16f;
    total_hi.y = -1e16f;
    total_hi.z = -1e16f;
    AABB_unk total;
    total.mMin = total_lo;
    total.mMax = total_hi;
    Frustum_unk frustum(mCamera.mFrustum);
    Matrix3x4 view(mCamera.mView);
    Vector3 pos(mCamera.mPos);
    for (ShadowNode_unk* node = (ShadowNode_unk*)arg; node != 0; node = node->mNext) {
        Vector3 b_lo;
        b_lo.x = 1e16f;
        b_lo.y = 1e16f;
        b_lo.z = 1e16f;
        Vector3 b_hi;
        b_hi.x = -1e16f;
        b_hi.y = -1e16f;
        b_hi.z = -1e16f;
        AABB_unk b;
        b.mMin = b_lo;
        b.mMax = b_hi;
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
    Vector3 m;
    m.x = margin;
    m.y = margin;
    m.z = margin;
    mBox.mMin.x -= m.x;
    mBox.mMin.y -= m.y;
    mBox.mMin.z -= m.z;
    mBox.mMax.x += m.x;
    mBox.mMax.y += m.y;
    mBox.mMax.z += m.z;
    SetCam_unk(mLightCamera, fn_800B7090(mBox, dir));
    ShadowCam_unk(atn::RenderManager::instance_) = mLightCamera;
    if (lbl_8087EFA8->m12C != 0) {
        mBox.fn_8006FE08(0xFFFFFF00);
        lbl_8087EEB0->fn_80063764(mLightCamera.mPos, mLightCamera.mTarget, 0.0f, 0xFFFF0000);
        Vector3 d, q, to;
        d.z = mLightCamera.mTarget.z - mLightCamera.mPos.z;
        d.y = mLightCamera.mTarget.y - mLightCamera.mPos.y;
        d.x = mLightCamera.mTarget.x - mLightCamera.mPos.x;
        q.z = d.z * 0.25f;
        q.y = d.y * 0.25f;
        q.x = d.x * 0.25f;
        to.z = mLightCamera.mPos.z + q.z;
        to.y = mLightCamera.mPos.y + q.y;
        to.x = mLightCamera.mPos.x + q.x;
        lbl_8087EEB0->fn_800638B0(0.0f, 2.0f, mLightCamera.mPos, to, 0xFFFF0000);
        float scale = 1.0f;
        float f = -mLightCamera.mFar;
        float n = -mLightCamera.mNear;
        float right = mLightCamera.mRight;
        float left = mLightCamera.mLeft;
        float bottom = mLightCamera.mBottom;
        float top = mLightCamera.mTop;
        Vector3 corners[8];
        corners[0].x = left;
        corners[0].y = top;
        corners[0].z = n;
        corners[1].x = right;
        corners[1].y = top;
        corners[1].z = n;
        corners[2].x = right;
        corners[2].y = bottom;
        corners[2].z = n;
        corners[3].x = left;
        corners[3].y = bottom;
        corners[3].z = n;
        corners[4].x = scale * left;
        corners[4].y = scale * top;
        corners[4].z = f;
        corners[5].x = scale * right;
        corners[5].y = scale * top;
        corners[5].z = f;
        corners[6].x = scale * right;
        corners[6].y = scale * bottom;
        corners[6].z = f;
        corners[7].x = scale * left;
        corners[7].y = scale * bottom;
        corners[7].z = f;
        for (int i = 0; i < 8; i++) {
            Vector3* c = &corners[i];
            PSMTXMultVec(mLightCamera.mInvView.m, c, c);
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

// inferred: accessor (name invented)
static inline void SetCamera_unk(atn::RenderManager* view, const Camera_unk& c) {
    CameraRef_unk(view) = c;
}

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
    SetCamera_unk(atn::RenderManager::instance_, mLightCamera);
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    rs->fn_80071E04();
    rs->fn_80076760(6, 2);
    rs->fn_80071D74(mLightCamera.mProj.m);
    rs->fn_80076760(8, 1);
    rs->fn_80076760(9, 2);
    rs->fn_80076760(10, 1);
    GXSetViewport(0.0f, 0.0f, lbl_8087EFA8->m158, lbl_8087EFA8->m15C, 0.0f, 1.0f);
    ShadowColorF_unk clear(lbl_8087EEE0->mClearColor);
    GXColor clear8 = clear;
    ShadowColorF_unk black(0.0f, 0.0f, 0.0f, 1.0f);
    GXSetCopyClear(black, 0xFFFFFF);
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
