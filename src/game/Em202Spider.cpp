#include "game/PlayerManager.h"
#include "atn/SoundRef.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "game/PlayerTask.h"
#include "game/GameTask.h"
#include "game/Em202Spider.h"
#include "math/VecAssign_unk.h"
#include "atn/Material_unk.h"
#include "math/Vec.h"
#include "game/FriendManager.h"
#include "game/CharaStatus.h"
#include "atn/Csv.h"
#include "std/string.h"
#include "std/string_members.h"
#include "atn/ColliBase.h"
#include "game/BattleTask.h"
#include "game/GameSceneFind_unk.h"

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" int fn_800DC12C(const char* s); // inferred: string to int
extern "C" GameTask* lbl_8087F430;
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);

extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
// inferred: effect manager (class unknown), global instance at 0x8087F3C0
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" PlayerManager* lbl_8087F8A0;
// inferred: next character of the player lists (PlayerTask::mNext)
static inline CharaTask* NextChara_unk(CharaTask* chara) {
    return static_cast<PlayerTask*>(chara)->mNext;
}
extern "C" double cos(double x);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
#include "math/Color4f_unk.h"
// inferred: sends `id` to the gimmicks in a cone (game/SpecialEnemyBase.cpp)
extern "C" void fn_805A5078(atn::Vector3* pos, atn::Vector3* dir, int id, float radius, float angle);

// inferred: sounds of the spider
static const char* const sSe_unk[3] = {"SE_EM202_008", "SE_EM202_002", "SE_DG001_014"};
static const char* const sSeGroup_unk = "GROUP_DG001";

// inferred: size of a list through a reference (the clear() of MSL; as in game/Em301LShade.cpp)
template <class V>
static inline const unsigned int& SizeOf_unk(const V& v) {
    return v.mSize;
}
template <class V>
static inline void ClearList_unk(V& v) {
    unsigned int n = SizeOf_unk(v);
    v.mSize = SizeOf_unk(v) - n;
}

Em202Spider::Em202Spider(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14D8(0), m14DC(55.0f), m14E4(0), m14E8(0), m14EC(0), m14F0(0), m14FC(0),
      m1500(0), m1504(0), m1508(0), m150C(0), m1510(0), m1514(0), m1518(0), m151C(0), m1520(0), m1524(0),
      m1528(0), m152C(0), m1534(60), m1538(0), m153C(0.0f), m1544(0), m1548(0), m154C(1) {
    mFlag22 = 1;
    mStatus.mParamB.m9C |= 0x10;
    m55C = 3;
    ClearList_unk(m14C0);
    ClearList_unk(m14CC);
    m14F4[0] = 0;
    m14F4[1] = 0;
    m151C = 0;
    m14B8 = 0;
    m14BC = 0;
    std::string dir("database/chara/special/");
    std::string name("db_em202_00_00.csv");
    atn::Csv csv(info->m2C, strlen(info->m2C));
    do {
        const char* s = csv.fn_8005B9CC();
        if (s == 0 || strcmp(s, "") == 0) {
            break;
        }
        if (strncmp(s, "db_name=", 8) == 0) {
            name = s + 8;
        }
    } while (csv.fn_8005BBF8());
    std::string path = fn_8006AFF8(dir, name);
    m14B0.vf0C(path.c_str());
    m1550.LoadRequest("/effect/ef_uc019.efp");
    m155C.LoadRequest("/effect/ef_sk002b.eff");
    m1568.LoadRequest("/effect/ef_uc001.efp");
    m1574.LoadRequest("/effect/ef_sk002d.efp");
    m1580.LoadRequest("/effect/ef_uc007.efp");
    m158C.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202Spider::~Em202Spider() {}

// inferred: GameScene::FindPlace_unk with the array read inside the loop (as in game/Em208Queen.cpp)
static inline gs::WarpPoint* FindRoutePlace2_unk(GameScene* table, int id) {
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}
// inferred: as FindRoutePlace2_unk on the field table (register order of the place lookups of vf10)
static inline gs::WarpPoint* FindRoutePlace3_unk(int id) {
    GameScene* table = lbl_8087F430->m10D8;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

int Em202Spider::vf0C() {
    if (fn_8013655C() == 0 && (m1438 == 0 || (m1438->mFlags & 2) == 2) && m1550.IsLoading() == 0 &&
        m155C.IsLoading() == 0 && m1568.IsLoading() == 0 && m1574.IsLoading() == 0 &&
        m1580.IsLoading() == 0 && m158C.IsLoading() == 0 && m14B0.fn_80473F50() == 0) {
        if (m14B0.fn_80470580() != 0 && lbl_8087F430 != 0 && lbl_8087F430->m10D8 != 0) {
            atn::Csv csv((const char*)m14B0.fn_80470580(), m14B0.fn_8047059C());
            do {
                const char* key = csv.fn_8005B9CC();
                if (strcmp(key, "start_state") == 0) {
                    key = csv.fn_8005B9CC();
                    if (strcmp(key, "1st") == 0) {
                        m14E4 = 0;
                    } else if (strcmp(key, "2nd") == 0) {
                        m14E4 = 1;
                    }
                } else if (strcmp(key, "1st_needle_point") == 0) {
                    m14B8 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "NeedleChargeTime") == 0) {
                    m1534 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "tackle_point") == 0) {
                    m14BC = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "CrowSkillID") == 0) {
                    m1508 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "JumpAttackSkillID") == 0) {
                    m150C = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "TackleSkillID") == 0) {
                    m1510 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "DashSkillID") == 0) {
                    m1514 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "NeedleSkillID") == 0) {
                    m1518 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "needle_point") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = lbl_8087F430->m10D8->FindPlace_unk(id);
                        if (place != 0) {
                            m14C0.push_back(place);
                        }
                    } while (id != 0);
                } else if (strcmp(key, "outer_point") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = lbl_8087F430->m10D8->FindPlace_unk(id);
                        if (place != 0) {
                            m14CC.push_back(place);
                        }
                    } while (id != 0);
                }
            } while (csv.fn_8005BBF8());
        }
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC219;
        mStatus.m18 |= 0x3800000;
        m14E0 = m5B0;
        m5B0 = 25.0f;
        if (m1438 != 0) {
            m1438->fn_800D246C(0);
            m1438->mFlags |= 4;
        }
        return 1;
    }
    return 0;
}

// inferred: front direction of the character (name invented)
static inline atn::Vector3 FrontDir_unk(CharaTask* self) {
    atn::Vector3 fwd(0.0f, 0.0f, 1.0f);
    Mtx m;
    float ry = self->mRot.y;
    PSMTXRotRad(m, 'y', ry);
    PSMTXMultVec(m, &fwd, &fwd);
    return fwd;
}

// inferred: difference on the ground plane (name invented)
inline void SetFlat_unk(atn::Vector3& v, float x, float z) {
    v.z = z;
    v.x = x;
    v.y = 0.0f;
}

// inferred: squared distance on the ground plane (name invented)
inline float FlatDistSq_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d;
    SetFlat_unk(d, a.x - b.x, a.z - b.z);
    return PSVECSquareMag(&d);
}

// inferred: translation of a node matrix (name invented, as in game/Em205Ogre.cpp)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: effect `efp` on the model (names invented)
inline void PlayModelEffect_unk(Em202Spider* self, int id, atn::EfpFile* efp) {
    fn_80232B7C(self, id);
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
    lbl_8087F3C0->fn_8023A8B4(efp, &self->mMotion, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: melee hit of `self` with the skill (name invented)
static inline void SkillHit_unk(CharaTask* self, HitInfo_unk* skill, int id) {
    lbl_8087F048->fn_800F8C6C(0, 0, self, skill, id, 0.0f, 30, -1);
}

// inferred: back to state 0 (names invented)
inline void Em202Spider::ResetState_unk() {
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 0;
    fn_8016E970(3);
    m15A8.fn_800CB5C8(15, 0);
    lbl_8087F3C0->fn_80239DAC(this, 200, 0);
}

// inferred: squared distance (name invented)
static inline float TargetDistSq_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 d = a - b;
    return PSVECSquareMag(&d);
}
// inferred: effect on the model with no offset (name invented)
static inline void StartEffect_unk(atn::EfpFile* efp, atn::Model* model) {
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
    atn::EffectManager* mgr = lbl_8087F3C0;
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}
// inferred: the same lookup with the id read by the inline (name invented)
static inline gs::WarpPoint* FindRouteKey_unk(const int& key) {
    GameScene* table = lbl_8087F430->m10D8;
    int id = key;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

void Em202Spider::vf10() {
    atn::Vector3 pos;
    mC58.mC8 = (int)mC58.mC4; // inferred: previous target (mC8 is an int in the shared header)
    if (m58C == 6 || m58C == 9) {
        m1454 = 0;
    } else if (m14E4 == 0) {
        m1454 = 0;
        float best = 1e16f;
        CharaTask* target = 0;
        for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
            if (c->CanAct_unk()) {
                float dist = TargetDistSq_unk(c->mPos, mPos);
                if (dist < best) {
                    best = dist;
                    target = c;
                }
            }
        }
        m14EC = target;
    } else {
        m1454 = 1;
        m14EC = mC58.mC4;
    }
    mC58.mC4 = m14EC;
    m14D8++;
    if (mC58.mC0 == 0 || m14EC == 0) {
        fn_8016E970(3);
    } else {
        if (m154C != 0) {
            m154C = 0;
            fn_80232B7C(this, 1000);
            StartEffect_unk(&m1550, &mMotion);
        }
        if (m55C == 2) {
            fn_8016E970(3);
        }
        switch (m58C) {
        case 1: {
            float frame = mMotion.mTracks[0].m08;
            if (frame >= mMotion.fn_80097D7C(0)) {
                ResetState_unk();
            } else {
                float f = mMotion.mTracks[0].m08;
                if (f >= 17.0f && f <= 22.0f) {
                    SkillHit_unk(this, m1508, m590);
                }
            }
            break;
        }
        case 2: {
            float frame = mMotion.mTracks[0].m08;
            if (frame >= mMotion.fn_80097D7C(0)) {
                ResetState_unk();
            } else {
                float f = mMotion.mTracks[0].m08;
                if (f >= 18.0f && f <= 20.0f) {
                    SkillHit_unk(this, m150C, m590);
                }
            }
            break;
        }
        case 3: {
            float frame = mMotion.mTracks[0].m08;
            if (frame >= mMotion.fn_80097D7C(0)) {
                ResetState_unk();
            } else {
                float f = mMotion.mTracks[0].m08;
                if (f >= 12.0f && f <= 17.0f) {
                    SkillHit_unk(this, m1510, m590);
                }
            }
            break;
        }
        case 4:
            fn_8027F8A8();
            break;
        case 5:
            fn_8027FA7C();
            break;
        case 7: {
            gs::WarpPoint* place = FindRouteKey_unk(m1504);
            if (FlatDistSq_unk(mPos, place->mPos) < 100.0f) {
                m151C = 0;
                fn_80281924(m14EC);
            } else {
                fn_8027EB14();
            }
            break;
        }
        case 8: {
            gs::WarpPoint* place = FindRouteKey_unk(m1504);
            if (FlatDistSq_unk(mPos, place->mPos) < 100.0f) {
                if (m14F0 < 2) {
                    m1504 = m14F4[m14F0];
                    fn_8017039C(m1504, 2);
                    m14F0++;
                } else {
                    m151C = 0;
                    fn_80281924(m14EC);
                }
            } else {
                fn_8027EB14();
            }
            break;
        }
        case 6:
            fn_80280184();
            break;
        case 10:
            vfEC();
            break;
        case 9:
            fn_802805C8();
            break;
        case 11: {
            float frame = mMotion.mTracks[0].m08;
            if (frame >= mMotion.fn_80097D7C(0)) {
                ResetState_unk();
            }
            break;
        }
        case 12:
            if (m14D8 >= 450) {
                ResetState_unk();
            }
            break;
        default:
            if (m55C != 6) {
                fn_8027F504();
            }
            if (m58C == 0) {
                if (m55C != 6) {
                    if (m55C == 7) {
                        if (m14EC != mRoute.mTarget) {
                            if (fn_802826A0(m14EC, 0) != 0) {
                                break;
                            }
                            fn_8016E970(3);
                        }
                    } else {
                        if (fn_802826A0(m14EC, 0) != 0) {
                            break;
                        }
                        m55C = 3;
                        fn_80170A20(m14EC, -1.0f, 0);
                    }
                }
                fn_8027EB14();
            }
            break;
        }
    }
    m5B0 = m14E0;
    fn_8014C540();
    fn_80145334();
    atn::Vector3& feet = pos;
    feet = mPos;
    pos.y -= 7.0f;
    if (m58C == 5) {
        atn::Vector3 off = FrontDir_unk(this) * 20.0f;
        pos += off;
        m620 = m5B0;
        m614 = feet;
        m614.y += m620;
    }
    atn::Vector3 top = pos;
    top.y = mPos.y + m5B0;
    mColli.m3C = pos;
    mColli.m48 = top;
    mColli.m54 = m5B0;
    m1548++;
    if (m58C == 6) {
        m1548++;
    }
    if (m1548 > 10 && (m58C - 6U <= 3 || m58C == 0)) {
        fn_8027F69C();
        m1548 = 0;
    }
}

// inferred: color of the spider when it is down (0.7, 0.2, 0.2, 1.0; made by the __sinit of
// game/Em202SpiderBase.cpp)
extern "C" SpiderColor_unk lbl_807C8398;

// inferred: a moved towards b by the fraction t (name invented)
static inline SpiderColor_unk Lerp_unk(const SpiderColor_unk& a, const SpiderColor_unk& b, float t) {
    return (b - a) * t + a;
}

void Em202Spider::vf14() {
    SpiderColor_unk target;
    if (IsDown_unk()) {
        target = lbl_807C8398;
    }
    SpiderColor_unk c = Lerp_unk(m1598, target, 0.15f);
    m1598 = c;
    mMotion.fn_80092954("em202_body")->mColor = c.ToGX();
    mMotion.fn_80092954("em202_tail")->mColor = m1598.ToGX();
    fn_80149A30();
}

// inferred: the spider guards the hits from the front (from the back in the states 4 and 5)
// inferred: dot of the front of the spider with the direction to pos (name invented)
static inline float FrontDot_unk(CharaTask* self, const atn::Vector3& pos) {
    atn::Vector3 fwd(0.0f, 0.0f, 1.0f);
    Mtx m;
    float ry = self->mRot.y;
    PSMTXRotRad(m, 'y', ry);
    PSMTXMultVec(m, &fwd, &fwd);
    atn::Vector3 d(pos - self->mPos);
    return PSVECDotProduct(&d, &fwd);
}

void Em202Spider::vf3C(HitMsg_unk* msg, int) {
    bool down = true;
    unsigned int flags = mStatus.m0C;
    if ((flags & 0x80000) != 0x80000 && (flags & 0x1000000) != 0x1000000) {
        down = false;
    }
    if (!down && m58C != 11) {
        if (m58C - 4U <= 1) {
            msg->m10 = lbl_807C7030;
        }
        if (msg->mData->mKind != 1) {
            int guard = 0;
            float dot = FrontDot_unk(this, msg->m1C);
            if (m58C - 4U <= 1) {
                if (dot < -(float)cos(90.0)) {
                    guard = 1;
                }
            } else if (dot > (float)cos(90.0)) {
                guard = 1;
            }
            if (guard) {
                msg->m10 = lbl_807C7030;
                msg->m48 = 1;
            }
        }
    }
    if (m58C == 12) {
        msg->m10 *= 0.0f;
    }
    float len = PSVECSquareMag(&msg->m10);
    if (!((float)__fabs(len) < 1.1920929e-7f) && len >= 25.0f) {
        PSVECNormalize(&msg->m10, &msg->m10);
        msg->m10 *= 4.9f;
    }
    fn_80151448(msg);
    vf40(msg);
}

void Em202Spider::vf40(HitMsg_unk* msg) {
    m14FC += msg->m68;
    if (m55C == 6 && m560 - 22U <= 1) {
        m58C = 0;
        m14D8 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m15A8.fn_800CB5C8(15, 0);
        lbl_8087F3C0->fn_80239DAC(this, 200, 0);
    }
    if ((mStatus.m0C & 0x20) == 0x20) {
        fn_802829DC();
        return;
    }
    if (msg->mData != 0 && msg->mData->mId == 0x1791) {
        m14D8 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m58C = 12;
        fn_8016E970(3);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 0.0f;
        mMotion.fn_80097C08(0, 2, 0.0f, 1, 1, 1, 0.1f);
        fn_80232B7C(this, 200);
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
        lbl_8087F3C0->fn_8023A8B4(&m158C, &mMotion, 0, pos, rot, color, -1, -1, 1, 1.0f);
        BattleTask* mgr = lbl_8087F048;
        atn::Vector3 p = fn_801781B0();
        mgr->fn_80108F38(&p, 0x80);
    }
    switch (m14E4) {
    case 0:
        if (msg->mData->mKind == 1 || (float)m14FC >= 60.0f) {
            m14E8 = 1;
        }
        break;
    case 1:
        if (m58C != 4 && m58C != 5) {
            if (msg->mData->mKind == 1) {
                m1500 = 1;
            }
            m14FC = 0;
        }
        if (m14FC >= 120) {
            m1500 = 1;
        }
        break;
    }
}

void Em202Spider::vf54() {
    if (m624.mSize != 0) {
        if (m58C == 5) {
            atn::Vector3 off = FrontDir_unk(this) * 20.0f;
            m624[0].m04.mRadius = 1.5f * m5B0;
            m624[0].m04.mCenter = mPos + m5A4 + off;
            m624[0].m04.mCenter.y += 0.5f * m624[0].m04.mRadius;
        } else {
            m624[0].m04.mRadius = 1.5f * m5B0;
            m624[0].m04.mCenter = mPos + m5A4;
            m624[0].m04.mCenter.y += 0.5f * m624[0].m04.mRadius;
        }
    }
}

void Em202Spider::vf7C(int arg) {
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 11;
    fn_8016E970(6);
    m560 = 0x16;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x1DD, 0.0f, 0, 0, 1, 0.05f);
}

// inferred: result of a ray test (0x50 bytes, as in game/Em208Queen.cpp)
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
// inferred: nonzero when the sound group is loaded (game/Se_unk.cpp declares it with an int; same C symbol)
extern "C" int fn_800C3118(const char* group);
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
struct HomingParam_unk;

// inferred: negated vector (Vector3::operator- is out of line in the shared header); name invented
static inline atn::Vector3 Negate_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: dash attack in front; the position and the front vector come by value (names invented)
inline void Em202Spider::Dash_unk(const atn::Vector3& rot, atn::Vector3 pos, atn::Vector3 fwd) {
    Mtx m;
    PSMTXRotRad(m, 'y', mRot.y);
    PSMTXMultVec(m, &fwd, &fwd);
    fn_805A5078(&pos, &fwd, 20, m1514->m58, m1514->m50);
    lbl_8087F048->fn_800F8C6C(0, 0, this, m1514, m590, rot.y - mRot.y, 30, -1);
}

// inferred: movement of the frame (route in state 7, escape from the target when it is too near)
void Em202Spider::fn_8027EB14() {
    float speed = 0.0f;
    float rate = 1.0f;
    int route = 0;
    atn::Vector3 rot = mRot;
    if (m55C == 7) {
        mRoute.fn_80126214();
        atn::Vector3 dir(mRoute.m58);
        speed = dir.Length_unk();
        if (speed > 0.0001f) {
            rot = dir.GetNormalize().ToRotation_unk();
        }
        CharaTask* target = m14EC;
        dir = target->mPos - mPos;
        dir.y = 0.0f;
        float dist = dir.Length_unk();
        if (m58C == 7) {
            mRot = atn::Vector3(0.0f, 0.0f, -1.0f).ToRotationZ_unk();
        } else {
            PSVECNormalize(&dir, &dir);
            dir.fn_80139F60();
            mRot.y = dir.y;
        }
        if (m58C - 6U > 2 && dist < m14DC) {
            if (dist < 0.8f * m14DC) {
                atn::VecAssign_unk(rot, Negate_unk(dir.GetNormalize().ToRotation_unk()));
                rate = 1.0f;
            } else {
                rate = 0.0f;
            }
        }
        route = 1;
        if (m151C != 0) {
            rate *= 2.0f;
            if (m1514 != 0) {
                Dash_unk(rot, atn::Vector3(mPos), atn::Vector3(0.0f, 0.0f, 1.0f));
            }
        }
    } else if (m55C == 6) {
        fn_8013A258();
        return;
    }
    if (route) {
        fn_801426A4(&rot, speed, m568 * rate);
    } else {
        fn_8013CB68(rot, 0, speed, m568 * rate);
    }
}

// inferred: chooses the action of phase 0 (crow attacks, then the needle point) and phase 1
void Em202Spider::fn_8027F504() {
    if (m14EC != 0) {
        atn::Vector3 pos(*m14EC->fn_8013C38C());
        float dist = (pos - mPos).Length_unk();
        switch (m14E4) {
        case 0:
            if (m14E8 == 0) {
                if (m1524 < 2) {
                    if (dist < 50.0f) {
                        fn_80281054(m14EC);
                        m1524++;
                    }
                } else {
                    fn_80281ED8();
                    m1524 = 0;
                }
            } else {
                fn_80281634(m14EC, 6);
                m14E4 = 1;
                m14E8 = 0;
                m14FC = 0;
            }
            break;
        case 1:
            if (m1500 == 0 && m1544 < 3) {
                if (m14D8 > 60) {
                    if (m1524 < 2) {
                        if (dist < 50.0f) {
                            fn_80281054(m14EC);
                            m1524++;
                        }
                    } else if (dist < 50.0f) {
                        fn_80281344(m14EC);
                        m1524 = 0;
                        m1544++;
                    }
                }
            } else {
                fn_80281F88();
                m1524 = 0;
                m1544 = 0;
                m1500 = 0;
                m14FC = 0;
            }
            break;
        }
    }
}

// inferred: nodes of the tips of the arms
static const char* sArmNodes_unk[6] = {"leftbackarm2",  "leftmiddlearm2",  "leftfrontarm2",
                                       "rightbackarm2", "rightmiddlearm2", "rightfrontarm2"};

// inferred: position of a character (name invented)
static inline const atn::Vector3& PosOf_unk(const CharaTask* c) { return c->mPos; }

void Em202Spider::fn_8027F69C() {
    int played = 0;
    for (int i = 0; i < 6; i++) {
        MtxPtr m = mMotion.GetNodeMtx_unk(sArmNodes_unk[i]);
        atn::Vector3 to;
        atn::Vector3 pos = GetNodePos_unk(m);
        atn::VecAssign_unk(to, pos);
        const atn::Vector3& origin = PosOf_unk(this);
        to -= origin;
        to.x *= 1.3f;
        to.z *= 1.3f;
        to += origin;
        to.y = mPos.y;
        atn::ColliResult_unk result;
        if (lbl_8087EE98->fn_8004ED34(&result, &origin, &to, 0x80000000, 0, 0) != 0) {
            if (!played && fn_800C3118(sSeGroup_unk) != 0) {
                fn_800C344C(sSe_unk[2], &result.m10, 0, -1, 1.0f);
                played = 1;
            }
            fn_80232B7C(0, 0);
            Color4f_unk color;
            color.r = 1.0f;
            color.g = 1.0f;
            color.b = 1.0f;
            color.a = 1.0f;
            lbl_8087F3C0->fn_8023A8B4(&m1580, 0, 0, result.m10, lbl_807C7030, color, -1, -1, 1, 1.0f);
        }
    }
}

void Em202Spider::fn_8027F8A8() {
    if (m1520 < 0) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m1520 = 0;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x14C, 0.0f, 1, 0, 1, 0.1f);
        }
        return;
    }
    if (m1520 < 30) {
        m1520++;
        return;
    }
    switch (m1528) {
    case 5:
        fn_80281924(m14EC);
        break;
    case 6: {
        int place = m14BC;
        if (m14B8 > 0) {
            m14D8 = 0;
            m590 = lbl_8087F048->fn_800F8548();
            m58C = 6;
            fn_8016E970(6);
            m560 = 4;
            m1504 = place;
            fn_8017039C(place, 2);
            m151C = 1;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 2.0f;
            mMotion.fn_80097C08(0, 0x14, 0.0f, 1, 1, 1, 0.1f);
        }
        break;
    }
    default:
        m14D8 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m58C = 0;
        fn_8016E970(3);
        m15A8.fn_800CB5C8(15, 0);
        lbl_8087F3C0->fn_80239DAC(this, 200, 0);
        break;
    }
    m1528 = 0;
    m1520 = -1;
}

// inferred: state 5 (needle attack: charge for m1534 frames, then shoot from the hips)
void Em202Spider::fn_8027FA7C() {
    switch (m1530) {
    case 0: {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m1530 = 1;
            PlayModelEffect_unk(this, 100, &m1574);
            m15A8 = fn_800C344C(sSe_unk[0], &mPos, 0, -1, 1.0f);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x143, 0.0f, 1, 0, 1, 0.1f);
        }
        break;
    }
    case 1:
        m1520++;
        if (m1520 >= m1534) {
            m1530 = 2;
            m1520 = 0;
            lbl_8087F3C0->fn_80239DAC(this, 100, 1);
            m15A8.fn_800CB5C8(0, 0);
            fn_800C344C(sSe_unk[1], &mPos, 0, -1, 1.0f);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x144, 0.0f, 0, 0, 1, 0.1f);
        }
        break;
    case 2: {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= 7.0f && frame <= 9.0f) {
            atn::Model* model = &mMotion;
            MtxPtr m = model->GetNodeMtx_unk("hips");
            atn::Vector3 pos = GetNodePos_unk(m);
            atn::Vector3 dir(0.0f, 0.0f, 1.0f);
            Mtx r;
            PSMTXRotRad(r, 'y', mRot.y);
            PSMTXMultVec(r, &dir, &dir);
            lbl_8087F048->fn_800F8574(this, m1518, &pos, &dir, 0, 0, 0, 0.0f, 1.0f);
            break;
        }
        float f = mMotion.mTracks[0].m08;
        if (12.5f < f && f < 13.5f) {
            m1520++;
            if (m1520 < 15) {
                mMotion.mTracks[0].m08 = 12.0f;
            }
            break;
        }
        float end = mMotion.mTracks[0].m08;
        if (end >= mMotion.fn_80097D7C(0)) {
            m152C++;
            if (m14E4 == 0 && m152C >= 2) {
                fn_80281634(m14EC, 6);
                m14E4 = 1;
            } else if (m14E4 == 1) {
                CharaTask* target = m14EC;
                if (target != 0) {
                    m14D8 = 0;
                    m590 = lbl_8087F048->fn_800F8548();
                    m58C = 6;
                    fn_8016E970(6);
                    m560 = 4;
                    m1504 = 0;
                    fn_80170A20(target, 0.0f, 2);
                    m151C = 1;
                    mMotion.m34C = 1;
                    mMotion.mTracks[0].m20 = 1.0f;
                    mMotion.mTracks[0].m0C = 2.0f;
                    mMotion.fn_80097C08(0, 0x14, 0.0f, 1, 1, 1, 0.1f);
                }
            } else {
                ResetState_unk();
            }
        }
        break;
    }
    }
}

// inferred: state 6 (tackle): runs to the place m1504, or to the target (then state 3 in reach)
void Em202Spider::fn_80280184() {
    atn::Vector3 flat;
    m1520++;
    if (m1504 <= 0) {
        atn::Vector3 d = m14EC->mPos - mPos;
        float dist = PSVECSquareMag(&d);
        if (dist < 2500.0f) {
            fn_80281344(m14EC);
            m151C = 0;
            return;
        }
    } else {
        gs::WarpPoint* place = FindRoutePlace3_unk(m1504);
        SetFlat_unk(flat, mPos.x - place->mPos.x, mPos.z - place->mPos.z);
        if (PSVECSquareMag(&flat) < 100.0f) {
            ResetState_unk();
            m151C = 0;
            return;
        }
    }
    fn_8027EB14();
}

// inferred: state 9 (turn of m153C radians), then the action m1538 on the target m1540
void Em202Spider::fn_802805C8() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        switch (m1538) {
        case 0:
            ResetState_unk();
            break;
        case 1:
            fn_80281054(m1540);
            break;
        case 2:
            fn_80281344(m1540);
            break;
        case 3:
            fn_80281344(m1540);
            break;
        case 5:
            fn_80281924(m1540);
            break;
        }
    } else {
        float f = mMotion.mTracks[0].m08;
        if (5.0f <= f && f <= 16.0f) {
            float speed = mMotion.mTracks[0].m0C;
            mRot.y += (m153C * speed) / 12.0f;
        }
    }
}

// inferred: death sequence (after the death motion: effect m1568 at frame 29 of the countdown m1434)
void Em202Spider::vfEC() {
    if (mMotion.mTracks[0].m00 != 0x2E) {
        fn_802829DC();
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        if (m1434 > 0) {
            m1434--;
            if (m1434 == 29) {
                lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
                fn_80232B7C(0, 0);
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
                lbl_8087F3C0->fn_8023A8B4(&m1568, &mMotion, 0, pos, rot, color, -1, -1, 1, 1.0f);
                vf9C(1);
            }
        } else {
            mFlag15 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        m1434 = 30;
    }
}

void Em202Spider::fn_80281054(CharaTask* target) {
    if (fn_802826A0(target, 1) != 0) {
        return;
    }
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 1;
    fn_8016E970(6);
    m560 = 4;
    atn::Vector3 pos(target->mPos);
    mRot = (pos - mPos).GetNormalize().ToRotation_unk();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
}

void Em202Spider::fn_80281344(CharaTask* target) {
    if (fn_802826A0(target, 3) != 0) {
        return;
    }
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 3;
    fn_8016E970(6);
    m560 = 4;
    atn::Vector3 pos(target->mPos);
    mRot = (pos - mPos).GetNormalize().ToRotation_unk();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x145, 0.0f, 0, 0, 1, 0.1f);
}

void Em202Spider::fn_80281634(CharaTask* target, int next) {
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 4;
    fn_8016E970(3);
    m1528 = next;
    m1520 = -1;
    atn::Vector3 pos(target->mPos);
    mRot = (pos - mPos).GetNormalize().ToRotation_unk();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x14B, 0.0f, 0, 0, 1, 0.1f);
}

// inferred: adds the positions of the active friends (name invented)
static inline int AddFriends_unk(atn::Vector3& center) {
    int count = 1;
    for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = NextChara_unk(c)) {
        if ((c->mStatus.m0C & 0x20) != 0x20) {
            count++;
            center += c->mPos;
        }
    }
    return count;
}

// inferred: starts state 5 (attack): faces backwards in the phase 0, else the center of the party
// inferred: the zero vector copied with VecAssign_unk and the friends counted in an inline (AddFriends_unk)
void Em202Spider::fn_80281924(CharaTask* target) {
    if (fn_802826A0(target, 5) != 0) {
        return;
    }
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 5;
    fn_8016E970(3);
    atn::Vector3 center;
    if (m14E4 == 0) {
        mRot = atn::Vector3(0.0f, 0.0f, -1.0f).ToRotationZ_unk();
    } else {
        CharaTask* player = lbl_8087F8A0->mHead;
        if (player->mFlag28) {
            center = player->mPos;
        } else {
            atn::VecAssign_unk(center, lbl_807C7030);
            center = player->mPos;
            int count = AddFriends_unk(center);
            float inv = 1.0f / count;
            center *= inv;
        }
        mRot = (center - mPos).GetNormalize().ToRotation_unk();
    }
    m1520 = 0;
    m1530 = 0;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x142, 0.0f, 0, 0, 1, 0.1f);
}

void Em202Spider::fn_80281ED8() {
    if (m14B8 > 0) {
        m14D8 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        m58C = 7;
        m1504 = m14B8;
        fn_8017039C(m14B8, 2);
        m1520 = 0;
        m151C = 1;
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 2.0f;
        mMotion.fn_80097C08(0, 0x14, 0.0f, 0, 0, 1, 0.1f);
    }
}

// inferred: squared length of a temporary vector (name invented)
static inline float DistSq_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}

// inferred: pieces of fn_80281F88 (registers and order of the original; names invented)
static inline int RayBy_unk(atn::ColliResult_unk& result, const atn::Vector3& from, atn::Vector3& to, const atn::Vector3& d) {
    to = d;
    to += from;
    return lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0);
}
static inline void SetWall_unk(atn::Vector3& wall, const atn::ColliResult_unk& result) {
    wall = result.m10;
}
static inline void Wrap_unk(int& i, int n) {
    if (i < 0) {
        i = n - 1;
    }
    if (i >= n) {
        i = 0;
    }
}
// inferred: middle point of the party
static inline atn::Vector3 PartyCenter_unk() {
    atn::Vector3 center;
    atn::VecAssign_unk(center, lbl_807C7030);
    int count = 1;
    center = lbl_8087F8A0->mHead->mPos;
    for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = NextChara_unk(c)) {
        if ((c->mStatus.m0C & 0x20) != 0x20) {
            count++;
            center += c->mPos;
        }
    }
    float inv = 1.0f / count;
    center *= inv;
    return center;
}

// inferred: starts state 8: finds the wall at the left or the right (whichever is nearer), the outer
// point nearest to it and the two needle points around it (m14F4), and runs to the outer point
void Em202Spider::fn_80281F88() {
    int outer = 0;
    atn::ColliResult_unk left;
    atn::ColliResult_unk right;
    atn::Vector3 to;
    atn::Vector3 wall;
    int hitLeft = RayBy_unk(left, mPos, to, atn::Vector3(1000.0f * -FrontDir_unk(this).x, 0.0f, 0.0f));
    if (hitLeft != 0 && (left.m38->mFlags & 4) != 4) {
        hitLeft = 0;
    }
    int hitRight = RayBy_unk(right, mPos, to, atn::Vector3(0.0f, 0.0f, 1000.0f * -FrontDir_unk(this).z));
    if (hitRight != 0 && (right.m38->mFlags & 4) != 4) {
        hitRight = 0;
    }
    if (hitLeft != 0 && hitRight != 0) {
        SetWall_unk(wall, left);
        if ((mPos - right.m10).LengthSq_unk() < (mPos - left.m10).LengthSq_unk()) {
            SetWall_unk(wall, right);
        }
    } else if (hitLeft != 0) {
        SetWall_unk(wall, left);
    } else if (hitRight != 0) {
        SetWall_unk(wall, right);
    } else {
        return;
    }
    float best = 1e16f;
    for (unsigned int i = 0; i < m14CC.size(); i++) {
        float dist = DistSq_unk(wall - m14CC[i]->mPos);
        if (best > dist) {
            best = dist;
            outer = i;
        }
    }
    atn::Vector3 center = PartyCenter_unk();
    int needle;
    int n = m14C0.size();
    if (outer % 2 == 1) {
        int a = outer / 2 - 1;
        Wrap_unk(a, n);
        int b = outer / 2 + 1;
        Wrap_unk(b, n);
        float da = DistSq_unk(center - m14C0[a]->mPos);
        if (da > DistSq_unk(center - m14C0[b]->mPos)) {
            needle = a;
        } else {
            needle = b;
        }
    } else {
        needle = outer / 2;
    }
    m14F4[0] = m14C0[needle]->mId;
    int a = needle - 1;
    Wrap_unk(a, n);
    int b = needle + 1;
    Wrap_unk(b, n);
    float da = DistSq_unk(center - m14C0[a]->mPos);
    if (da > DistSq_unk(center - m14C0[b]->mPos)) {
        m14F4[1] = m14C0[a]->mId;
    } else {
        m14F4[1] = m14C0[b]->mId;
    }
    m14F0 = 0;
    m1504 = m14CC[outer]->mId;
    fn_8017039C(m1504, 2);
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 8;
    m1520 = 0;
    m151C = 1;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 2.0f;
    mMotion.fn_80097C08(0, 0x14, 0.0f, 0, 0, 1, 0.1f);
}

// inferred: the yaw read into a float (with the Vector3 local the 0.0f of ToRotationZ_unk takes f3)
int Em202Spider::fn_802826A0(CharaTask* target, int arg) {
    if (m58C == 9) {
        return 0;
    }
    float ry = mRot.y;
    float yaw = (target->mPos - mPos).ToRotationZ_unk().y;
    m153C = atn::WrapAngle_unk(yaw - ry);
    if (-0.3926991f < m153C && m153C < 0.3926991f) {
        return 0;
    }
    m1538 = arg;
    m1540 = target;
    m14D8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = 9;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 2.0f;
    mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 1, 1, 0.1f);
    return 1;
}

void Em202Spider::fn_802829DC() {
    if (m58C == 5 && m1530 == 1) {
        lbl_8087F3C0->fn_80239DAC(this, 0, 0);
    }
    m15A8.fn_800CB5C8(15, 0);
    lbl_8087F3C0->fn_80239DAC(this, 200, 0);
    vf48();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    m58C = 10;
    mMotion.fn_80097CCC(0, 0.0f);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x2E, 0.0f, 0, 0, 1, 0.1f);
    fn_800EB7A0();
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
