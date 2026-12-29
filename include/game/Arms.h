#ifndef GAME_ARMS_H
#define GAME_ARMS_H

#include "atn/Model_unk.h"
#include "atn/EfpHandle_unk.h"
#include "atn/LH_Binary.h"
#include "math/Vec.h"
#include "db/ArmsCond_unk.h"
#include <boost/scoped_ptr.hpp>

class CharaTask;
struct HitInfo_unk;

struct WeaponParamEntry_unk; // db/WeaponParam_unk.h

struct WeaponEffect_unk; // db/WeaponParam_unk.h

// inferred: weapon object (class name from RTTI, vtable at 0x80777494); the characters keep it as
// chr::CharaPart_unk (CharaTask::m648). Parameters named by the members they are stored in.
class Arms {
public:
    Arms(int kind, int id, int arg0C, CharaTask* chara, int arg5); // 0x80043EAC (arg5 unused)
    virtual ~Arms();                                     // 0x80044134
    virtual int vf0C();                                  // 0x8004424C
    virtual void vf10();                                 // 0x80044780
    virtual void vf14();                                 // 0x80044BB0
    // inferred: called by CharaTask with the zero vector twice, 0 and 200 when an attack starts
    // (see chr::CharaPart_unk); only Gun::vf18 reads an argument (d)
    virtual void vf18(const atn::Vector3& a, const atn::Vector3& b, int c, int d); // 0x800457A0

    void fn_8004439C();                 // inferred: reads the .chr file
    atn::Vector3 fn_80044BD4();         // inferred: position of the "shot" node (or of the model)
    HitInfo_unk* fn_80044C30(int i);    // inferred: skill i
    int fn_80044C50(CharaTask* chara);  // inferred: the effect condition holds
    void fn_80044CCC();                 // inferred: starts the effect
    int fn_80044E98(int i, int a, int b, int flags, CharaTask* user, CharaTask* chara, HitInfo_unk* hit);
    int fn_80044F54(int i, CharaTask* chara);
    static int fn_80044FBC(ArmsCond_unk* cond, int a, int b, unsigned int flags, CharaTask* user, CharaTask* chara,
                           HitInfo_unk* hit);
    static int fn_80045510(ArmsCond_unk* cond, CharaTask* chara);
    ArmsCond_unk* fn_80045694(int kind, int value, int kind2, int value2); // inferred: finds a condition

    atn::Model* GetModel_unk() { return mModel.GetModel_unk(); }
    int fn_8013C43C(); // codegen: accessor called out of line from CharaTask (0x8013C43C)

    int m04; // inferred: kind (0 sword, 1 and 2 guns; see fn_800457A4)
    int m08;
    int m0C;
    atn::ModelBase mModel;   // 0x10
    MtxPtr m224;              // inferred: node matrix followed by the weapon
    atn::Matrix3x4 m228;      // inferred: offset matrix applied on top of m224
    atn::Vector3 m258;        // inferred: rotation (degrees in the file)
    atn::Vector3 m264;        // inferred: scale
    CharaTask* m270; // inferred: owner
    WeaponParamEntry_unk* m274; // inferred: fn_80206B14(m04, m08)
    int m278;                 // inferred: index of the "shot" node
    atn::LH_Binary m27C;      // inferred: the .chr file
    int m284;                 // inferred: load state (3 = loaded)
    int m288;
    int m28C;
    HitInfo_unk* m290[3];
    boost::scoped_ptr<atn::EfpFile> m29C;
    int m2A0;                 // inferred: the effect is playing
    WeaponEffect_unk* m2A4;
};

extern "C" Arms* fn_800457A4(int kind, int id, int arg0C, CharaTask* chara, int arg5); // inferred: creates a weapon

#endif
