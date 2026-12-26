#include "atn/EffectManager.h"
#include "game/PlayerManager.h"
#include "game/GameConfig_unk.h"
#include "game/Np131LivingArmor.h"
#include "game/BattleTask.h"
#include "game/GameUI.h"
#include "game/GimmickCommon.h"
#include "std/vector.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "game/GameTask.h"

extern "C" int rand();
extern "C" double cos(double x);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
// inferred: bullets (as in gmk/LandMine.cpp)
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
// inferred: field (lbl_8087F430); the event flags are read with fn_80370A78 and written with fn_80370AE4
extern "C" GameTask* lbl_8087F430;
extern "C" GameConfig_unk* lbl_8087F0A8;
namespace atn {
struct Camera;
}
typedef atn::Camera Camera_unk;
extern "C" PlayerManager* lbl_8087F8A0;
extern "C" GameUI* lbl_8087F490;
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg, int arg2, float volume); // inferred: plays a sound

// inferred: colors of the fade of the death sequence (names invented)
static float sFadeColorFrom = 0.8f;
static float sFadeColorTo = 1.0f;
static float sFadeAlphaFrom = 0.5f;
static float sFadeAlphaTo = 1.0f;
// inferred: fn_80547468 runs once per frame for all the armors (cleared by vf14)
static int sChecked;

Np131LivingArmor::Np131LivingArmor(atn::Task* parent, const EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B0(0), m14B4(0), m14E0(0), m14E4(0), m14E8(0), m14F8(0), m14FC(0) {
    m54C |= 0x02000000;
    m14B8.LoadRequest("ef_uc069.eff");
    m14C4.LoadRequest("gm005_009a_01.eff");
    m14D0.LoadRequest("ef_uc068.efp");
    mFlagB13 = 1;
}

Np131LivingArmor::~Np131LivingArmor() {}

int Np131LivingArmor::vf0C() {
    if (m14B8.IsLoading() != 0 || m14C4.IsLoading() != 0 || m14D0.IsLoading() != 0) {
        return 0;
    }
    if (BattleCharaTask::vf0C() != 0) {
        mStatus.m18 |= 0x180;
        m14EC = 0.8f * mStatus.mParamB.m84;
        mStatus.m18 |= 0x10041;
        return 1;
    }
    return 0;
}

// inferred: size in bytes of `n` elements (name invented)
static inline unsigned int StandBytes_unk(unsigned int n) {
    return n * sizeof(GimmickCommon*);
}
// inferred: this copy of the buffer's move keeps the size in bytes in a local (registers of the push_back of
// PickArmorStand_unk); same code as the generic one of std/vector.h, where the local breaks other elements
namespace std {
template <>
inline void __vec_split_unk<GimmickCommon*>::__push_front_unk(GimmickCommon** first, GimmickCommon** last) {
    unsigned int n = ((char*)last - (char*)first) / (int)sizeof(GimmickCommon*);
    mStart -= n;
    unsigned int bytes = StandBytes_unk(n);
    memcpy(this->mData + mStart, first, bytes);
    memset(first, 0, bytes);
    this->mSize += n;
}
}

// inferred: element of the reallocation buffer by index (names invented): the address of the start of the buffer is
// computed before the index, as in game/Em301LShade.cpp
static inline GimmickCommon** BufAt_unk(std::__vec_split_unk<GimmickCommon*>* b, unsigned int i) {
    return b->begin() + i;
}
template <>
inline void std::__vec_split_unk<GimmickCommon*>::__append_copies_unk(unsigned int n, GimmickCommon* const& x) {
    for (; n != 0; n--) {
        *BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}

// inferred: a random armor stand that is free (names invented)
inline GimmickCommon* PickArmorStand_unk() {
    std::vector<GimmickCommon*> list;
    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
        if (g->mId == 0x1391 && g->m54 == 2) {
            std::vector<GimmickCommon*>& stands = list;
            GimmickCommon* const& stand = g;
            stands.push_back(stand);
        }
    }
    GimmickCommon* result;
    if (list.size() == 0) {
        result = 0;
    } else {
        result = list[rand() % list.size()];
    }
    return result;
}

// inferred: linear interpolation (name invented)
inline float LerpF_unk(const float& a, const float& b, float t) {
    return (b - a) * t + a;
}

// inferred: speed of the armor when it leaves a high place, forwards; two levels of inline (stack slots of the
// original); names invented
static inline void SetForwardSpeed_unk(Np131LivingArmor* armor) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', armor->mRot.y);
    PSMTXMultVec(m, &v, &v);
    armor->m6B8 = v * 3.0f;
}
static inline void JumpOff_unk(Np131LivingArmor* armor) {
    SetForwardSpeed_unk(armor);
}
// inferred: effect of the armor when it stands up again (name invented)
static inline void PlayRise_unk(Np131LivingArmor* t) {
    EffectColor_unk color;
    color.r = 0.8f;
    color.g = 0.8f;
    color.b = 0.8f;
    color.a = 0.5f;
    fn_80232B7C(&t->m14B8, 0);
    lbl_8087F3C0->fn_8023A680(&t->m14B8, -1, 5, &t->mMotion.mMtx, 0, 0, &color, 0, -1, 1, 1.0f);
}

void Np131LivingArmor::vf10() {
    m14A8 |= 0x04000000;
    mFlag26 = 1;
    switch (m58C) {
    case 6:
        fn_80546B84();
        m14A8 &= ~0x04000000;
        mFlag26 = 0;
        m54C |= 0x2000;
        break;
    case 7:
        fn_80139560();
        if (m55C != 6) {
            m58C = 0;
            if (mPos.y > 90.0f) {
                JumpOff_unk(this);
            }
            fn_8016EB48(0, 0, 0);
            fn_8015495C(0, 1, 1, 1);
        }
        fn_80145334();
        fn_8014C540();
        m14A8 &= ~0x04000000;
        mFlag26 = 0;
        m54C &= ~0x2000;
        break;
    case 2:
        if (m14E0 == 1) {
            m14E8++;
            mPos.y += 0.2f;
            mRot.y += 0.31415927f;
            m540.x *= 0.99f;
            m540.y *= 0.99f;
            m540.z *= 0.99f;
            EffectColor_unk color;
            color.b = color.g = color.r = LerpF_unk(sFadeColorFrom, sFadeColorTo, m14E8 / 60.0f);
            color.a = LerpF_unk(sFadeAlphaFrom, sFadeAlphaTo, m14E8 / 60.0f);
            lbl_8087F3C0->fn_8023A184(&m14B8, 0, &color);
            fn_80145334();
            fn_8014C540();
            if (m14E8 > 60) {
                atn::Vector3 pos(mPos);
                pos.y += 8.0f;
                lbl_8087F3C0->fn_80239DAC(&m14B8, 0, 1);
                BattleTask* mgr = lbl_8087F048;
                mgr->fn_800FAB80(this, fn_80219E6C(0x7F1), mgr->fn_800F8548(), &mPos, &mRot, 0, 30, -1, -1, 0.0f,
                            1.0f);
                vf44();
                m14E0 = 2;
            }
        } else if (m14E0 == 2) {
            vfF0();
            fn_80145334();
            fn_8014C540();
        } else if (fn_8015EB2C() == 0) {
            vfF0();
            fn_80145334();
            fn_8014C540();
        } else {
            lbl_8087F048->fn_80105BD8(&mMotion);
            GimmickCommon* stand = PickArmorStand_unk();
            fn_8016E4C4(0);
            m14DC = stand;
            m58C = 6;
            PlayRise_unk(this);
            mPos.y += 4.0f;
            fn_80144710();
            mStatus.fn_8012D8B8();
            mStatus.m04 = m14EC;
            mC58.mC0 = 1;
            m14B4 = 0;
            m14F0 = 0;
            if (lbl_8087F430->fn_80370A78(250) == 0) {
                lbl_8087F430->fn_80370AE4(250, m58);
            }
        }
        m54C &= ~0x2000;
        break;
    default:
        fn_800E2FE0();
        m54C &= ~0x2000;
        break;
    }
    if (sChecked == 0) {
        fn_80547468();
        sChecked = 1;
    }
}

void Np131LivingArmor::vf14() {
    sChecked = 0;
    fn_80149A30();
    if (lbl_8087F0A8->mDrawCharaColli != 0) {
        lbl_8087EEB0->fn_80063484(20, mPos.x, 3.0f + mPos.y, mPos.z, mRot.y, 0.0f, 12.0f, 1.5707964f, 0xFFFF0000);
    }
}

void Np131LivingArmor::vfC0(void* draw) {
    if (m58C == 2 && m14E0 == 1) {
        float alpha = 1.0f - m14E8 / 60.0f;
        alpha *= 90.0f;
        atn::Vector3 pos = mPos + atn::Vector3(0.0f, 10.0f, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(pos);
        if (0.0f < screen.z && screen.z < 1.0f) {
            int a = 0.999f + alpha;
            if (a < 0) {
                a = 0;
            }
            static_cast<GameUI*>(draw)->fn_803E2A30(2, a, screen, 1, 0);
        }
    }
}

void Np131LivingArmor::fn_80546B84() {
    if (m14DC != 0 && m14DC->m54 != 2) {
        m14DC = PickArmorStand_unk();
    }
    if (m14DC == 0) {
        m14E0 = 1;
        m14E8 = 0;
        vf44();
        return;
    }
    m14F0++;
    atn::Vector3 target;
    target.Assign_unk(m14DC->m6C);
    target.y += 10.0f;
    atn::Vector3 d = target - mPos;
    if (d.LengthSqXZ_unk() > 625.0f) {
        d.y = 0.0f;
    }
    if (d.Length_unk() < 4.0f) {
        lbl_8087F3C0->fn_80239DAC(&m14B8, 0, 1);
        m14DC->vf70(1);
        mPos = m14DC->m6C;
        mRot = m14DC->m78;
        m58C = 7;
        mStatus.fn_8012D8B8();
        mColli.mFlags |= 1;
        mStatus.m224 = 0;
        fn_8015495C(0, 1, 1, 1);
        mC58.mC0 = 1;
        fn_80161570(2, 0, 0, -1.0f, -1.0f);
        mMotion.mTracks[0].m10 = 1.0f;
        fn_8016E4C4(1);
        mFlag25 = 0;
        fn_80145334();
        fn_80232B7C(0, 0);
        lbl_8087F3C0->fn_8023A680(&m14C4, -1, 0, 0, &mPos, &mRot, 0, 0, -1, 1, 1.0f);
        m14E4++;
        fn_80145334();
        return;
    }
    d.Normalize_unk();
    float speed = m14F0 > 30 ? 1.2f : 0.8f;
    mPos += d * (speed * mStatus.fn_8012DB04());
    mRot = d.ToRotation_unk();
    fn_80144710();
    fn_80145334();
    atn::ColliCapsuleShape_unk shape;
    shape.mStart = mPos;
    shape.mEnd = mPos;
    shape.mEnd.y += 0.1f;
    shape.mRadius = 3.0f;
    *mColli.fn_80315644() = shape;
    m624.mData[0].m04.mCenter = mPos;
    m624.mData[0].m04.mRadius = 3.0f;
}

void Np131LivingArmor::vf3C(HitMsg_unk* msg, int) {
    if (m58C == 6) {
        msg->m64 = 3;
        msg->m90 = 0;
        msg->m84 = 2;
        msg->m88 = msg->mData->mC4;
        msg->m68 = 0;
    } else {
        fn_80151448(msg);
        vf40(msg);
    }
}

void Np131LivingArmor::vf40(HitMsg_unk* hit) {
    BattleCharaTask::vf40(hit);
}

void Np131LivingArmor::fn_80547468() {
    float best = 1e16f;
    CharaTask* player = lbl_8087F8A0->mHead;
    GimmickCommon* found = 0;
    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
        if (g->mId == 0x1391 && g->m54 == 2) {
            atn::Vector3 d = player->mPos - g->m6C;
            if (d.Length_unk() < best) {
                best = d.Length_unk();
                found = g;
            }
        }
    }
    if (found != 0) {
        int usable = 0;
        atn::Vector3 dir = found->m6C - player->mPos;
        dir.y = 0.0f;
        if (best < 30.0f) {
            atn::Vector3 front(0.0f, 0.0f, 1.0f);
            Mtx m;
            PSMTXRotRad(m, 'y', player->mRot.y);
            PSMTXMultVec(m, &front, &front);
            float dot = PSVECDotProduct(&dir, &front);
            if (dot > (float)cos(0.7853982f)) {
                if (player->m55C == 6) {
                    if (player->m560 == 4) {
                        usable = 1;
                    }
                } else if (player->fn_8016DDB0(0) && m14F8 == 0 && !player->mFlag6 && !player->mFlag31) {
                    usable = 1;
                }
            }
        }
        if (m14FC != 0) {
            GameUI* ui = lbl_8087F490;
            if (ui != 0) {
                ui->m764.m00 = 6;
                ui->m764.m04 = 0x10;
                ui->m764.m08 = -1;
                ui->m764.m0C = 0;
                ui->m764.m10 = 0;
                ui->m764.m14 = 0;
                ui->m764.m18 = 0;
            }
            if (fn_800A555C(lbl_8087EF70, 0, 4) != 0) {
                player->fn_8016AB0C((chr::GmkTarget_unk*)found, this);
                found->vf70(3);
                fn_800C31F4("SE_UICOM_011", 0, -1, 1.0f);
                if (lbl_8087F490 != 0) {
                    lbl_8087F490->fn_803E3384();
                }
            }
        }
        m14F8 = player->mFlag31;
        m14FC = usable;
    }
}

// inferred: called by chr::ControlGmkBreakArmor when the player breaks the armor stand `target`
// (declared there with C linkage)
extern "C" void fn_80547708(void* arg, chr::GmkTarget_unk* target) {
    Np131LivingArmor* armor = (Np131LivingArmor*)arg;
    if (target != 0) {
        GimmickCommon* stand = (GimmickCommon*)target;
        EffectColor_unk color;
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 1.0f;
        fn_80232B7C(0, 0);
        lbl_8087F3C0->fn_8023A8B4(&armor->m14D0, 0, 0, stand->m6C, stand->m78, color, -1, -1, 1, 1.0f);
        fn_800C31F4("SE_NP132_002", 0, -1, 1.0f);
    }
}
