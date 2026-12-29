#include "atn/LoadCore.h"
#include "atn/LH_ColliObject.h"
#include "atn/ColliBase.h"
#include "atn/ColliData_unk.h"
#include "atn/LoadManager.h"
#include "atn/LoaderFind_unk.h"
#include "math/Vec.h"
#include "sdk/mtx.h"
#include "game/HColliData_unk.h"

extern "C" atn::Matrix3x4 lbl_807C7060; // inferred: identity matrix

#define __MAX_unk(a, b) ((a) > (b) ? (a) : (b))

// Helpers of fn_80472424 (names invented). The stack layout of the original (the transform vectors
// below the radius temporaries, the rotation steps in ascending order) and its register use (the
// rotation matrix address kept in a register, the scale product not) depend on this split.
inline atn::Vector3 __ToVec_unk(const float* p) {
    return atn::Vector3(p[0], p[1], p[2]);
}

inline void __MtxTranslate_unk(atn::Matrix3x4& m, const float* p) {
    Mtx a;
    Mtx b;
    atn::Vector3 v = __ToVec_unk(p);
    PSMTXTrans(a, v.x, v.y, v.z);
    PSMTXConcat(m.m, a, b);
    __MtxCopy(m.m, b);
}

static inline void __MtxRotAxis_unk(Mtx r, char axis, float rad) {
    if (rad != 0.0f) {
        Mtx a;
        Mtx t;
        PSMTXRotRad(a, axis, rad);
        PSMTXConcat(r, a, t);
        __MtxCopy(r, t);
    }
}

// inferred: rotation z * y * x
inline void __MtxRotateXYZ_unk(atn::Matrix3x4& m, const float* p) {
    atn::Vector3 v = __ToVec_unk(p);
    Mtx b;
    atn::Matrix3x4 r;
    MtxPtr rp = r.m;
    r.SetIdentity();
    __MtxRotAxis_unk(rp, 'z', v.z);
    __MtxRotAxis_unk(rp, 'y', v.y);
    __MtxRotAxis_unk(rp, 'x', v.x);
    PSMTXConcat(m.m, rp, b);
    __MtxCopy(m.m, b);
}

inline void __MtxScale_unk(atn::Matrix3x4& m, const float* p) {
    Mtx a;
    atn::Matrix3x4 b;
    atn::Vector3 v = __ToVec_unk(p);
    PSMTXScale(a, v.x, v.y, v.z);
    PSMTXConcat(m.m, a, b.m);
    m = b;
}

inline atn::Vector3 __Lerp_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (a - b) * t + b;
}

// inferred: fabs through a float function (fabs + frsp)
inline float __Abs_unk(float x) {
    return __fabs(x);
}

inline float __Length_unk(const atn::Vector3& v) {
    return PSVECMag(&v);
}


namespace atn {

// inferred from __vt__Q23atn15LoadColliObject (0x8078FC10)
class LoadColliObject : public LoadCore {
public:
    LoadColliObject(const char* path);
    virtual ~LoadColliObject();
    virtual void vf0C();
    // inferred: grows the bounding sphere with the spheres of the node tree
    void fn_80472424(void* node, const Matrix3x4& mtx, const Vector3& scale);

    ColliObjData_unk* m5C;
    atn::ColliSphereShape_unk mBound; // 0x60: inferred: bounding sphere of the whole object
};

// inferred: not inline: it is inlined into Loader::Get_unk<LoadColliObject> and stripped by the linker, but
// generating it first puts its 0.0f at the start of the .sdata2 pool (before the 1.0f of vf0C), as in the original
LoadColliObject::LoadColliObject(const char* path) : LoadCore(path), m5C(0), mBound(0.0f) {}

LoadColliObject::~LoadColliObject() {}

void LoadColliObject::vf0C() {
    if (mState == 2) {
        ColliObjectData_unk data(m54);
        m5C = (ColliObjData_unk*)data.m20;
        fn_80472424(m5C->mRoot, lbl_807C7060, Vector3(1.0f, 1.0f, 1.0f));
        fn_80473104(3);
    }
}

void LoadColliObject::fn_80472424(void* p, const Matrix3x4& mtx, const Vector3& scale) {
    while (p != 0) {
        ColliObjNode_unk* node = (ColliObjNode_unk*)p;
        ColliObjTriList_unk* sphere = node->mList;
        Vector3 scl(scale);
        Matrix3x4 m(mtx);
        if (node->mFlags & 1) {
            __MtxTranslate_unk(m, &node->mTrans.x);
        }
        if (node->mFlags & 4) {
            __MtxRotateXYZ_unk(m, &node->mRot.x);
        }
        if (node->mFlags & 8) {
            __MtxScale_unk(m, &node->mScale.x);
            scl.x *= node->mScale.x;
            scl.y *= node->mScale.y;
            scl.z *= node->mScale.z;
        }
        if (sphere != 0) {
            float k = 1.01f * (0.57735026f * scl.Length_unk());
            atn::ColliSphereShape_unk bound;
            Vector3 c;
            c.x = sphere->mCenter.x;
            c.y = sphere->mCenter.y;
            c.z = sphere->mCenter.z;
            PSMTXMultVec(m.m, &c, &c);
            bound.SetCenter_unk(c);
            bound.mRadius = sphere->mRadius * k;
            if (bound.mRadius > 0.0f) {
                if (__Abs_unk(mBound.mRadius) < 1.1920929e-07f) {
                    mBound = bound;
                } else {
                    float t = mBound.mRadius / (mBound.mRadius + bound.mRadius);
                    Vector3 center = __Lerp_unk(mBound.mCenter, bound.mCenter, t);
                    float radius = __MAX_unk(bound.mRadius + __Length_unk(bound.mCenter - center),
                                             mBound.mRadius + __Length_unk(mBound.mCenter - center));
                    mBound.mCenter = center;
                    mBound.mRadius = radius;
                }
            }
        }
        if (node->mChild != 0) {
            fn_80472424(node->mChild, m, scl);
        }
        p = node->mNext;
    }
}

ColliObjData_unk* LH_ColliObject::fn_80472A34() {
    if (mCore != 0) {
        return ((LoadColliObject*)mCore)->m5C;
    }
    return 0;
}

void LH_ColliObject::vf0C(const char* path) {
    fn_80473F88();
    mCore = lbl_8087F518->Get_unk<LoadColliObject>(path, 1);
}

} // namespace atn

// inferred: bounding sphere of the loaded object (called by atn/atn_colli.cpp as a free function)
atn::ColliSphereShape_unk* atn::LH_ColliObject::fn_80472C90() {
    if (this->mCore != 0) {
        return &((atn::LoadColliObject*)this->mCore)->mBound;
    }
    return 0;
}
