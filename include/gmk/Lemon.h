#ifndef GMK_LEMON_H
#define GMK_LEMON_H

namespace atn {
class MindowsFolder;
}

#include "game/GimmickCommon.h"
#include "atn/Sphere.h"
#include "atn/ColliBase.h"
#include "atn/ModelInstance.h"


namespace gmk {

// inferred: building model (gmXXX_XXX.building) that is knocked away by message 3 and bounces on
// the collision. The name is in the DOL (__vt__Q23gmk5Lemon).
class Lemon : public GimmickCommon {
public:
    Lemon(atn::Task* parent, int id, int arg);
    static GimmickCommon* fn_8041524C(atn::Task* parent, int id, int arg); // inferred: factory
    static GimmickCommon* fn_8041537C(atn::Task* parent, GimmickDesc_unk* desc); // inferred: factory
    virtual ~Lemon();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf1C();
    virtual void vf20();
    virtual void Start();
    virtual int vf40(GimmickMsg_unk* msg);
    virtual int vf60();
    virtual void vf6C(atn::MindowsFolder* menu);
    void fn_80415F6C(); // inferred: moves while flying
    int fn_80416268(atn::ColliResult_unk* out, const atn::Vector3* pos, const atn::Vector3* vel, float radius);

    atn::ModelInstance mInst; // 0xF4
    atn::Vector3 mVel;        // 0x17C
    float mRadius;            // 0x188: inferred: "PARAM" 1
    float mBounce;            // 0x18C: inferred: "PARAM" 2
    float mFriction;          // 0x190: inferred: "PARAM" 3
    int m194;                 // inferred: "PARAM" 4
    int m198;
    int m19C;                 // inferred: unused (the object is 0x1A0 bytes)
};

} // namespace gmk

#endif
