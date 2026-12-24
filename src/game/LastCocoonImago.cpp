#include "atn/RenderSetting_unk.h"
#include "atn/ColliManager_unk.h"
#include "atn/XsfCurveSet_unk.h"
#include "atn/EffectManager.h"
#include "game/LastCocoonImago.h"
#include "chr/ControlBase.h"
#include "game/GameMessageList.h"
#include "game/GimmickManager.h"
#include "game/GameTask.h"
#include "game/CharaManager.h"
#include "game/PlayerTask.h"
#include "game/GameUI.h"
#include "game/GameConfig_unk.h"
#include "chr/ControlStickByQuark.h"
#include <boost/tokenizer.hpp>
#include "std/string_members.h"
#include "std/string.h"
#include "macros.h"
#include "math/VecAssign_unk.h"
#include "atn/DrawHelper.h"
#include "gmk/Lemon.h"
#include "atn/Camera_unk.h"
#include "atn/RenderManager.h"
#include "game/BattleTask.h"
#include "game/GameSceneFind_unk.h"

extern "C" BattleTask* lbl_8087F048; // inferred: battle manager
extern "C" GameTask* lbl_8087F430;
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" atn::Vector3 lbl_807C7030;        // inferred: zero vector
extern "C" int fn_80051B14(const atn::ColliSphereShape_unk* s, const atn::ColliCapsuleShape_unk* c); // inferred: hit test

extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b); // inferred: a + b

// The original is over the inlining budget (docs/inlining.md R3) and calls every inline (LH_Binary, Vector3,
// LH_Xsca and ResHandle constructors, the strings, the tokenizer): the locals of the token loop carry the cost
// (a local in a nested block costs budget; with one of them less it stays under and inlines everything)
LastCocoonImago::LastCocoonImago(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B8(0), m14BC(0), m14C0(0), m14C4(0), m14D0(5), m18C8(1), m18CC(1),
      m18D0(0), m18EC(0), m18F0(0), m1960(0), m1978(0), m197C(0), m1984(0), m1988(40.0f) {
    mFlag22 = 1;
    std::string dir("database/chara/special/");
    std::string name("db_last_cocoon.csv");
    std::string params(info->m2C);
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    Tokenizer tok(params, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tok.begin(); it != tok.end(); ++it) {
        const char* key = it->c_str();
        int cmp = strncmp(key, "db_name=", 8);
        if (cmp == 0) {
            const char* value = it->c_str();
            name = value + 8;
        }
    }
    std::string path = fn_8006AFF8(dir, name);
    m14B0.vf0C(path.c_str());
    m14F0.LoadRequest("ef_sk023a.efp");
    m18F8 = 0;
    m1948 = lbl_807C7030;
    m1954 = 30.0f;
    m1958 = 0;
    m195C = 0;
    m1964.vf0C("camera/battle/cm000_em206_00.xsca");
    m196C.LoadRequest("ef_uc030.efp");
    mFlagC31 = 1;
}

// inferred: GameScene::FindPlace_unk with the array read inside the loop (as in
// game/LastCocoonQuadruped.cpp)
inline gs::WarpPoint* FindImagoPlace_unk(GameScene* table, int id) {
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

int LastCocoonImago::vf0C() {
    if (fn_8013655C() == 0 && m14F0.IsLoading() == 0 && m14B0.fn_80473F50() == 0 && m1964.fn_80473F50() == 0 &&
        m196C.IsLoading() == 0) {
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC219;
        mStatus.m18 |= 0x3800000;
        (m1980.Load("LastCocoonImago"))->fn_80087994("DebugDisp", &m1984, 0, 0);
        if (m14B0.fn_80470580() != 0 && lbl_8087F430 != 0 && lbl_8087F430->m10D8 != 0) {
            m18F4 = FindImagoPlace_unk(lbl_8087F430->m10D8, 2);
        }
        m56C = 0.02f;
        m5B0 = 25.0f;
        m5B4 = 120.0f;
        for (int i = 0; i < 11; i++) {
            mCapsules[i].mFlags |= 3;
            mCapsules[i].m0C = this;
            mCapsules[i].mFlags &= ~0x80000000;
        }
        m18FC.mFlags |= 3;
        m18FC.m0C = this;
        vf20();
        ResetAttacks_unk();
        return 1;
    }
    return 0;
}

#include "math/Color4f_unk.h"
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
extern "C" double sqrt(double x);
// inferred: plays an effect on the model with the default color and scale (as in game/LastCocoonEgg.cpp)
static inline void PlayEfp_unk(atn::EfpFile* efp, void* model) {
    atn::Vector3 pos;
    atn::Vector3 rot;
    rot.Set_unk(0.0f, 0.0f, 0.0f);
    pos.Set_unk(0.0f, 0.0f, 0.0f);
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

extern "C" double cos(double x);
// inferred: starts the mode `mode` with the motion `motion` (names invented)
inline void LastCocoonImago::PlayMode_unk(int mode, int motion) {
    m14BC = 0;
    m14C0 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = mode;
    fn_8016E970(3);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, motion, 0.0f, 0, 1, 1, 0.025f);
}
// inferred: forward direction of the imago (name invented)
inline atn::Vector3 LastCocoonImago::Front_unk() {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 rot;
    rot.SetRotationY_unk(mRot.y);
    PSMTXMultVec(rot.m, &v, &v);
    return v;
}
// inferred: mode 11 (motion 0x13F): effect m14F0 and the capsules of the body hit `m14B8` (name invented)
inline void LastCocoonImago::Charge_unk() {
    PlayMode_unk(11, 0x13F);
    fn_80232B7C(this, 1000);
    PlayEfp_unk(&m14F0, &mMotion);
    for (int i = 0; i < 11; i++) {
        mCapsules[i].m20 = 4;
    }
    m14FC = m14B8;
}


// inferred: back to the mode 0 (name invented)
inline void LastCocoonImago::EndMode_unk() {
    m14BC = 0;
    m14C0 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 0;
    fn_8016E970(3);
}
// inferred: roar of the mode 6 (motion 0x145 from the frame 30; name invented)
inline void LastCocoonImago::Roar_unk() {
    if (m14BC == 0) {
        if (mMotion.mTracks[0].m08 >= 30.0f) {
            m14BC = 1;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x145, 0.0f, 0, 0, 1, 0.025f);
        }
    } else if (m14BC == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (frame > 60.0f) {
            lbl_8087F430->fn_80370AE4(0x5A, 1);
        } else if (frame >= mMotion.fn_80097D7C(0)) {
            EndMode_unk();
        }
    }
}

extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: skill data
struct HitResult_unk;
struct HomingParam_unk;
extern "C" GameConfig_unk* lbl_8087F0A8; // inferred: game settings
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager

// inferred: pieces of vf10 (stack order and saved registers of the original; names invented)
static inline atn::Vector3 LerpTo_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline BattleTask* Battle_unk() {
    return lbl_8087F048;
}
// inferred: mode 15: falls towards the gimmick m1960
static inline void Fall_unk(LastCocoonImago* s) {
    atn::Vector3 g = s->m1960->m6C;
    float y = s->mPos.y;
    s->mPos = LerpTo_unk(s->mPos, g, 0.1f);
    s->mPos.y = y;
    s->m574.y += -98.1f / (float)(lbl_8087F0A8->m030 * lbl_8087F0A8->m030);
    s->mPos.y += s->m574.y;
    if (s->mPos.y < -20.0f) {
        s->mPos.y = -20.0f;
        s->m574.y = 0.0f;
    }
}
// inferred: mode 11: bullet from the right hand to the hips of the target
static inline void Throw_unk(LastCocoonImago* s) {
    atn::Vector3 hand = ((atn::Matrix3x4*)s->mMotion.GetNodeMtx_unk("righthand"))->GetTrans_unk();
    atn::Vector3 hips = ((atn::Matrix3x4*)s->m14FC->mMotion.GetNodeMtx_unk("hips"))->GetTrans_unk();
    atn::Vector3 dir;
    dir = hips - hand;
    dir.Normalize_unk();
    Battle_unk()->fn_800F8574(s, fn_80219E6C(0x5B7), &hand, &dir, 0, 0x24, 0, 0.0f, 1.0f);
}
// inferred: mode 9: hit around the imago
static inline void Hit_unk(LastCocoonImago* s) {
    HitInfo_unk* bullet = fn_80219E6C(0x5B8);
    s->fn_80144710();
    lbl_8087F048->fn_800F8C6C(0, 0, s, bullet, s->m590, 0.0f, 30, -1);
    if (s->m1984 != 0) {
        lbl_8087EEB0->fn_80063D3C(s->mPos, s->mStatus.mParamB.m28 + bullet->m40, 0.0f, 0xFFFF0000);
    }
}
// inferred: one inline level more than Charge_unk (stack order of the original)
static inline void StartCharge_unk(LastCocoonImago* s) {
    s->Charge_unk();
}
static inline void UpdateBoth_unk(LastCocoonImago* s) {
    for (int i = 0; i < 2; i++) {
        s->fn_8045EDEC(i);
    }
}

// inferred: update: finds the gimmicks 0x6D9C (hang point) and 0x6DD8, keeps the target, runs the mode,
// the arrows of the weak points, the glow, and the fall onto the gimmick m1960
void LastCocoonImago::vf10() {
    if (m18F8 == 0) {
        for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
            if (g->mId == 0x6D9C && g->m4C == 100) {
                m18F8 = g;
                m1948 = g->m6C;
                break;
            }
        }
    }
    if (m1960 == 0) {
        for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
            if (g->mId == 0x6DD8 && g->m4C == 1) {
                m1960 = g;
                break;
            }
        }
    }
    m14B8 = mC58.mC4;
    if (m14B8 == 0) {
        m14B8 = lbl_8087F8A0->mHead;
        mC58.mC4 = m14B8;
    }
    m14C0++;
    if (mC58.mC0 == 0 || m14B8 == 0) {
        fn_8016E970(3);
        if (m58C == 6) {
            Roar_unk();
        }
    } else {
        if (m14B8 != 0) {
            switch (m58C) {
            case 6:
                Roar_unk();
                break;
            case 7:
                fn_8045E548();
                break;
            case 8: {
                float frame = mMotion.mTracks[0].m08;
                if (frame >= mMotion.fn_80097D7C(0)) {
                    EndMode_unk();
                }
                fn_8045ABB4(m14E0, 0.0f, m568);
                break;
            }
            case 9: {
                mMotion.mTracks[0].m0C = mStatus.fn_8012DB04();
                float frame = mMotion.mTracks[0].m08;
                if (frame >= mMotion.fn_80097D7C(0)) {
                    EndMode_unk();
                } else if (mMotion.mTracks[0].m08 >= 57.0f && mMotion.mTracks[0].m08 <= 65.0f) {
                    Hit_unk(this);
                }
                break;
            }
            case 10:
                fn_8045E780();
                break;
            case 11:
                if (m14BC == 0) {
                    if (mMotion.mTracks[0].m08 >= 104.0f) {
                        m14BC = 1;
                        m12CC = 0.4f;
                        Throw_unk(this);
                    }
                } else {
                    float frame = mMotion.mTracks[0].m08;
                    if (frame >= mMotion.fn_80097D7C(0)) {
                        for (int i = 0; i < 11; i++) {
                            mCapsules[i].m20 = 0;
                        }
                        EndMode_unk();
                    }
                }
                break;
            case 12:
                fn_8045D3A4();
                break;
            case 14:
                fn_8045DF34();
                break;
            case 13: {
                float frame = mMotion.mTracks[0].m08;
                if (frame >= mMotion.fn_80097D7C(0)) {
                    StartCharge_unk(this);
                }
                break;
            }
            case 15: {
                Fall_unk(this);
                float frame = mMotion.mTracks[0].m08;
                if (frame >= mMotion.fn_80097D7C(0)) {
                    EndMode_unk();
                }
                break;
            }
            case 2:
                vfEC();
                break;
            default:
                if (m55C != 6) {
                    fn_8016E970(3);
                    fn_80170A20(m14B8, -1.0f, 0);
                }
                fn_8045B82C();
                if (m55C != 6) {
                    fn_8045BFFC();
                }
                break;
            }
        }
        switch (m18CC) {
        case 1:
            if (m18D0 == 0) {
                fn_8045EDEC(m18C8);
            }
            break;
        case 2:
            UpdateBoth_unk(this);
            break;
        }
        fn_8045CB24();
        if (m18EC == 0 && lbl_8087F430->fn_80370A78(0xCE) == 2) {
            m18EC = 1;
        }
        if (m195C > 0 && ++m195C > 150) {
            if (lbl_8087F430->fn_80370A78(0xD1) == 0) {
                lbl_8087F430->fn_80370AE4(0xD1, 1);
            }
        }
    }
    if (m197C != 0 && m58C != 15) {
        mPos.y = -20.0f;
    }
    fn_8014C540();
    fn_80145334();
    fn_8045F4CC();
    if (m197C == 0 && m18F4 != 0) {
        atn::Vector3 d = m18F4->mPos - mPos;
        d.y = 0.0f;
        if (d.LengthSq_unk() < 225.0f && m1960->m54 == 2) {
            GimmickMsg_unk gm(3);
            m1960->vf40(&gm);
            PlayMode_unk(15, 0x38);
            m197C = 1;
            m574.y = 0.0f;
        }
    }
}

void LastCocoonImago::vf3C(HitMsg_unk* msg, int) {
    if (m58C == 12 && msg->mData->mId != 0x5BC) {
        return;
    }
    // inferred: HitMsg_unk+0x40 is the index of the part hit (as in game/Em205Ogre.cpp)
    if (*(int*)&msg->m3C[4] == 3) {
        if (m18F8->m54 == 3 || m18F8->m54 == 4) {
            return;
        }
        if (++m1958 > 3) {
            GimmickMsg_unk gm;
            atn::Vector3 d = mPos - m1948;
            if ((float)sqrt(d.x * d.x + d.z * d.z) < 30.0f) {
                gm.mType = 3;
                m14BC = 0;
                m14C0 = 0;
                m590 = lbl_8087F048->fn_800F8548();
                m58C = 14;
                fn_8016E970(3);
                mMotion.m34C = 1;
                mMotion.mTracks[0].m20 = 1.0f;
                mMotion.mTracks[0].m0C = 1.0f;
                mMotion.fn_80097C08(0, 0x2F, 0.0f, 0, 0, 1, 0.1f);
                m574 = lbl_807C7030;
            } else {
                gm.mType = 4;
                m195C = 1;
            }
            m18F8->vf40(&gm);
            m18FC.mFlags &= ~1;
        } else {
            GimmickMsg_unk gm;
            gm.mType = m1958 % 2 == 0 ? 2 : 6;
            m18F8->vf40(&gm);
            if (lbl_8087F430->fn_80370A78(0xD3) == 0) {
                lbl_8087F430->fn_80370AE4(0xD3, 1);
            }
        }
        return;
    }
    msg->m10 *= 0.0f;
    if (m58C == 14 || m58C == 12) {
        msg->m0C |= 0x80;
    } else if (!IsDown_unk() && !msg->mData->m90.Check(0x80000)) {
        msg->m0C |= 8;
    }
    if (*(int*)&msg->m3C[4] == 1) {
        msg->m0C |= 0x80000000;
        msg->m0C &= ~8;
        fn_80232B7C(0, 0);
        PlayEfp_unk(&m196C, &mMotion);
    }
    fn_80151448(msg);
    vf40(msg);
}

// inferred: hit point ratio (weak copy 0x8029F3AC of game/Em203GreaterDaemonRedMp.cpp)
static inline float fn_8029F3AC(CharaStatus* status) {
    if (status->mParamB.m84 > 0) {
        return status->m04 / status->mParamB.m84;
    }
    return 0.0f;
}
// inferred: starts a knockback mode (7 or 8) pushed along `dir` (name invented)
inline void LastCocoonImago::Knockback_unk(atn::Vector3 dir, int mode, int motion) {
    m14BC = 0;
    m14C0 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = mode;
    fn_8016E970(3);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, motion, 0.0f, 0, 1, 1, 0.025f);
    atn::Vector3 n = dir;
    n.Normalize_unk();
    atn::Vector3 push = dir;
    push.y *= 0.3f;
    SetM6B8_unk(push);
    m14E0 = atn::Vector3(-n.x, -n.y, -n.z).ToRotation_unk();
}

// inferred: hit reaction: the attack 0x1791 pushes it (towards the place m18F4 while m18EC is set), the
// hits of part 1 with a power of 3 or more knock it back; asks for help at 70 % of the hit points
void LastCocoonImago::vf40(HitMsg_unk* msg) {
    if (m58C == 12) {
        return;
    }
    if (m58C == 14) {
        if ((mStatus.m0C & 0x20) == 0x20) {
            fn_8045EB60();
        }
        return;
    }
    if ((mStatus.m0C & 0x20) == 0x20) {
        fn_8045EB60();
        return;
    }
    if (msg->mData->mId == 0x1791) {
        atn::Vector3 dir = msg->m28 * 0.5f;
        if (m18EC != 0) {
            if (lbl_8087F430->fn_80370A78(0xCF) == 0) {
                lbl_8087F430->fn_80370AE4(0xCF, 1);
            }
            dir = m18F4->mPos - mPos;
            dir.y = 0.0f;
            dir.Normalize_unk();
            dir *= 0.5f;
        }
        if (m197C == 0) {
            Knockback_unk(dir, 7, 0x14A);
        }
    } else if (*(int*)&msg->m3C[4] == 1) {
        if (msg->mData->m3C >= 3 && m58C != 7) {
            atn::Vector3 dir = msg->m28 * 5.0f;
            dir.y = 0.0f;
            if (m18EC != 0) {
                dir *= 0.1f;
            }
            if (m197C == 0) {
                Knockback_unk(dir, 8, 0x33);
            }
        }
        m18D4[1].mCount = 15;
    }
    if (m18EC == 0 && fn_8029F3AC(&mStatus) < 0.7f) {
        if (lbl_8087F430->fn_80370A78(0xCE) == 0) {
            lbl_8087F430->fn_80370AE4(0xCE, 1);
        }
    }
}

atn::Vector3 LastCocoonImago::vf64(int center) {
    atn::Vector3 result = mPos;
    if (center == 0) {
        result = mPos;
    } else if (m18D0 != 0 && m58C != 12) {
        result = m624.mData[m18C8].m04.mCenter;
    }
    return result;
}

// inferred: the three attacks of the imago: nodes, two values, a radius and the wait before the first one
// (names invented)
struct ImagoAttack_unk {
    const char* mNode0;
    const char* mNode1;
    const char* mNode2;
    int m0C;
    int m10;
    float mRadius;
    int mWait;
};
static const ImagoAttack_unk sImagoAttacks_unk[3] = {
    {"reference", "", "", -1, -1, 25.0f, 0},
    {"head", "", "em206_body_l", 100, 200, 12.0f, 1000},
    {"spine1", "", "", -1, -1, 30.0f, 1000},
};

// inferred: hit capsules of the body: two nodes and a radius (vf20; names invented)
struct ImagoCapsule_unk {
    const char* mFrom;
    const char* mTo;
    float mRadius;
};
static const ImagoCapsule_unk sImagoCapsules_unk[11] = {
    {"neck", "ef_eye", 8.0f},
    {"spine", "neck", 20.0f},
    {"rightleg", "rightfoot", 10.0f},
    {"rightupleg", "rightleg", 10.0f},
    {"leftleg", "leftfoot", 10.0f},
    {"leftupleg", "leftleg", 10.0f},
    {"righthand", "rightmiddle3", 10.0f},
    {"rightarm", "righthand", 10.0f},
    {"lefthand", "leftmiddle1", 10.0f},
    {"leftarm", "lefthand", 10.0f},
    {"tail1", "tail3", 15.0f},
};

inline void LastCocoonImago::ResetAttacks_unk() {
    for (int i = 0; i < 3; i++) {
        m18D4[i].mWait = sImagoAttacks_unk[i].mWait;
        m18D4[i].mCount = 0;
    }
}

inline void LastCocoonImago::SetMode_unk(int mode) {
    m14BC = 0;
    m14C0 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    vf48();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    m58C = mode;
    fn_8016E970(3);
}

// inferred: name of the character, unless the current target is its sphere
int LastCocoonImago::vfB8(wchar_t* name) {
    if (lbl_8087F048 != 0 && lbl_8087F048->m3E2E8 != &m18FC && m5C != 0 && m5C->mC4 > 0 && lbl_8087F430 != 0) {
        GameMessage* entry = lbl_8087F430->mMessages.fn_803B3B38(m5C->mC4);
        if (entry != 0) {
            wcscpy(name, entry->mText);
            return 1;
        }
    }
    return 0;
}

// inferred: false while the cursor is on its own sphere m18FC (GameUI 0x803DBD44)
int LastCocoonImago::vfBC(atn::ColliBase* target) {
    return target != &m18FC;
}

// inferred: a + (b - a) * t with the points by value (their copies are the temporaries below the item in the
// original stack; name invented)
static inline atn::Vector3 ImagoLerpV_unk(atn::Vector3 pa, atn::Vector3 pb, float t) {
    return (pb - pa) * t + pa;
}

// inferred: damage spheres: the three attack nodes (between the two nodes when both exist) and m1948;
// the original clears mFlagB29 at the end (it was missing)
void LastCocoonImago::vf50() {
    Item14_unk item;
    for (int i = 0; i < 3; i++) {
        MtxPtr a = mMotion.GetNodeMtx_unk(sImagoAttacks_unk[i].mNode0);
        MtxPtr b = mMotion.GetNodeMtx_unk(sImagoAttacks_unk[i].mNode1);
        if (a != 0) {
            if (b != 0) {
                item.m04.mCenter = ImagoLerpV_unk(((atn::Matrix3x4*)a)->GetTrans_unk(),
                                                  ((atn::Matrix3x4*)b)->GetTrans_unk(), 0.6f);
            } else {
                item.m04.mCenter = ((atn::Matrix3x4*)a)->GetTrans_unk();
            }
            item.m04.mRadius = sImagoAttacks_unk[i].mRadius;
            m624.push_back(item);
        }
    }
    item.m04.mCenter = m1948;
    item.m04.mRadius = m1954;
    m624.push_back(item);
    mFlagB29 = 0;
}

// inferred: a + (b - a) * t (name invented)
inline atn::Vector3 ImagoLerp_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
// inferred: front direction and node position (as Em206CocoonMp::vf54, its twin; names invented)
inline atn::Vector3 ImagoFront_unk(const atn::Vector3& rot) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    Mtx r;
    PSMTXRotRad(r, 'y', rot.y);
    PSMTXMultVec(r, &v, &v);
    return v;
}
inline atn::Vector3 ImagoNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}
void LastCocoonImago::vf54() {
    if (m624.mSize != 0) {
        for (int i = 0; i < 3; i++) {
            if (i == 0) {
                m624.mData[i].m04.mCenter = mPos - ImagoFront_unk(mRot) * 3.0f;
                m624.mData[i].m04.mCenter.y += 0.5f * sImagoAttacks_unk[i].mRadius;
            } else {
                MtxPtr a = mMotion.GetNodeMtx_unk(sImagoAttacks_unk[i].mNode0);
                MtxPtr b = mMotion.GetNodeMtx_unk(sImagoAttacks_unk[i].mNode1);
                if (a != 0) {
                    if (b != 0) {
                        m624.mData[i].m04.mCenter = ImagoLerp_unk(ImagoNodePos_unk(a), ImagoNodePos_unk(b), 0.6f);
                    } else {
                        m624.mData[i].m04.mCenter = ImagoNodePos_unk(a);
                    }
                }
            }
        }
        m624.mData[3].m04.mCenter = m1948;
    }
}

struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
extern "C" atn::RenderConfig* lbl_8087EFA8;

// NONMATCHING: 96.28% - float registers (dt, speed, move) and stack slots
// inferred: turns towards `rot` and walks (when `move` is over a third) at `speed`, with gravity, the push
// m6B8 and the collision sweep; leans with the turn (m584)
// logica revisada 2026-12-23
void LastCocoonImago::fn_8045ABB4(const atn::Vector3& target, float move, float speed) {
    if (m197C != 0) {
        move = 0.0f;
    }
    atn::Vector3 pos = mPos;
    atn::Vector3 rot = mRot;
    m14C8 = 0;
    float d = atn::WrapAngle_unk(target.y - rot.y);
    float dt = lbl_8087EFA8->m3A4;
    float step = d * (m56C * (1.0f + 0.75f * atn::Abs_unk(d / 3.1415927f)));
    if (step < 0.034906585f) {
        m14C8 = 1;
    }
    rot.y += step;
    atn::Vector3 vel(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(rot.y);
    PSMTXMultVec(m.m, &vel, &vel);
    if (move > 0.33333334f) {
        vel *= 0.33333334f * speed;
        m14C8 = 1;
    } else {
        vel *= 0.0f;
    }
    if (m58C != 7 && m58C != 8) {
        vf24();
    }
    int fps = lbl_8087F0A8->m030;
    vel.y += 2.0f * (dt * (-98.1f / (float)(fps * fps)));
    vel.x += m6B8.x * MIN(1.0f, dt);
    vel.z += m6B8.z * MIN(1.0f, dt);
    vel.y += m6B8.y;
    atn::Vector3 friction(m6B8.x * MIN(1.0f, 0.19999999f * dt), m6B8.y * MIN(1.0f, 0.19999999f * dt),
                          m6B8.z * MIN(1.0f, 0.19999999f * dt));
    m6B8.x -= friction.x;
    m6B8.z -= friction.z;
    m6B8.y = 0.0f;
    if (m6B8.Length_unk() < 0.1f) {
        m6B8.x = 0.0f;
        m6B8.y = 0.0f;
        m6B8.z = 0.0f;
    }
    if (vel.y < -12.0f) {
        vel.y = -12.0f;
    }
    atn::ColliResult_unk result;
    atn::Vector3 oldPos = pos;
    Sphere_unk sphere;
    sphere.mCenter = m614;
    sphere.mRadius = m620;
    lbl_8087EE98->fn_8004D388(&result, &sphere.mCenter, &vel, fn_80179D44() | 0x80000000, &mColli, 0, sphere.mRadius);
    pos = result.m10;
    pos -= m5A4;
    pos.y -= sphere.mRadius;
    m634 = result.m34 != 0 ? *(int*)result.m34 : -1;
    atn::Vector3 moved = vel + (pos - oldPos);
    float lean = 0.0f;
    if (PSVECSquareMag(&moved) > 0.001f && move > 0.001f) {
        lean = atn::WrapAngle_unk(moved.GetNormalize().ToRotation_unk().y - mRot.y);
    }
    lean *= 2.0f;
    m584 = MAX(MIN(m584 - 0.5f * lean, 1.0471976f), -1.0471976f) * 0.9f;
    mPos = pos;
    mRot = rot;
    mRot.x = atn::WrapAngle_unk(mRot.x);
    mRot.y = atn::WrapAngle_unk(mRot.y);
    mRot.z = atn::WrapAngle_unk(mRot.z);
    m574 = atn::Vector3(0.0f, 0.0f, 0.0f);
    m630 = 0;
    m610 = 0;
}

void LastCocoonImago::vf24() {
    if (m55C == 6 && mControl && !mControl->vf3C()) {
        return;
    }
    if (m197C) {
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x3B, 0.0f, 1, 0, 1, 0.025f);
    } else if (m14C8 != 0) {
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x14, 0.0f, 1, 0, 1, 0.025f);
    } else {
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 2, 0.0f, 1, 0, 1, 0.025f);
    }
}

// inferred: sets the segment and radius of a capsule (as in Em204BigMulue; name invented)
static inline void SetCapsule_unk(atn::ColliCapsule& c, const atn::Vector3& a, const atn::Vector3& b, float r) {
    c.m3C = a;
    c.m48 = b;
    c.m54 = r;
}

// inferred: m620 set first, the sphere filled through a local declared after the loop, the copies of the
// capsules through SetCapsule_unk and the head through VecAssign_unk
// inferred: places the collision capsule, the hit capsules of the body and the sphere
void LastCocoonImago::vf20() {
    m620 = m5B0;
    m614 = mPos + m5A4;
    m614.y += m620;
    atn::Vector3 a = m614;
    atn::Vector3 b = a;
    b.y += m5B4 - 2.0f * m620;
    mColli.m3C = a;
    mColli.m48 = b;
    mColli.m54 = m620;
    for (int i = 0; i < 11; i++) {
        float r = sImagoCapsules_unk[i].mRadius;
        a = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk(sImagoCapsules_unk[i].mFrom))->GetTrans_unk();
        b = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk(sImagoCapsules_unk[i].mTo))->GetTrans_unk();
        SetCapsule_unk(mCapsules[i], a, b, r);
    }
    atn::ColliSphereShape_unk sphere;
    sphere.mCenter = m1948;
    sphere.mRadius = m1954;
    m18FC.mSphere = sphere;
    atn::VecAssign_unk(m148C, ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk());
    m1498 = 13.0f;
}

extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
// inferred: walk of the mode 7: towards the place m18F4 while the leader is the target and the place is
// nearer (and ahead), otherwise towards the target; stops near it
void LastCocoonImago::fn_8045B82C() {
    float move = 0.0f;
    atn::Vector3 rot = mRot;
    float speed = 1.0f;
    bool fast = (mStatus.m0C & 8) == 8 || (mStatus.m0C & 0x200) == 0x200;
    if (!fast) {
        speed *= 2.0f;
    }
    if (m55C == 7) {
        int done = 0;
        if (m18EC != 0 && m14B8 == lbl_8087F8A0->mHead) {
            atn::Vector3 toPlace(m18F4->mPos.x - mPos.x, m18F4->mPos.y - mPos.y, m18F4->mPos.z - mPos.z);
            atn::Vector3 toTarget(m14B8->mPos.x - mPos.x, m14B8->mPos.y - mPos.y, m14B8->mPos.z - mPos.z);
            toPlace.y = 0.0f;
            toTarget.y = 0.0f;
            if (toPlace.LengthSq_unk() < toTarget.LengthSq_unk()) {
                if (toPlace.LengthSq_unk() > 25.0f) {
                    toPlace.Normalize_unk();
                    toTarget.Normalize_unk();
                    if (PSVECDotProduct(&toPlace, &toTarget) > 0.70710677f) {
                        done = 1;
                        move = 1.0f;
                        rot = toPlace.ToRotation_unk();
                    }
                } else {
                    move = 0.0f;
                    rot = toPlace.ToRotation_unk();
                    done = 1;
                }
            }
        }
        if (done == 0) {
            atn::Vector3 dir;
            CharaTask* target = m14B8;
            dir = target->mPos - mPos;
            dir.Normalize_unk();
            move = (m14B8->mPos - mPos).Length_unk() < 60.0f ? 0.0f : 1.0f;
            rot = dir.ToRotation_unk();
        }
    } else if (m55C == 6) {
        fn_8013A258();
        return;
    }
    fn_8045ABB4(rot, move, m568 * speed);
}

// inferred: starts the attack `mode` with its motion towards `v` (name invented)
static inline void Attack_unk(LastCocoonImago* self, atn::Vector3 v, int mode, int motion) {
    self->PlayMode_unk(mode, motion);
    self->m14D4 = v;
}
// inferred: choice of the attack: lunge to the place m18F4 when the gimmick m1960 is ready, otherwise after
// a wait the charge (mode 11), the lunge (mode 10) or the bite (mode 9, motion 0x156) by distance and angle
void LastCocoonImago::fn_8045BFFC() {
    if (m14B8 == 0) {
        return;
    }
    if (m197C == 0 && m1960 != 0 && m1960->m54 == 1) {
        atn::Vector3 d = m18F4->mPos - mPos;
        d.y = 0.0f;
        if (d.LengthSq_unk() < 324.0f) {
            Attack_unk(this, Front_unk(), 10, 0x14D);
            return;
        }
    }
    bool fast = (mStatus.m0C & 8) == 8 || (mStatus.m0C & 0x200) == 0x200;
    int wait = 120;
    if (!fast) {
        wait = 60;
    }
    if (m18EC != 0) {
        wait *= 2;
    }
    if (m14C0 <= wait) {
        return;
    }
    if (m14D0 >= 5 || m14C0 > wait * 2) {
        if (m197C != 0) {
            Charge_unk();
        } else if (m18EC != 0) {
            if (m18F0 != 0) {
                Attack_unk(this, Front_unk(), 10, 0x14D);
                if (lbl_8087F430->fn_80370A78(0xD2) == 0) {
                    lbl_8087F430->fn_80370AE4(0xD2, 1);
                }
            } else {
                Charge_unk();
            }
        } else {
            Charge_unk();
        }
        m14D0 = 0;
        return;
    }
    atn::Vector3 target = m14B8->mPos;
    atn::Vector3 dir = target - mPos;
    float dist = dir.Length_unk();
    dir.Normalize_unk();
    atn::Vector3 front = Front_unk();
    float dot = PSVECDotProduct(&front, &dir);
    if (dot >= (float)cos(60.0)) {
        if (dist < 60.0f) {
            Attack_unk(this, dir, 9, 0x156);
            m14D0++;
        } else if (dist < 120.0f) {
            if (m197C == 0) {
                Attack_unk(this, dir, 10, 0x14D);
            }
            m14D0++;
        }
    }
}

// inferred: position and rotation (from a direction) of an appearing imago; the whole body of vf80 is an inline
// as in Em316LastLaser (names invented)
static inline void SetRotTo_unk(CharaTask* chara, atn::Vector3 v) {
    v.fn_80139F60();
    chara->mRot = v;
}
static inline void Appear_unk(LastCocoonImago* self, const atn::Vector3& pos, const atn::Vector3& dir) {
    self->m14BC = 0;
    self->m14C0 = 0;
    self->m590 = lbl_8087F048->fn_800F8548();
    self->m58C = 6;
    self->fn_8016E970(3);
    self->mMotion.m34C = 1;
    self->mMotion.mTracks[0].m20 = 1.0f;
    self->mMotion.mTracks[0].m0C = 1.0f;
    self->mMotion.fn_80097C08(0, 2, 1.0f, 0, 1, 1, 0.025f);
    self->mPos = pos;
    self->mMotion.mTracks[0].m08 = 0.0f;
    SetRotTo_unk(self, dir);
    self->fn_80144710();
    self->mMotion.CalcMatrixStack(atn::ModelNodeCallback_unk());
}

// inferred: placed at pos facing dir, in mode 6 (motion 2)
void LastCocoonImago::vf80(const atn::Vector3& pos, const atn::Vector3& dir) {
    Appear_unk(this, pos, dir);
}

extern "C" double sin(double x);
// inferred: pulsing glow of the body (frame counter m1978, `speed` degrees per frame); name invented
static inline float ImagoGlow_unk(const int& frame, float speed) {
    return 0.6f * MIN(1.0f, 0.5f * (float)sin(0.017453292f * (speed * frame)) + 0.5f) + 0.2f;
}

// NONMATCHING: 97.01% - registers of the three channels (set from b: b = glow; g = b; r = b, so MWCC keeps
// three registers and multiplies each one)
// inferred: colours of the body parts: pulsing glow, faded in and out by the frame of the motion in the
// modes 9, 10 and 12
// logica revisada 2026-12-23
void LastCocoonImago::fn_8045CB24() {
    float b = ImagoGlow_unk(m1978, 4.0f);
    float g = b;
    float r = b;
    switch (m58C) {
    case 9:
        if (mMotion.mTracks[0].m08 < 20.0f) {
            float k = 1.0f - mMotion.mTracks[0].m08 / 20.0f;
            r *= k;
            g *= k;
            b *= k;
        } else if (mMotion.mTracks[0].m08 < 86.0f) {
            if (mMotion.mTracks[0].m08 < 71.0f) {
                g = MIN(1.0f, MAX(0.0f, (mMotion.mTracks[0].m08 - 30.0f) / 20.0f));
            } else {
                g = MIN(1.0f, MAX(0.0f, 1.0f - (mMotion.mTracks[0].m08 - 71.0f) / 15.0f));
            }
            r = g;
            m1978 = 0x43;
            b = 0.0f;
        } else {
            float k = MIN(1.0f, (mMotion.mTracks[0].m08 - 76.0f) / 30.0f);
            r *= k;
            m1978 = 0x43;
            g *= k;
            b *= k;
        }
        break;
    case 10:
        if (mMotion.mTracks[0].m08 < 20.0f) {
            float k = 1.0f - mMotion.mTracks[0].m08 / 20.0f;
            r *= k;
            g *= k;
            b *= k;
        } else if (mMotion.mTracks[0].m08 < 65.0f) {
            if (mMotion.mTracks[0].m08 < 50.0f) {
                g = MIN(1.0f, MAX(0.0f, (mMotion.mTracks[0].m08 - 20.0f) / 20.0f));
            } else {
                g = MIN(1.0f, MAX(0.0f, 1.0f - (mMotion.mTracks[0].m08 - 50.0f) / 15.0f));
            }
            r = g;
            m1978 = 0x43;
            b = g;
        } else {
            float k = MIN(1.0f, (mMotion.mTracks[0].m08 - 65.0f) / 15.0f);
            r *= k;
            m1978 = 0x43;
            g *= k;
            b *= k;
        }
        break;
    case 12:
        if (mMotion.mTracks[0].m08 > 140.0f) {
            b = ImagoGlow_unk(m1978, 64.0f);
            g = b;
            r = b;
            float end = mMotion.fn_80097D7C(0) - 120.0f;
            if (mMotion.mTracks[0].m08 > end) {
                float k = MAX(0.0f, 1.0f - (mMotion.mTracks[0].m08 - end) / 90.0f);
                r *= k;
                g *= k;
                b *= k;
            }
        } else {
            b = ImagoGlow_unk(m1978, 16.0f);
            g = b;
            r = b;
        }
        break;
    case 7:
    case 8:
    case 14:
        b = ImagoGlow_unk(m1978, 16.0f);
        g = b;
        r = b;
        break;
    }
    Color4f_unk one;
    Color4f_unk cb;
    Color4f_unk cg;
    Color4f_unk cr;
    cr.r = r;
    cr.g = r;
    cr.b = r;
    cr.a = 1.0f;
    cg.r = g;
    cg.g = g;
    cg.b = g;
    cg.a = 1.0f;
    cb.r = b;
    cb.g = b;
    cb.b = b;
    cb.a = 1.0f;
    one.r = 1.0f;
    one.g = 1.0f;
    one.b = 1.0f;
    one.a = 1.0f;
    mMotion.fn_80094958("em206_body_l", &cr, &one, &one);
    mMotion.fn_80094958("em206_tail_l", &cr, &one, &one);
    mMotion.fn_80094958("em206_rarm_l", &cg, &one, &one);
    mMotion.fn_80094958("em206_larm_l", &cb, &one, &one);
    m1978++;
}

void LastCocoonImago::vf38(int enable) {
    for (int i = 0; i < 11; i++) {
        if (enable) {
            mCapsules[i].mFlags |= 1;
        } else {
            mCapsules[i].mFlags &= ~1;
        }
    }
}

void LastCocoonImago::vfEC() {
    if (m18F8->m54 == 5 && m18F8->vf38() != 0) {
        // inferred: the model is read again before each access (a local per access keeps the constants
        // out of the saved registers)
        atn::Model* model = m18F8->vf38();
        model->mTracks[0].m0C = 1.0f;
        model = m18F8->vf38();
        if (model->mTracks[0].m08 < 201.0f) {
            model = m18F8->vf38();
            model->mTracks[0].m08 = 201.0f;
        }
    }
    if (m14C0 == 120) {
        LastCocoonImago::vf38(0);
        if (lbl_8087F430->fn_80370A78(0xCD) == 0) {
            lbl_8087F430->fn_80370AE4(0xCD, 1);
        }
    } else {
        mMotion.fn_80097D7C(0);
    }
}

extern "C" double tan(double x);
extern "C" double atan(double x);
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
#include "atn/Xsca_unk.h"
// inferred: camera of the game task (as GameCam_unk of game/Em309Ghoul.cpp; name invented)
static inline const Camera_unk& GameCam_unk(const GameTask* task) {
    return task->mCamera.mCamera;
}
// inferred: rotation y * x * z with the three axes in an inline of their own (stack order of the original; names
// invented)
static inline void ImagoAxesOf_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    if (r.y != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', r.y);
    }
    if (r.x != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', r.x);
    }
    if (r.z != 0.0f) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', r.z);
    }
}
static inline atn::Matrix3x4& ImagoRotationOf_unk(atn::Matrix3x4& rot, const atn::Vector3& r) {
    rot.SetIdentity();
    ImagoAxesOf_unk(rot, r);
    return rot;
}
static inline void ImagoTurn_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    Mtx t;
    atn::Matrix3x4 rot;
    PSMTXConcat(m.m, ImagoRotationOf_unk(rot, r).m, t);
    __MtxCopy(m.m, t);
}
// inferred: PlayEfp_unk with the manager as a parameter (0x8045DCF8 loads it before the constants; name invented)
static inline void PlayEfpM_unk(atn::EffectManager* mgr, atn::EfpFile* efp, void* model) {
    atn::Vector3 pos;
    atn::Vector3 rot;
    rot.Set_unk(0.0f, 0.0f, 0.0f);
    pos.Set_unk(0.0f, 0.0f, 0.0f);
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: mode 12: the camera follows the xsca curves "cm000_em206_00" around the imago until the motion ends
// (then the capsules are disabled), effects and sounds at fixed frames, and from frame 200 the field camera
// blends back and the imago goes to mode 14 (motions 0x2F, 0x30) and tells the gimmick m18F8 (message 3)
// logica revisada 2026-12-23
void LastCocoonImago::fn_8045D3A4() {
    XsfCurveSet_unk* curve = ((Xsca_unk*)m1964.fn_804786F8())->fn_805BDCBC(0);
    atn::Vector3 eye;
    atn::Vector3 target;
    curve->fn_805BF410(mMotion.mTracks[0].m08, &eye.x, 1, 2, 3);
    curve->fn_805BF410(mMotion.mTracks[0].m08, &target.x, 7, 8, 9);
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, mPos.x, mPos.y, mPos.z);
    ImagoTurn_unk(m, atn::Vector3(0.0f, mRot.y, 0.0f));
    PSMTXMultVec(m.m, &eye, &eye);
    PSMTXMultVec(m.m, &target, &target);
    atn::Camera camera(GameCam_unk(lbl_8087F430));
    camera.mPos = eye;
    camera.mTarget = target;
    float fov = curve->fn_805BF204(mMotion.mTracks[0].m08, 0);
    float aspect = camera.mAspect;
    camera.mFovy = 2.0f * (float)atan((float)tan(0.5f * (0.017453292f * fov)) / aspect);
    camera.fn_8004B378();
    float frame = mMotion.mTracks[0].m08;
    if (frame < mMotion.fn_80097D7C(0)) {
        fn_8008B964()->SetCamera_unk(camera);
    } else {
        LastCocoonImago::vf38(0);
    }
    frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0) - 30.0f && lbl_8087F430->fn_80370A78(0xCD) == 0) {
        lbl_8087F430->fn_80370AE4(0xCD, 1);
    }
    if ((m14BC == 0 && mMotion.mTracks[0].m08 > 139.0f) || (m14BC == 1 && mMotion.mTracks[0].m08 > 144.0f) ||
        (m14BC == 2 && mMotion.mTracks[0].m08 > 150.0f) || (m14BC == 3 && mMotion.mTracks[0].m08 > 155.0f) ||
        (m14BC == 4 && mMotion.mTracks[0].m08 > 170.0f) || (m14BC == 5 && mMotion.mTracks[0].m08 > 190.0f) ||
        (m14BC == 6 && mMotion.mTracks[0].m08 > 220.0f)) {
        m14BC++;
        fn_80232B7C(0, 0);
        PlayEfpM_unk(lbl_8087F3C0, &m196C, &mMotion);
        if (m14BC % 2 == 0) {
            fn_800C344C("SE_EM206_011", &mPos, 0, -1, 1.0f);
        }
    }
    frame = mMotion.mTracks[0].m08;
    if (frame >= 140.0f && frame < mMotion.fn_80097D7C(0) - 10.0f) {
        lbl_8087EFA8->m240.mEnabled = 1;
    } else {
        lbl_8087EFA8->m240.mEnabled = 0;
    }
    if (mMotion.mTracks[0].m08 >= 200.0f && (mStatus.m0C & 0x20) != 0x20) {
        lbl_8087F430->mCamera.fn_80392D2C(&camera, 0.033333335f);
        m14BC = 0;
        m14C0 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m58C = 14;
        fn_8016E970(3);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x2F, 0.0f, 0, 0, 1, 0.1f);
        m574 = lbl_807C7030;
        mMotion.fn_80097C08(0, 0x30, 0.0f, 1, 0, 1, 0.025f);
        m14BC = 2;
        GimmickMsg_unk msg(3);
        m18F8->vf40(&msg);
        lbl_8087EFA8->m240.mEnabled = 0;
    }
}

extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" GameUI* lbl_8087F490;
extern "C" GameConfig_unk* lbl_8087F0A8; // inferred: game settings (m48C: input)
extern "C" float PSVECMag(const atn::Vector3* v);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
// inferred: button hint of the UI with its defaults (as MulueUIHint_unk in game/Em204Mulue.cpp)
struct ImagoUIHint_unk : public GameUIElem1C_unk {
    ImagoUIHint_unk(int a, int b) {
        m00 = a;
        m04 = b;
        m18 = 1;
    }
};

// inferred: the leader (name invented)
static inline PlayerTask* Leader_unk() { return lbl_8087F8A0->mHead; }
// inferred: mode 11: carries the gimmick m18F8 (its position follows the imago at the height m1948.y),
// shoots the skill 0x5BD from frame 85 and then waits for the player to thrust (chr::ControlThrustForCocoon)
void LastCocoonImago::fn_8045DF34() {
    if (m14BC == 0) {
        if (mMotion.mTracks[0].m08 < 60.0f) {
            atn::Vector3 pos = m18F8->m6C;
            pos = ImagoLerp_unk(pos, mPos, 0.05f);
            pos.y = m1948.y;
            m18F8->m6C = pos;
            m1948 = pos;
            atn::Vector3 rot = m18F8->m78;
            float turn = 0.05f * atn::WrapAngle_unk(mRot.y - rot.y);
            rot.y = atn::WrapAngle_unk(rot.y + turn);
            m18F8->m78 = rot;
        } else {
            atn::Vector3 pos = m18F8->m6C;
            pos = mPos;
            pos.y = m1948.y;
            m18F8->m6C = pos;
            m1948 = pos;
            atn::Vector3 rot = m18F8->m78;
            rot = mRot;
            m18F8->m78 = rot;
            if (mMotion.mTracks[0].m08 >= 85.0f) {
                m14BC++;
                HitInfo_unk* bullet = fn_80219E6C(0x5BD);
                atn::Vector3 at = mPos + Front_unk();
                BattleTask* mgr = lbl_8087F048;
                mgr->fn_800FAB80(Leader_unk(), bullet, mgr->fn_800F8548(), &at, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
            }
        }
    } else if (m14BC == 1) {
        atn::Vector3 pos = m18F8->m6C;
        pos = mPos;
        pos.y = m1948.y;
        m18F8->m6C = pos;
        m1948 = pos;
        atn::Vector3 rot = m18F8->m78;
        rot = mRot;
        m18F8->m78 = rot;
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14BC++;
            mMotion.fn_80097C08(0, 0x30, 1.0f, 1, 0, 1, 0.1f);
            if (lbl_8087F430->fn_80370A78(0xD0) == 0) {
                lbl_8087F430->fn_80370AE4(0xD0, 1);
            }
        }
    } else {
        m18F8->vf38()->mTracks[0].m08 = m18F8->vf38()->fn_80097D7C(0);
        PlayerTask* player = lbl_8087F8A0->mHead;
        atn::Vector3 d = player->mPos - mPos;
        d.y = 0.0f;
        if (PSVECMag(&d) < 80.0f) {
            int ok = player->fn_8016DDB0(0);
            if (player->m55C == 6 && player->m560 == 4) {
                ok = 1;
            }
            PSVECNormalize(&d, &d);
            if (PSVECDotProduct(&d, &(Front_unk())) < 0.0f) {
                ok = 0;
            }
            if (ok) {
                GameUI* ui = lbl_8087F490;
                if (ui != 0) {
                    ui->m764 = ImagoUIHint_unk(6, 0x11);
                }
                if (lbl_8087F0A8->mInput.fn_801231D0(0)) {
                    player->fn_80178208(new ((MemoryTag)3, "", "", 0) chr::ControlThrustForCocoon(player, this, 0x5BC));
                    fn_8045ECC4();
                    if (lbl_8087F490 != 0) {
                        lbl_8087F490->fn_803E3384();
                    }
                }
            }
        }
    }
}

void LastCocoonImago::fn_8045E548() {
    if (m14BC == 0) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14EC = 210;
            m14BC = 1;
            mMotion.fn_80097C08(0, 0x14B, 0.0f, 1, 1, 1, 0.025f);
        }
    } else if (m14BC == 1) {
        if (--m14EC < 0) {
            ResetAttacks_unk();
            m14BC = 2;
            mMotion.fn_80097C08(0, 0x14C, 0.0f, 0, 1, 1, 0.025f);
        }
    } else if (m14BC == 2) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            atn::Vector3 dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            atn::Matrix3x4 rot;
            rot.SetRotationY_unk(mRot.y);
            PSMTXMultVec(rot.m, &dir, &dir);
            dir *= 15.0f;
            atn::Vector3 pos = dir;
            m14BC = 0;
            m14C0 = 0;
            m590 = lbl_8087F048->fn_800F8548();
            m58C = 10;
            fn_8016E970(3);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 1, 1, 0.025f);
            m14D4 = pos;
            return;
        }
    }
    fn_8045ABB4(m14E0, 0.0f, m568);
}

extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: skill data
struct HitResult_unk;

void LastCocoonImago::fn_8045E780() {
    mMotion.mTracks[0].m0C = mStatus.fn_8012DB04();
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        m14BC = 0;
        m14C0 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m58C = 0;
        fn_8016E970(3);
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= 28.0f && frame <= 58.0f) {
        float t = mMotion.mTracks[0].m0C * lbl_8087EFA8->m3A4;
        atn::Vector3 dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        atn::Matrix3x4 m;
        m.SetRotationY_unk(mRot.y);
        PSMTXMultVec(m.m, &dir, &dir);
        mPos += dir * 3.75f * t;
        float turn = t * (0.15f * (m14D4.ToRotation_unk().y - mRot.y));
        mRot.y = atn::WrapAngle_unk(mRot.y + turn);
        frame = mMotion.mTracks[0].m08;
        if (frame >= 35.0f && frame <= 46.0f) {
            HitInfo_unk* bullet = fn_80219E6C(0x5B6);
            fn_80144710();
            lbl_8087F048->fn_800F8C6C(0, 0, this, bullet, m590, 0.0f, 30, -1);
        }
    }
}

__declspec(noinline) void LastCocoonImago::fn_8045EB60() {
    int fromHang = m58C == 14;
    SetMode_unk(2);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, fromHang ? 0x31 : 0x37, 0.0f, 0, 0, 1, 0.025f);
    mMotion.mTracks[0].m0C = 0.5f;
    if (fromHang) {
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.mTracks[0].m08 = 200.0f;
        GimmickMsg_unk msg;
        msg.mType = 5;
        m18F8->vf40(&msg);
    }
    m574 = lbl_807C7030;
}

// called with bl by fn_8045DF34 (MWCC would inline it there)
__declspec(noinline) void LastCocoonImago::fn_8045ECC4() {
    SetMode_unk(12);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x31, 0.0f, 0, 0, 1, 0.1f);
    m574 = lbl_807C7030;
    GimmickMsg_unk msg;
    msg.mType = 5;
    m18F8->vf40(&msg);
}

extern "C" int fn_80051B70(const atn::Vector3* line, const CharaTask::Sphere_unk* sphere); // inferred: segment hits
                                                                                             // sphere
// inferred: the field camera looks around (as in gmk/WindyItem.cpp; name invented)
inline bool ImagoLookMode_unk(int mode) {
    return mode == 3 || mode == 1 || mode == 4;
}
// inferred: result of a query (28 bytes: three -1 and four 0) that fn_8045EDEC builds and never reads: the original
// keeps its seven dead stores (0x8045EE5C-0x8045EE74: -1 at 0x1E0, 0xF4, 0x114 and 0 at 0x134, 0x154, 0x174, 0x194 of
// the stack) and the frame of 0x280 bytes. The same object is in Em206EggMonster::fn_802C5F5C. Names invented
struct AimResult_unk {
    AimResult_unk() : m00(-1), m04(-1), m08(-1), m0C(0), m10(0), m14(0), m18(0) {}
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
    int m18;
};
// inferred: helpers of the arrow (as in gmk/WindyItem.cpp; names invented)
static inline float AimDistance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECMag(&(a - b));
}
static inline void VecPut_unk(atn::Vector3& d, const atn::Vector3& v) {
    d = v;
}
// inferred: the sphere can be seen from `eye` (as CanSee_unk of gmk/WindyItem.cpp, other mask; name invented)
static inline int ImagoCanSee_unk(const atn::Vector3& eye, const CharaTask::Sphere_unk& sphere) {
    atn::Vector3 line[2];
    VecPut_unk(line[0], eye);
    line[1] = sphere.mCenter;
    float radius = sphere.mRadius;
    float len = AimDistance_unk(line[1], line[0]);
    if (!(atn::Abs_unk(len) < 1.1920929e-7f)) {
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= len - radius;
        line[1] += line[0];
    }
    return lbl_8087EE98->fn_8004ECC0(0, &line[0], &line[1], 0x80000000, 0, 0) == 0;
}

// inferred: arrow of the weak point `index` (sphere of m624): when the field camera looks around and the sphere is
// in front of it and visible, the UI shows the target (and the hint of the attack once); otherwise, when it is
// near (800) and visible, the UI shows it too
// logica revisada 2026-12-23
void LastCocoonImago::fn_8045EDEC(int index) {
    GameTask* field = (GameTask*)lbl_8087F430;
    CharaTask::Sphere_unk ball = m624.mData[index].m04;
    AimResult_unk result;
    if (field->mCamera.m7FC == 3 || field->mCamera.m7FC == 1 || field->mCamera.m7FC == 4) {
        atn::Vector3 line[2];
        line[0] = field->mCamera.mCamera.mPos;
        line[1] = field->mCamera.mCamera.mTarget;
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= 800.0f;
        line[1] += line[0];
        CharaTask::Sphere_unk item = ball;
        item.mRadius *= 1.4f;
        float dist = AimDistance_unk(item.mCenter, field->mCamera.mCamera.mPos);
        atn::Vector3 lo(-ball.mRadius, -ball.mRadius, 0.0f);
        atn::Vector3 hi(ball.mRadius, ball.mRadius, 0.0f);
        atn::Matrix3x4 view = field->mCamera.mCamera.mInvView;
        view.m[0][3] = 0.0f;
        view.m[1][3] = 0.0f;
        view.m[2][3] = 0.0f;
        PSMTXMultVec(view.m, &lo, &lo);
        PSMTXMultVec(view.m, &hi, &hi);
        atn::Vector3 p1 = ball.mCenter + lo;
        p1 = atn::RenderManager::instance_->GetScreenPosition(p1);
        atn::Vector3 p2 = ball.mCenter + hi;
        p2 = atn::RenderManager::instance_->GetScreenPosition(p2);
        atn::Vector2_unk center(0.5f * (p1.x + p2.x), 0.5f * (p1.y + p2.y));
        atn::Vector2_unk size(0.5f * atn::Abs_unk(p1.x - p2.x), 0.5f * atn::Abs_unk(p1.y - p2.y));
        int shown = 0;
        if (fn_80051B70(line, &item) != 0 && ImagoCanSee_unk(line[0], item)) {
            shown = 1;
            atn::Vector3 at(center.x, center.y, p1.z);
            lbl_8087F490->fn_803E3050(ball.mCenter, at, size, dist);
            int held;
            if (lbl_8087F0A8->m0B0 != 0) {
                held = lbl_8087F0A8->mInput.fn_801240B4(0x24);
            } else {
                held = 1;
            }
            if (held != 0 && m18D0 == 0 && index < 3) {
                lbl_8087F430->fn_80370AE4(sImagoAttacks_unk[index].m10, 1);
                m18D0 = 1;
            }
        }
        if (shown == 0 && dist < 800.0f && ImagoCanSee_unk(line[0], item)) {
            atn::Vector3 at(center.x, center.y, p1.z);
            lbl_8087F490->fn_803E3050(ball.mCenter, at, size, dist);
        }
    }
}

// inferred: the sphere of a ColliSphere read as one shape (name invented)
inline const atn::ColliSphereShape_unk& GetShape_unk(const atn::ColliSphere& c) {
    return *(const atn::ColliSphereShape_unk*)&c.mSphere;
}
// inferred: the segment and radius of a capsule (m3C-m57) read as one shape (name invented)
inline const atn::ColliCapsuleShape_unk& GetShape_unk(const atn::ColliCapsule& c) {
    return *(const atn::ColliCapsuleShape_unk*)&c.m3C;
}

void LastCocoonImago::fn_8045F4CC() {
    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
        if (g->m50 == 1 && g->vf5C() != 0) {
            atn::ColliSphere* colli = (atn::ColliSphere*)g->vf50();
            if (colli != 0) {
                atn::ColliSphereShape_unk s = GetShape_unk(*colli);
                int hit = 0;
                atn::ColliCapsuleShape_unk c = GetShape_unk(mColli);
                if (fn_80051B14(&s, &c)) {
                    hit = 1;
                }
                c = GetShape_unk(mCapsules[6]);
                if (fn_80051B14(&s, &c)) {
                    hit = 1;
                }
                c = GetShape_unk(mCapsules[8]);
                if (fn_80051B14(&s, &c)) {
                    hit = 1;
                }
                if (hit) {
                    GimmickMsg_unk msg;
                    msg.mType = 4;
                    g->vf40(&msg);
                }
            }
        }
    }
}

// inferred: frames 80-105 of the motion of state 11
int LastCocoonImago::vfE4() {
    if (m58C == 11) {
        float frame = mMotion.mTracks[0].m08;
        if (80.0f <= frame && frame <= 105.0f) {
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 98% - offsets in the string pool (lbl_80754DE0, the strings of the unwritten functions are missing)
// inferred: the four points of the body (right shoulder, spine, left shoulder, hips)
void LastCocoonImago::vfCC(atn::Vector3* out, const atn::Vector3& dir) {
    out[0] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightshoulder"))->GetTrans_unk();
    out[1] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine1"))->GetTrans_unk();
    out[2] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftshoulder"))->GetTrans_unk();
    out[3] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("hips"))->GetTrans_unk();
}

// NONMATCHING: 99.4% - offset of "head" in the string pool (see vfCC)
atn::Vector3 LastCocoonImago::vfD8(CharaTask* target) {
    atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    pos.y += 10.0f;
    return pos;
}

float LastCocoonImago::vfDC() {
    return 0.7f;
}

float LastCocoonImago::vfD4() {
    return 2.2f;
}

float LastCocoonImago::vf90() {
    return 5.0f;
}

LastCocoonImago::~LastCocoonImago() {}
