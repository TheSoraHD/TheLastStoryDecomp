#include "atn/RenderSetting_unk.h"
#include "atn/Model_unk.h"
#include "atn/Memory.h"
#include "atn/Sphere.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/AABB_unk.h"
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

extern "C" int fn_8009FFCC(MapModelCache_unk* data); // inferred: nonzero while loading
extern "C" void PSMTXMultVecArray(const Mtx m, const atn::Vector3* src, atn::Vector3* dst, unsigned int count); // PSMTXMultVecArray
extern "C" atn::AABB_unk fn_80070B60(const atn::AABB_unk* box, float scale); // inferred: scales a box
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

// inferred: shadow test of the model flags (inline, name invented)
inline int HasShadow_unk(ModelBase* model) {
    unsigned int flags = model->mFlags;
    int shadow = false;
    int cast = true;
    if ((flags & 0x400) != 0x400 && (flags & 0x800) != 0x800) {
        cast = false;
    }
    if (cast) {
        atn::Scene* lens = model->m1DC;
        int enabled = true;
        if (lens == 0) {
            lens = atn::RenderManager::instance_->mScene;
        }
        if (lens->mReflectChara == 0 && (flags & 0x1000) != 0x1000) {
            enabled = false;
        }
        if (enabled) {
            shadow = true;
        }
    }
    return shadow;
}

// NONMATCHING: 99.11% - register choices of the bools of the inlined shadow tests (shadow/cast r3/r4 in the
// original); DataOf_unk/DrawOrderOf_unk (Val_unk probe) fixed the reloads of the flags (97.53 -> 99.11)
// inferred: data of an instance; draw order of a model (names invented; read through an inline, found with the
// Val_unk probe)
static inline MapModelCache_unk* DataOf_unk(const ModelInstance* inst) {
    return inst->mData;
}

static inline float DrawOrderOf_unk(const ModelBase& model) {
    return model.m98;
}

void ModelInstance::fn_8009E6EC(int arg) {
    Sphere* sphere = &mSphere;
    ModelBase* model = &mData->mModel;
    SetupLens_unk(model);
    mData->mModel.mFlags &= 0x42030;
    int flags = mFlags;
    DataOf_unk(this)->mModel.mFlags |= flags;
    mVisible = 1;
    if (fn_8004FF58(&atn::RenderManager::instance_->mCamera.mFrustum, sphere) == 0) {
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
        if (fn_8004FF58(&atn::RenderManager::instance_->mCamera.mFrustum, (Sphere*)&shadow) != 0) {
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
    if (HasShadow_unk(&mData->mModel)) {
        if ((mData->mModel.mFlags & 0x400) == 0x400) {
            if (mShadowVisible) {
                atn::Scene* lens = mData->mModel.m1DC;
                if (lens == 0) {
                    lens = atn::RenderManager::instance_->mScene;
                }
                InstPlane_unk* plane = (InstPlane_unk*)&lens->mPlane;
                if (plane->Distance_unk(shadow.mCenter) < shadow.mRadius) {

                    atn::RenderManager::instance_->AddRender(this, 4, mData->mModel.m98);
                }
            }
        } else if (mVisible) {
            atn::RenderManager::instance_->AddRender(this, 4, DrawOrderOf_unk(mData->mModel));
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

// inferred: draws the shared model with this instance (inline, name invented)
inline void ModelInstance::DrawModel_unk(ModelBase* model, RenderManager* camera) {
    if (model->m20C_31_24 == 8) {
        int flags = mFlags;
        model->mFlags |= flags;
        static_cast<Matrix3x4&>(model->mMtx) = mMtx;
        model->mCallback = ModelCallback_unk((void (*)(void*, void*))fn_8009F444, (void (*)(void*, void*))fn_8009F448,
                                            this, model);
        model->m50 = mLod;
        int count = model->m20C_23_16;
        if (model->m50 >= count) {
            model->m50 = count - 1;
        }
        if (model == &mData->mModel) {
            SetupLens_unk(model);
        }
    }
    model->vf10(camera);
    model->mCallback.Clear_unk();
    if (model == &mData->mModel) {
        model->m1DC = mLens;
    }
    int flags = mFlags;
    model->mFlags &= ~flags;
}

// NONMATCHING: 98.84% - r4/r5 for the two callbacks and the stack slots of the callback and lens
// temporaries; the draw part is an inline (its camera parameter gives the saved registers)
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

// NONMATCHING: 49% - the original takes the smallest and largest corners with paired-single selects
// (inline asm in the original headers) and builds the corners in a different order
void ModelInstance::fn_8009EE30(const Matrix3x4& mtx) {
    mMtx = mtx;
    double sz = PSVECMag(&Vector3(mMtx.m[0][2], mMtx.m[1][2], mMtx.m[2][2]));
    double sy = PSVECMag(&Vector3(mMtx.m[0][1], mMtx.m[1][1], mMtx.m[2][1]));
    Vector3 scale(PSVECMag(&Vector3(mMtx.m[0][0], mMtx.m[1][0], mMtx.m[2][0])), sy, sz);
    float maxYZ = ((float)sy > (float)sz) ? (float)sy : (float)sz;
    float maxScale;
    if (scale.x > maxYZ) {
        maxScale = scale.x;
    } else if (scale.y > scale.z) {
        maxScale = scale.y;
    } else {
        maxScale = scale.z;
    }
    if (fn_8009FFCC(mData) != 0) {
        return;
    }
    mSphere = mData->mModel.mSphere;
    PSMTXMultVec(mMtx.m, &mSphere.mCenter, &mSphere.mCenter);
    mSphere.mRadius *= maxScale * mData->mModel.mAC;
    atn::AABB_unk* box = (atn::AABB_unk*)mData->mModel.GetRes_unk(); // inferred: box at 0x10 of the loaded data
    if (box == 0) {
        return;
    }
    atn::AABB_unk local = *(atn::AABB_unk*)((unsigned char*)box + 0x10);
    Vector3 corners[8];
    corners[0] = Vector3(local.mMin.x, local.mMin.y, local.mMin.z);
    corners[1] = Vector3(local.mMax.x, local.mMin.y, local.mMin.z);
    corners[2] = Vector3(local.mMin.x, local.mMax.y, local.mMin.z);
    corners[3] = Vector3(local.mMax.x, local.mMax.y, local.mMin.z);
    corners[4] = Vector3(local.mMin.x, local.mMin.y, local.mMax.z);
    corners[5] = Vector3(local.mMax.x, local.mMin.y, local.mMax.z);
    corners[6] = Vector3(local.mMin.x, local.mMax.y, local.mMax.z);
    corners[7] = Vector3(local.mMax.x, local.mMax.y, local.mMax.z);
    PSMTXMultVecArray(mMtx.m, corners, corners, 8);
    atn::AABB_unk out;
    out.mMin = corners[0];
    out.mMax = corners[0];
    for (int i = 1; i < 8; i++) {
        if (corners[i].x < out.mMin.x) out.mMin.x = corners[i].x;
        if (corners[i].y < out.mMin.y) out.mMin.y = corners[i].y;
        if (corners[i].z < out.mMin.z) out.mMin.z = corners[i].z;
        if (corners[i].x > out.mMax.x) out.mMax.x = corners[i].x;
        if (corners[i].y > out.mMax.y) out.mMax.y = corners[i].y;
        if (corners[i].z > out.mMax.z) out.mMax.z = corners[i].z;
    }
    mBox = out;
    mBox = fn_80070B60(&mBox, mData->mModel.mAC);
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
    model->fn_80091684(atn::RenderManager::instance_->mCamera.mView.m, (const int*)model->mLods[model->m50].m10.mData);
    if (model == &mData->mModel && m7C != 0) {
        model->GetModel_unk()->fn_800954DC(m7C, m74, m70);
    }
}

} // namespace atn
