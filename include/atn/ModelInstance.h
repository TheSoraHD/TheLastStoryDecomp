#ifndef ATN_MODELINSTANCE_H
#define ATN_MODELINSTANCE_H

#include "atn/RenderSetting_unk.h"
#include "atn/Model_unk.h"
#include "atn/Sphere.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/AABB_unk.h"
#include "atn/MapModelCache_unk.h"

namespace atn {
class ModelInstance;
}

extern "C" atn::RenderConfig* lbl_8087EFA8;

namespace atn {

// inferred from __vt__Q23atn13ModelInstance (0x80778958): instance of a shared model
class ModelInstance : public IRender {
public:
    ModelInstance(MapModelCache_unk* data);
    virtual ~ModelInstance();
    // inferred: the overrides are declared in this order: their weak copies come out in reverse order of
    // declaration (vf14, vf1C, vf18, GetRenderType_unk) as in the original
    virtual int GetRenderType_unk() { return 1; }
    virtual void vf10(RenderManager* view); // inferred: draw
    virtual void vf18(RenderManager* view) {
        if (mData->mModel.m20C_31_24 == 8 && mVisible && lbl_8087EFA8->m1D0 != 0) {
            mVisible = view->fn_800C0A50(&mBox);
        }
    }
    virtual void vf1C() {}
    virtual int vf14(const Matrix3x4*, const Vector3*, const Frustum_unk*, AABB_unk*) { return 1; }

    void fn_8009E6EC(int arg); // inferred: culling and queueing (arg unused; callers pass 0 or 1)
    void fn_8009EB20(); // inferred: LOD selection
    void fn_8009EE30(const Matrix3x4& mtx); // inferred: sets the matrix
    void fn_8009F4AC(ModelBase* model); // inferred: applies the instance matrices to the model

    static void fn_8009F444(ModelInstance* instance, ModelBase* model);
    static void fn_8009F448(ModelInstance* instance, ModelBase* model);

    // inferred: lens of the model and screen data of the instance (inline, name invented)
    void DrawModel_unk(ModelBase* model, RenderManager* camera);
    void SetupLens_unk(ModelBase* model) {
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

    MapModelCache_unk* mData; // 0x04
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
