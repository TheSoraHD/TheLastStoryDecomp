// inferred: controls of the characters stuck, thrust, held or thrown by enemies (vtables
// 0x8077DE00-0x8077ED00, RTTI names in .data). The classes are declared in .dol order in
// chr/ControlStickByQuark.h (their implicit destructors are emitted at the end of the file).
#include "db/CharaIdTable_unk.h"
#include "chr/ControlStickByQuark.h"
#include "game/PopupTask.h"
#include "game/GameVoice.h"
#include "game/CharaTask.h"
#include "game/EnemyQuarkStand.h"
#include "game/EnemyManager.h"
#include "game/Em302Kraken.h"
#include "atn/Memory.h"
#include "game/GameUI.h"
#include "game/GimmickCommon.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlDamage.h"
#include "chr/FuncPair_unk.h"
#include <boost/bind.hpp>
#include "math/VecAssign_unk.h"
#include "atn/ColliBase.h"
#include "game/BattleTask.h"
#include "game/GameTask.h"
#include "game/DamageResult_unk.h"
#include "game/GameConfig_unk.h"




// inferred: weak copy 0x80116BAC
inline Input_unk* GameConfig_unk::fn_80116BAC() {
    return &mInput;
}

// inferred: starts a shake of the field camera (GameCamera::mShake, name invented); the frame keeps its parity
static inline void Shake_unk(GameTask* task, int time, float a, float b) {
    CameraShake_unk& shake = task->mCamera.mShake;
    shake.mFrame %= 2;
    shake.mLength = time;
    shake.mWidth = a;
    shake.mHeight = b;
}
// inferred: the field task (lbl_8087F430); the thrust uses GameCamera::m834 (character followed),
// m958 (zoom), m95C and m960 (eye offset kept during the thrust)
extern "C" GameTask* lbl_8087F430;
extern "C" int rand();
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
class BattleTask;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: bullet data by id
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
extern "C" int fn_8004ED34(void* colli, atn::ColliResult_unk* result, const atn::Vector3* from, const atn::Vector3* to,
                           unsigned int mask, void* ignore, int arg7);
extern "C" int fn_8004D388(void* world, atn::ColliResult_unk* result, CharaTask::Sphere_unk* sphere, atn::Vector3* move,
                           unsigned int mask, void* ignore, int arg, float radius); // inferred: sweep test
// inferred: the damage computation (game/DamageCalc_unk.h, with the record above)
struct DamageParam_unk;
extern "C" DamageParam_unk lbl_807C6B90;
extern "C" int fn_8003EA3C(DamageResult_unk* result, HitInfo_unk* data, CharaTask* attacker, CharaTask* target,
                           unsigned int flags, const DamageParam_unk* param, const atn::Vector3* pos,
                           const atn::Vector3* rot);
extern "C" int swprintf(wchar_t* buf, unsigned long size, const wchar_t* format, ...);
// inferred: start yaw of the climb (a zero float in .sdata in the original, only read here); MWCC only keeps
// it in .sdata with explicit_zero_data (approved exception, only around the zero definition; without it the
// variable goes to .sbss)
#pragma push
#pragma explicit_zero_data on
float lbl_8087DA00 = 0.0f;
#pragma pop

extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button pressed

// inferred: HUD hint request (as ZanUIHint_unk of game/Em201ZanGurgFinal.cpp)
struct ThrustHint_unk : public GameUIElem1C_unk {
    ThrustHint_unk(int a, int b, int c) {
        m08 = c;
        m0C = 0;
        m10 = 0;
        m14 = 0;
        m00 = a;
        m04 = b;
        m18 = 1;
    }
};

// inferred: game state (lbl_8087F490 of chr/ControlAttackBase.cpp): m3A4 is the time scale
// inferred: slow motion settings (names invented)
struct SlowParam_unk {
    SlowParam_unk() {}
    int m00;
    int m04;
    float m08;
    float m0C;
    int m10;
    int m14;
    float m18;
    float m1C;
};
struct Slow_unk {
    Slow_unk(int on, const SlowParam_unk& param) : mParam(param) { mOn = on; }
    int mOn;
    SlowParam_unk mParam;
};
struct GameState_unk {
    unsigned char m000[0x240];
    // inferred: turns the slow motion on with the parameters of `s` (only the flag is stored; name
    // invented)
    void Start_unk(const Slow_unk& s) { mSlow.mOn = s.mOn; }
    void Set_unk(const Slow_unk& s) {
        mSlow.mOn = s.mOn;
        mSlow.mParam = s.mParam;
    }
    Slow_unk mSlow; // 0x240
    unsigned char m264[0x3A4 - 0x264];
    float m3A4;     // inferred: time scale
};
extern "C" GameState_unk* lbl_8087EFA8;

namespace atn {
class EffectManager;
}
struct Color4f_unk {
    Color4f_unk() {}
    Color4f_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80239DAC(atn::EffectManager* mgr, void* owner, int id, int arg); // inferred: stops an effect
extern "C" atn::EfpFile* fn_800EFBC4(int id); // inferred: battle effect of row `id`
extern "C" void fn_8023A8B4(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, void* node,
                            const atn::Vector3& pos, const atn::Vector3& rot, const Color4f_unk& color, int arg7,
                            int arg8, int arg9, float scale);

// inferred: plays an effect on a model (name invented)
static inline void PlayEfp_unk(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model) {
    atn::Vector3 pos;
    atn::Vector3 rot;
    Color4f_unk color;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    fn_8023A8B4(mgr, efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: special sword attack held by chr::ControlStickSwordSp (class unknown)
struct SwordEffect_unk {
    unsigned char m00[0x04];
    int mId; // 0x04: inferred: battle effect row
};
struct SwordParam_unk {
    SwordParam_unk() {}
    float m00;
    int m04;
    int m08;
    SwordEffect_unk* mEffect; // 0x0C
    int m10;
    float m14;
    float m18;
};
class SwordAttack_unk {
public:
    virtual void vf08();
    virtual void vf0C(int a, int b);
    unsigned char m04[0x5C - 0x04];
    SwordParam_unk mParam; // 0x5C
};
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: weak copy 0x8013C38C (address of the position), inlined here
inline atn::Vector3* CharaTask::fn_8013C38C() {
    return &mPos;
}

namespace chr {

// inferred: a + (b - a) * t (name invented, as in chr/ControlLadder.cpp)
static inline atn::Vector3 LerpTo_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

// inferred: m = m * translation(v) (name invented, as in gmk/Chain.cpp)
static inline void TranslateMtx_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    Mtx r;
    Mtx t;
    PSMTXTrans(t, v.x, v.y, v.z);
    PSMTXConcat(m.m, t, r);
    __MtxCopy(m.m, r);
}

static inline void TranslateXYZ_unk(atn::Matrix3x4& m, float x, float y, float z) {
    TranslateMtx_unk(m, atn::Vector3(x, y, z));
}

// inferred: frame of track 0 (name invented)
// inferred: the controlled character read again at each use (name invented)
static inline CharaTask* Owner_unk(const ControlBase* self) {
    return self->mChara;
}

static inline float Frame_unk(Motion_unk* m) {
    return m->mTracks[0].m08;
}

// inferred: fires `hit` from `pos` (name invented)
static inline void ShootHit_unk(BattleTask* mgr, CharaTask* chara, HitInfo_unk* hit, const atn::Vector3& pos,
                                const atn::Vector3* rot) {
    mgr->fn_800FAB80(chara, hit, mgr->fn_800F8548(), &pos, rot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: fires the bullet `id` from `pos` (name invented)
static inline void ShootFrom_unk(BattleTask* mgr, CharaTask* chara, int id, int arg, const atn::Vector3& pos,
                                 const atn::Vector3* rot) {
    mgr->fn_800FAB80(chara, fn_80219E6C(id), arg, &pos, rot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: fires the bullet `id` from `pos` (name invented)
static inline void ShootIdFrom_unk(BattleTask* mgr, CharaTask* chara, int id, const atn::Vector3& pos,
                                   const atn::Vector3* rot) {
    mgr->fn_800FAB80(chara, fn_80219E6C(id), mgr->fn_800F8548(), &pos, rot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: fires the bullet `id` from a character (name invented)
static inline void Shoot_unk(BattleTask* mgr, CharaTask* chara, int id, const atn::Vector3* pos,
                             const atn::Vector3* rot) {
    mgr->fn_800FAB80(chara, fn_80219E6C(id), mgr->fn_800F8548(), pos, rot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: front of a character (z axis turned by its yaw; name invented)
static inline atn::Vector3 Front_unk(CharaTask* chara) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', chara->mRot.y);
    PSMTXMultVec(m.m, &v, &v);
    return v;
}

// inferred: -v by value (name invented)
static inline atn::Vector3 Neg_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: a x b by value (name invented, as in chr/ControlChaseCaught.cpp)
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}

// inferred: matrix the character follows (CharaTask::mF1C holds its address; name invented)
static inline atn::Matrix3x4* FollowMtx_unk(CharaTask* chara) {
    return (atn::Matrix3x4*)chara->mF1C;
}

ControlStickByQuark::ControlStickByQuark(Chara_unk* chara, int quark)
    : ControlBase(chara), mQuark((EnemyQuarkStand*)quark), mDone(false), mStuck(false), mReleased(false),
      mCount(30) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x53);
}

// inferred: state test of a character; through an inline the three tests of vf0C are not merged into a
// range check (the original has three cmpwi/beq)
static inline bool StateIs_unk(const Chara_unk* c, int s) {
    return c->m58C == s;
}

int ControlStickByQuark::vf0C() {
    EnemyQuarkStand* quark = mQuark;
    int ret = 0;
    Motion_unk* m = &mChara->mMotion;
    if (mStuck) {
        m->mTracks[0].m0C = m->mTracks[0].m08 < 60.0f ? 0.5f : 1.0f;
        if (mReleased) {
            float frame = m->mTracks[0].m08;
            if (frame >= m->fn_80097D7C(0)) {
                ret = 1;
            }
        } else {
            if (mChara->mType == 0) {
                lbl_8087F490->m728 = 1;
                if (lbl_8087F0A8->mInput.fn_8012476C(0x22) && --mCount <= 0) {
                    mDone = true;
                }
            }
            if (mDone && m->mTracks[0].m08 >= 86.0f) {
                quark->m17EC = 1;
                ret = 1;
            }
            if (!mDone && m->mTracks[0].m08 >= 88.0f) {
                mReleased = true;
                mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
                mChara->mRot = Neg_unk(Front_unk(mQuark)).ToRotation_unk();
                mChara->mF1C = 0;
            }
        }
    }
    if (StateIs_unk(quark, 0xE) || StateIs_unk(quark, 0xF) || StateIs_unk(quark, 0x10)) {
        ret = 1;
    }
    if (mChara->mF1C) {
        mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
    }
    if (ret && mChara->mF1C) {
        mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
        mChara->mRot = Neg_unk(Front_unk(mQuark)).ToRotation_unk();
        mChara->mF1C = 0;
    }
    return ret;
}

// inferred: the character is stuck on the right arm of the quark (called by EnemyQuarkStand)
void ControlStickByQuark::fn_80192FB4() {
    mStuck = true;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x217, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    m->mTracks[0].m08 = 28.0f;
    mChara->mF1C = (int)mQuark->mMotion.GetNodeMtx_unk("rightwepoint");
}


boost::function<void()> ControlStickByQuark::vf10() const {
    if (mDone) {
        EnemyQuarkStand* quark = mQuark;
        atn::Vector3 dir = quark->mPos - mChara->mPos;
        dir.y = 0.0f;
        dir.Normalize_unk();
        if (quark->m17F0 == 0) {
            atn::VecAssign_unk(dir, Cross_unk(dir, atn::Vector3(0.0f, -1.0f, 0.0f)));
        } else {
            atn::VecAssign_unk(dir, Cross_unk(dir, atn::Vector3(0.0f, 1.0f, 0.0f)));
        }
        return boost::bind(&CharaTask::fn_80155790, (CharaTask*)mChara, dir);
    }
    return boost::bind(&CharaTask::fn_8015ECC4, (CharaTask*)mChara);
}

void ControlStickByQuark::vf1C() {
    mChara->mF1C = 0;
}

// inferred: keeps the offset of the eye from the target (name invented)
static inline void SaveEyeOffset_unk(GameTask* t) {
    t->mCamera.m960 = t->mCamera.mCamera.mPos - t->mCamera.mCamera.mTarget;
}

// NONMATCHING: 94.7% - float registers shifted by one and r3/r9 around the eye offset (SaveEyeOffset_unk
// gives its stack slot)
// inferred: thrust at `other` from the offset `offset` (turned by its yaw) in 24 frames
ControlThrust::ControlThrust(Chara_unk* chara, Chara_unk* other, atn::Vector3 offset, int b)
    : ControlBase(chara), mOther(other), m1C(b), m20(0), m24(0) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x4B);
    float yaw = other->mRot.y;
    atn::Vector3 pos = offset;
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', yaw);
    PSMTXMultVec(m.m, &pos, &pos);
    pos += other->mPos;
    m14 = (3.1415927f + yaw - mChara->mRot.y) / 24.0f;
    SaveEyeOffset_unk(lbl_8087F430);
    mStep = atn::Vector3(pos - mChara->mPos) * (1.0f / 24.0f);
    Motion_unk* mo = &mChara->mMotion;
    mo->m34C = 1;
    mo->mTracks[0].m20 = 1.0f;
    mo->fn_80097C08(0, 0x20B, 0, 0, 1, 0.0f, 0.1f);
    mo->mTracks[0].m0C = 1.0f;
    if (lbl_8087F498 != 0 && rand() % 2 == 0) {
        lbl_8087F498->fn_803EA77C(mChara, 0x20, 0, 1.0f, 10.0f);
    }
}

// NONMATCHING: 98.2% - volatile registers of the slow motion block (cam/lbl_8087EFA8 in r7/r8 and the 1
// in r0 in the original) and of the sound call
// inferred: forward, hold and back phases of the thrust; the player can push again (button 4) for
// a second thrust while the enemy is down
static inline void ThrustShoot_unk(ControlBase* self, const atn::Vector3* pos, const atn::Vector3* rot) {
    BattleTask* mgr = lbl_8087F048;
    mgr->fn_800FAB80(self->mChara, fn_80219E6C(0xCC), mgr->fn_800F8548(), pos, rot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

int ControlThrust::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    atn::Vector3 pos = mChara->mPos;
    atn::Vector3 rot = mChara->mRot;
    if (m24) {
        if (m1C && m20 < 2 && mOther && mOther->CanAct_unk() && lbl_8087F490) {
            lbl_8087F490->m764 = ThrustHint_unk(6, 0x10, -1);
        }
        if (m->mTracks[0].m08 <= 42.0f) {
            m->mTracks[0].m0C = 1.0f;
            m24 = 0;
        }
    } else if (m->mTracks[0].m08 >= 0.0f && m->mTracks[0].m08 < 24.0f) {
        lbl_8087F430->mCamera.m958 = m->mTracks[0].m08 / 24.0f;
        pos += mStep;
        rot.y += m14;
    } else if (Frame_unk(m) >= m->fn_80097D7C(0) - 24.0f && Frame_unk(m) <= m->fn_80097D7C(0)) {
        lbl_8087F430->mCamera.m958 = (m->fn_80097D7C(0) - Frame_unk(m)) / 24.0f;
        pos.x -= mStep.x * 1.1f;
        pos.y -= mStep.y;
        pos.z -= mStep.z * 1.1f;
        rot.y -= m14;
    } else {
        lbl_8087F430->mCamera.m958 = 1.0f;
        if (m->mTracks[0].m08 > 54.0f && m->mTracks[0].m08 <= 55.0f) {
            ThrustShoot_unk(this, &mChara->mPos, &mChara->mRot);
            Shake_unk(lbl_8087F430, 10, 0.3f, 0.3f);
            if (m20 >= 1) {
                CharaTask* c = mChara;
                fn_800C344C("SE_SP009_002", &c->mPos, 0, -1, 1.5f);
            }
        }
        bool hint = CanRepeat_unk() && mOther->CanAct_unk();
        // inferred: with hint false the original also skips the button 4 block (logic fix for the port)
        if (hint) {
            if (m->mTracks[0].m08 > 42.0f && m->mTracks[0].m08 <= 75.0f && hint && lbl_8087F490) {
                lbl_8087F490->m764 = ThrustHint_unk(6, 0x10, -1);
            }
            if (m->mTracks[0].m08 > 55.0f && m->mTracks[0].m08 <= 75.0f && fn_800A555C(lbl_8087EF70, 0, 4)) {
                m24 = 1;
                m20++;
                m->mTracks[0].m0C = -1.5f;
                fn_800C31F4("SE_UICOM_011", 0, -1, 1.0f);
                if (lbl_8087F490) {
                    lbl_8087F490->fn_803E3384();
                }
            }
        }
        if (mOther && (mOther->mStatus.m0C & 0x20) == 0x20) {
            GameTask* cam = lbl_8087F430;
            if (m->mTracks[0].m08 > 42.0f && m->mTracks[0].m08 <= 75.0f) {
                lbl_8087EFA8->Start_unk(Slow_unk(1, lbl_8087EFA8->mSlow.mParam));
                lbl_8087EFA8->m3A4 = 0.4f;
                cam->mCamera.m834 = mChara;
                cam->mCamera.m95C = 0.3f * ((m->mTracks[0].m08 - 42.0f) / 35.0f) + 1.0f;
            } else {
                lbl_8087EFA8->Set_unk(Slow_unk(0, lbl_8087EFA8->mSlow.mParam));
                lbl_8087EFA8->m3A4 = 1.0f;
                cam->mCamera.m834 = 0;
                cam->mCamera.m95C = 1.0f;
            }
        }
    }
    CharaTask* c = mChara;
    c->mPos = pos;
    mChara->mRot = rot;
    float frame = m->mTracks[0].m08;
    return frame >= m->fn_80097D7C(0);
}

// inferred: point of the thrust above the crab (name invented; the offset stays out of the stack)
static inline atn::Vector3 CrabTarget_unk(const Chara_unk* crab) {
    atn::Vector3 t(0.0f, -20.451f, 0.0f);
    t += crab->mPos;
    return t;
}

// NONMATCHING: 89% - the original keeps the offset vector out of the stack (frame 0x170)
// inferred: thrust at a crab (control id 0x4C); faces the crab
ControlThrustForCrab::ControlThrustForCrab(Chara_unk* chara, Chara_unk* crab) : ControlBase(chara) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x4C);
    atn::Vector3 target = CrabTarget_unk(crab);
    mStep = atn::Vector3(target - mChara->mPos) * 0.025f * 1.5f;
    mBack = atn::Vector3(mChara->mPos - target) * 0.04f;
    atn::Vector3 rot = mChara->mRot;
    rot.y = (target - mChara->mPos).ToRotation_unk().y;
    mChara->mRot = rot;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x20E, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.5f;
    if (lbl_8087F498 != 0 && rand() % 2 == 0) {
        lbl_8087F498->fn_803EA77C(mChara, 0x20, 0, 1.0f, 10.0f);
    }
}

// inferred: bullet of the thrust at the crab; through an inline the bullet manager gets r31 as in the
// original
static inline void CrabShoot_unk(ControlBase* self) {
    CharaTask* c = self->mChara;
    BattleTask* mgr = lbl_8087F048;
    mgr->fn_800FAB80(self->mChara, fn_80219E6C(0xD1), 1000, &c->mPos, &c->mRot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

int ControlThrustForCrab::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    atn::Vector3 pos = mChara->mPos;
    if (m->mTracks[0].m08 >= 0.0f && m->mTracks[0].m08 < 40.0f) {
        m->mTracks[0].m0C = 1.5f;
        pos += mStep;
    } else if (Frame_unk(m) >= m->fn_80097D7C(0) - 25.0f && Frame_unk(m) <= m->fn_80097D7C(0)) {
        m->mTracks[0].m0C = 1.0f;
        pos += mBack;
    } else {
        m->mTracks[0].m0C = 1.0f;
    }
    mChara->mPos = pos;
    if (m->mTracks[0].m08 >= 41.0f && m->mTracks[0].m08 < 43.0f) {
        CrabShoot_unk(this);
        Shake_unk(lbl_8087F430, 10, 0.3f, 0.3f);
    }
    return Frame_unk(m) >= m->fn_80097D7C(0);
}

// NONMATCHING: 97.5% - scheduling of the copy of `target` (the original reloads target.x/z for dir)
// inferred: thrust at a kraken from `target`; the effect is played for the kraken of kind 0x1E
ControlThrustForKraken::ControlThrustForKraken(Chara_unk* chara, int kraken, atn::Vector3 target)
    : ControlBase(chara) {
    Em302Kraken* k = (Em302Kraken*)kraken;
    chara->m58C = 0;
    mChara->SetControlId_unk(0x4D);
    if (k->m60->m24 == 0x1E) {
        PlayEfp_unk(lbl_8087F3C0, &k->m15F4, (atn::Model*)mChara->m648->m010);
    }
    mTarget = target;
    mTarget.y = 70.0f + k->mPos.y;
    mFrom = k->mPos;
    mFrom.y = 70.0f + k->mPos.y;
    atn::Vector3 dir = mTarget - mFrom;
    dir.y = 0.0f;
    dir.Normalize_unk();
    mDest = mFrom + dir * 30.0f;
    mDir = dir;
    mDir2 = dir;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x20D, 0, 1, 1, 1.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    m->mTracks[0].m08 = 23.0f;
    if (lbl_8087F498 != 0) {
        lbl_8087F498->fn_803EA77C(mChara, 0x20, 0, 1.0f, 10.0f);
    }
}

// inferred: bullet of the thrust at the kraken from the weapon node; the rotation is the last argument
// (evaluated first: the original takes &mRot before the node lookup) and the manager is read inside
static inline void KrakenShoot_unk(ControlBase* self, const atn::Vector3& pos, const atn::Vector3* r) {
    BattleTask* mgr = lbl_8087F048;
    mgr->fn_800FAB80(self->mChara, fn_80219E6C(0xD5), 1000, &pos, r, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: swings the weapon around the kraken and thrusts it (frames 23-62), holds it, then pulls
// back (frames 112-153); the bullet is fired from the weapon node at frame 48
int ControlThrustForKraken::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    atn::Vector3 pos = mChara->mPos;
    atn::Vector3 rot = mChara->mRot;
    if (m->mTracks[0].m08 > 23.0f && m->mTracks[0].m08 <= 62.0f) {
        mChara->mF1C = 0;
        float t = (Frame_unk(m) - 23.0f) / 39.0f;
        pos = LerpTo_unk(mTarget - mDir2 * 45.0f, mFrom, t);
        rot = LerpTo_unk(mDir, mDir2, t);
        rot.RotZ_unk();
    } else if (m->mTracks[0].m08 > 62.0f && m->mTracks[0].m08 <= 112.0f) {
        pos = mFrom;
    } else if (m->mTracks[0].m08 > 112.0f && m->mTracks[0].m08 <= 153.0f) {
        float t = (m->mTracks[0].m08 - 112.0f) / 41.0f;
        atn::VecAssign_unk(pos, LerpTo_unk(mFrom, mDest, t));
    }
    CharaTask* c = mChara;
    c->mPos = pos;
    mChara->mRot = rot;
    if (m->mTracks[0].m08 >= 48.0f && m->mTracks[0].m08 < 50.0f) {
        KrakenShoot_unk(this, ((atn::Matrix3x4*)m->GetNodeMtx_unk("rightwepoint"))->GetTrans_unk(), &mChara->mRot);
    }
    return Frame_unk(m) >= m->fn_80097D7C(0);
}

atn::Vector3 ControlThrustForKraken::vf14() const {
    return mFrom + (mFrom - mTarget).GetNormalize() * 30.0f;
}

// inferred: thrust motions (names invented); enum constants keep the choice as a branch (int
// constants differing by one become branchless arithmetic)
enum {
    kThrustMotion215_unk = 0x215,
    kThrustMotion216_unk = 0x216,
};

// inferred: thrust at a standing quark (control id 0x89); `kind` 2 thrusts from 30 units further
ControlThrustForQuarkStand::ControlThrustForQuarkStand(Chara_unk* chara, Chara_unk* quark, int kind)
    : ControlBase(chara), mQuark(quark), mKind(kind), m28(0) {
    chara->SetControlId_unk(0x89);
    Motion_unk* m = &mChara->mMotion;
    int motion = mKind == 2 ? kThrustMotion216_unk : kThrustMotion215_unk;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, motion, 0, 0, 1, 1.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    mStart = mChara->mPos;
    mTarget = quark->mPos;
    if (mKind == 2) {
        atn::Vector3 dir(mStart.x - mTarget.x, 0.0f, mStart.z - mTarget.z);
        dir.Normalize_unk();
        mChara->mRot = dir.ToRotation_unk();
        mTarget += dir * 30.0f;
    } else {
        atn::Vector3 dir(mStart.x - mTarget.x, 0.0f, mStart.z - mTarget.z);
        dir.Normalize_unk();
        mChara->mRot = dir.ToRotation_unk();
    }
    mFront = Front_unk(mChara);
}

// inferred: bullet of a thrust with the hit data `hit` from the node `node` (the position goes to the caller's
// `pos`, the manager and the rotation are read inside: stack slot and saved registers of the original)
static inline void StandShoot_unk(ControlBase* self, atn::Vector3& pos, const atn::Matrix3x4* node,
                                  HitInfo_unk* hit) {
    pos.Set_unk(node->m[0][3], node->m[1][3], node->m[2][3]);
    BattleTask* mgr = lbl_8087F048;
    const atn::Vector3* r = &self->mChara->mRot;
    mgr->fn_800FAB80(self->mChara, hit, mgr->fn_800F8548(), &pos, r, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

int ControlThrustForQuarkStand::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    float frame = m->mTracks[0].m08;
    if (frame <= 20.0001f) {
        if (mKind != 2) {
            atn::Vector3 pos = LerpTo_unk(mStart, mTarget, Frame_unk(m) / 20.0f);
            mChara->mPos = pos;
        } else {
            atn::Vector3 pos = mTarget;
            mChara->mPos = pos;
        }
        lbl_8087EFA8->mSlow.mOn = 1;
    } else if (mKind == 2) {
        lbl_8087EFA8->mSlow.mOn = !(frame >= 180.0f);
        if (m->mTracks[0].m08 >= 120.0f && m->mTracks[0].m08 < 165.0f) {
            float scale = lbl_8087EFA8->m3A4 - 0.05f;
            lbl_8087EFA8->m3A4 = 0.3f > scale ? 0.3f : scale;
            if (m28 == 0 && m->mTracks[0].m08 >= 130.0f) {
                m28 = 1;
            }
        } else {
            lbl_8087EFA8->m3A4 = 1.0f;
        }
    } else if (frame <= 26.0001f) {
    } else if (frame <= 60.0001f) {
        lbl_8087EFA8->mSlow.mOn = 0;
        lbl_8087EFA8->m3A4 = 1.0f;
        if (m28 == 0 && m->mTracks[0].m08 > 55.0f) {
            m28 = 1;
            mChara->fn_8016DA4C();
            atn::Vector3 from;
            StandShoot_unk(this, from, (atn::Matrix3x4*)m->GetNodeMtx_unk("rightwepoint"), mChara->m638);
        }
    } else if (frame > 90.0001f) {
        atn::Vector3 pos = mChara->mPos;
        pos += mFront * 1.8333334f;
        mChara->mPos = pos;
        atn::Vector3 rot = mChara->mRot;
        rot.y = atn::WrapAngle_unk(rot.y + 3.1415927f / (m->fn_80097D7C(0) - 90.0f));
        CharaTask* c = mChara;
        c->mRot = rot;
    }
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        mChara->m570 = 0.0f;
        mChara->m574 = lbl_807C7030;
        return 1;
    }
    return 0;
}

void ControlThrustForQuarkStand::vf1C() {
    lbl_8087EFA8->m3A4 = 1.0f;
    lbl_8087EFA8->mSlow.mOn = 0;
}

// inferred: thrust at the neck of a ghoul (control id 0x51)
ControlThrustForGhoul::ControlThrustForGhoul(Chara_unk* chara, Chara_unk* other, const char* name)
    : ControlBase(chara), mOther(other), m34(15.0f), m38(false), m39(false) {
    chara->SetControlId_unk(0x51);
    mStart = mChara->mPos;
    mTarget = mOther->mPos;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x20A, 0, 0, 1, 1.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    atn::Vector3 dir(mTarget.x - mStart.x, 0.0f, mTarget.z - mStart.z);
    mChara->mRot = dir.ToRotationZ_unk();
    m10 = mStart;
}

// inferred: turns `v` around the y axis (name invented)
static inline void RotY_unk(atn::Vector3& v, float rad) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'y', rad);
    PSMTXMultVec(m.m, &v, &v);
}

// NONMATCHING: 99.5% - saved registers of the bullet call (hit r27, manager r29, rotation r28 in the
// original), f4/f5 of m34 and stack slots of the third phase
// inferred: the thrust (frames 0-15), the hit (15-65) and the step back (65-80); the back
// point is moved aside when a wall is behind the character
int ControlThrustForGhoul::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    m34 -= m->mTracks[0].m0C * lbl_8087EFA8->m3A4;
    float frame = m->mTracks[0].m08;
    if (frame <= 15.0001f) {
        float scale = lbl_8087EFA8->m3A4 - 0.05f;
        lbl_8087EFA8->m3A4 = 0.5f > scale ? 0.5f : scale;
        lbl_8087EFA8->mSlow.mOn = 1;
        float t = m->mTracks[0].m08 / 15.0f;
        atn::Vector3 target = mOther->mPos;
        atn::Vector3 pos = LerpTo_unk(mStart, target, t);
        mChara->mPos = pos;
        m10 = pos;
        m10.y += 20.0f * t;
    } else if (frame <= 65.0001f) {
        lbl_8087EFA8->mSlow.mOn = 0;
        lbl_8087EFA8->m3A4 = 1.0f;
        if (!m38 && m->mTracks[0].m08 > 30.0f) {
            m38 = true;
            mChara->fn_8016DA4C();
            HitInfo_unk* hit = mChara->m638;
            atn::Matrix3x4* node = (atn::Matrix3x4*)m->GetNodeMtx_unk("rightwepoint");
            atn::Vector3 pos = node->GetTrans_unk();
            BattleTask* mgr = lbl_8087F048;
            const atn::Vector3* r = &mChara->mRot;
            mgr->fn_800FAB80(mChara, hit, mgr->fn_800F8548(), &pos, r, 0, 0x1E, -1, -1, 0.0f, 1.0f);
            Shake_unk(lbl_8087F430, 6, 0.0f, 2.0f);
        }
        m10 = mChara->mPos;
        m10.y += 20.0f;
    } else if (frame <= 80.0001f) {
        if (!m39) {
            atn::Vector3 back = Front_unk(mChara) * -25.0f;
            mTarget = Owner_unk(this)->mPos + back;
            atn::Vector3 from = mChara->mPos;
            from.y += 10.0f;
            atn::Vector3 to = from + back;
            atn::ColliResult_unk result;
            if (fn_8004ED34(lbl_8087EE98, &result, &from, &to, 0x80000000, 0, 0)) {
                back = Front_unk(mChara) * -25.0f;
                atn::Matrix3x4 rl;
                PSMTXRotRad(rl.m, 'y', 0.9424779f);
                PSMTXMultVec(rl.m, &back, &back);
                mTarget = Owner_unk(this)->mPos + back;
                to = from + back;
                if (fn_8004ED34(lbl_8087EE98, &result, &from, &to, 0x80000000, 0, 0)) {
                    back = Front_unk(mChara) * -25.0f;
                    atn::Matrix3x4 rr;
                    PSMTXRotRad(rr.m, 'y', -0.9424779f);
                    PSMTXMultVec(rr.m, &back, &back);
                    mTarget = Owner_unk(this)->mPos + back;
                    to = from + back;
                    if (fn_8004ED34(lbl_8087EE98, &result, &from, &to, 0x80000000, 0, 0)) {
                        back = Front_unk(mChara) * -20.0f;
                        mTarget = Owner_unk(this)->mPos + back;
                    }
                }
            }
            from = mTarget;
            from.y += 10.0f;
            to = mTarget;
            to.y -= 10.0f;
            if (fn_8004ED34(lbl_8087EE98, &result, &from, &to, 0x80000000, 0, 0)) {
                mTarget = result.m04;
            }
            mStart = mChara->mPos;
            m39 = true;
        }
        float t = 1.0f - (m->mTracks[0].m08 - 65.0f) / 15.0f;
        Owner_unk(this)->mPos = LerpTo_unk(mTarget, mStart, t);
        m10 = LerpTo_unk(Owner_unk(this)->mPos, mOther->mPos, t);
        m10.y += 20.0f * t;
    } else {
        m10 = mChara->mPos;
    }
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        mChara->m570 = 0.0f;
        mChara->m574 = lbl_807C7030;
        return 1;
    }
    return 0;
}

atn::Vector3 ControlThrustForGhoul::vf14() const {
    return m10;
}

void ControlThrustForGhoul::vf40() {
}

void ControlThrustForGhoul::vf1C() {
    lbl_8087EFA8->m3A4 = 1.0f;
    lbl_8087EFA8->mSlow.mOn = 0;
}

// inferred: thrust at a cocoon (control id 0x4F), facing it
ControlThrustForCocoon::ControlThrustForCocoon(Chara_unk* chara, Chara_unk* cocoon, int a)
    : ControlBase(chara), mCocoon(cocoon), m28(a), m2C(false) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x4F);
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x212, 0, 1, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    mYaw = atn::WrapAngle_unk(3.1415927f + cocoon->mRot.y);
    mTarget = cocoon->mPos;
    mStart = mChara->mPos;
}

// inferred: bullet of the thrust at the cocoon (as KrakenShoot_unk, with the bullet kind m28)
static inline void CocoonShoot_unk(ControlThrustForCocoon* self, const atn::Vector3& pos, const atn::Vector3* r) {
    BattleTask* mgr = lbl_8087F048;
    mgr->fn_800FAB80(self->mChara, fn_80219E6C(self->m28), mgr->fn_800F8548(), &pos, r, 0, 0x1E, -1, -1, 0.0f, 1.0f);
}

// inferred: approach (frames 0-25), thrust and bullet (140), step back from frame 175

int ControlThrustForCocoon::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    atn::Vector3 pos = mChara->mPos;
    atn::Vector3 rot = mChara->mRot;
    float frame = m->mTracks[0].m08;
    if (frame < 25.0f) {
        pos = LerpTo_unk(mStart, mTarget, Frame_unk(m) / 30.0f);
        rot.y += 0.1f * atn::WrapAngle_unk(mYaw - rot.y);
    } else if (frame > 175.0f) {
        float t = (frame - 175.0f) / 50.0f;
        t = 1.0f < t ? 1.0f : t;
        atn::VecAssign_unk(pos, LerpTo_unk(mTarget, mStart, t));
    } else {
        pos = mTarget;
        rot.y = mYaw;
        lbl_8087F430->mCamera.m958 = 1.0f;
        if (!m2C && m->mTracks[0].m08 > 140.0f) {
            m2C = true;
            CocoonShoot_unk(this, ((atn::Matrix3x4*)m->GetNodeMtx_unk("rightwepoint"))->GetTrans_unk(), &mChara->mRot);
        }
    }
    rot.x = atn::WrapAngle_unk(rot.x);
    rot.y = atn::WrapAngle_unk(rot.y);
    rot.z = atn::WrapAngle_unk(rot.z);
    CharaTask* c = mChara;
    c->mPos = pos;
    mChara->mRot = rot;
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        return 1;
    }
    if ((mCocoon->mStatus.m0C & 0x20) != 0x20 && m->mTracks[0].m08 >= 240.0f) {
        return 1;
    }
    return 0;
}

ControlAbsorbed::ControlAbsorbed(Chara_unk* chara) : ControlBase(chara) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x41);
    mChara->fn_8016DA4C();
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x20C, 1, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

int ControlAbsorbed::vf0C() {
    return 0;
}

// inferred: ends with the motion of the other character
int ControlStickSword::vf0C() {
    float frame = m08->mMotion.mTracks[0].m08;
    if (frame >= m08->mMotion.fn_80097D7C(0)) {
        m08->vf44();
        return 1;
    }
    return 0;
}

// inferred: the special attack: plays its effect when the first motion ends, then a second motion
int ControlStickSwordSp::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    switch (mState) {
    case 0: {
        float frame = m->mTracks[0].m08;
        if (frame >= m->fn_80097D7C(0)) {
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->fn_80097C08(0, 0x211, 0, 0, 1, 0.0f, 0.1f);
            m->mTracks[0].m0C = 1.0f;
            SwordParam_unk param = mAttack->mParam;
            atn::EfpFile* efp = fn_800EFBC4(param.mEffect->mId);
            if (efp) {
                Color4f_unk color;
                atn::Vector3 rot;
                atn::Vector3 pos;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                color.r = 1.0f;
                color.g = 1.0f;
                color.b = 1.0f;
                color.a = 1.0f;
                fn_8023A8B4(lbl_8087F3C0, efp, (atn::Model*)m, 0, pos, rot, color, -1, -1, 1, 1.0f);
            }
            mAttack->vf0C(0, 1);
            mState = 1;
        }
        break;
    }
    case 1: {
        float frame = m->mTracks[0].m08;
        if (frame >= m->fn_80097D7C(0)) {
            mChara->vf44();
            return 1;
        }
        break;
    }
    }
    return 0;
}

bool ControlStickSwordSp::fn_80196C68() const {
    Motion_unk* m = &mChara->mMotion;
    bool ret = false;
    if (mState == 1) {
        float frame = m->mTracks[0].m08;
        if (frame >= m->fn_80097D7C(0)) {
            ret = true;
        }
    }
    return ret;
}

// inferred: guards while held by the mat (the player shakes the remote to break free)
int ControlMatHoldGuard::vf0C() {
    if ((mChara->mStatus.m0C & 0x20) == 0x20) {
        mChara->vf44();
        return 1;
    }
    Motion_unk* m = &mChara->mMotion;
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        lbl_8087EFA8->m3A4 = 1.0f;
        return 1;
    }
    if (Frame_unk(m) >= m->fn_80097D7C(0) - 8.0f) {
        float speed = m->mTracks[0].m0C - 0.1f;
        m->mTracks[0].m0C = 0.05f > speed ? 0.05f : speed;
    }
    if (mChara->mType == 0) {
        lbl_8087F490->m738 = 1;
        if (mCount > 0 && lbl_8087F0A8->mInput.fn_801231D0(0)) {
            mCount--;
        }
    }
    atn::Matrix3x4 mtx = *(atn::Matrix3x4*)mHolder;
    TranslateXYZ_unk(mtx, -5.0f, 0.0f, -9.0f);
    atn::Vector3 pos = mtx.GetTrans_unk();
    mChara->mPos = LerpTo_unk(*mChara->fn_8013C38C(), pos, 0.2f);
    mtx.m[0][3] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][3] = 0.0f;
    atn::Vector3 dir;
    dir = atn::Vector3(0.0f, 0.0f, 1.0f);
    PSMTXMultVec(mtx.m, &dir, &dir);
    mChara->mRot = dir.ToRotation_unk();
    if (mCount <= 0) {
        lbl_8087EFA8->m3A4 = 1.0f;
        return 1;
    }
    return 0;
}

// inferred: thrown backwards when broken free
boost::function<void()> ControlMatHoldGuard::vf10() const {
    if (mCount <= 0) {
        return boost::bind(&CharaTask::fn_8015DEC0, (CharaTask*)mChara, Neg_unk(Front_unk(mChara)));
    }
    return ControlBase::vf10();
}

void ControlMatHoldGuard::vf1C() {
    lbl_8087EFA8->m3A4 = 1.0f;
}

// inferred: grabbed by the holder (control id 0x6E); plays with the speed of the holder
ControlMatHoldPre::ControlMatHoldPre(Chara_unk* chara, Chara_unk* holder) : ControlBase(chara), m08(holder) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x6E);
    mChara->fn_8016DA4C();
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = m08->mMotion.mTracks[0].m0C;
    m->fn_80097C08(0, 0x21C, 0, 0, 1, 0.0f, 0.1f);
}

// inferred: turns towards the holder
int ControlMatHoldPre::vf0C() {
    mChara->mMotion.mTracks[0].m0C = m08->mMotion.mTracks[0].m0C;
    if ((mChara->mStatus.m0C & 0x20) == 0x20) {
        mChara->vf44();
        return 1;
    }
    atn::Vector3 dir = m08->mPos - mChara->mPos;
    dir.y = 0.0f;
    dir.RotZ_unk();
    atn::Vector3 rot = mChara->mRot;
    rot.y += 0.3f * atn::WrapAngle_unk(dir.y - rot.y);
    mChara->mRot = rot;
    return 0;
}

// inferred: held by the mat (control id 0x6E); the player shakes the remote 20 times to break free
ControlMatHold::ControlMatHold(Chara_unk* chara, int mtx) : ControlBase(chara), mMtx(mtx), mCount(20) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x6E);
    mChara->fn_8016DA4C();
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    Motion_unk* m = &mChara->mMotion;
    mChara->mF1C = mMtx;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    m->fn_80097C08(0, 0x21D, 1, 0, 1, 0.0f, 0.1f);
}

int ControlMatHold::vf0C() {
    if ((mChara->mStatus.m0C & 0x20) == 0x20) {
        mChara->mF1C = 0;
        mChara->vf44();
        return 1;
    }
    if (mChara->mType == 0) {
        lbl_8087F490->m738 = 1;
        if (mCount > 0 && lbl_8087F0A8->mInput.fn_801231D0(0)) {
            mCount--;
        }
    }
    if (mCount <= 0) {
        vf1C();
        return 1;
    }
    return 0;
}

// inferred: thrown backwards when broken free
boost::function<void()> ControlMatHold::vf10() const {
    if (mCount <= 0) {
        return boost::bind(&CharaTask::fn_8015DEC0, (CharaTask*)mChara, Neg_unk(Front_unk(mChara)));
    }
    return ControlBase::vf10();
}

// inferred: leaves the matrix of the mat, facing its z axis
void ControlMatHold::vf1C() {
    if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        mChara->mRot = dir.ToRotation_unk();
        mChara->fn_80144710();
    }
    mChara->mF1C = 0;
}

// inferred: released by the mat (control id 0x70)
ControlMatHoldRelease::ControlMatHoldRelease(Chara_unk* chara) : ControlBase(chara) {
    chara->SetControlId_unk(0x70);
    if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        mChara->mRot = dir.ToRotation_unk();
        mChara->fn_80144710();
    }
    mChara->mF1C = 0;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x1DE, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

// inferred: pushed backwards for the first 25 frames
int ControlMatHoldRelease::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    if (m->mTracks[0].m08 < 25.0f) {
        atn::Vector3 back = Neg_unk(Front_unk(mChara));
        mChara->SetM6B8_unk(back * 0.33f);
    }
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        return 1;
    }
    return 0;
}

// inferred: damaged by the mat (control id 0x6F)
ControlMatHoldDamage::ControlMatHoldDamage(Chara_unk* chara) : ControlBase(chara) {
    chara->SetControlId_unk(0x6F);
    if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        mChara->mRot = dir.ToRotation_unk();
        mChara->fn_80144710();
    }
    mChara->mF1C = 0;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x21E, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

// NONMATCHING: 95.6% - the saved registers differ (the original keeps the motion in r31, this in r30, the
// character in r28 and the matrix pointer in r29) and f8/f11 of the zero; the stack slots of the rotation
// temporaries are right with the Mtx locals declared x, y, z (as in game/Em309Ghoul.cpp)
// inferred: falls back for 64 frames, then takes a 10000 damage
int ControlMatHoldDamage::vf0C() {
    CharaTask* c = mChara;
    Motion_unk* m = &c->mMotion;
    if (m->mTracks[0].m08 < 64.0f) {
        int fps = lbl_8087F0A8->m030;
        atn::Vector3 move(0.0f, -98.1f / (float)(fps * fps), -0.46875f);
        atn::Matrix3x4 rot;
        Mtx rx;
        Mtx tx;
        Mtx ry;
        Mtx ty;
        Mtx rz;
        Mtx tz;
        atn::Matrix3x4* p = &rot;
        p->SetIdentity();
        if (0.0f != c->mRot.z) {
            PSMTXRotRad(rz, 'z', c->mRot.z);
            PSMTXConcat(p->m, rz, tz);
            __MtxCopy(p->m, tz);
        }
        if (0.0f != c->mRot.y) {
            PSMTXRotRad(ry, 'y', c->mRot.y);
            PSMTXConcat(p->m, ry, ty);
            __MtxCopy(p->m, ty);
        }
        if (0.0f != c->mRot.x) {
            PSMTXRotRad(rx, 'x', c->mRot.x);
            PSMTXConcat(p->m, rx, tx);
            __MtxCopy(p->m, tx);
        }
        PSMTXMultVec(rot.m, &move, &move);
        atn::ColliResult_unk result;
        CharaTask::Sphere_unk sphere = mChara->fn_80176548(mChara->mPos);
        fn_8004D388(lbl_8087EE98, &result, &sphere, &move, 0x80000000, mChara->GetColli_unk(), 0, sphere.mRadius);
        atn::Vector3 pos = result.m10;
        CharaTask* o = mChara;
        pos -= o->m5A4;
        pos.y -= sphere.mRadius;
        mChara->mPos = pos;
    }
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        DamageResult_unk damage;
        damage.mDamage = 10000;
        damage.mType = 1;
        atn::Vector3 pos = mChara->mPos;
        pos += atn::Vector3(0.0f, 15.0f, 0.0f);
        lbl_8087F048->fn_80108C10(&damage, pos, 0, mChara, 0, 0);
        mChara->vf44();
        return 1;
    }
    return 0;
}
// inferred: thrown by the mat towards `target` (control id 0x71), landing after `frames` frames
ControlThrown::ControlThrown(Chara_unk* chara, const atn::Vector3& target, int frames)
    : ControlBase(chara), mTarget(target), mFrames(frames), mCount(15), mDone(0) {
    chara->SetControlId_unk(0x71);
    mChara->fn_8016DA4C();
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    if (mChara->IsFlag5_unk() != 0) {
        mChara->mFlag5 = 0;
    }
    float inv;
    float n = (float)frames;
    inv = 1.0f / n;
    CharaTask* c = mChara;
    mVel = (mTarget - c->mPos) * inv;
    mVel.y -= 0.5f * (n * (0.5f * (-98.1f / (float)(lbl_8087F0A8->m030 *
                                                     lbl_8087F0A8->m030))));
    atn::Vector3 dir;
    dir = mTarget - mChara->mPos;
    dir.Normalize_unk();
    dir.y = 0.0f;
    mChara->mRot = dir.ToRotation_unk();
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    if (mChara->m1208) {
        m->fn_80097C08(0, 0x221, 1, 0, 1, 0.0f, 0.1f);
        mState = 0;
    } else {
        m->fn_80097C08(0, 0x220, 1, 0, 1, 0.0f, 0.1f);
        mState = 1;
    }
    if (lbl_8087F498 != 0) {
        lbl_8087F498->fn_803EA77C(mChara, 0x10, 0, 1.0f, 10.0f);
    }
}

// inferred: as CharaTask::fn_80139E9C, inlined (name invented)
static inline bool HasGimmick_unk(const CharaTask* c) {
    return c->m1208 != 0;
}

// inferred: flight, then landing (the player can shake the remote to land on his feet)
int ControlThrown::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    mChara->mPos = mChara->mPos + mVel;
    int fps = lbl_8087F0A8->m030;
    float scale = lbl_8087EFA8->m3A4;
    mVel.y += scale * (0.5f * (-98.1f / (float)(fps * fps)));
    mFrames--;
    switch (mState) {
    case 0:
        if (mFrames < 0) {
            if (HasGimmick_unk(mChara)) {
                GimmickCommon* gimmick = (GimmickCommon*)mChara->m1208;
                mChara->fn_801750FC();
                GimmickMsg_unk msg;
                msg.mType = 6;
                msg.mVec = mTarget;
                msg.m10 = 0; // inferred: stored again after the constructor in the original
                msg.m04 = 1;
                gimmick->vf40(&msg);
            }
            return 1;
        }
        break;
    case 1:
        if (mChara->mType == 0 && mCount > 0 && mFrames > 30) {
            lbl_8087F490->m728 = 1;
            if (lbl_8087F0A8->mInput.fn_8012476C(0x22)) {
                mCount--;
            }
            if (mCount <= 0) {
                mDone = 1;
            }
        }
        if (mDone && m->mTracks[0].m08 >= 30.0f) {
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->mTracks[0].m0C = 1.0f;
            m->fn_80097C08(0, 0x222, 0, 0, 1, 0.0f, 0.1f);
            mState = 2;
        }
        break;
    case 2:
        if (Frame_unk(m) >= m->fn_80097D7C(0)) {
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->mTracks[0].m0C = 1.0f;
            m->fn_80097C08(0, 0x68, 1, 0, 1, 0.0f, 0.1f);
            mState = 3;
        }
        break;
    case 3:
        if (mFrames < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

atn::Vector3 ControlThrown::vf14() const {
    return mTarget;
}

// inferred: carried away on the matrix `mtx` for `frames` frames (control id 0x72)
ControlThrownAway::ControlThrownAway(Chara_unk* chara, int mtx, int frames)
    : ControlBase(chara), mMtx(mtx), mFrames(frames) {
    chara->SetControlId_unk(0x72);
    mChara->mF1C = mMtx;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x224, 1, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

// inferred: the store goes through an inline (an inline call keeps the vtable store of the destructor)
// inferred: name invented
static inline void SetFollowMtx_unk(CharaTask* chara, int mtx) {
    chara->mF1C = mtx;
}

ControlThrownAway::~ControlThrownAway() {
    if (mChara) {
        SetFollowMtx_unk(mChara, 0);
    }
}

int ControlThrownAway::vf0C() {
    if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        dir.RotZ_unk();
        dir.x = 0.0f; // inferred: only the yaw of the matrix is kept
        dir.z = 0.0f;
        mChara->mRot = dir;
        mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
    }
    if (--mFrames < 0) {
        return 1;
    }
    return 0;
}

atn::Vector3 ControlThrownAway::vf14() const {
    atn::Vector3 pos = mChara->mPos;
    pos.y -= 10.0f;
    return pos;
}

// inferred: thrown and caught again on the matrix `mtx` (control id 0x73)
ControlThrownAvoid::ControlThrownAvoid(Chara_unk* chara, int mtx, const atn::Vector3& dir)
    : ControlBase(chara), mMtx(mtx), mDir(dir) {
    chara->SetControlId_unk(0x73);
    mChara->mF1C = mMtx;
    if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        dir.RotZ_unk();
        dir.x = 0.0f; // inferred: only the yaw of the matrix is kept
        dir.z = 0.0f;
        mChara->mRot = dir;
        mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
    }
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x223, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

// inferred: follows the matrix for 8 frames, then flies along mDir
int ControlThrownAvoid::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    if (Frame_unk(m) >= m->fn_80097D7C(0)) {
        return 1;
    }
    if (m->mTracks[0].m08 >= 8.0f) {
        mChara->mF1C = 0;
        float speed = mDir.Length_unk();
        atn::Vector3 rot = mDir.ToRotation_unk();
        mChara->fn_801426A4(&rot, speed, 1.5f);
    } else if (mChara->mF1C) {
        atn::Matrix3x4 mtx = FollowMtx_unk(mChara)->GetRotation_unk();
        atn::Vector3 dir;
        dir = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(mtx.m, &dir, &dir);
        dir.RotZ_unk();
        dir.x = 0.0f; // inferred: only the yaw of the matrix is kept
        dir.z = 0.0f;
        mChara->mRot = dir;
        mChara->mPos = FollowMtx_unk(mChara)->GetTrans_unk();
    }
    return 0;
}

// inferred: point below the feet, turned with the character
atn::Vector3 ControlThrownAvoid::vf14() const {
    atn::Vector3 v(0.0f, -5.0f, 0.5f);
    Mtx m;
    float a = mChara->mRot.y;
    PSMTXRotRad(m, 'y', a);
    PSMTXMultVec(m, &v, &v);
    v += mChara->mPos;
    return v;
}

// inferred: falls along mDir afterwards
boost::function<void()> ControlThrownAvoid::vf10() const {
    ControlDropDown* next = new ((MemoryTag)0, "", "", 0) ControlDropDown(mChara, mDir);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

// inferred: held by the skeleton king on its weapon node (control id 0x71)
ControlCaughtSkelton::ControlCaughtSkelton(Chara_unk* chara, CharaTask* holder) : ControlBase(chara), mHolder(holder) {
    chara->SetControlId_unk(0x71);
    mChara->fn_8016DA4C();
    if (mChara->mFlag31) {
        chara->fn_801539E0();
    }
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    m->fn_80097C08(0, 0x28, 1, 0, 1, 0.0f, 0.1f);
    mNode = (atn::Matrix3x4*)mHolder->mMotion.GetNodeMtx_unk("rightwepoint");
    mChara->mPos = mNode->GetTrans_unk();
}

int ControlCaughtSkelton::vf0C() {
    atn::Vector3 pos = mNode->GetTrans_unk();
    CharaTask* c = mChara;
    c->mPos = pos;
    mChara->mRot.Assign_unk(mHolder->mRot);
    return 0;
}

// inferred: thrown by the skeleton king at `target`, head first (control id 0x71); `data` is the hit
ControlThrownSkelton::ControlThrownSkelton(Chara_unk* chara, const atn::Vector3& target, HitInfo_unk* data)
    : ControlBase(chara), mHit(data), mTarget(target) {
    chara->SetControlId_unk(0x71);
    mChara->fn_8016DA4C();
    if (mChara->mFlag31) {
        chara->fn_801539E0();
    }
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    m->fn_80097C08(0, 2, 1, 0, 1, 0.0f, 0.2f);
    CharaTask* c = mChara;
    mDir = mTarget - c->mPos;
    mDir.Normalize_unk();
    atn::Vector3 rot = mDir.ToRotation_unk();
    rot.x += 1.5707964f;
    mChara->mRot = rot;
    mChara->mF1C = 0;
}

// inferred: flies along mDir until it hits a wall; the hit fires the bullet mHit
int ControlThrownSkelton::vf0C() {
    ColliManager_unk* world = lbl_8087EE98;
    atn::ColliResult_unk result;
    atn::ColliCapsule* colli = &mChara->mColli;
    atn::Vector3 from = mChara->mPos + mDir * 5.0f;
    atn::Vector3 to = mChara->mPos + mDir * 30.0f;
    if (fn_8004ED34(world, &result, &from, &to, mChara->fn_80179D44(), colli, 0)) {
        CharaTask* c = mChara;
        c->mPos = result.m04;
        mDir.y = 0.0f;
        mChara->mRot = mDir.ToRotation_unk();
        BattleTask* mgr = lbl_8087F048;
        mgr->fn_800FAB80(mChara, mHit, mgr->fn_800F8548(), &result.m04, &mChara->mRot, 0, 0x1E, -1, -1, 0.0f, 1.0f);
        return 1;
    }
    CharaTask* c = mChara;
    c->mPos = c->mPos + mDir * 10.0f;
    return 0;
}

// inferred: breaks against the wall
boost::function<void()> ControlThrownSkelton::vf10() const {
    ControlThrownBreakSkelton* next = new ((MemoryTag)0, "", "", 0) ControlThrownBreakSkelton(mChara);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

// inferred: the skeleton breaks apart (control id 0x71)
ControlThrownBreakSkelton::ControlThrownBreakSkelton(Chara_unk* chara) : ControlBase(chara) {
    chara->SetControlId_unk(0x71);
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    m->fn_80097C08(0, 0x2E, 0, 0, 1, 0.0f, 0.1f);
}

int ControlThrownBreakSkelton::vf0C() {
    float frame = mChara->mMotion.mTracks[0].m08;
    if (frame >= mChara->mMotion.fn_80097D7C(0)) {
        return 1;
    }
    mChara->vf34(mChara->mRot, 0, 0.0f, 1.0f);
    return 0;
}

// inferred: revives as a skeleton
boost::function<void()> ControlThrownBreakSkelton::vf10() const {
    return boost::bind(&CharaTask::fn_8015EFAC, (CharaTask*)mChara, 1);
}

extern "C" void fn_800CB5C8(atn::SoundRef* sound, int frames, int arg); // inferred: stops the sound
extern "C" void fn_800CB6E4(atn::SoundRef* sound, const atn::Vector3* pos); // inferred: moves the sound

// inferred: caught by the thread of `other` (control id 0x74), pulled towards it
ControlThreadCatch::ControlThreadCatch(Chara_unk* chara, int other, int b)
    : ControlBase(chara), m08(0), mOther((CharaTask*)other), m1C(0x5A), m24(b) {
    if (mChara->m58C != 2) {
        mChara->m58C = 0;
    }
    mChara->SetControlId_unk(0x74);
    mChara->mColli.mFlags &= ~1;
    mChara->fn_8016DA4C();
    mChara->fn_80164DCC(1);
    if (mChara->mFlag31) {
        chara->fn_801539E0();
    }
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    CharaTask* c = mChara;
    mDir = c->mPos - ((CharaTask*)other)->mPos;
    mDir.y = 0.0f;
    mDir.Normalize_unk();
    mDir *= 15.0f;
    mChara->SetM6B8_unk(mDir);
    mChara->mRot = mDir.ToRotation_unk();
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x225, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

ControlThreadCatch::~ControlThreadCatch() {
    fn_800CB5C8(&mSound, 3, 0);
}

// inferred: pulled by the thread, then struggles (the player shakes the remote to break it)
int ControlThreadCatch::vf0C() {
    if (m08 == 0) {
        mChara->fn_8013CB68(mDir.ToRotation_unk(), 0, 0.0f, mChara->m568);
        Motion_unk* m = &mChara->mMotion;
        float frame = mChara->mMotion.mTracks[0].m08;
        if (frame >= m->fn_80097D7C(0)) {
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->fn_80097C08(0, 0x32, 1, 0, 1, 0.0f, 0.1f);
            m->mTracks[0].m0C = 1.0f;
            m08 = 1;
            mChara->SetControlId_unk(0x75);
            if (m24) {
                mSound = fn_800C344C("SE_EM202_013", &mChara->mPos, 0, -1, 1.0f);
            }
        }
    } else if (m08 == 1) {
        if (mChara->mType == 0) {
            lbl_8087F490->m728 = 1;
            if (lbl_8087F0A8->mInput.fn_8012476C(0x22)) {
                m1C -= 5;
            }
        }
        if (m1C <= 0) {
            mChara->mColli.mFlags |= 1;
            return 1;
        }
        fn_800CB6E4(&mSound, &mChara->mPos);
    }
    return 0;
}

void ControlThreadCatch::vf1C() {
    mChara->mColli.mFlags |= 1;
}

// inferred: released afterwards
boost::function<void()> ControlThreadCatch::vf10() const {
    ControlThreadRelease* next = new ((MemoryTag)0, "", "", 0) ControlThreadRelease(mChara);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

// inferred: killed by the thread (control id 0x76); the collision is turned off until the end
ControlThreadDead::ControlThreadDead(Chara_unk* chara, int a) : ControlBase(chara), m08(a) {
    chara->SetControlId_unk(0x76);
    mChara->mColli.mFlags &= ~1;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x226, 0, 0, 1, 1.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
    if (lbl_8087F498 != 0) {
        lbl_8087F498->fn_803EA77C(chara, 0xA, 0x1E, 1.0f, 10.0f);
    }
}

int ControlThreadDead::vf0C() {
    float frame = mChara->mMotion.mTracks[0].m08;
    if (frame >= mChara->mMotion.fn_80097D7C(0)) {
        mChara->mColli.mFlags |= 1;
        return 1;
    }
    return 0;
}

void ControlThreadDead::vf1C() {
    mChara->mColli.mFlags |= 1;
}

ControlThreadRelease::ControlThreadRelease(Chara_unk* chara) : ControlBase(chara) {
    Motion_unk* m = &chara->mMotion;
    if ((chara->mStatus.m0C & 0x20) == 0x20) {
        m->m34C = 1;
        m->mTracks[0].m20 = 1.0f;
        m->fn_80097C08(0, 0x32, 1, 0, 1, 0.0f, 0.1f);
        m->mTracks[0].m0C = 1.0f;
        mDone = 1;
    } else {
        chara->SetControlId_unk(0x77);
        m->m34C = 1;
        m->mTracks[0].m20 = 1.0f;
        m->fn_80097C08(0, 0x3C, 0, 0, 1, 0.0f, 0.1f);
        m->mTracks[0].m0C = 1.0f;
        mDone = 0;
    }
}

int ControlThreadRelease::vf0C() {
    if (mDone) {
        return 1;
    }
    Motion_unk* m = &mChara->mMotion;
    float frame = m->mTracks[0].m08;
    return frame >= m->fn_80097D7C(0);
}

// inferred: bound by a shade (control id 0x7A) for `time` frames; the player breaks free with `count`
// swings
ControlBoundShade::ControlBoundShade(Chara_unk* chara, int time, int b, int count)
    : ControlBase(chara), mState(0), mTime(time), mTimer(0), mCount(count), m18(b) {
    chara->SetControlId_unk(0x7A);
    if (mChara->mType == 0) {
        mChara->m564 = (CharaTask::CONTROL_MODE)1;
    } else {
        mChara->m564 = (CharaTask::CONTROL_MODE)2;
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->IsFlag5_unk()) {
        mChara->mFlag5 = 0;
    }
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x84, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

int ControlBoundShade::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    if (mState == 0) {
        float frame = m->mTracks[0].m08;
        if (frame >= m->fn_80097D7C(0)) {
            mState++;
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->fn_80097C08(0, 0x1E4, 1, 0, 1, 0.0f, 0.1f);
            m->mTracks[0].m0C = 1.0f;
        }
    } else {
        if (++mTimer > mTime) {
            return 1;
        }
        if (mChara->mType == 0) {
            lbl_8087F490->m728 = 1;
            if (lbl_8087F0A8->mInput.fn_8012476C(0x22)) {
                mCount--;
            }
            if (mCount <= 0) {
                return 1;
            }
        }
    }
    return 0;
}

// inferred: gets up and fires the bullet m18 at itself when not broken free in time
boost::function<void()> ControlBoundShade::vf10() const {
    if (mCount > 0) {
        return DoubleFunction(boost::bind(&CharaTask::fn_8016EB48, (CharaTask*)mChara, false, false, false),
                            boost::bind(&CharaTask::fn_80164454, (CharaTask*)mChara, m18, (CharaTask*)mChara, (CharaTask*)mChara, 0));
    }
    return boost::bind(&CharaTask::fn_8016E970, (CharaTask*)mChara, mChara->m564);
}

int ControlThrownSimple::vf0C() {
    CharaTask* c = mChara;
    c->mPos = c->mPos + mVel;
    int fps = lbl_8087F0A8->m030;
    mVel.y += (float)lbl_8087EFA8->m3A4 * (0.5f * (-98.1f / (float)(fps * fps)));
    mFrames--;
    return 0;
}

atn::Vector3 ControlThrownSimple::vf14() const {
    return mTarget;
}

ControlAbsorbedHP::ControlAbsorbedHP(Chara_unk* chara, CharaTask* other, HitInfo_unk* hit)
    : ControlBase(chara), mCount(30), mTimer(3) {
    chara->m58C = 0;
    mChara->SetControlId_unk(0x82);
    mOther = other;
    mHit = hit;
    atn::Vector3 dir(0.0f, 0.0f, 15.0f);
    RotY_unk(dir, other->mRot.y);
    CharaTask* o = mOther;
    mTarget = o->mPos + dir;
    atn::Vector3 rot(0.0f, 3.1415927f + o->mRot.y, 0.0f);
    mChara->mRot = rot;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->mTracks[0].m0C = 1.0f;
    m->fn_80097C08(0, 0x227, 0, 0, 1, 0.0f, 0.1f);
}

int ControlAbsorbedHP::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    if (mChara->mStatus.IsState_unk(0x20)) {
        mChara->vf44();
        return 1;
    }
    if (m->mTracks[0].m00 == 0x227) {
        if (Frame_unk(m) >= m->fn_80097D7C(0)) {
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->mTracks[0].m0C = 1.0f;
            m->fn_80097C08(0, 0x228, 1, 0, 1, 0.0f, 0.1f);
        }
        atn::Vector3 pos = mChara->mPos;
        pos = LerpTo_unk(pos, mTarget, 0.3f);
        mChara->mPos = pos;
    } else {
        if (--mTimer < 0) {
            mTimer = 30;
            DamageResult_unk damage;
            fn_8003EA3C(&damage, mHit, mOther, mChara, 0, &lbl_807C6B90, 0, 0);
            atn::Vector3 pos = mChara->fn_80148B0C(0)->m04.mCenter;
            pos += atn::Vector3(0.0f, 15.0f, 0.0f);
            lbl_8087F048->fn_80108C10(&damage, pos, mOther, mChara, 0, 0);
            mOther->mStatus.fn_8012DF7C(-damage.mDamage, 0, 0);
            pos = mOther->fn_80148B0C(0)->m04.mCenter;
            pos += atn::Vector3(0.0f, 15.0f, 0.0f);
            wchar_t text[0x20];
            swprintf(text, 0x20, L"%d", damage.mDamage);
            lbl_8087F8A8->fn_8054D794(1, text, &pos, 0, 0, 1, 0, 0, 0, 1, -1, -1);
        }
        if (mChara->mType == 0) {
            lbl_8087F490->m728 = 1;
            if (lbl_8087F0A8->mInput.fn_8012476C(0x22)) {
                mCount--;
            }
        }
    }
    return mCount <= 0;
}

inline ControlAbsorbedHPReleased::ControlAbsorbedHPReleased(Chara_unk* chara) : ControlBase(chara) {
    chara->SetControlId_unk(0x83);
    // inferred: through the accessor (as the ctors of chr/ControlJumpAt.h); &mChara->mMotion puts the boost
    // node of vf10 in another register
    Motion_unk* m = mChara->GetModel_unk();
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x229, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

boost::function<void()> ControlAbsorbedHP::vf10() const {
    if (mCount > 0) {
        atn::Vector3 dir(0.0f, 0.0f, -1.0f);
        RotY_unk(dir, mChara->mRot.y);
        ControlKnockdown* next = new ((MemoryTag)0, "", "", 0) ControlKnockdown(mChara, dir, -1, 0);
        return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
    }
    ControlAbsorbedHPReleased* next = new ((MemoryTag)0, "", "", 0) ControlAbsorbedHPReleased(mChara);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

int ControlAbsorbedHPReleased::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    return Frame_unk(m) >= m->fn_80097D7C(0);
}

ControlCliffhangZanGurg::ControlCliffhangZanGurg(Chara_unk* chara, const atn::Vector3 from,
                                                 const atn::Vector3 to, const atn::Vector3 face)
    : ControlBase(chara) {
    mFrom = from;
    mTo = to;
    mState = 0;
    mCount = 0;
    mFace = face;
    chara->SetControlId_unk(0x85);
    mChara->fn_8016DA4C();
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    if (mChara->IsFlag5_unk() != 0) {
        mChara->mFlag5 = 0;
    }
    atn::Vector3 dir;
    dir = mTo - mFrom;
    PSVECNormalize(&dir, &dir);
    mDir = dir;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x3A, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

int ControlCliffhangZanGurg::vf0C() {
    CharaTask* c = mChara;
    Motion_unk* m = &c->mMotion;
    if (mState == 0) {
        atn::Vector3 pos = LerpTo_unk(mFrom, mTo, Frame_unk(m) / 20.0f);
        c->mPos = pos;
        atn::Vector3 rot = mChara->mRot;
        atn::Vector3 dir = LerpTo_unk(mDir, mFace, Frame_unk(m) / 20.0f);
        rot.y = dir.ToRotationZ_unk().y;
        mChara->mRot = rot;
        if (Frame_unk(m) >= 20.0f) {
            mState = 1;
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->fn_80097C08(0, 0x22A, 0, 0, 1, 0.0f, 0.1f);
            m->mTracks[0].m0C = 1.0f;
        }
    } else if (mState == 1) {
        lbl_8087F490->m738 = 1;
        if (fn_800A555C(lbl_8087EF70, 0, 4)) {
            mCount++;
        }
        mChara->mPos = mTo;
        if (Frame_unk(m) >= m->fn_80097D7C(0)) {
            mState = 2;
            m->m34C = 1;
            m->mTracks[0].m20 = 1.0f;
            m->fn_80097C08(0, 0x22B, 0, 0, 1, 0.0f, 0.1f);
            m->mTracks[0].m0C = 1.0f;
        }
    } else if (mState == 2) {
        lbl_8087F490->m738 = 1;
        if (fn_800A555C(lbl_8087EF70, 0, 4)) {
            mCount++;
        }
    }
    return 0;
}

atn::Vector3 ControlCliffhangZanGurg::vf14() const {
    const Motion_unk& m = mChara->mMotion;
    atn::Vector3 pos = ((atn::Matrix3x4*)m.GetNodeMtx_unk("hips"))->GetTrans_unk();
    pos.y -= 15.0f;
    return pos;
}

ControlEndCliffhangZanGurg::ControlEndCliffhangZanGurg(Chara_unk* chara, const atn::Vector3 target)
    : ControlBase(chara), mTarget(target) {
    chara->SetControlId_unk(0x86);
    mChara->fn_8016DA4C();
    mOffset = mChara->mPos - mTarget;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x22C, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

// inferred: m * v (name invented); through an inline the turned offset is a temporary below pos and rot, as
// in the original
static inline atn::Vector3 MulVec_unk(Mtx m, const atn::Vector3& v) {
    atn::Vector3 r = v;
    PSMTXMultVec(m, &r, &r);
    return r;
}

int ControlEndCliffhangZanGurg::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    float frame = Frame_unk(m);
    float end = m->fn_80097D7C(0);
    float t = frame / end;
    Mtx mtx;
    PSMTXRotRad(mtx, 'y', t * (2.0943952f - lbl_8087DA00) + lbl_8087DA00);
    atn::Vector3 pos = mTarget + MulVec_unk(mtx, mOffset);
    atn::Vector3 rot = (mTarget - pos).ToRotationZ_unk();
    CharaTask* c = mChara;
    c->mPos = pos;
    mChara->mRot = rot;
    if (frame >= end) {
        return 1;
    }
    return 0;
}

atn::Vector3 ControlEndCliffhangZanGurg::vf14() const {
    const CharaTask* chara = mChara; // inferred: read through a const pointer (frame loaded before the prologue)
    Motion_unk* m = &mChara->mMotion;
    float frame = chara->mMotion.mTracks[0].m08;
    float end = m->fn_80097D7C(0);
    atn::Vector3 pos = ((atn::Matrix3x4*)m->GetNodeMtx_unk("hips"))->GetTrans_unk();
    pos.y -= 15.0f;
    pos = LerpTo_unk(pos, *mChara->fn_8013C38C(), frame / end);
    return pos;
}

ControlStickZanGurgStand::ControlStickZanGurgStand(Chara_unk* chara, const atn::Vector3 pos,
                                                   const atn::Vector3 dir)
    : ControlBase(chara), mPos(pos), mDir(dir) {
    chara->SetControlId_unk(0x87);
    mChara->fn_8016DA4C();
    if (mChara->mFlag6) {
        mChara->fn_80155DAC(0);
    }
    if (mChara->mFlag31) {
        mChara->fn_801539E0();
    }
    if (mChara->IsFlag5_unk() != 0) {
        mChara->mFlag5 = 0;
    }
    mChara->mRot = mDir.ToRotation_unk();
    mChara->mPos = mPos;
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x22D, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

int ControlStickZanGurgStand::vf0C() {
    CharaTask* c = mChara;
    Motion_unk* m = &c->mMotion;
    float frame = Frame_unk(m);
    if (frame < 45.0f) {
        atn::Vector3 pos = c->mPos;
        pos += mDir * (20.0f / 45.0f);
        c->mPos = pos;
    } else if (45.0f <= frame && frame < 70.0f) {
        atn::Vector3 rot = c->mRot;
        rot.y += 0.12566371f;
        c->mRot = rot;
    } else if (70.0f <= frame && frame < 80.0f) {
        atn::Vector3 pos = c->mPos;

        pos += mDir * 3.0f;
        mChara->mPos = pos;
    }
    return frame >= m->fn_80097D7C(0);
}

atn::Vector3 ControlStickZanGurgStand::vf14() const {
    const Motion_unk& m = mChara->mMotion;
    atn::Vector3 pos = ((atn::Matrix3x4*)m.GetNodeMtx_unk("hips"))->GetTrans_unk();
    pos.y -= 15.0f;
    return pos;
}

boost::function<void()> ControlStickZanGurgStand::vf10() const {
    ControlGetUp* next = new ((MemoryTag)0, "", "", 0) ControlGetUp(mChara);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

ControlStickZanGurgCliff::ControlStickZanGurgCliff(Chara_unk* chara, const atn::Vector3 pos,
                                                   const atn::Vector3 dir)
    : ControlBase(chara), mPos(pos), mDir(dir) {
    chara->SetControlId_unk(0x88);
    Motion_unk* m = &mChara->mMotion;
    m->m34C = 1;
    m->mTracks[0].m20 = 1.0f;
    m->fn_80097C08(0, 0x22E, 0, 0, 1, 0.0f, 0.1f);
    m->mTracks[0].m0C = 1.0f;
}

int ControlStickZanGurgCliff::vf0C() {
    Motion_unk* m = &mChara->mMotion;
    float frame = Frame_unk(m);
    if (atn::Abs_unk(frame - 45.0f) < 1.1920929e-7f) {
        m->m34C = 1;
        m->mTracks[0].m20 = 1.0f;
        m->fn_80097C08(0, 0x22D, 0, 0, 1, 1.0f, 0.1f);
        m->mTracks[0].m0C = 1.0f;
        m->mTracks[0].m08 = 45.0f;
    }
    if (frame < 45.0f) {
        atn::Vector3 pos = mChara->mPos;
        pos += mDir * (20.0f / 45.0f);
        mChara->mPos = pos;
    } else if (45.0f <= frame && frame < 70.0f) {
        atn::Vector3 rot = mChara->mRot;
        rot.y += 0.12566371f;
        mChara->mRot = rot;
    } else if (70.0f <= frame && frame < 80.0f) {
        atn::Vector3 pos = mChara->mPos;
        pos += mDir * 3.0f;
        mChara->mPos = pos;
    } else if (80.0f <= frame && frame < 82.0f) {
        mChara->vf44();
    }
    return Frame_unk(m) >= m->fn_80097D7C(0);
}

atn::Vector3 ControlStickZanGurgCliff::vf14() const {
    const Motion_unk& m = mChara->mMotion;
    atn::Vector3 pos = ((atn::Matrix3x4*)m.GetNodeMtx_unk("hips"))->GetTrans_unk();
    pos.y -= 15.0f;
    return pos;
}

boost::function<void()> ControlStickZanGurgCliff::vf10() const {
    ControlGetUp* next = new ((MemoryTag)0, "", "", 0) ControlGetUp(mChara);
    return boost::bind(&CharaTask::fn_80178208, (CharaTask*)mChara, next);
}

ControlReflectLaser::~ControlReflectLaser() {
    if (lbl_8087F3C0) {
        fn_80239DAC(lbl_8087F3C0, this, -2, 0);
    }
}

// inferred: helpers called by ControlReflectLaser::vf0C (over the inlining budget, so all of them are
// weak copies; the ones first emitted here are at 0x801A03E0-0x801A0408). Names invented.
extern "C" atn::Vector3 lbl_807C7030;   // inferred: zero vector
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
// inferred: mtx = mtx * rot_z * rot_y * rot_x (weak copy 0x800F80B8 of game/BattleTask.cpp)
extern "C" inline void fn_800F80B8(MtxPtr mtx, const atn::Vector3* rot) {
    ((atn::Matrix3x4*)mtx)->RotateZYX_unk(*rot);
}
// inferred: mtx = mtx * scale (weak copy 0x800F8290 of game/BattleTask.cpp)
extern "C" inline void fn_800F8290(MtxPtr mtx, float x, float y, float z) {
    Mtx s;
    PSMTXScale(s, x, y, z);
    Mtx t;
    PSMTXConcat(mtx, s, t);
    __MtxCopy(mtx, t);
}
// inferred: the hit object of a collision result
extern "C" inline EnemyManager* fn_801A03E0() {
    return EnemyManager::sInstance;
}
extern "C" inline float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}
extern "C" inline EnemyTask* fn_801A03EC(EnemyTask* chara) {
    return chara->mNext;
}
// inferred: asserts of the debug build, empty in release: they only count for the inline budget (with them
// ControlReflectLaser::vf0C goes over it and calls every inline out of line, as the original)
#define LASER_ASSERT_UNK(x) ((void)0)
// inferred: the object hit by a ray (atn::ColliResult_unk::m38): bit 1 of its flags = a character
extern "C" inline int fn_801A03F4(atn::ColliBase* obj) {
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0); LASER_ASSERT_UNK(obj != 0);
    return (obj->mFlags >> 1) & 1;
}
// inferred: the character owning the shape
extern "C" inline CharaTask* fn_801A0400(atn::ColliBase* obj) {
    return (CharaTask*)obj->m0C;
}
extern "C" inline EnemyTask* fn_801A0408(EnemyManager* mgr) {
    return mgr->mHead;
}
// inferred: rotation matrix from euler angles (weak copy 0x800109E0 of Event/Puppeteer_CharaTask.cpp)
extern "C" inline atn::Matrix3x4 fn_800109E0(const atn::Vector3& rot) {
    atn::Matrix3x4 m;
    m.SetIdentity();
    if (0.0f != rot.z) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'z', rot.z);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.y) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'y', rot.y);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.x) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'x', rot.x);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    return m;
}
// inferred: translation matrix by value (weak copy 0x800F80A8 of game/BattleTask.cpp)
extern "C" inline atn::Matrix3x4 fn_800F80A8(const atn::Vector3* pos) {
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, pos->x, pos->y, pos->z);
    return m;
}
extern "C" inline GameConfig_unk* fn_800F52F8() {
    return lbl_8087F0A8;
}
} // namespace chr
// inferred: global accessors (weak copies of other files, outside chr)
inline BattleTask* fn_8013A194() {
    return lbl_8087F048;
}
inline void* fn_801404F8() {
    return lbl_8087EE98;
}
namespace chr {

// over the inline budget as the original (empty asserts in fn_801A03F4): every inline call is a bl and the
// weak accessors 0x801A03E0-0x801A0408 follow it
int ControlReflectLaser::vf0C() {
    if (mDone) {
        return 1;
    }
    int ret = 0;
    atn::Model* model = mChara->GetModel_unk();
    float end = model->fn_80097D7C(0) - 4.0f;
    if (model->GetMotionFrame(0) > end) {
        model->SetMotionSpeed(0, 0.02f);
    }
    mChara->SetM6B8_unk(mChara->fn_8014052C() * -0.05f);
    mChara->vf34(*mChara->GetRot_unk(), 0, 0.0f, 1.0f);
    atn::Vector3 pos(*mChara->fn_8013C38C());
    pos.y += 13.0f;
    pos += mChara->fn_8014052C() * 4.0f;
    atn::Vector3 rot = mDir.ToRotation_unk();
    if (mChara->IsPlayer()) {
        if (mChara->fn_80178078() > 0.4f) {
            atn::Vector3 front = mChara->fn_80178018();
            atn::Vector3 dir(0.0f, 0.0f, 1.0f);
            dir.fn_80011410(fn_800109E0(front));
            float best = 1e16f;
            EnemyTask* target = 0;
            for (EnemyTask* e = fn_801A0408(fn_801A03E0()); e != 0; e = fn_801A03EC(e)) {
                if (e->CanAct_unk()) {
                    atn::Vector3 d = *e->fn_8013C38C() - pos;
                    float len = d.Length_unk();
                    d.y = 0.0f;
                    d.Normalize_unk();
                    if (fn_801A03E8(dir, d) > 0.5f && len < best) {
                        best = len;
                        target = e;
                    }
                }
            }
            if (target) {
                atn::Vector3 d = *target->fn_8013C38C() - pos;
                d.Normalize_unk();
                atn::Vector3 diff = d.ToRotation_unk() - rot;
                diff.Apply_unk(atn::WrapAngle_unk);
                float maxYaw = 0.04712389f;
                float maxPitch = 0.02199115f;
                diff.y = diff.y >= 0.0f ? (diff.y < maxYaw ? diff.y : maxYaw) : (diff.y > -maxYaw ? diff.y : -maxYaw);
                diff.x = diff.x >= 0.0f ? (diff.x < maxPitch ? diff.x : maxPitch)
                                        : (diff.x > -maxPitch ? diff.x : -maxPitch);
                rot += diff;
                mDir.Set_unk(0.0f, 0.0f, 1.0f);
                mDir.fn_80011410(fn_800109E0(rot));
            }
        }
        atn::ColliResult_unk result;
        atn::Vector3 from(pos);
        atn::Vector3 to = pos + mDir * 1000.0f;
        if (fn_8004ED34(fn_801404F8(), &result, &from, &to, 6, mChara->GetColli_unk(), 0)) {
            atn::ColliBase* obj = result.m38;
            if (obj != 0 && fn_801A03F4(obj)) {
                CharaTask* hit = fn_801A0400(result.m38);
                if (hit != 0 && hit->fn_8013A158() && hit->CanAct_unk()) {
                    fn_8013A194()->fn_800FAB80(mChara, fn_80219E6C(0x76F), fn_8013A194()->fn_800F8548(), &result.m04,
                                &lbl_807C7030, 0, 0x1E, -1, -1, 0.0f, 1.0f);
                }
            }
        }
    }
    if (mChara->IsPlayer() && !fn_800F52F8()->fn_80116BAC()->fn_801240B4(7)) {
        ret = 1;
    }
    mLength = 0.1f + mLength < 100.0f ? 0.1f + mLength : 100.0f;
    mMtx = fn_800F80A8(&pos);
    fn_800F80B8(mMtx.m, &rot);
    fn_800F8290(mMtx.m, 1.0f, 1.0f, mLength);
    return ret;
}

} // namespace chr
