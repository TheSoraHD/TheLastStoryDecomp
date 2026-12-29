// atn/Geometry_unk.cpp: utilidades de cajas alineadas (AABB): interseccion con rayos, volumen,
// dibujo de depuracion, proyeccion a pantalla y escalado (nombre de fichero inventado).
#include "atn/GraphicsDevice.h"
#include "math/Vec.h"
#include "math/VecAssign_unk.h"
#include "atn/Sphere.h"
#include "atn/AABB_unk.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"

extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void PSMTX44Concat(const float a[4][4], const float b[4][4], float ab[4][4]); // inferred: PSMTX44Concat
extern "C" void PSMTX44MultVecArray(const float m[4][4], const atn::Vector3* src, atn::Vector3* dst,
                            unsigned long n); // inferred: PSMTX44MultVecArray


// inferred: profile layer (debug menu "Profile Layer" of game/GameConfig_unk.cpp, its only user). Defined here because its .sbss is between
// those of atn/Font_unk and atn/GraphicsDevice, and this is the only file linked between them
extern "C" int lbl_8087EED0 = 0;

// inferred: point of a ray at distance t (name invented)
static inline atn::Vector3 At_unk(const atn::Vector3& o, const atn::Vector3& d, float t) {
    return d * t + o;
}

// inferred: ray against box: true when the ray from `origin` along `dir` hits it (t is the
// distance along dir)
// The tests are written as `!(a < b)` (blt, as in the original).
int atn::AABB_unk::fn_8006FAB0(float* t, const atn::Vector3* origin, const atn::Vector3* dir) const {
    Plane_unk planes[6] = {};
    atn::VecAssign_unk(planes[0].mNormal, atn::Vector3(1.0f, 0.0f, 0.0f));
    planes[0].mDist = -this->mMin.x;
    atn::VecAssign_unk(planes[1].mNormal, atn::Vector3(-1.0f, 0.0f, 0.0f));
    planes[1].mDist = this->mMax.x;
    atn::VecAssign_unk(planes[2].mNormal, atn::Vector3(0.0f, 1.0f, 0.0f));
    planes[2].mDist = -this->mMin.y;
    atn::VecAssign_unk(planes[3].mNormal, atn::Vector3(0.0f, -1.0f, 0.0f));
    planes[3].mDist = this->mMax.y;
    atn::VecAssign_unk(planes[4].mNormal, atn::Vector3(0.0f, 0.0f, 1.0f));
    planes[4].mDist = -this->mMin.z;
    atn::VecAssign_unk(planes[5].mNormal, atn::Vector3(0.0f, 0.0f, -1.0f));
    planes[5].mDist = this->mMax.z;
    *t = 0.0f;
    atn::Vector3 point(*origin);
    int hit = 0;
    for (int i = 0; i < 6 && hit == 0; i++) {
        Plane_unk* plane = &planes[i];
        float denom = PSVECDotProduct(&plane->mNormal, dir);
        float dist = plane->mDist + PSVECDotProduct(&plane->mNormal, origin);
        if (atn::Abs_unk(dist) < 1.1920929e-7f) {
            return 1;
        }
        if (!(atn::Abs_unk(denom) < 1.1920929e-7f)) {
            *t = -dist / denom;
            if (!(*t < 0.0f)) {
                hit = 1;
                point = At_unk(*origin, *dir, *t);
                Plane_unk* other = planes;
                for (int j = 0; j < 6 && hit != 0; j++) {
                    if (j != i) {
                        hit = 0.00015 + (other->mDist + PSVECDotProduct(&other->mNormal, &point)) >= 0.0;
                    }
                    other++;
                }
            }
        }
    }
    return hit;
}

// inferred: volume of the box
float atn::AABB_unk::fn_8006FDD8() const {
    float w = this->mMax.x - this->mMin.x;
    float h = this->mMax.y - this->mMin.y;
    float d = this->mMax.z - this->mMin.z;
    return w * h * d;
}

// inferred: debug drawing of the box
void atn::AABB_unk::fn_8006FE08(unsigned int color) const {
    atn::Vector3 center = (this->mMax + this->mMin) * 0.5f;
    atn::Vector3 half = (this->mMax - this->mMin) * 0.5f;
    lbl_8087EEB0->fn_800629F0(center, half, 0.0f, color, 0);
}

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

// inferred: 4x4 matrix from a 3x4 one (the column 3 is cleared first, unlike the constructor of
// atn::Matrix44_unk; the rows go through temporaries in ascending order: inlined); name invented
inline void ToMatrix44_unk(atn::Matrix44_unk* out, const atn::Matrix3x4& a) {
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    out->SetRow_unk(0, a.GetRow_unk(0));
    out->SetRow_unk(1, a.GetRow_unk(1));
    out->SetRow_unk(2, a.GetRow_unk(2));
    out->SetTrans_unk(a.GetTrans_unk());
}

// inferred: bounds of the 8 corners of the box transformed by m (inlined in fn_8006FEBC and
// fn_800704DC: its locals are in ascending order on the stack); name invented
inline atn::AABB_unk ProjectBox_unk(const float m[4][4], const atn::AABB_unk* box) {
    // inferred: read in this order (max z first): it decides which values get saved FPRs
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
    PSMTX44MultVecArray(m, corners, corners, 8);
    atn::Vector3 max(corners[0]);
    atn::Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &corners[1].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[2].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[3].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[4].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[5].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[6].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[7].x, &min.x, &max.x);
    return atn::AABB_unk(min, max);
}

// inferred: screen rectangle of the box (projects the 8 corners with the camera)
void atn::AABB_unk::fn_8006FEBC(const atn::AABB_unk* box) {
    atn::RenderManager* cam = atn::RenderManager::instance_;
    atn::Matrix44_unk view;
    ToMatrix44_unk(&view, cam->mCamera.mView);
    float m[4][4];
    PSMTX44Concat(cam->mCamera.mProj.m, view.m, m);
    atn::AABB_unk b = ProjectBox_unk(m, box);
    float hw = 0.5f * (float)lbl_8087EEE0->mWidth;
    float hh = 0.5f * (float)lbl_8087EEE0->mHeight;
    atn::AABB_unk r;
    r.mMax.x = b.mMax.x * hw + hw;
    r.mMin.x = b.mMin.x * hw + hw;
    r.mMin.y = -b.mMax.y * hh + hh;
    r.mMax.y = -b.mMin.y * hh + hh;
    r.mMax.z = 1.0f + b.mMax.z;
    r.mMin.z = 1.0f + b.mMin.z;
    *this = r;
}

// inferred: as fn_8006FEBC with the combined matrix of the camera
void atn::AABB_unk::fn_800704DC(const atn::AABB_unk* box) {
    atn::AABB_unk b = ProjectBox_unk(atn::RenderManager::instance_->mCamera.mProj.m, box);
    float hw = 0.5f * (float)lbl_8087EEE0->mWidth;
    float hh = 0.5f * (float)lbl_8087EEE0->mHeight;
    this->mMax.x = b.mMax.x * hw + hw;
    this->mMin.x = b.mMin.x * hw + hw;
    this->mMin.y = -b.mMax.y * hh + hh;
    this->mMax.y = -b.mMin.y * hh + hh;
    this->mMax.z = 1.0f + b.mMax.z;
    this->mMin.z = 1.0f + b.mMin.z;
}

// inferred: true when the point is inside the box
int atn::AABB_unk::fn_800709F4(const atn::Vector3* p) const {
    int ret = 0;
    if (this->mMin.x <= p->x && this->mMax.x >= p->x && this->mMin.y <= p->y && this->mMax.y >= p->y &&
        this->mMin.z <= p->z && this->mMax.z >= p->z) {
        ret = 1;
    }
    return ret;
}

// inferred: true when a corner of `other` is inside `box`
int atn::AABB_unk::fn_80070A70(const atn::AABB_unk* other) const {
    for (int i = 0; i < 8; i++) {
        atn::Vector3 corner((i & 1) ? other->mMin.x : other->mMax.x, (i & 2) ? other->mMin.y : other->mMax.y,
                            (i & 4) ? other->mMin.z : other->mMax.z);
        if (fn_800709F4(&corner)) {
            return 1;
        }
    }
    return 0;
}

// inferred: center of the box through an inline (its temporaries go below the ones of the caller;
// half size + min, unlike AABB_unk::GetCenter_unk); name invented
static inline atn::Vector3 CenterOf_unk(const atn::AABB_unk& b) { return (b.mMax - b.mMin) * 0.5f + b.mMin; }

// inferred: the box scaled around its center
atn::AABB_unk atn::AABB_unk::fn_80070B60(float scale) const {
    atn::Vector3 center = CenterOf_unk(*this);
    atn::AABB_unk r;
    r.mMax = this->mMax - center;
    r.mMin = this->mMin - center;
    r.mMax *= scale;
    r.mMin *= scale;
    r.mMax += center;
    r.mMin += center;
    return r;
}

namespace atn {

AABB_unk AABB_unk::Merge_unk(const AABB_unk& o) const {
    AABB_unk r;
    __VecMin(&r.mMin.x, &mMin.x, &o.mMin.x);
    __VecMax(&r.mMax.x, &mMax.x, &o.mMax.x);
    return r;
}

} // namespace atn

// inferred: vertical cylinder (position, radius, height); names invented
struct Cylinder_unk {
    atn::Vector3 mPos;
    float mRadius;
    float mHeight;
};
#include "atn/Segment_unk.h"
extern "C" float fn_80050A1C(const atn::Vector3* point, const Segment_unk* seg, atn::Vector3* out);

// inferred: cylinder against sphere
extern "C" int fn_80070D04(const Cylinder_unk* cyl, const atn::Sphere* sphere) {
    if (sphere->mCenter.y + sphere->mRadius >= cyl->mPos.y &&
        sphere->mCenter.y - sphere->mRadius <= cyl->mPos.y + cyl->mHeight) {
        Segment_unk seg;
        seg.mStart = cyl->mPos;
        atn::VecAssign_unk(seg.mEnd, cyl->mPos + atn::Vector3(0.0f, 1.0f, 0.0f) * cyl->mHeight);
        float d = fn_80050A1C(&sphere->mCenter, &seg, 0);
        float r = cyl->mRadius + sphere->mRadius;
        return d <= r * r;
    }
    return 0;
}
