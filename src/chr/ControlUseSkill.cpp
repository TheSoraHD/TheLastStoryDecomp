#include "chr/ControlUseSkill.h"
#include "game/GameTask.h"
#include "math/VecAssign_unk.h"
#include "game/BattleTask.h"

extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
class GameTask;
extern "C" GameTask* lbl_8087F430; // inferred: field manager (as in game/CharaTask.cpp)
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
// inferred: parameters of fn_8003EA3C (defined in game/CharaTask.cpp)
struct HitParam_unk;
extern "C" HitParam_unk lbl_807C6B90; // inferred: default parameters
#include "game/DamageResult_unk.h"
extern "C" void fn_8003EA3C(DamageResult_unk* result, HitInfo_unk* data, CharaTask* attacker, CharaTask* owner,
                            unsigned int flags, const HitParam_unk* param, const atn::Vector3* pos, const atn::Vector3* rot); // inferred: computes the damage


namespace chr {

ControlUseSkill::ControlUseSkill(Chara_unk* chara, void* data, CharaTask* target, int motion, const char* name, float f)
    : ControlBase(chara), mData((HitInfo_unk*)data), mMotion(motion), mFrame(f), mNode(0) {
    chara->m560 = 0x25;
    Motion_unk* m = &mChara->mMotion;
    if (mMotion < 0) {
        mMotion = 0x6A;
    }
    if (mFrame < 0.0f) {
        mFrame = 24.0f;
    }
    if (name != 0) {
        mNode = m->GetNodeMtx_unk(name);
    }
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, mMotion, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    if (data != 0 && (int)((HitInfo_unk*)data)->m02 == 4) {
        mTarget = mChara;
    } else {
        mTarget = target;
    }
    if (mChara->IsOnLedge_unk()) {
        mChara->fn_801539E0();
    }
}

// inferred: the node matrix read through a local pointer (with the cast in the call the copy of its
// translation into pos swaps r3/r4)
int ControlUseSkill::vf0C() {
    Motion_unk* motion = &mChara->mMotion;
    int result = 0;
    atn::Vector3 rot;
    atn::Vector3 dir(mTarget->mPos.x - mChara->mPos.x, mTarget->mPos.y - mChara->mPos.y,
                     mTarget->mPos.z - mChara->mPos.z);
    if (!(atn::Abs_unk(PSVECSquareMag(&dir)) < 1.1920929e-7f)) {
        rot = dir.GetNormalize().ToRotation_unk();
    } else {
        rot = mChara->mRot;
    }
    float frame = motion->mTracks[0].m08;
    if (atn::Abs_unk(frame - mFrame) < 1.1920929e-7f) {
        HitInfo_unk* data = mData;
        if (data == 0) {
            goto end;
        }
        signed char kind = data->m02;
        if (kind == 2 || kind == 6 || kind == 1) {
            atn::Vector3 pos = mChara->mPos + atn::Vector3(0.0f, 10.0f, 0.0f);
            if (mNode != 0) {
                atn::Matrix3x4* m = (atn::Matrix3x4*)mNode;
                atn::VecAssign_unk(pos, m->GetTrans_unk());
            }
            atn::Vector3 d = dir;
            if (!(atn::Abs_unk(PSVECSquareMag(&d)) < 1.1920929e-7f)) {
                PSVECNormalize(&d, &d);
            }
            lbl_8087F048->fn_800F8574(mChara, data, &pos, &d, 0, 0, 0, 0.0f, 1.0f);
        } else if (data->mKind == 0) {
            lbl_8087F048->fn_800F8C6C(0, 0, mChara, data, lbl_8087F048->fn_800F8548(), 0.0f, 30, -1);
        } else if ((data->mAC & 0x100000) == 0x100000) {
            DamageResult_unk res;
            fn_8003EA3C(&res, data, mChara, mChara, 0, &lbl_807C6B90, 0, 0);
        } else {
            BattleTask* mgr = lbl_8087F048;
            mgr->fn_800FB4B0(mChara, data, mgr->fn_800F8548(), &mChara->mPos, 0, 30, -1, 1);
        }
        if (lbl_8087F430 != 0 && ((GameTask*)lbl_8087F430)->fn_80375184() && data->mId == mChara->mStatus.m2CC[3].m[0]) {
            if (mChara->mType == 2) {
                lbl_8087F048->fn_801092C8(0xC, mChara, data->mId, 0);
            } else {
                lbl_8087F048->fn_801092C8(0xD, mChara, data->mId, 0);
            }
        }
        if ((data->mAC & 0x40000) == 0x40000) {
            mChara->mStatus.m228 = 0.0f;
        } else if (mChara->mType == 0) {
            mChara->mStatus.m08 = 0.0f;
        }
    } else if (frame >= motion->fn_80097D7C(0)) {
        if (mChara->mC58.mDC != 0 && (mChara->mType == 2 || mChara->mType == 3)) {
            mChara->mC58.mDone_unk = 1;
        }
        result = 1;
    }
end:
    mChara->vf34(rot, 0, 0.0f, 1.0f);
    return result;
}

} // namespace chr
