#include "db/CharaIdTable_unk.h"
#include "atn/EffectManager.h"
#include "game/GameTask.h"
#include "game/GameConfig_unk.h"
#include "game/EnvSeManager.h"
#include "game/ChaseManager.h"
#include "game/CharaTask.h"
#include "game/CharaManager.h"
#include "game/PlayerTask.h"
#include "atn/Memory.h"
#include "game/EnemyManager.h"
#include "game/EnemyTask.h"
#include "game/ChaserGuard.h"
#include "atn/RenderManager.h"
#include "game/TownTask.h"
#include "game/MiniMapTask.h"
#include "game/GameSceneFind_unk.h"

extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" GameConfig_unk* lbl_8087F0A8;
// inferred: m50-m58 of the chase settings read as one vector (camera offset)
inline atn::Vector3& ChaseCameraOffset_unk(GameConfig_unk* config) {
    return *(atn::Vector3*)&config->m4DC.m50;
}
extern "C" GameTask* lbl_8087F430;
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length

ChaseManager* lbl_8087F098;

// inferred: player of the player manager (name invented)
inline CharaTask* GetPlayer_unk() {
    if (lbl_8087F8A0 != 0) {
        return (CharaTask*)lbl_8087F8A0->mHead;
    }
    return 0;
}

// inferred: minimap of the town (name invented)
// inferred: TownTask::m258 is the MiniMapTask (fn_804AABA8, fn_804AAD54 are its methods)
inline MiniMapTask* GetMiniMap_unk() {
    if (lbl_8087FA20 != 0) {
        return (MiniMapTask*)lbl_8087FA20->m258;
    }
    return 0;
}

ChaseManager* ChaseManager::fn_801823A8(atn::Task* parent) {
    if (parent != 0 && lbl_8087F098 == 0) {
        lbl_8087F098 = new ((MemoryTag)3, "", "", 0) ChaseManager(parent);
    }
    return lbl_8087F098;
}

inline void ChaseManager::SetEffect_unk(int mode) {
    if (mEffect != 0) {
        lbl_8087F3C0->fn_80239DAC(this, 0, 0);
    }
    mEffect = mode;
    switch (mEffect) {
    case 0:
        ChaseCameraOffset_unk(lbl_8087F0A8).Set_unk(0.0f, 11.5f, 8.0f);
        lbl_8087F0A8->m4DC.m5C = 0.0f;
        break;
    case 1:
        ChaseCameraOffset_unk(lbl_8087F0A8).Set_unk(0.0f, 30.0f, 0.0f);
        lbl_8087F0A8->m4DC.m5C = 0.0f;
        break;
    }
}

ChaseManager::ChaseManager(atn::Task* parent)
    : atn::Task(parent), mState(0), m4C(0), m50(0), m54(0), mFrames(0), mGoalId(0), mGoal(0.0f, 0.0f, 0.0f),
      mCatcher(0), mCaught(0), m1A4(1.0f), m1A8(1.0f), m1AC(1.0f), m1B0(1.0f), m1B4(-1.0f), mShowGoal(0),
      mEffect(0), mMarker(-1) {
    mFC[0].LoadRequest("ef_ui009a.eff");
    m114[0].LoadRequest("ef_ui010b.eff");
    m12C[0].LoadRequest("ef_ui010c.eff");
    mFC[1].LoadRequest("ef_ui009a.eff");
    m114[1].LoadRequest("ef_ui009b.eff");
    m12C[1].LoadRequest("ef_ui010c.eff");
    SetEffect_unk(0);
}

ChaseManager::~ChaseManager() {
    lbl_8087F098 = 0;
    if (lbl_8087F8A0 != 0 && lbl_8087F8A0->mHead != 0) {
        ((CharaTask*)lbl_8087F8A0->mHead)->fn_8014C228();
    }
    if (lbl_8087F418 != 0) {
        lbl_8087F418->fn_80360780(1, 8, 0x3C);
    }
}

void ChaseManager::fn_801826E0() {
    fn_80182874();
    mFrames = 0;
    for (unsigned int i = 0; i < mCharas.mSize; i++) {
        if (mCharas.mData[i] != (CharaTask*)lbl_8087F8A0->mHead) {
            mCharas.mData[i]->fn_8015A184();
        }
    }
    if (lbl_8087F418 != 0) {
        lbl_8087F418->fn_80360780(0, 8, 0x3C);
    }
}

void ChaseManager::fn_80182788(ChaserGuard* guard, CharaTask* target) {
    if (mCatcher == 0) {
        mCatcher = guard;
        m6C = 0;
        mState = 2;
        mCaught = target;
        target->fn_801598B4(guard, lbl_8087F0A8->m4DC.mReleaseSwingCount, lbl_8087F0A8->m4DC.mCapturedTime);
        lbl_8087F430->m5660 = 1;
        for (unsigned int i = 0; i < mCharas.mSize; i++) {
            if (mCharas.mData[i] != mCaught) {
                mCharas.mData[i]->fn_80159E9C();
            }
        }
    }
    if (mGuards.size() < 32) {
        mGuards.push_back(guard);
    }
}

void ChaseManager::fn_80182874() {
    mCatcher = 0;
    mCaught = 0;
    mState = 1;
    mGuards.mSize = 0;
}

void ChaseManager::fn_80182890() {
    if (mCaught != 0) {
        mCaught->mF1C = 0;
    }
    mCatcher = 0;
    mCaught = 0;
    mState = 0;
    m6C = 0;
    mGuards.mSize = 0;
    mFrames = 0;
    mCharas.mSize = 0;
    if (lbl_8087F8A0 != 0 && lbl_8087F8A0->mHead != 0) {
        ((CharaTask*)lbl_8087F8A0->mHead)->fn_8014C228();
    }
    if (lbl_8087F418 != 0) {
        lbl_8087F418->fn_80360780(1, 8, 0x3C);
    }
}

int ChaseManager::vf0C() {
    int ret = 0;
    if (mFC[0].IsLoading() == 0 && m114[0].IsLoading() == 0 && mFC[1].IsLoading() == 0 &&
        m114[1].IsLoading() == 0 && m12C[0].IsLoading() == 0 && m12C[1].IsLoading() == 0) {
        ret = 1;
    }
    return ret;
}

extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
extern "C" void PSMTXRotAxisRad(Mtx m, const atn::Vector3* axis, float rad);
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
extern "C" void PSMTXMultVec(const Mtx m, const atn::Vector3* src, atn::Vector3* dst);
extern "C" double sin(double x);

// inferred: rotate `m` around `axis` when the angle is not zero (the constant is compared first)
inline void ChaseRotate_unk(Mtx m, char axis, const float& rad) {
    if (0.0f != rad) {
        Mtx r;
        PSMTXRotRad(r, axis, rad);
        Mtx t;
        PSMTXConcat(m, r, t);
        __MtxCopy(m, t);
    }
}
// inferred: m = m * rotation (z, y, then x), skipping zero angles (name invented)
inline MtxPtr __MtxRotateZYX_unk(Mtx m, const atn::Vector3& r) {
    ChaseRotate_unk(m, 'z', r.z);
    ChaseRotate_unk(m, 'y', r.y);
    ChaseRotate_unk(m, 'x', r.x);
    return m;
}
// inferred: holding a ledge (name invented)
inline bool IsLedgeHold_unk(CharaTask* chara) {
    return chara->mFlag31 && chara->mC48 != 0;
}

// inferred: cross product and view direction by value; bit 6 of the flags of a character (names invented)
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

static inline bool IsFlag6_unk(CharaTask* p) { return p->mFlag6 != 0; }
static inline atn::Vector3 ViewDir_unk(const atn::Camera& c) { return (c.mTarget - c.mPos).GetNormalize(); }

// inferred: places the goal marker (two effects) in front of the player (name invented)
static inline void PlaceGoal_unk(ChaseManager* self, CharaTask* player) {
    atn::Vector3 pos = player->mPos;
    atn::Vector3 dir = self->mGoal - pos;
    float dist = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    if (self->mEffect == 1) {
        dir.y = 0.0f;
    }
    atn::Vector3 offset = ChaseCameraOffset_unk(lbl_8087F0A8);
    Mtx tilt;
    atn::Matrix3x4 rotY;
    rotY.SetRotationY_unk(dir.ToRotation_unk().y);
    PSMTXMultVec(rotY.m, &offset, &offset);
    pos += offset;
    atn::Vector3 angle = dir.ToRotation_unk();
    if (self->mEffect == 0) {
        float s = sin(atn::DegToRad_unk(3.0f * self->m1B4));
        pos.y += 0.5f * s;
        pos.y += 5.0f * -(float)sin(angle.x);
        if (player->mFlag3) {
            pos.y += 5.0f;
        }
    }
    atn::Vector3 axis = Cross_unk(ViewDir_unk(atn::RenderManager::instance_->mCamera), atn::Vector3(0.0f, 1.0f, 0.0f));
    PSMTXRotAxisRad(tilt, &axis, lbl_8087F0A8->m4DC.m5C);
    Mtx t;
    Mtx trans;
    PSMTXTrans(trans, pos.x, pos.y, pos.z);
    PSMTXConcat(trans, tilt, t);
    __MtxCopy(self->m144, t);
    Mtx t3;
    Mtx t2;
    atn::Matrix3x4 m;
    m.SetIdentity();
    MtxPtr turned = __MtxRotateZYX_unk(m.m, angle);
    Mtx trans2;
    PSMTXTrans(trans2, pos.x, pos.y, pos.z);
    PSMTXConcat(tilt, turned, t2);
    PSMTXConcat(trans2, t2, t3);
    __MtxCopy(self->m174, t3);
    lbl_8087F3C0->fn_8023A098(self, 0, 2);
    if (dist < 15.0f) {
        if (self->m1B4 > 0.5f) {
            if (lbl_8087F3C0->fn_80239D58(self, 0) != 0) {
                lbl_8087F3C0->fn_80239DAC(self, 0, 0);
            }
            fn_80232B7C(0, 0);
            lbl_8087F3C0->fn_8023A680(&self->m12C[self->mEffect], -1, 5, &self->m174, 0, 0, 0, 0, -1, 1, 1.0f);
            self->m1B4 = 0.0f;
        }
    } else if (lbl_8087F3C0->fn_80239D58(self, 0) == 0) {
        fn_80232B7C(self, 0);
        if (self->mEffect != 0) {
            lbl_8087F3C0->fn_8023A680(&self->mFC[self->mEffect], -1, 5, &self->m144, 0, 0, 0, 0, -1, 1, 1.0f);
        }
        lbl_8087F3C0->fn_8023A680(&self->m114[self->mEffect], -1, 5, &self->m174, 0, 0, 0, 0, -1, 1, 1.0f);
        self->m1B4 = 1.0f;
    } else {
        self->m1B4 += 1.0f;
    }
}
// inferred: one more level of inline (registers of the original; name invented)
static inline void PlaceGoal1_unk(ChaseManager* self, CharaTask* player) { PlaceGoal_unk(self, player); }
// inferred: shows the guard that caught the player (name invented)
static inline void SetCaught_unk(CharaTask* caught) {
    lbl_8087F430->mCamera.m834 = caught;
}

// inferred: counts the guards by state, then places the goal marker
void ChaseManager::vf10() {
    if (mState != 0 && lbl_8087F8A0 != 0 && lbl_8087F8A0->mHead != 0) {
        mFrames++;
        lbl_8087F430->mCamera.m834 = 0;
        if (lbl_8087F8A0->mHead->m484[3] != 0x1F) {
            lbl_8087F8A0->mHead->fn_8014C0B4(3, 0x1F);
            lbl_8087F8A0->mHead->fn_8014C0B4(2, 0x19);
        }
        m54 = 0;
        m50 = 0;
        m4C = 0;
        for (EnemyTask* enemy = EnemyManager::sInstance->mHead; enemy != 0; enemy = enemy->mNext) {
            if (enemy->CanAct_unk() && enemy->m60->m24 == 0x35) {
                switch ((int)(unsigned int)((ChaserGuard*)enemy)->m14B0) {
                case 3:
                    m54++;
                    m50++;
                    break;
                case 1:
                case 2:
                    m50++;
                    break;
                case 4:
                    m4C++;
                    break;
                }
            }
        }
    }
    if (mState == 2) {
        m6C++;
        SetCaught_unk(mCaught);
    }
    GameTask* task;
    int state;
    int goal;
    CharaTask* player = lbl_8087F8A0->mHead;
    if (mShowGoal != 0 && (task = lbl_8087F430) != 0 && (state = task->m54E4) == 0 && (goal = mGoalId) > 0 &&
        !IsFlag6_unk(lbl_8087F8A0->mHead) && !IsLedgeHold_unk(lbl_8087F8A0->mHead)) {
        PlaceGoal1_unk(this, player);
    } else if (lbl_8087F3C0->fn_80239D58(this, 0) != 0) {
        lbl_8087F3C0->fn_80239DAC(this, 0, 0);
    }
}

void ChaseManager::vf14() {}

void ChaseManager::fn_80183588(int id) {
    if (id == 0) {
        CharaTask* player = (CharaTask*)lbl_8087F8A0->mHead;
        mCharas.push_back(player);
    } else {
        CharaTask* chara = (CharaTask*)lbl_8087F8A0->Find_unk(id);
        mCharas.push_back(chara);
        chara->fn_8015A184();
    }
}

inline void ChaseManager::RemoveMarker_unk() {
    MiniMapTask* minimap = GetMiniMap_unk();
    if (minimap != 0 && mMarker >= 0) {
        minimap->fn_804AAD54(mMarker);
    }
    mMarker = -1;
}

inline void ChaseManager::AddMarker_unk() {
    MiniMapTask* minimap = GetMiniMap_unk();
    if (minimap != 0 && mGoalId > 0) {
        mMarker = minimap->fn_804AABA8(mGoal, atn::Color(1.0f, 0.7843138f, 0.0f, 1.0f), 1.0f);
    }
}

// inferred: goal table of the field (name invented)
static inline GameScene* GoalTable_unk() {
    return lbl_8087F430->m10D8;
}

// inferred: the goal table read through an inline (GoalTable_unk) gives the registers of the search loop
void ChaseManager::fn_80183618(int id) {
    RemoveMarker_unk();
    gs::WarpPoint* goal = GoalTable_unk()->FindPlace_unk(id);
    if (goal != 0) {
        mGoalId = id;
        mGoal = goal->mPos;
        if (mShowGoal != 0) {
            AddMarker_unk();
        }
    } else {
        mGoalId = 0;
    }
}

void ChaseManager::fn_80183774(int show) {
    mShowGoal = show;
    if (show != 0 && mGoalId > 0) {
        AddMarker_unk();
    } else {
        RemoveMarker_unk();
    }
}

CharaTask* ChaseManager::fn_80183860(const atn::Vector3* pos) {
    if (mCaught != 0) {
        return mCaught;
    }
    float best = 1.0e10f;
    CharaTask* ret = 0;
    for (unsigned int i = 0; i < mCharas.mSize; i++) {
        CharaTask* chara = mCharas.mData[i];
        atn::Vector3 d(pos->x - chara->mPos.x, pos->y - chara->mPos.y, pos->z - chara->mPos.z);
        float dist = PSVECSquareMag(&d);
        if (dist < best) {
            ret = chara;
            best = dist;
        }
    }
    return ret;
}

void ChaseManager::fn_80183930() {
    if (mState != 0) {
        mState = 3;
    }
}

// inferred: second half of fn_801826E0 (the characters stop and the sound goes back); name invented
static inline void StopCharas_unk(ChaseManager* self) {
    self->mFrames = 0;
    for (unsigned int i = 0; i < self->mCharas.mSize; i++) {
        if (self->mCharas.mData[i] != (CharaTask*)lbl_8087F8A0->mHead) {
            self->mCharas.mData[i]->fn_8015A184();
        }
    }
    if (lbl_8087F418 != 0) {
        lbl_8087F418->fn_80360780(0, 8, 0x3C);
    }
}

// inferred: values of mState (names invented)
enum ChaseState_unk {
    CHASE_IDLE_UNK,
    CHASE_ON_UNK
};

// inferred: body of fn_80182874 with the state in a local of the enum (0 goes to r0 and 1 to r4 here, the other
// way round in fn_80182874 and fn_801826E0: 0x80183970); name invented
static inline void Release_unk(ChaseManager* self) {
    self->mCatcher = 0;
    self->mCaught = 0;
    ChaseState_unk state = CHASE_ON_UNK;
    self->mState = state;
    self->mGuards.mSize = 0;
}

void ChaseManager::fn_80183948() {
    if (GetState_unk() != 0) {
        Release_unk(this);
        StopCharas_unk(this);
    }
}
