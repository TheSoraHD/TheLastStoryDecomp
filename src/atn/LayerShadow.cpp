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
static inline Camera_unk& LightCam_unk(LayerShadow* layer) { return layer->mLightCamera; }

// inferred: one-line accessors used by vf10 (names invented). With the fields read and written directly the function goes over the
// inline budget (docs/inlining.md, R3) and everything the original has inline is called
static inline float& VecX_unk(Vector3& v) { return v.x; }
static inline float& VecY_unk(Vector3& v) { return v.y; }
static inline float& VecZ_unk(Vector3& v) { return v.z; }
static inline const float& VecX_unk(const Vector3& v) { return v.x; }
static inline const float& VecY_unk(const Vector3& v) { return v.y; }
static inline const float& VecZ_unk(const Vector3& v) { return v.z; }
static inline const Vector3& CamPos_unk(const Camera_unk& c) { return c.mPos; }
static inline const Vector3& CamTarget_unk(const Camera_unk& c) { return c.mTarget; }
static inline const float& CamTop_unk(const Camera_unk& c) { return c.mTop; }
static inline const float& CamBottom_unk(const Camera_unk& c) { return c.mBottom; }
static inline const float& CamLeft_unk(const Camera_unk& c) { return c.mLeft; }
static inline const float& CamRight_unk(const Camera_unk& c) { return c.mRight; }
static inline const Matrix3x4& CamInvView_unk(const Camera_unk& c) { return c.mInvView; }
static inline const Vector3& ShadowDir_unk(const atn::Scene* scene) { return scene->mShadow.mDir; }
static inline Vector3& Corner_unk(Vector3* corners, int i) { return corners[i]; }
static inline void SetMin_unk(AABB_unk& box, const Vector3& v) { box.mMin = v; }
static inline void SetMax_unk(AABB_unk& box, const Vector3& v) { box.mMax = v; }
static inline void Transform_unk(const Matrix3x4& m, Vector3& v) { PSMTXMultVec(m.m, &v, &v); }
// inferred: the world bounds of the frustum as a box (same layout, see atn/Camera_unk.h)
static inline const AABB_unk& BoxOf_unk(const Frustum_unk& f) { return *(const AABB_unk*)&f.mBounds; }

void LayerShadow::vf10(void* arg) {
    if (arg == 0) {
        atn::RenderManager::instance_->AddRender(0, 3, 0.0f);
    }
    mCamera = CameraOf_unk(View_unk());
    atn::RenderConfig* s = lbl_8087EFA8;
    float dirZ = -VecZ_unk(s->m104.mDir);
    float dirY = -VecY_unk(s->m104.mDir);
    float dirX = -VecX_unk(s->m104.mDir);
    Vector3 dir(dirX, dirY, dirZ);
    atn::Scene* light = atn::RenderManager::instance_->fn_800C1424();
    if (light->mShadowSet != 0) {
        float dz = -ShadowDir_unk(light).z;
        float dy = -ShadowDir_unk(light).y;
        float dx = -ShadowDir_unk(light).x;
        VecAssign_unk(dir, Vector3(dx, dy, dz));
    }
    int zero = dir.IsZero_unk();
    if (zero) {
        float one = 1.0f;
        float minus = -1.0f;
        dir = Vector3(one, minus, one).GetNormalize();
    }
    dir.Normalize_unk();
    AABB_unk total;
    VecAssign_unk(total.mMin, Vector3(1e16f, 1e16f, 1e16f));
    VecAssign_unk(total.mMax, Vector3(-1e16f, -1e16f, -1e16f));
    Frustum_unk frustum(mCamera.mFrustum);
    Matrix3x4 view(mCamera.mView);
    Vector3 pos(mCamera.mPos);
    for (ShadowNode_unk* node = (ShadowNode_unk*)arg; node != 0; node = node->mNext) {
        AABB_unk b;
        SetMin_unk(b, Vector3(1e16f, 1e16f, 1e16f));
        SetMax_unk(b, Vector3(-1e16f, -1e16f, -1e16f));
        if (node->mObj != 0 && node->mObj->vf14(&view, &pos, &frustum, &b)) {
            int debug = lbl_8087EFA8->m12C;
            if (debug != 0) {
                b.fn_8006FE08(0xFF0000FF);
            }
            total = total.Merge_unk(b);
        } else {
            node->mObj = 0;
        }
    }
    AABB_unk fbox(BoxOf_unk(frustum));
    s = lbl_8087EFA8;
    int fixed = s->m140;
    if (fixed != 0) {
        int fit = s->m138;
        if (fit != 0) {
            float size = total.fn_8006FDD8();
            if (size > 1.0f) {
                mBox = total;
            } else {
                mBox = fbox;
            }
        } else {
            const atn::RenderConfig* cf = s;
            float z = s->m164;
            float y = s->m16C;
            float x = s->m174;
            mBox.mMin = Vector3(x, y, z);
            float maxZ = lbl_8087EFA8->m160;
            float maxY = lbl_8087EFA8->m168;
            float maxX = lbl_8087EFA8->m170;
            mBox.mMax = Vector3(maxX, maxY, maxZ);
        }
    }
    if (lbl_8087EFA8->m17C != 0) {
        mBox = fn_800B6C70((int)lbl_8087EFA8->m180, mBox);
    }
    float margin = lbl_8087EFA8->m190;
    Vector3 m;
    VecX_unk(m) = margin;
    VecY_unk(m) = margin;
    VecZ_unk(m) = margin;
    VecX_unk(mBox.mMin) -= VecX_unk(m);
    VecY_unk(mBox.mMin) -= VecY_unk(m);
    VecZ_unk(mBox.mMin) -= VecZ_unk(m);
    VecX_unk(mBox.mMax) += VecX_unk(m);
    VecY_unk(mBox.mMax) += VecY_unk(m);
    VecZ_unk(mBox.mMax) += VecZ_unk(m);
    LightCam_unk(this) = fn_800B7090(mBox, dir);
    SetCam_unk(ShadowCam_unk(View_unk()), mLightCamera);
    if (lbl_8087EFA8->m12C != 0) {
        unsigned int yellow = 0xFFFFFF00;
        mBox.fn_8006FE08(yellow);
        unsigned int red = 0xFFFF0000;
        lbl_8087EEB0->fn_80063764(CamPos_unk(mLightCamera), CamTarget_unk(mLightCamera), 0.0f, red);
        lbl_8087EEB0->fn_800638B0(0.0f, 2.0f, CamPos_unk(mLightCamera), CamPos_unk(mLightCamera) + (CamTarget_unk(mLightCamera) - CamPos_unk(mLightCamera)) * 0.25f, red);
        float top = CamTop_unk(mLightCamera);
        float bottom = CamBottom_unk(mLightCamera);
        float left = CamLeft_unk(mLightCamera);
        float right = CamRight_unk(mLightCamera);
        const float& scale = 1.0f;
        const float& farRight = scale * right;
        float far = mLightCamera.mFar;
        const float& farZ = -far;
        const float& farTop = scale * top;
        const float& farLeft = scale * left;
        float near = mLightCamera.mNear;
        const float& nearZ = -near;
        const float& farBottom = scale * bottom;
        Vector3 corners[8];
        VecX_unk(Corner_unk(corners, 0)) = left;
        VecY_unk(Corner_unk(corners, 0)) = top;
        VecZ_unk(Corner_unk(corners, 0)) = nearZ;
        VecX_unk(Corner_unk(corners, 1)) = right;
        VecY_unk(Corner_unk(corners, 1)) = top;
        VecZ_unk(Corner_unk(corners, 1)) = nearZ;
        VecX_unk(Corner_unk(corners, 2)) = right;
        VecY_unk(Corner_unk(corners, 2)) = bottom;
        VecZ_unk(Corner_unk(corners, 2)) = nearZ;
        VecX_unk(Corner_unk(corners, 3)) = left;
        VecY_unk(Corner_unk(corners, 3)) = bottom;
        VecZ_unk(Corner_unk(corners, 3)) = nearZ;
        VecX_unk(Corner_unk(corners, 4)) = farLeft;
        VecY_unk(Corner_unk(corners, 4)) = farTop;
        VecZ_unk(Corner_unk(corners, 4)) = farZ;
        VecX_unk(Corner_unk(corners, 5)) = farRight;
        VecY_unk(Corner_unk(corners, 5)) = farTop;
        VecZ_unk(Corner_unk(corners, 5)) = farZ;
        VecX_unk(Corner_unk(corners, 6)) = farRight;
        VecY_unk(Corner_unk(corners, 6)) = farBottom;
        VecZ_unk(Corner_unk(corners, 6)) = farZ;
        VecX_unk(Corner_unk(corners, 7)) = farLeft;
        VecY_unk(Corner_unk(corners, 7)) = farBottom;
        VecZ_unk(Corner_unk(corners, 7)) = farZ;
        for (int i = 0; i < 8; i++) {
            Transform_unk(CamInvView_unk(mLightCamera), corners[i]);
        }
        unsigned int green = 0xFF00FF00;
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 0), Corner_unk(corners, 1), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 1), Corner_unk(corners, 2), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 2), Corner_unk(corners, 3), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 3), Corner_unk(corners, 0), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 4), Corner_unk(corners, 5), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 5), Corner_unk(corners, 6), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 6), Corner_unk(corners, 7), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 7), Corner_unk(corners, 4), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 0), Corner_unk(corners, 4), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 1), Corner_unk(corners, 5), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 2), Corner_unk(corners, 6), 0.0f, green);
        lbl_8087EEB0->fn_80063764(Corner_unk(corners, 3), Corner_unk(corners, 7), 0.0f, green);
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
