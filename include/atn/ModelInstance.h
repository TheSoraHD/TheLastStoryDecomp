#ifndef ATN_MODELINSTANCE_H
#define ATN_MODELINSTANCE_H

#include "atn/RenderSetting_unk.h"
#include "atn/Model_unk.h"
#include "atn/Sphere.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/AABB_unk.h"

namespace atn {
class ModelInstance;
}

extern "C" atn::RenderConfig* lbl_8087EFA8;

// inferred: LOD entry of a model (0x18 bytes)
struct InstLod_unk {
    unsigned char m00[0x08];
    float mDistance; // 0x08
    unsigned char m0C[0x10 - 0x0C];
    void* mData; // 0x10
    unsigned char m14[0x18 - 0x14];
};

// inferred: callbacks called by the model while it is drawn (0x1F0 in the model)
struct InstCallback_unk {
    InstCallback_unk() : mFunc1(0), mFunc2(0), mInstance(0), mModel(0) {}
    InstCallback_unk(void (*f1)(atn::ModelInstance*, atn::Model*), void (*f2)(atn::ModelInstance*, atn::Model*),
                     atn::ModelInstance* instance, atn::Model* model)
        : mFunc1(f1), mFunc2(f2), mInstance(instance), mModel(model) {}
    void (*mFunc1)(atn::ModelInstance*, atn::Model*);
    void (*mFunc2)(atn::ModelInstance*, atn::Model*);
    // inferred: name invented
    void Clear_unk() { *this = InstCallback_unk(); }
    atn::ModelInstance* mInstance;
    atn::Model* mModel;
};

// inferred: view of the model fields used here (offsets in atn::Model)
struct InstModel_unk {
    virtual ~InstModel_unk();
    virtual void vf0C();
    virtual void vf10(atn::RenderManager* camera); // inferred: draw

    unsigned int mFlags; // 0x04
    unsigned char m08[0x38 - 0x08];
    unsigned int mNodeCount; // 0x38
    // inferred: matrices of the nodes (name invented; read through an inline, Val_unk probe)
    atn::Matrix3x4* GetNodes_unk() const { return mNodeMtx; }
    atn::Matrix3x4* mNodeMtx; // 0x3C
    unsigned char m40[0x50 - 0x40];
    int mLod; // 0x50
    unsigned char m54[0x98 - 0x54];
    float mDrawOrder; // 0x98
    atn::Sphere mSphere; // 0x9C
    float mScale;        // 0xAC
    unsigned char mB0[0x168 - 0xB0];
    InstLod_unk mLods[1]; // 0x168
    unsigned char m180[0x1DC - 0x180];
    atn::Scene* mLens; // 0x1DC
    unsigned char m1E0[0x1F0 - 0x1E0];
    InstCallback_unk mCallback; // 0x1F0
    unsigned char m200[0x20C - 0x200];
    int mType : 8;              // 0x20C
    int mLodCount : 8;
    unsigned int m20C_15_0 : 16;
    unsigned char m210[0x218 - 0x210];
    int mInstances; // 0x218
};

// inferred: model data shared by the instances: a header followed by the model (names invented)
struct InstData_unk {
    void Release_unk() { mModel.mInstances--; } // inferred: name invented
    unsigned char m00[0x10];
    InstModel_unk mModel;
};

namespace atn {

// inferred from __vt__Q23atn13ModelInstance (0x80778958): instance of a shared model
class ModelInstance : public IRender {
public:
    ModelInstance(InstData_unk* data);
    virtual ~ModelInstance();
    virtual int GetRenderType_unk() { return 1; }
    virtual void vf10(RenderManager* view); // inferred: draw
    virtual int vf14(const Matrix3x4*, const Vector3*, const Frustum_unk*, AABB_unk*) { return 1; }
    virtual void vf18(RenderManager* view) {
        if (mData->mModel.mType == 8 && mVisible && lbl_8087EFA8->m1D0 != 0) {
            mVisible = view->fn_800C0A50(&mBox);
        }
    }
    virtual void vf1C() {}

    void fn_8009E6EC(int arg); // inferred: culling and queueing (arg unused; callers pass 0 or 1)
    void fn_8009EB20(); // inferred: LOD selection
    void fn_8009EE30(const Matrix3x4& mtx); // inferred: sets the matrix
    void fn_8009F4AC(InstModel_unk* model); // inferred: applies the instance matrices to the model

    static void fn_8009F444(ModelInstance* instance, InstModel_unk* model);
    static void fn_8009F448(ModelInstance* instance, InstModel_unk* model);

    // inferred: lens of the model and screen data of the instance (inline, name invented)
    void DrawModel_unk(InstModel_unk* model, RenderManager* camera);
    void SetupLens_unk(InstModel_unk* model) {
        atn::Scene* lens = model->mLens;
        atn::Scene* screen = m64;
        if (lens == 0) {
            lens = atn::RenderManager::instance_->mScene;
        }
        mLens = lens;
        if (screen == 0) {
            screen = atn::RenderManager::instance_->fn_800C122C(mSphere);
            m64 = screen;
        }
        model->mLens = screen;
    }

    InstData_unk* mData; // 0x04
    Sphere mSphere;      // 0x08
    atn::AABB_unk mBox;    // 0x18
    Matrix3x4 mMtx;      // 0x30
    int mLod;            // 0x60
    atn::Scene* m64;     // inferred: scene of the instance (RenderManager::fn_800C122C)
    atn::Scene* mLens; // 0x68
    int mFlags;          // 0x6C: inferred: flags added to the model while drawn
    float m70;           // inferred: UV scroll speed
    Vector2_unk m74;     // inferred: UV scroll
    void* m7C;           // inferred: UV scroll owner
    Matrix3x4* m80;      // inferred: node matrices given by the owner
    union {
        unsigned char m84;
        struct {
            unsigned char mVisible : 1; // 0x84
            unsigned char mFlag40 : 1;
            unsigned char mShadowVisible : 1;
            unsigned char m84_4 : 5;
        };
    };
};

} // namespace atn

#endif
