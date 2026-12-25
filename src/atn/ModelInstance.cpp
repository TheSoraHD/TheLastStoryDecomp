#include "atn/RenderSetting_unk.h"
#include "atn/MapModelCache_unk.h"
#include "atn/Camera_unk.h"
#include "atn/Model_unk.h"
#include "atn/Memory.h"
#include "atn/Sphere.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/AABB_unk.h"
#include "atn/AABBTransform_unk.h"
#include "atn/ModelInstance.h"

extern "C" double fabs(double x);

namespace atn {
class ModelInstance;
}


extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
// inferred: plane {normal, distance} (name invented)
struct InstPlane_unk {
    float Distance_unk(const atn::Vector3& p) const { return mDist + PSVECDotProduct(&mNormal, &p); }
    atn::Vector3 mNormal;
    float mDist;
};


// inferred: sphere without the copy constructor of atn::Sphere
struct InstSphere2_unk {
    atn::Vector3 mCenter;
    float mRadius;
};

// inferred: axis-aligned box (min, max)

extern "C" void PSMTXMultVecArray(const Mtx m, const atn::Vector3* src, atn::Vector3* dst, unsigned int count); // PSMTXMultVecArray
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);


// inferred: matrices saved while an instance draws the shared model
static atn::Matrix3x4* lbl_8087EF40;

namespace atn {

ModelInstance::ModelInstance(MapModelCache_unk* data) : mData(data) {
    mMtx.SetIdentity();
    mLod = 0;
    m64 = 0;
    mFlags = 0;
    m70 = 1.0f;
    m74.x = 0.0f;
    m74.y = 0.0f;
    m7C = 0;
    m80 = 0;
    if (lbl_8087EF40 == 0) {
        lbl_8087EF40 = new ((MemoryTag)6, "", "", 0) Matrix3x4[0x100];
    }
    m84 = 0;
    mData->m228++;
}

// inferred: one reference less to the cache entry (inline, name invented)
inline void Release_unk(MapModelCache_unk* data) {
    data->m228--;
}

// inferred: the release is an inline call (a call in the body makes MWCC reset the vtable pointer)
ModelInstance::~ModelInstance() {
    Release_unk(mData);
}

// inferred: flag tests of the model flags and the scene of a model (the current one by default) as inline
// expressions, as in atn/Model fn_8008CD60 (names invented)
static inline int TestFlags_unk(unsigned int flags, unsigned int flag) {
    return (flags & flag) == flag;
}

static inline int IsMirrored_unk(unsigned int flags) {
    return TestFlags_unk(flags, 0x400) || TestFlags_unk(flags, 0x800);
}

static inline Scene* CurrentScene_unk() {
    return RenderManager::instance_->mScene;
}

static inline Scene* SceneOr_unk(Scene* scene) {
    return scene == 0 ? CurrentScene_unk() : scene;
}

static inline int SceneReflects_unk(ModelBase* model) {
    return SceneOr_unk(model->m1DC)->mReflectChara != 0 || (model->mFlags & 0x1000) == 0x1000;
}

static inline int SceneReflects_unk(ModelBase* model, unsigned int flags) {
    return SceneOr_unk(model->m1DC)->mReflectChara != 0 || (flags & 0x1000) == 0x1000;
}

// inferred: the instance is also drawn in the reflection pass (flags 0x400 or 0x800, and the scene reflects the
// characters or flag 0x1000); name invented
static inline int HasShadow_unk(ModelBase* model) {
    return IsMirrored_unk(model->mFlags) && SceneReflects_unk(model);
}

static inline int CastsShadow_unk(unsigned int flags) {
    int cast = 1;
    if ((flags & 0x400) != 0x400 && (flags & 0x800) != 0x800) {
        cast = 0;
    }
    return cast;
}

// inferred: the same test with flags already read by the caller
static inline int HasShadow_unk(ModelBase* model, const unsigned int& flags) {
    int shadow = 0;
    if (CastsShadow_unk(flags)) {
        if (SceneReflects_unk(model, flags)) {
            shadow = 1;
        }
    }
    return shadow;
}

// inferred: data of an instance (names invented; read through an inline, found with the Val_unk probe; the second
// one keeps it in a local: registers of the second shadow test)
static inline MapModelCache_unk* DataOf_unk(const ModelInstance* inst) {
    return inst->mData;
}

static inline MapModelCache_unk* DataPtr_unk(const ModelInstance* inst) {
    MapModelCache_unk* data = inst->mData;
    return data;
}

void ModelInstance::fn_8009E6EC(int arg) {
    Sphere* sphere = &mSphere;
    ModelBase* model = &mData->mModel;
    SetupLens_unk(model);
    mData->mModel.mFlags &= 0x42030;
    int flags = mFlags;
    DataOf_unk(this)->mModel.mFlags |= flags;
    mVisible = 1;
    if ((&atn::RenderManager::instance_->mCamera.mFrustum)->fn_8004FF58(sphere) == 0) {
        mVisible = 0;
    }
    mShadowVisible = 0;
    InstSphere2_unk shadow;
    if (HasShadow_unk(&mData->mModel) && (mData->mModel.mFlags & 0x400) == 0x400) {
        atn::Scene* lens = mData->mModel.m1DC;
        if (lens == 0) {
            lens = atn::RenderManager::instance_->mScene;
        }
        Vector3 center(sphere->mCenter);
        PSMTXMultVec(lens->mReflect.m, &center, &center);
        shadow.mCenter = center;
        shadow.mRadius = sphere->mRadius;
        if ((&atn::RenderManager::instance_->mCamera.mFrustum)->fn_8004FF58((Sphere*)&shadow) != 0) {
            mShadowVisible = 1;
        }
    }
    mFlag40 = 0;
    if (!mVisible && !mShadowVisible) {
        return;
    }
    atn::RenderManager::instance_->AddRender(this, 2, 0.0f);
    if ((mData->mModel.mFlags & 4) == 4 && mVisible) {
        atn::RenderManager::instance_->AddRender(this, 3, mData->mModel.m98);
    }
    MapModelCache_unk* data = DataPtr_unk(this);
    unsigned int shadowFlags = data->mModel.mFlags;
    if (HasShadow_unk(&data->mModel, shadowFlags)) {
        if ((shadowFlags & 0x400) == 0x400) {
            if (mShadowVisible) {
                atn::Scene* lens = data->mModel.m1DC;
                if (lens == 0) {
                    lens = atn::RenderManager::instance_->mScene;
                }
                InstPlane_unk* plane = (InstPlane_unk*)&lens->mPlane;
                if (plane->Distance_unk(shadow.mCenter) < shadow.mRadius) {

                    atn::RenderManager::instance_->AddRender(this, 4, mData->mModel.m98);
                }
            }
        } else if (mVisible) {
            atn::RenderManager::instance_->AddRender(this, 4, data->mModel.m98);
        }
    }
    if (mVisible) {
        if ((mData->mModel.mFlags & 0x10) == 0x10) {
            atn::RenderManager::instance_->AddRender(this, 8, mData->mModel.m98);
        }
        if ((mData->mModel.mFlags & 0x20) == 0x20) {
            atn::RenderManager::instance_->AddRender(this, 6, mData->mModel.m98);
        }
    }
    if ((mData->mModel.mFlags & 0x2000) == 0x2000) {
        atn::RenderManager::instance_->AddRender(this, 9, mData->mModel.m98);
    }
    if ((mData->mModel.mFlags & 0x40000) == 0x40000) {
        atn::RenderManager::instance_->m54960 = 1;
    }
    if (mFlag40) {
        atn::RenderManager::instance_->AddRender(this, 0, 0.0f);
    }
}

void ModelInstance::fn_8009EB20() {
    if (mData->mModel.m20C_23_16 <= 1) {
        return;
    }
    RenderManager* camera = atn::RenderManager::instance_;
    Vector3* eye = &camera->mCamera.mPos;
    Vector3 d(mSphere.mCenter.x - eye->x, mSphere.mCenter.y - eye->y, mSphere.mCenter.z - eye->z);
    float dist = PSVECMag(&d) - mSphere.mRadius;
    float zero = (0.0f > dist) ? 0.0f : dist;
    for (mLod = mData->mModel.m20C_23_16 - 1; mLod != 0; mLod--) {
        float lod = mData->mModel.mLods[mLod].m0C;
        if ((float)__fabs(lod) < 1.1920929e-7f) {
            lod = lbl_8087EFA8->m20C[mLod - 1];
        }
        if (lod <= zero) {
            break;
        }
    }
}

// inferred: setters of the callback and of the level of detail of a model (names invented)
typedef void (*ModelCallbackFn_unk)(void*, void*);
static inline void SetModelCallback_unk(ModelBase* model, ModelCallbackFn_unk a, ModelCallbackFn_unk b, void* p, void* q) {
    model->mCallback = ModelCallback_unk(a, b, p, q);
}
static inline void SetModelLod_unk(ModelBase* model, int lod) { model->mMtx.m48 = lod; }
// inferred: draws the shared model with this instance (inline, name invented)
inline void ModelInstance::DrawModel_unk(ModelBase* model, RenderManager* camera) {
    if (model->m20C_31_24 == 8) {
        int flags = mFlags;
        model->mFlags |= flags;
        static_cast<Matrix3x4&>(model->mMtx) = mMtx;
        SetModelCallback_unk(model, (ModelCallbackFn_unk)fn_8009F444, (ModelCallbackFn_unk)fn_8009F448, this, model);
        SetModelLod_unk(model, mLod);
        int count = model->m20C_23_16;
        if (model->mMtx.m48 >= count) {
            model->mMtx.m48 = count - 1;
        }
        if (model == &mData->mModel) {
            atn::Scene* lens = model->m1DC;
            atn::Scene* screen = m64;
            if (lens == 0) {
                lens = atn::RenderManager::instance_->mScene;
            }
            mLens = lens;
            if (screen == 0) {
                screen = atn::RenderManager::instance_->fn_800C122C(mSphere);
                m64 = screen;
            }
            model->m1DC = screen;
        }
    }
    model->vf10(camera);
    model->mCallback.Clear_unk();
    if (model == &mData->mModel) {
        model->m1DC = mLens;
    }
    unsigned int keep = mFlags;
    keep = ~keep;
    model->mFlags &= keep;
}

// inferred: the draw part is an inline (its camera parameter gives the saved registers)
void ModelInstance::vf10(RenderManager* view) {
    RenderManager* camera = view;
    ModelBase* model = &mData->mModel;
    switch (camera->m2F8) {
    case 0:
        if (!mFlag40) {
            return;
        }
        break;
    case 4:
        if (!mShadowVisible) {
            return;
        }
        break;
    case 6:
    case 8:
        if (!mVisible) {
            return;
        }
        break;
    }
    DrawModel_unk(model, camera);
}

// inferred: length of a column of a matrix; name invented
static inline float ColLen_unk(const Matrix3x4& m, int i) {
    return PSVECMag(&Vector3(m.m[0][i], m.m[1][i], m.m[2][i]));
}

// inferred: larger of two lengths, compared as float (frsp of both before the fcmpo); name invented
static inline float MaxLen_unk(double a, double b) {
    return (float)a > (float)b ? (float)a : (float)b;
}

// inferred: scale of the loaded model (mData is read again after it); name invented
static inline float ModelScale_unk(const ModelInstance* p) {
    return p->mData->mModel.mAC;
}

// inferred: the box of the loaded data, transformed by the instance matrix (fn_8008F5F8 inlined) and scaled
void ModelInstance::fn_8009EE30(const Matrix3x4& mtx) {
    Matrix3x4& m = mMtx;
    m = mtx;
    float sz = ColLen_unk(m, 2);
    float sy = ColLen_unk(m, 1);
    Vector3 scale(ColLen_unk(m, 0), sy, sz);
    float maxYZ = MaxLen_unk(sy, sz);
    float maxScale;
    if (scale.x > maxYZ) {
        maxScale = scale.x;
    } else if (scale.y > scale.z) {
        maxScale = scale.y;
    } else {
        maxScale = scale.z;
    }
    if (mData->fn_8009FFCC() != 0) {
        return;
    }
    mSphere = mData->mModel.mSphere;
    PSMTXMultVec(m.m, &mSphere.mCenter, &mSphere.mCenter);
    mSphere.mRadius *= maxScale * ModelScale_unk(this);
    if (mData->mModel.GetRes_unk() == 0) {
        return;
    }
    mBox.mMin = mData->mModel.GetRes_unk()->GetMin_unk();
    mBox.mMax = mData->mModel.GetRes_unk()->GetMax_unk();
    mBox = fn_8008F5F8(mBox, m);
    mBox = mBox.fn_80070B60(mData->mModel.mAC);
}

// inferred: node matrices of the model (read through an inline, Val_unk probe; name invented)
static inline Matrix3x4* NodesOf_unk(const ModelBase* model) {
    return model->mMtx.mNodes.mData;
}

void ModelInstance::fn_8009F444(ModelInstance* instance, ModelBase* model) {
    instance->fn_8009F4AC(model);
}

void ModelInstance::fn_8009F448(ModelInstance* instance, ModelBase* model) {
    unsigned int i;
    Matrix3x4* nodes = model->mMtx.mNodes.mData;
    for (i = 0; i < model->mMtx.mNodes.size(); i++) {
        nodes[i] = lbl_8087EF40[i];
    }
}

// inferred: the nodes read through GetNodes_unk (Val_unk probe) and the skinning built by the ModelBase method
// (ModelBase is a view of the model)
void ModelInstance::fn_8009F4AC(ModelBase* model) {
    Matrix3x4 base(mMtx);
    if ((mFlags & 0x400) == 0x400 && atn::RenderManager::instance_->m2F8 == 4) {
        Matrix3x4 m;
        PSMTXConcat(atn::RenderManager::instance_->mScene->mReflect.m, base.m, m.m);
        base = m;
    }
    Matrix3x4* nodes = NodesOf_unk(model);
    for (unsigned int i = 0; i < model->mMtx.mNodes.size(); i++) {
        lbl_8087EF40[i] = nodes[i];
        Matrix3x4* src;
        Matrix3x4 tmp;
        if (m80 != 0) {
            src = &m80[i];
        } else {
            PSMTXConcat(base.m, nodes[i].m, tmp.m);
            src = &tmp;
        }
        nodes[i] = *src;
    }
    model->fn_80091684(atn::RenderManager::instance_->mCamera.mView.m, (const int*)model->mLods[model->mMtx.m48].m10.mData);
    if (model == &mData->mModel && m7C != 0) {
        model->GetModel_unk()->fn_800954DC(m7C, m74, m70);
    }
}

} // namespace atn
