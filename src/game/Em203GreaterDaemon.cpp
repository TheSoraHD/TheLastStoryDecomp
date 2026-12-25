#include "atn/Mindows_unk.h"
#include "db/CharaIdTable_unk.h"
#include "atn/ColliManager_unk.h"
#include "atn/EffectManager.h"
#include "atn/RenderSetting_unk.h"
#include "game/Em203GreaterDaemon.h"
#include "game/GameScene.h"
#include "atn/Csv.h"
#include "game/CharaManager.h"
#include "game/PlayerTask.h"
#include "math/Vec.h"
#include "game/HomingBullet.h"
#include "std/string.h"
#include "std/string_members.h"
#include "atn/DrawHelper.h"
#include "game/BattleTask.h"
#include "game/GameTask.h"
#include "math/VecAssign_unk.h"
#include "atn/ColliBase.h"
#include "game/DamageResult_unk.h"
#include "game/GameSceneFind_unk.h"
#include "atn/TextTable_unk.h"

// inferred: empty release assert (some state functions of the original are not auto-inlined)
#define ASSERT_UNK(x) ((void)0)
#define ASSERT10_UNK(x) ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x); ASSERT_UNK(x)
#define ASSERT100_UNK(x) ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x); ASSERT10_UNK(x)

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_800DC12C(const char* s);   // inferred: string to int
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
// inferred: input state of the field (as in game/EnemyJill.cpp); the rumble block at 0x900
inline void SetCameraLookPos_unk(GameCamera& camera, const atn::Vector3& pos) {
    camera.mTarget.mPos = pos;
}
// inferred: input of the field (weak copy 0x80122550 of another file)
// inferred: starts a rumble (weak copy 0x8028CFB8, also called by Em309Ghoul and EnemyQuarkSecond)
// inferred: the empty asserts (release build) only count for the inline budget: with them fn_8028CB38 goes over
// it and calls every inline out of line, as the original (about 130-150 are needed; the original had
// statements of its own somewhere in its inline candidates, docs/inlining.md R3)
extern "C" inline void fn_8028CFB8(GameCamera* input, int frames, float a, float b) {
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0); ASSERT_UNK(input != 0);
    input->mShake.mLength = frames;
    input->mShake.mWidth = a;
    input->mShake.mFrame = input->mShake.mFrame % 2;
    input->mShake.mHeight = b;
}
extern "C" GameTask* lbl_8087F430;
// inferred: field accessor (weak copy 0x80121F00 of another file)
extern "C" inline GameTask* fn_80121F00() {
    return lbl_8087F430;
}
// inferred: player manager accessor (weak copy 0x8000D9E8 of another file)
extern "C" CharaManager<PlayerTask>* fn_8000D9E8();
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" atn::Vector3 lbl_807C7030;              // inferred: zero vector
extern "C" double sqrt(double x);
extern "C" int rand();
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
// inferred: effect manager (class unknown), global instance at 0x8087F3C0
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" atn::RenderConfig* lbl_8087EFA8;
// inferred: skill effect manager (class unknown, as in gmk/HealPoint.cpp)
class SkillEffect;
class SkillEffectManager;
extern "C" SkillEffectManager* lbl_8087F9E8;
extern "C" SkillEffect* fn_8059B66C(void* mgr, HitInfo_unk* skill, CharaTask* user, CharaTask* target,
                                    const atn::Vector3* pos, const atn::Vector3* rot,
                                    boost::function<void(SkillEffect*)> callback, float rate);
#include "game/U16Table_unk.h"
extern "C" float fn_800F8524(const float* a, const float* b, float t); // inferred: lerp of two floats
// inferred: length in the xz plane (weak copy 0x801C3910, as in chr/ControlMoveCursor.cpp)
extern "C" inline float fn_801C3910(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}
// inferred: debug drawing (lbl_8087EEB0, as in gmk/Brazier.cpp)
// inferred: accessors of IntVector_unk (weak copies 0x800E0AA8/0x800E0AB0 of atn/WordWrap_unk.cpp)
extern "C" inline unsigned int fn_800E0AA8(const IntVector_unk* v) {
    return v->mSize;
}
// inferred: the empty asserts only count for the inline budget of fn_8028B47C (the original calls all its inline
// functions out of line, docs/inlining.md R3)
extern "C" inline bool fn_800E0AB0(const IntVector_unk* v) {
    ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0);
    ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0);
    ASSERT100_UNK(v != 0); ASSERT100_UNK(v != 0);
    return v->mSize == 0;
}
// std::vector<int>::operator[] is emitted out of line here (weak copy 0x8028B74C, also called by
// Em203GreaterDaemonRed, EnemyQuarkSecond and GameScene)
// inferred: rotation matrix from euler angles, z then y then x (weak copy 0x800109E0 of
// Event/Puppeteer_CharaTask.cpp)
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
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
inline ColliManager_unk* fn_801404F8() {
    return lbl_8087EE98;
}
// inferred: effect/bullet manager (weak copy 0x8013A194 of another file)
inline BattleTask* fn_8013A194() {
    return lbl_8087F048;
}
// inferred: sets CharaTask::m560 (weak copy 0x801C0730 of another file)
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
// inferred: weak copies 0x800F7FA0 and 0x800F7FA8 of another file (as in game/EnemyQuarkSecond.cpp)
extern "C" inline atn::EffectManager* fn_800F7FA0() {
    return lbl_8087F3C0;
}
extern "C" inline void fn_800F7FA8(atn::EffectManager* mgr, void* owner, int arg) {
    fn_80232B7C(owner, arg);
}
extern "C" void fn_8026607C(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, int arg);
#include "math/Color4f_unk.h"
struct HomingParam_unk;
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
// inferred: homing parameters with their defaults (the constants are pooled before the values set by
// the callers); name invented
struct DaemonHoming_unk : public HomingParam_unk {
    DaemonHoming_unk() {
        mTarget = 0;
        mAccel = 0.0f;
        m08 = -1.0f;
        mMaxSpeed = 10.0f;
        mTurn = 0.09424778f;
        mTime = 300.0f;
        mDelay = 5.0f;
        mNode = 0;
        mCount = -1;
    }
};
extern "C" void PSMTXIdentity(Mtx m);

// NONMATCHING: 99.86% - register swap on the second std::string temporary (known)
Em203GreaterDaemon::Em203GreaterDaemon(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B0(0), m14B4(0), m14B8(0), m14BC(0), m14C0(0), m14C4(0), m14C8(0), m14E4(0),
      m1500(0), m1510(0.0f), m1514(0.0f), m1518(1695.0f), m1544(0), m1548(0), m154C(0), m1558(0.0f), m15D4(0),
      m15E4(0.0f), m1628(0), m162C(0), m1640(0), m1974(0), m1990(0), m1994(0.1f), m199C(3.0f), m19A4(3), m19A8(1),
      m19AC(3), m19B0(10), m19BC(20), m19C0(5), m19C4(35), m19C8(35) {
    mFlag22 = 1;
    std::string dir("database/chara/special/");
    std::string name("db_em203_00_00.csv");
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
    m1984.vf0C(path.c_str());
    m1504 = 52;
    m1508 = 51;
    m152C = 0;
    m1530 = 0;
    m151C.x = 0.0f;
    m151C.y = 0.0f;
    m151C.z = 0.0f;
    m1944.m00.LoadRequest("/effect/hateline/hate_line_06a.eff");
    m1944.m0C.LoadRequest("/effect/hateline/ef_ui003_01.eff");
    m192C.m00.LoadRequest("/effect/hateline/hate_line_06a.eff");
    m192C.m0C.LoadRequest("/effect/hateline/hate_line_06b.eff");
    m195C.m00.LoadRequest("/effect/hateline/hate_line_03a.eff");
    m195C.m0C.LoadRequest("/effect/hateline/hate_line_03b.eff");
    m15B8.LoadRequest("/effect/hateline/ef_bs014a.efp");
    m155C.LoadRequest("/effect/hateline/ef_bs012a.efp");
    m1568.LoadRequest("/effect/hateline/ef_bs012b_01.eff");
    m1574.LoadRequest("ef_ev093.efp");
    m15D8.LoadRequest("/effect/ef_mb005c.efp");
    m1634.LoadRequest("/effect/ef_bs034c.efp");
}

Em203GreaterDaemon::~Em203GreaterDaemon() {}

int Em203GreaterDaemon::vf0C() {
    if (fn_8013655C() == 0 && m1984.fn_80473F50() == 0 && m15B8.IsLoading() == 0 && m155C.IsLoading() == 0 &&
        m1568.IsLoading() == 0 && m1574.IsLoading() == 0 && fn_80288DD8(&m1944) == 0 &&
        fn_80288DD8(&m192C) == 0 && fn_80288DD8(&m195C) == 0 && m15D8.IsLoading() == 0 &&
        m1634.IsLoading() == 0) {
        mRoute.SetA0_unk(2);
        fn_80288E30(1.0f);
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC219;
        mStatus.m18 |= 0x3800000;
        GameScene* table = fn_80121F00()->fn_8013C504();
        if (m1984.fn_80470580() != 0 && table != 0) {
            atn::Csv csv((const char*)m1984.fn_80470580(), m1984.fn_8047059C());
            int skill;
            do {
                const char* key = csv.fn_8005B9CC();
                if (strcmp(key, "FlyingDist") == 0) {
                    m1518 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "FlySpeed") == 0) {
                    m1994 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "HoverSpeed") == 0) {
                    m1998 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "BulletSpeed") == 0) {
                    m199C = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "LimitAngle") == 0) {
                    m19A0 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "AngryAttachWaitTime") == 0) {
                    m19A4 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "AbsorbTime") == 0) {
                    m19A8 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "AbsorbNum") == 0) {
                    m19AC = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "AbsorbValue") == 0) {
                    m19B0 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "StunTime") == 0) {
                    m19B4 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "StunAttackNum") == 0) {
                    m19B8 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "BreathExplodeDelay") == 0) {
                    m19BC = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandTime") == 0) {
                    m19C0 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandAttackTime") == 0) {
                    m19C4 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandBreathTime") == 0) {
                    m19C8 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "Arganan") == 0) {
                    int id = fn_800DC12C(csv.fn_8005B9CC());
                    m1630 = fn_8000D9E8()->Find_unk(id);
                } else if (strcmp(key, "FlyPoint") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
                        if (place != 0) {
                            m14F4.push_back(place);
                        }
                    } while (id != 0);
                } else if (strcmp(key, "HoverPoint") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
                        if (place != 0) {
                            m14E8.push_back(place);
                        }
                    } while (id != 0);
                } else if (strcmp(key, "CenterPoint") == 0) {
                    int id = fn_800DC12C(csv.fn_8005B9CC());
                    m1500 = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
                } else if (strcmp(key, "1stStepSkill") == 0) {
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m15EC[0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "2ndStepSkill") == 0) {
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m15EC[1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "3rdStepSkill") == 0) {
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m15EC[2].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "4thStepSkill") == 0) {
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m15EC[3].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "5thStepSkill") == 0) {
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m15EC[4].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "LaserID") == 0) {
                    m14CC = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "BreathID") == 0) {
                    m14D0 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "FlareID") == 0) {
                    m14D4 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "AbsorbSkill") == 0) {
                    m14D8 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "TackleID") == 0) {
                    m14DC = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "ClawID") == 0) {
                    m14E0 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "SpecialBreathID") == 0) {
                    m14E4 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                }
            } while (csv.fn_8005BBF8());
        }
        fn_802914F8();
        gs::WarpPoint* center = fn_80121F00()->fn_8013C504()->FindPlace_unk(1001);
        if (center != 0) {
            m1978 = center->mPos;
        } else {
            m1978.Set_unk(0.0f, 200.0f, 0.0f);
        }
        mRot.y = (m1978 - mPos).GetNormalize().ToRotation_unk().y;
        return 1;
    }
    return 0;
}


// inferred: translation of a node matrix (as in game/Em208Queen.cpp; name invented)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: hit point ratio (name invented)
inline float Em203GreaterDaemon::HpRate_unk() {
    return mStatus.m04 / (float)mStatus.mParamB.m84;
}

// inferred: nonzero when the motion of track 0 has reached its end minus `margin` (name invented)
inline bool Em203GreaterDaemon::IsMotionNearEnd_unk(float margin) {
    float frame = mMotion.mTracks[0].m08;
    return frame >= mMotion.fn_80097D7C(0) - margin;
}

// inferred: clears the counters of the state and takes a new bullet id (name invented)
inline void Em203GreaterDaemon::ResetState_unk() {
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
}

// inferred: plays a motion on track 0 (name invented)
inline void Em203GreaterDaemon::PlayMotion_unk(int motion, int loop, int arg, float speed) {
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = speed;
    mMotion.fn_80097C08(0, motion, 0.0f, loop, arg, 1, 0.1f);
}

// inferred: turns to the centre of the arena (name invented)
inline void Em203GreaterDaemon::FaceCenter_unk() {
    mRot.y = (m1978 - mPos).GetNormalize().ToRotation_unk().y;
}

// inferred: route table of the game task (name invented)
static inline GameScene* Scene_unk() {
    return lbl_8087F430->m10D8;
}

// inferred: nearest route point (name invented)
static inline atn::Vector3& Nearest_unk(Em203GreaterDaemon* self) {
    GameScene* table = Scene_unk();
    int index = table->fn_803C1560(&self->mPos, self->fn_80179D44(), 0, 1, 1, -1.0f) - 1;
    return table->m98.mData[index].mPos;
}

// inferred: starts state 17 (takes off to the nearest route point; name invented)
inline void Em203GreaterDaemon::StartFly_unk() {
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
    m58C = 17;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 10, 0.0f, 0, 0, 1, 0.1f);
    fn_8016E970(6);
    m560 = 4;
    atn::Vector3& point = Nearest_unk(this);
    m151C = point - mPos;
    m1528 = atn::WrapAngle_unk((m1978 - point).ToRotationZ_unk().y - mRot.y);
    m153C = 0;
}

// The frames are read into a local before fn_80097D7C, and the end test of the default state is written in
// place (as an inline bool its result is kept in a register).
// inferred: frame speed of the render settings (name invented; read through an inline, found with the Val_unk probe)
static inline float FrameSpeedOf_unk(const atn::RenderConfig* setting) {
    return setting->m3A4;
}

// inferred: state 14 (turn to the target, then fly or land); name invented
static inline void TakeOff_unk(Em203GreaterDaemon* self, CharaTask* target) {
    atn::Vector3 pos = target->mPos;
    fn_801C3910(pos - self->mPos);
    if ((self->mStatus.m0C & 4) != 4) {
        if (self->HpRate_unk() < 0.4f) {
            self->m14C0 = 4;
        } else {
            self->m14C0 = 0;
        }
        self->StartFly_unk();
    } else {
        self->fn_8028B75C(1);
    }
}

// inferred: frame of the first track; move to the landing point, then turn to the centre (names invented)
static inline float Frame_unk(const Em203GreaterDaemon* self) {
    return self->mMotion.mTracks[0].m08;
}
static inline void Land_unk(Em203GreaterDaemon* self) {
    float start = 24.999f;
    float length = 20.0f;
    if (Frame_unk(self) >= start && Frame_unk(self) < start + length) {
        atn::Vector3 move = self->m151C * (1.0f / length) * FrameSpeedOf_unk(lbl_8087EFA8);
        self->mPos += move;
        self->mRot.y += self->m1528 / length * FrameSpeedOf_unk(lbl_8087EFA8);
    } else if (Frame_unk(self) > start + length) {
        self->mRot.y = (self->m1978 - self->mPos).GetNormalize().ToRotation_unk().y;
    }
}

void Em203GreaterDaemon::vf10() {
    fn_8028ADF4();
    if (mC58.mC0 == 0) {
        fn_8016E970(3);
    } else {
        if (m1630 != 0) {
            m1630->fn_800D246C(1);
            m1630->fn_80145334();
            m1630->mColli.mFlags &= ~1;
        }
        CharaTask* target = m14B0;
        m14B8++;
        if (target != 0) {
            switch (m58C) {
            case 7:
                fn_8028BFE0();
                break;
            case 9:
                fn_8028C834();
                break;
            case 10:
                fn_8028CB38();
                break;
            case 21:
                fn_8028F1D0();
                break;
            case 11:
                fn_8028CFE0();
                break;
            case 12:
                fn_8028D5C8();
                break;
            case 13:
                fn_8028DF34();
                break;
            case 15:
                fn_8028E1A0();
                m153C++;
                break;
            case 16:
                fn_8028E488();
                m153C++;
                break;
            case 14:
                TakeOff_unk(this, target);
                m153C++;
                break;
            case 17: {
                Land_unk(this);
                float frame = mMotion.mTracks[0].m08;
                if (frame > mMotion.fn_80097D7C(0) - 2.0f) {
                    ResetState_unk();
                    m58C = 6;
                    fn_8016E970(3);
                    PlayMotion_unk(2, 1, 0, 1.0f);
                    lbl_8087F3C0->fn_80239DAC(this, -2, 1);
                }
                break;
            }
            case 18:
                fn_8028E800();
                break;
            case 19:
                fn_8028EDC4();
                break;
            case 20:
                fn_8028EF20();
                break;
            default: {
                int end;
                float frame = mMotion.mTracks[0].m08;
                if (frame >= mMotion.fn_80097D7C(0) - 2.0f) {
                    FaceCenter_unk();
                    end = 1;
                } else {
                    end = 0;
                }
                if (end) {
                    fn_8028B47C();
                }
                break;
            }
            }
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em203GreaterDaemon::vf14() {
    fn_80149A30();
}

// inferred: the daemon is not knocked back; the absorb skill and the hits after the 10% rage do no damage
void Em203GreaterDaemon::vf3C(HitMsg_unk* msg, int) {
    int down = (mStatus.m0C >> 2) & 1;
    msg->m10 *= 0.0f;
    if (m14C8 != 0 || msg->mData == m14D8) {
        msg->m68 = 0;
        msg->m4C = 0;
        return;
    }
    if (m58C == 18) {
        msg->m0C |= 0x80;
    }
    fn_80151448(msg);
    vf40(msg);
    if (m58C != 21 && msg->mData != 0) {
        if ((msg->mData->mAC & 0x40000) == 0x40000) {
            if (CanFall_unk()) {
                m58C = 20;
                ResetState_unk();
                fn_8016E970(6);
                m560 = 4;
                m590 = lbl_8087F048->fn_800F8548();
                PlayMotion_unk(0x37, 0, 0, 0.5f);
                m14B4 = 0;
                m151C = atn::Vector3(0.0f, -80.0f, 0.0f);
                m1528 = 0.0f;
                m1974 = 0;
                lbl_8087F3C0->fn_80239DAC(this, -2, 1);
            }
        } else if (down == 0 && (mStatus.m0C & 4) == 4) {
            ResetState_unk();
            m58C = 19;
            fn_8016E970(3);
            PlayMotion_unk(0x37, 0, 0, 1.0f);
            lbl_8087F3C0->fn_80239DAC(this, -2, 1);
            mStatus.fn_80133130(4, 600, 0);
            m14C0 = 3;
            if (lbl_8087F430->fn_80370A78(0xE6) == 0) {
                lbl_8087F430->fn_80370AE4(0xE6, 1);
            }
        }
    }
}

// inferred: nonzero when a hit of the "fall" kind may knock the daemon down (name invented)
inline int Em203GreaterDaemon::CanFall_unk() {
    if (m14C0 != 3) {
        return 0;
    }
    if (m58C == 13) {
        return 0;
    }
    if (m58C == 19) {
        return 0;
    }
    if (m58C == 11 && m14B4 == 0 && mMotion.mTracks[0].m08 <= 50.0f) {
        return 0;
    }
    return 1;
}

// inferred: kind of the skill, read through an int accessor (name invented)
static inline int SkillType_unk(HitInfo_unk* skill) {
    return skill->m02;
}

void Em203GreaterDaemon::vf40(HitMsg_unk* msg) {
    if (HpRate_unk() < 0.1f && m14C8 == 0) {
        m14C8 = 1;
        if (mStatus.IsState_unk(4)) {
            mStatus.fn_8013322C(4);
            fn_80168E60();
        }
    }
    if (m58C >= 6 && m58C <= 12 && msg->mData != 0 && msg->m44 == 2) {
        HitInfo_unk* skill = fn_80219E6C(msg->mData->m6C);
        if (msg->mAttacker != 0 && skill != 0 && skill->mId != 0 && SkillType_unk(skill) != 7) {
            msg->m94 |= 0x20000000;
            atn::Vector3 pos = mPos + (msg->mAttacker->mPos - mPos) * 0.5f;
            if (m1500 != 0) {
                atn::Vector3 dir = pos - m1500->mPos;
                if (dir.Length_unk() > 100.0f) {
                    dir.Normalize_unk();
                    dir *= 20.0f * ((float)(rand() % 1001) / 1000.0f) + 80.0f;
                    atn::VecAssign_unk(pos, m1500->mPos + dir);
                    pos.y += 100.0f;
                }
            }
            fn_8059B66C(lbl_8087F9E8, skill, msg->mAttacker, 0, &pos, &lbl_807C7030,
                        boost::function<void(SkillEffect*)>(), 1.0f);
        }
    }
}

int Em203GreaterDaemon::vfE4() {
    if (m58C == 11 && m14B4 == 0) {
        float frame = mMotion.mTracks[0].m08;
        if (220.0f <= frame && frame <= 225.0f) {
            return 1;
        }
    } else if (m58C == 9 && m14B4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (27.0f <= frame && frame <= 33.0f) {
            return 1;
        }
    }
    return 0;
}

// inferred: damage spheres on the body (tail, head, middle legs, spine, feet)
void Em203GreaterDaemon::vf50() {
    Item14_unk item;
    item.m04.mRadius = 5.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("tail"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 10.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 5.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightmiddle1"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 5.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftmiddle1"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 20.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine1"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 10.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftfoot"))->GetTrans_unk();
    m624.push_back(item);
    item.m04.mRadius = 10.0f;
    item.m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightfoot"))->GetTrans_unk();
    m624.push_back(item);
    mFlagB29 = 1;
}

void Em203GreaterDaemon::vf54() {
    if (m624.mSize != 0) {
        unsigned int i = 0;
        m624[i].m04.mRadius = 25.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("tail"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 12.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 8.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightmiddle1"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 8.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftmiddle1"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 20.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine1"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 10.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftfoot"))->GetTrans_unk();
        i++;
        m624[i].m04.mRadius = 10.0f;
        m624[i].m04.mCenter = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightfoot"))->GetTrans_unk();
    }
}

atn::Vector3 Em203GreaterDaemon::vf64(int center) {
    atn::Vector3 result = mPos;
    if (center == 0) {
        result = mPos;
    } else {
        result = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("tail"))->GetTrans_unk();
    }
    return result;
}

// inferred: scaled vector (one inline more than operator*; name invented)
static inline atn::Vector3 Scale_unk(const atn::Vector3& v, float s) {
    return v * s;
}

// inferred: point of a Catmull-Rom spline through p1 and p2 (weak copy 0x8028AC70; name invented)
extern "C" inline atn::Vector3 fn_8028AC70(const atn::Vector3& p0, const atn::Vector3& p1, const atn::Vector3& p2,
                                          const atn::Vector3& p3, float t) {
    float t2 = t * t;
    float t3 = t2 * t;
    return (Scale_unk(p0, -t3 + 2.0f * t2 - t) + Scale_unk(p1, 3.0f * t3 - 5.0f * t2 + 2.0f) +
            Scale_unk(p2, -3.0f * t3 + 4.0f * t2 + t) + Scale_unk(p3, t3 - t2)) * 0.5f;
}

// inferred: unit vector rotated around y (name invented)
static inline atn::Vector3 Front_unk(const float& angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', angle);
    PSMTXMultVec(m, &front, &front);
    return front;
}

// inferred: same rotation built with atn::Matrix3x4 (as Front_unk of game/Em203GreaterDaemonRed.cpp; name
// invented)
static inline atn::Vector3 FrontM_unk(const float& angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(angle);
    PSMTXMultVec(m.m, &front, &front);
    return front;
}

// inferred: moves along the spline of the four route points `points` (t: progress 0..1)
void Em203GreaterDaemon::fn_8028AA38(const atn::Vector3* points, float t) {
    atn::Vector3 pos = fn_8028AC70(points[0], points[1], points[2], points[3], t < 1.0f ? t : 1.0f);
    atn::Vector3 dir = pos - mPos;
    dir.Normalize_unk();
    atn::Vector3 rot = dir.ToRotation_unk();
    if (m58C == 7) {
        m1514 += (pos - mPos).Length_unk();
    }
    mPos = pos;
    atn::Vector3 a = points[1] - points[0];
    atn::Vector3 b = points[2] - points[1];
    atn::Vector3 c = points[3] - points[2];
    if (a.LengthSq_unk() < 0.0001f) {
        a = b;
    }
    if (c.LengthSq_unk() < 0.0001f) {
        c = b;
    }
    a.Normalize_unk();
    b.Normalize_unk();
    c.Normalize_unk();
    // inferred: dead value (likely a removed debug term); it places 0.8f in .sdata2 after 0.0001f
    float unused_unk = t * 0.8f;
    float ra = a.ToRotation_unk().y;
    float rb = b.ToRotation_unk().y;
    float rc = c.ToRotation_unk().y;
    float d1 = atn::WrapAngle_unk(rb - ra);
    float d2 = atn::WrapAngle_unk(rc - rb);
    fn_800F8524(&d1, &d2, t);
    if (m58C == 7) {
        mRot.y = atn::WrapAngle_unk((m1978 - mPos).ToRotation_unk().y) - 1.5707964f;
    } else {
        mRot.y = atn::WrapAngle_unk((m1978 - mPos).ToRotation_unk().y);
    }
}

// inferred: chooses the target and refreshes the hate lines when it changes
void Em203GreaterDaemon::fn_8028ADF4() {
    CharaTask* prev = m14B0;
    int prevMode = m1640;
    if (m58C == 11) {
        if (lbl_8087F8A0->mHead->mFlag28) {
            m1640 = 3;
        } else {
            m1640 = 2;
        }
        m14B0 = lbl_8087F8A0->mHead;
    } else if (m58C == 12) {
        m1640 = 1;
        m14B0 = m1630;
    } else {
        m1640 = 0;
        PlayerTask* player = lbl_8087F8A0->mHead;
        if (player->mFlag28) {
            m14B0 = player;
        } else {
            m14B0 = mC58.mC4;
        }
    }
    if (m14B0 == 0) {
        m14B0 = lbl_8087F8A0->mHead;
    }
    if (m1640 != prevMode || m14B0 != prev) {
        lbl_8087F3C0->fn_80239DAC(m1674, 0, 0);
        fn_802914F8();
        fn_8029207C();
    }
    fn_802921F8();
}

// inferred: point after `from` on the way to `to` (name invented)
static inline int Next_unk(GameScene* scene, int from, int to) {
    return scene->mA0[from - 1].fn_803CD958(to - 1);
}
// inferred: flies along the route (moving: the spline is followed; otherwise only the passing of
// the point is tested)
void Em203GreaterDaemon::fn_8028AFD8(int moving) {
    int next = 0;
    float speed;
    int ids[4];
    if (m58C == 7) {
        speed = 1.0f / m1994;
    } else {
        speed = 1.0f / m1998;
    }
    if (m58C == 7) {
        GameScene* t1 = lbl_8087F430->m10D8;
        int a = ((GameScene*)t1)->fn_803C1560(&m152C->mPos, fn_80179D44(), 0, 2, 1, -1.0f);
        GameScene* t2 = lbl_8087F430->m10D8;
        int b = ((GameScene*)t2)->fn_803C1560(&m1530->mPos, fn_80179D44(), 0, 2, 1, -1.0f);
        ids[1] = m1504;
        ids[0] = m1508;
        ids[2] = Next_unk(lbl_8087F430->m10D8, ids[1], b);
        if (ids[2] == 0) {
            ids[2] = Next_unk(lbl_8087F430->m10D8, ids[1], a);
        }
        m150C = ids[2];
        ids[3] = Next_unk(lbl_8087F430->m10D8, ids[2], b);
        if (ids[3] == 0) {
            ids[3] = Next_unk(lbl_8087F430->m10D8, ids[1], a);
        }
    } else if (m58C == 8) {
        GameScene* t3 = lbl_8087F430->m10D8;
        int a = ((GameScene*)t3)->fn_803C1560(&m152C->mPos, fn_80179D44(), 0, 1, 1, -1.0f);
        GameScene* t4 = lbl_8087F430->m10D8;
        int b = ((GameScene*)t4)->fn_803C1560(&m1530->mPos, fn_80179D44(), 0, 1, 1, -1.0f);
        ids[1] = m1504;
        ids[0] = m1508;
        ids[2] = Next_unk(lbl_8087F430->m10D8, ids[1], b);
        if (ids[2] == 0) {
            ids[2] = a;
        }
        m150C = ids[2];
        ids[3] = Next_unk(lbl_8087F430->m10D8, ids[2], b);
        if (ids[3] == 0) {
            ids[3] = a;
        }
    }
    atn::Vector3 points[4];
    for (int i = 0; i < 4; i++) {
        points[i].Assign_unk(lbl_8087F430->m10D8->m98.mData[ids[i] - 1].mPos);
    }
    if (moving) {
        (points[2] - points[1]).Length_unk();
        m1510 += speed;
        fn_8028AA38(points, m1510);
        if (m1510 >= 1.0f) {
            next = 1;
        }
    } else {
        float d0 = fn_801C3910(points[0] - mPos);
        if (fn_801C3910(points[2] - mPos) < d0) {
            next = 1;
        }
    }
    if (next) {
        m1508 = m1504;
        m1504 = ids[2];
        m1510 = 0.0f;
    }
    if (m1990 != 0) {
        const atn::Vector3* pos = &m14B0->mPos;
        GameScene* t5 = lbl_8087F430->m10D8;
        int point = ((GameScene*)t5)->fn_803C1560(pos, fn_80179D44(), 0, 1, 1, -1.0f);
        lbl_8087EEB0->fn_80063D3C(lbl_8087F430->m10D8->m98.mData[point - 1].mPos, 10.0f, 10000.0f, 0xFF0000FF);
    }
}

// inferred: chooses the next action (m14C0: 0 flight, 1 hovering, 2 skills of the step, 3 rest,
// 4 grand attack)
// inferred: over the inline budget (asserts of fn_800E0AB0): every inline is called out of line, so the hit
// point ratio is written out (HpRate_unk would be called)
void Em203GreaterDaemon::fn_8028B47C() {
    if (m14B0 == 0) {
        return;
    }
    atn::Vector3 target(*m14B0->fn_8013C38C());
    (target - mPos).Length_unk();
    if (m14C8 != 0) {
        fn_80292C9C();
        fn_8028F560();
        return;
    }
    int state = m14C0;
    if (state == 0) {
        int found = fn_80292C9C();
        if (m152C == m1530 || found == 0) {
            m14C0 = 1;
            return;
        }
        fn_8028F560();
        if (m14C4 == 0) {
            m14C0 = 1;
            m14C4 = 1;
        } else {
            m14C0 = 2;
        }
    } else if (state == 1) {
        fn_8028FB30();
        m14C0 = 0;
    } else if (state == 3) {
        m14C0 = 0;
    } else if (state == 4) {
        fn_8029055C();
        m14C0 = 0;
    } else if (state == 2) {
        IntVector_unk* list = &m15EC[0];
        if (!fn_800E0AB0(list)) {
            switch ((*list)[m1628]) {
            case 1:
                if (mStatus.m04 / (float)mStatus.mParamB.m84 < 0.4f) {
                    fn_8029055C();
                } else if (fn_80291390(m14D4)) {
                    fn_8028F8E4();
                }
                break;
            case 5:
                fn_8028FC28();
                break;
            case 2:
                fn_8028FA60();
                break;
            case 3:
                float hp = mStatus.m04;
                if (hp / mStatus.mParamB.m84 < 0.5f) {
                    fn_8028F998();
                } else if (fn_80291390(m14D4)) {
                    fn_8028F8E4();
                }
                break;
            }
            m1628++;
            if (m1628 >= (int)fn_800E0AA8(&m15EC[m14BC])) {
                m1628 = 0;
            }
            if (m1628 == 0) {
                int done = fn_80121F00()->fn_80370A78(0x9B);
                state = 1;
                if (done == 0) {
                    state = 2;
                }
            }
        }
        m14C0 = state;
    }
}

// inferred: attacks the target with the claws when it is in front and near, else takes off
void Em203GreaterDaemon::fn_8028B75C(int wait) {
    if (m14C8 != 0) {
        m14C0 = 0;
        StartFly_unk();
        return;
    }
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 spine = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine"))->GetTrans_unk();
    atn::Vector3 dir = target - spine;
    dir.y = 0.0f;
    float dist = dir.Length_unk();
    if (dist < 0.00001f) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        dist = 0.1f;
    } else {
        dir.Normalize_unk();
    }
    float limit = -0.5f;
    atn::Vector3 front = Front_unk(mRot.y);
    if (PSVECDotProduct(&dir, &front) > limit) {
        if (dist <= 45.0f + m14E0->m40) {
            if (wait == 0 || m14B8 > m19C4) {
                fn_8028FDB0();
            }
        } else if ((mStatus.m0C & 4) != 4) {
            if (HpRate_unk() < 0.4f) {
                m14C0 = 4;
            } else {
                m14C0 = 0;
            }
            StartFly_unk();
        } else {
            fn_80290088();
        }
    } else {
        fn_80290088();
    }
}

// inferred: frame of the first motion track (name invented, as in game/EnemyQuarkStand.cpp)
static inline float FrameOf_unk(const atn::Model& model) {
    return model.mTracks[0].m08;
}

// inferred: state 7 (flies around the arena along the route; m14B4: 0 take off, 1 flight, 2 landing)
// inferred: step of a move that lasts `length` frames (name invented)
static inline atn::Vector3 Part_unk(const atn::Vector3& v, float length) {
    float inv = 1.0f / length;
    return v * inv;
}
void Em203GreaterDaemon::fn_8028BFE0() {
    if (m14B4 == 0) {
        float length = mMotion.fn_80097D7C(0) - 2.0f;
        if (FrameOf_unk(mMotion) >= length) {
            PlayMotion_unk(0x143, 1, 0, 1.0f);
            m14B4 = 1;
            mPos = m152C->mPos;
            m14B8 = 0;
        } else {
            mPos += Part_unk(m151C, length);
            mRot.y += m1528 / length;
        }
    } else if (m14B4 == 1) {
        GameScene* table = lbl_8087F430->m10D8;
        if (m150C == ((GameScene*)table)->fn_803C1560(&m1530->mPos, fn_80179D44(), 0, 2, 1, -1.0f) && m1514 > m1518) {
            if (m14C8 != 0) {
                if (lbl_8087F430->fn_80370A78(0x14) == 0) {
                    lbl_8087F430->fn_80370AE4(0x14, 1);
                }
            } else {
                PlayMotion_unk(0x144, 0, 0, 1.0f);
                m14B4 = 2;
                m1514 = 0.0f;
                GameScene* table2 = lbl_8087F430->m10D8;
                int index = ((GameScene*)table2)->fn_803C1560(&m1530->mPos, fn_80179D44(), 0, 1, 1, -1.0f) - 1;
                gs::MovePoint& point = table2->m98.mData[index];
                m151C = point.mPos - mPos;
                m1528 = atn::WrapAngle_unk((m1978 - m1530->mPos).ToRotationZ_unk().y - mRot.y);
                return;
            }
        }
        fn_8028AFD8(1);
    } else if (m14B4 == 2) {
        float length = mMotion.fn_80097D7C(0) - 2.0f;
        if (FrameOf_unk(mMotion) >= length) {
            ResetState_unk();
            m58C = 6;
            fn_8016E970(3);
            PlayMotion_unk(2, 1, 0, 1.0f);
            lbl_8087F3C0->fn_80239DAC(this, -2, 1);
            mRot.y = (m1978 - mPos).GetNormalize().ToRotation_unk().y;
            GameScene* table = lbl_8087F430->m10D8;
            int index = ((GameScene*)table)->fn_803C1560(&m1530->mPos, fn_80179D44(), 0, 1, 1, -1.0f) - 1;
            mPos = table->m98.mData[index].mPos;
        } else {
            mPos += Part_unk(m151C, length);
            mRot.y += m1528 / length;
        }
    }
}

// inferred: state 9 (casts the flare at the target)
void Em203GreaterDaemon::fn_8028C834() {
    if (m14B4 == 0) {
        if (fn_802913B0() && mMotion.mTracks[0].m08 >= 28.0f) {
            fn_8016E970(6);
            m560 = 30;
            m14B4 = 1;
            PlayMotion_unk(0x145, 0, 0, 1.0f);
        }
    } else if (m14B4 == 1) {
        if (mMotion.mTracks[0].m08 >= 31.0f) {
            wchar_t text[256];
            fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xBD), m60->mName);
            lbl_8087F048->fn_80109828(text);
            atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("chin"))->GetTrans_unk();
            atn::Vector3 dir = m14B0->mPos - pos;
            dir.GetNormalize(); // inferred: the result is not used (the original fires along dir)
            lbl_8087F048->fn_800F8574(this, m15D0, &pos, &dir, 0, 0x100, 0, 0.0f, 1.0f);
            m14B4 = 2;
        }
    } else {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0) - 2.0f) {
        ResetState_unk();
        m58C = 6;
        fn_8016E970(3);
        PlayMotion_unk(2, 1, 0, 1.0f);
        lbl_8087F3C0->fn_80239DAC(this, -2, 1);
        }
    }
}

// inferred: rotation around x by value (weak copy 0x8028CFB0)
extern "C" inline atn::Matrix3x4 fn_8028CFB0(float rad) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'x', rad);
    return m;
}

static float lbl_8087DC38 = -15.0f; // inferred: start and end angles of the breath sweep (degrees)
static float lbl_8087DC3C = -70.0f;

// inferred: state 10 (breath: sweeps the flames from the neck while the motion runs)
// over the inline budget as the original (empty asserts in fn_8028CFB8): every inline is called out of line
void Em203GreaterDaemon::fn_8028CB38() {
    if (m14B4 == 0) {
        if (fn_802913B0() != 0 && mMotion.GetMotionFrame(0) >= 28.0f) {
            fn_8016E970(6);
            SetControlId_unk(30);
            m14B4 = 1;
            mMotion.fn_80139F24(1);
            mMotion.fn_8013C554(0, 1.0f);
            mMotion.SetMotionSpeed(0, 1.0f);
            mMotion.fn_80097C08(0, 0x14F, 0.0f, 0, 0, 1, 0.1f);
            fn_80290674();
            m14B8 = 0;
            m1550 = fn_8013A194()->fn_800F8548();
            m1554 = fn_8013A194()->fn_800F8548();
            if (fn_80121F00()->fn_80370A78(0x96) == 0) {
                fn_80121F00()->fn_80370AE4(0x96, 1);
            }
            m1558 = fn_801C3910(*m14B0->fn_8013C38C() - mPos);
            fn_800F7FA8(fn_800F7FA0(), this, 1000);
            fn_8026607C(fn_800F7FA0(), &m155C, &mMotion, 1);
        }
    } else if (m14B4 == 1) {
        float length = mMotion.fn_80097D7C(0);
        if (mMotion.GetMotionFrame(0) > length) {
            fn_8028F4AC();
        }
        if (75.0f <= mMotion.GetMotionFrame(0) && mMotion.GetMotionFrame(0) < 150.0f) {
            if (m154C == 0) {
                m154C = 1;
                m1548 = 0;
                (fn_800F7FA0())->fn_80239DAC(this, 1000, 1);
                fn_800F7FA8(fn_800F7FA0(), this, 1000);
                (fn_800F7FA0())->fn_8023A680(&m1568, -1, 5, &m1580, 0, 0, 0, 0, -1, 1, 1.0f);
            }
        } else if (m154C != 0) {
            m154C = 0;
            m1548 = 0;
            (fn_800F7FA0())->fn_80239DAC(this, 1000, 1);
        }
        if (m154C != 0) {
            float t = (mMotion.GetMotionFrame(0) - 75.0f) / 75.0f;
            atn::Vector3 dir(0.0f, -1.0f, 0.0f);
            dir.fn_80011410(fn_8028CFB0(atn::DegToRad_unk(fn_800F8524(&lbl_8087DC38, &lbl_8087DC3C, t))));
            dir.fn_80011410(fn_800109E0(mRot));
            m1580 = fn_800109E0(dir.ToRotation_unk());
            MtxPtr neck = mMotion.GetNodeMtx_unk("chin");
            atn::Vector3 pos(neck != 0 ? ((atn::Matrix3x4*)neck)->GetTrans_unk() : mPos);
            m1580.fn_801479E4(pos);
            if (++m1548 % 3 == 0) {
                atn::Vector3 from;
                atn::Vector3 to;
                from = pos;
                to = from + dir * 1000.0f;
                atn::ColliResult_unk result;
                if ((fn_801404F8())->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0) != 0) {
                    atn::Vector3 hit(result.m04);
                    fn_8013A194()->fn_800FAB80(this, m14D0, m1550, &hit, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
                }
            }
            fn_8028CFB8(fn_80121F00()->fn_80122550(), 1, 0.1f, 0.1f);
        }
    }
}

// inferred: end of state 11: goes back to state 6 (name invented)
static inline void EndAbsorb_unk(Em203GreaterDaemon* self) {
    lbl_8087F3C0->fn_80239DAC(self, 0, 1);
    self->ResetState_unk();
    self->m58C = 6;
    self->fn_8016E970(3);
    self->PlayMotion_unk(2, 1, 0, 1.0f);
    lbl_8087F3C0->fn_80239DAC(self, -2, 1);
}

// inferred: white colour and effect of the absorption (names invented)
static inline Color4f_unk White_unk() {
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    return color;
}
static inline void PlayAbsorb_unk(Em203GreaterDaemon* self, const atn::Vector3& pos) {
    lbl_8087F3C0->fn_8023A8B4(&self->m15B8, &self->mMotion, 0, pos, lbl_807C7030, White_unk(), -1, -1, 1, 2.0f);
}

// inferred: state 11 (absorbs: m14B4 0 rises, then hovers and drains the target)
// logica revisada 2026-12-23
void Em203GreaterDaemon::fn_8028CFE0() {
    if (m14B4 != 0) {
        return;
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame > mMotion.fn_80097D7C(0) - 1.0f) {
        mRot.y = (m1978 - mPos).GetNormalize().ToRotation_unk().y;
        EndAbsorb_unk(this);
        return;
    }
    if (mMotion.mTracks[0].m08 >= 10.0f && mMotion.mTracks[0].m08 < 11.0f) {
        if (lbl_8087F430->fn_80370A78(0x97) == 0) {
            lbl_8087F430->fn_80370AE4(0x97, 1);
        }
    }
    if (mMotion.mTracks[0].m08 >= 32.0f && mMotion.mTracks[0].m08 < 33.0f) {
        atn::Vector3 pos(0.0f, 0.0f, 30.0f);
        fn_80232B7C(this, 0);
        PlayAbsorb_unk(this, pos);
    }
    if (mMotion.mTracks[0].m08 >= 212.0f && mMotion.mTracks[0].m08 < 213.0f) {
        fn_8016E970(6);
        m560 = 30;
        lbl_8087F3C0->fn_80239DAC(this, 0, 1);
        fn_80290AB4();
    }
    if (mMotion.mTracks[0].m08 <= 50.0f) {
        // inferred: vector that nobody reads: the original has its three dead stores (0x8028D45C: 0.0f at
        // 0xB0, 0x8028D468: 0.0f at 0x14, 0x8028D46C: 400.0f / frames at 0x24 of the stack)
        atn::Vector3 step(0.0f, 0.0f, 400.0f / mMotion.fn_80097D7C(0));
        float turn = 0.06283186f;
        mRot.y += turn;
        float rate = 0.02f;
        mPos += m151C * rate;
    } else if (mMotion.mTracks[0].m08 >= 50.0f) {
        fn_802913B0();
    }
    if (mMotion.mTracks[0].m08 >= 20.0f && mMotion.mTracks[0].m08 <= 32.0f) {
        float step = -15.833333f;
        if (mPos.y > 30.0f) {
            mPos.y += step;
        } else {
            mPos.y = 30.0f;
        }
    }
    if (mMotion.mTracks[0].m08 >= 40.0f && mMotion.mTracks[0].m08 <= 55.0f) {
        float step = 12.666667f;
        if (mPos.y < 220.0f) {
            mPos.y += step;
        } else {
            mPos.y = 220.0f;
        }
    }
}

// inferred: rotates `v` around z (name invented)
static inline void RotateZ_unk(atn::Vector3& v, float angle) {
    Mtx m;
    PSMTXRotRad(m, 'z', angle);
    PSMTXMultVec(m, &v, &v);
}

// inferred: plays `efp` on `model` with no offset and a white colour (as in game/Em003LesserDaemon.cpp; name
// invented)
static inline void PlayEffectM_unk(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model) {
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
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: state 12 (drains Arganan: every AbsorbTime seconds a damage is applied to him and a
// homing magic is fired from his head; m162C counts the drains)
void Em203GreaterDaemon::fn_8028D5C8() {
    int done = 1;
    if (m162C < m19AC) {
        done = 0;
        if (m14B8 > m19A8 * 30) {
            m14B8 = 0;
            DamageResult_unk damage;
            damage.mDamage = m19B0;
            damage.mType = 1;
            // the original copies the status member by member, lowers the hit points of the copy, writes it
            // back with memcpy and destroys the copy
            CharaStatusBase& current = m1630->mStatus;
            CharaStatusBase status(current);
            status.SubHp_unk(damage.mDamage);
            memcpy(&current, &status, sizeof(CharaStatusBase));
            lbl_8087F048->fn_80108C10(&damage, m1630->mPos + atn::Vector3(0.0f, 15.0f, 0.0f), this, m1630, 0, 0);
            atn::Vector3 head = ((atn::Matrix3x4*)m1630->mMotion.GetNodeMtx_unk("spine"))->GetTrans_unk();
            atn::Vector3 spine = ((atn::Matrix3x4*)GetModel_unk()->GetNodeMtx_unk("spine"))->GetTrans_unk();
            atn::Vector3 dir = spine - head;
            RotateZ_unk(dir, 0.7853982f);
            DaemonHoming_unk param;
            param.mTarget = this;
            param.mDelay = 5.0f;
            param.mAccel = 0.3f;
            param.mMaxSpeed = m199C;
            param.mTime = (float)m14CC->m5C;
            param.mTurn = atn::DegToRad_unk(m19A0);
            lbl_8087F048->fn_800F8574(m1630, m14D8, &head, &dir, &param, 4, 0, 0.0f, 1.0f);
            fn_80232B7C(0, 0);
            PlayEffectM_unk(lbl_8087F3C0, &m1634, &m1630->mMotion);
            m162C++;
        }
    }
    if (mMotion.mTracks[0].m00 == 0x13F) {
        done = 0;
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            PlayMotion_unk(2, 1, 0, 1.0f);
        }
        if (mMotion.mTracks[0].m08 > 38.0f && mMotion.mTracks[0].m08 <= 39.0f) {
            GameTask* field = lbl_8087F430;
            field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
            field->mCamera.mShake.mLength = 10;
            field->mCamera.mShake.mWidth = 3.0f;
            field->mCamera.mShake.mHeight = 3.0f;
        }
    }
    if (done) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0) - 2.0f) {
            m162C = 0;
            ResetState_unk();
            m58C = 6;
            fn_8016E970(3);
            PlayMotion_unk(2, 1, 0, 1.0f);
            lbl_8087F3C0->fn_80239DAC(this, -2, 1);
        }
    }
}

// inferred: shakes the camera (name invented)
static inline void ShakeCamera_unk(int frames, float a, float b) {
    GameTask* field = lbl_8087F430;
    field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
    field->mCamera.mShake.mLength = frames;
    field->mCamera.mShake.mWidth = a;
    field->mCamera.mShake.mHeight = b;
}

// inferred: starts state 14 (tackle; name invented)
inline void Em203GreaterDaemon::StartTackle_unk() {
    m58C = 14;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x153, 1, 0, 1.0f);
}

// inferred: state 13 (dives to the ground, then tackles)
void Em203GreaterDaemon::fn_8028DF34() {
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        StartTackle_unk();
        return;
    }
    if (mMotion.mTracks[0].m08 <= 42.0f) {
        float k = 0.023809524f;
        mPos += m151C * k;
    }
    if (m14DC != 0 && mMotion.mTracks[0].m08 < 41.0f && m14DC != 0 && mMotion.mTracks[0].m08 >= 40.0f) {
        ShakeCamera_unk(10, 1.0f, 2.0f);
        if (lbl_8087F430->fn_80370A78(0xA0) == 0) {
            lbl_8087F430->fn_80370AE4(0xA0, 1);
        }
    }
    if (m14DC != 0 && mMotion.mTracks[0].m08 < 44.0f) {
        atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
        lbl_8087F048->fn_800FAB80(this, m14DC, m590, &pos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
    }
}

// inferred: state 15 (turns to the target and strikes with the claws)
void Em203GreaterDaemon::fn_8028E1A0() {
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    fn_801C3910(dir);
    PSVECNormalize(&dir, &dir);
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        StartTackle_unk();
        return;
    }
    if (mMotion.mTracks[0].m08 <= 20.0f) {
        mRot.y += atn::WrapAngle_unk(m1538 - m1534) / 20.0f;
    }
    if ((mMotion.mTracks[0].m08 > 36.0f && mMotion.mTracks[0].m08 < 40.0f) ||
        (mMotion.mTracks[0].m08 > 56.0f && mMotion.mTracks[0].m08 < 60.0f)) {
        atn::Vector3 spine = GetNodePos_unk(mMotion.GetNodeMtx_unk("spine"));
        spine += FrontM_unk(mRot.y) * 20.0f;
        lbl_8087F048->fn_800F8C6C(0, 0, this, m14E0, m590, 0.0f, 30, -1);
    } else {
        m590 = lbl_8087F048->fn_800F8548();
    }
}

// inferred: state 16 (walks to the target, then strikes)
void Em203GreaterDaemon::fn_8028E488() {
    ASSERT_UNK(m14B0 != 0);
    ASSERT_UNK(m14B0 != 0);
    ASSERT_UNK(m14B0 != 0);
    ASSERT_UNK(m14B0 != 0);
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    dir.y = 0.0f;
    float dist = dir.Length_unk();
    dir.Normalize_unk();
    float frame = mMotion.mTracks[0].m08;
    if (frame > 21.0f && frame <= 38.0f) {
        mRot.y += atn::WrapAngle_unk(m1538 - m1534) / 17.0f;
        if (dist > 50.0f) {
            mPos += dir * 50.0f * 0.2f;
        }
    } else {
        m1538 = dir.ToRotation_unk().y;
    }
    if (frame >= mMotion.fn_80097D7C(0)) {
        fn_8028B75C(0);
    }
}

// inferred: state 18 (knocked down: falls, then stays stunned for StunTime seconds)
void Em203GreaterDaemon::fn_8028E800() {
    if (m14B4 == 0) {
        GameTask* field = lbl_8087F430;
        if (mMotion.mTracks[0].m08 < 24.0f) {
            atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
            if (m1540 == 0) {
                field->mCamera.m834 = this;
                field->mCamera.fn_8026610C(pos, 0.0f, 0);
                m1540 = 1;
            } else {
                field->mCamera.m834 = this;
                atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
            }
        } else if (m1540 != 0) {
            field->mCamera.m834 = 0;
            field->mCamera.mTarget.m00 = 0;
            m1540 = 0;
        }
        if (m14DC != 0 && mMotion.mTracks[0].m08 < 36.0f && m14DC != 0 && mMotion.mTracks[0].m08 >= 35.0f) {
            ShakeCamera_unk(10, 1.0f, 2.0f);
        }
        mPos += m151C * (1.0f / mMotion.fn_80097D7C(0));
        float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
            PlayMotion_unk(0x1E2, 1, 0, 1.0f);
            m14B8 = 0;
            m14B4 = 1;
        }
    } else if (m14B4 == 1 && m14B8 > m19B4 * 30) {
        m14C0 = 2;
        m1974 = 0;
        StartFly_unk();
    }
}

// inferred: state 19 (stunned by the cannon: falls and stays down)
void Em203GreaterDaemon::fn_8028EDC4() {
    GameTask* field = lbl_8087F430;
    if (mMotion.mTracks[0].m08 < 20.0f) {
        atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
        if (m1540 == 0) {
            field->mCamera.m834 = this;
            field->mCamera.fn_8026610C(pos, 0.0f, 0);
            m1540 = 1;
        } else {
            field->mCamera.m834 = this;
            atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
        }
    } else if (m1540 != 0) {
        field->mCamera.m834 = 0;
        field->mCamera.mTarget.m00 = 0;
        m1540 = 0;
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        m1974 = 0;
        fn_8028FC28();
    }
}

// inferred: quotient through an inline with the operands as parameters (registers of the frame and of the
// constant in the movement tests; name invented)
static inline float Div2_unk(float a, float b) {
    float q = a / b;
    return q;
}

// inferred: state 20 (falls to the ground and goes back up)
void Em203GreaterDaemon::fn_8028EF20() {
    GameTask* field = lbl_8087F430;
    if (mMotion.mTracks[0].m08 < 30.0f) {
        atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
        if (m1540 == 0) {
            field->mCamera.m834 = this;
            field->mCamera.fn_8026610C(pos, 0.0f, 0);
            m1540 = 1;
        } else {
            field->mCamera.m834 = this;
            atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
        }
    } else if (m1540 != 0) {
        field->mCamera.m834 = 0;
        field->mCamera.mTarget.m00 = 0;
        m1540 = 0;
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ResetState_unk();
        m58C = 6;
        fn_8016E970(3);
        PlayMotion_unk(2, 1, 0, 1.0f);
        lbl_8087F3C0->fn_80239DAC(this, -2, 1);
    }
    frame = mMotion.mTracks[0].m08;
    if (frame <= 20.0f) {
        mPos += m151C * (1.0f / Div2_unk(20.0f, mMotion.mTracks[0].m0C));
    } else if (20.0f < frame && frame <= 40.0f) {
        mPos -= m151C * (1.0f / Div2_unk(20.0f, mMotion.mTracks[0].m0C));
    }
}

// inferred: state 21 (grand attack: breathes on all the party, one after the other); the frame read through
// FrameOf_unk (Val_unk probe) and arguments -1, -1, 1 of the effect, as the other calls
void Em203GreaterDaemon::fn_8028F1D0() {
    if (m14B4 == 0) {
        if (FrameOf_unk(mMotion) > mMotion.fn_80097D7C(0)) {
            m14B4 = 1;
            PlayMotion_unk(0x14F, 0, 0, 1.0f);
            fn_80232B7C(this, 1000);
            Color4f_unk color;
            atn::Vector3 pos(0.0f, 0.0f, 0.0f);
            atn::Vector3 rot(0.0f, 0.0f, 0.0f);
            color.r = 1.0f;
            color.g = 1.0f;
            color.b = 1.0f;
            color.a = 1.0f;
            lbl_8087F3C0->fn_8023A8B4(&m155C, &mMotion, 0, rot, pos, color, -1, -1, 1, 1.0f);
        }
        return;
    }
    if (FrameOf_unk(mMotion) > mMotion.fn_80097D7C(0)) {
        ResetState_unk();
        m58C = 6;
        fn_8016E970(3);
        PlayMotion_unk(2, 1, 0, 1.0f);
        lbl_8087F3C0->fn_80239DAC(this, -2, 1);
    }
    if (80.0f <= FrameOf_unk(mMotion) && FrameOf_unk(mMotion) < 150.0f) {
        mMotion.mTracks[0].m0C = 1.0f;
        if (m154C == 0) {
            m154C = 1;
            m1548 = 0;
            lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
            m15B4 = 0.0f;
            m15B0 = lbl_8087F8A0->mHead;
        }
    } else if (m154C != 0) {
        m154C = 0;
        m1548 = 0;
    }
    if (m154C != 0) {
        if (++m1548 % 4 == 0 && m15B0 != 0) {
            fn_8029101C(m15B0, m15B4);
            m15B0 = m15B0->mNext;
            if (m15B0 == 0) {
                m15B0 = lbl_8087F8A0->mHead;
            }
            m15B4 += 1.8849558f;
        }
        ShakeCamera_unk(1, 0.1f, 0.1f);
    }
}
// inferred: back to state 6 (idle in the air)
void Em203GreaterDaemon::fn_8028F4AC() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ResetState_unk();
    m58C = 6;
    fn_8016E970(3);
    PlayMotion_unk(2, 1, 0, 1.0f);
    lbl_8087F3C0->fn_80239DAC(this, -2, 1);
}

// inferred: starts state 7 (takes off for the flight around the arena)
void Em203GreaterDaemon::fn_8028F560() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ResetState_unk();
    m58C = 7;
    fn_8016E970(3);
    PlayMotion_unk(0x142, 0, 0, 1.0f);
    GameScene* table = lbl_8087F430->m10D8;
    m1504 = ((GameScene*)table)->fn_803C1560(&m152C->mPos, fn_80179D44(), 0, 2, 1, -1.0f);
    table = lbl_8087F430->m10D8;
    m1508 = ((GameScene*)table)->fn_803C1560(&m152C->mPos, fn_80179D44(), 0, 2, 1, -1.0f);
    m151C = m152C->mPos - mPos;
    mRot.y = (m1978 - mPos).GetNormalize().ToRotation_unk().y;
    m1528 = -1.5707964f;
}

// inferred: starts an action of the step skills (name invented)
inline void Em203GreaterDaemon::StartAction_unk(int state) {
    m58C = state;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 29;
    m590 = lbl_8087F048->fn_800F8548();
}

// inferred: starts state 9 (flare)
void Em203GreaterDaemon::fn_8028F8E4() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 9;
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
    fn_8016E970(6);
    m560 = 29;
    m590 = lbl_8087F048->fn_800F8548();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x66, 0.0f, 1, 0, 1, 0.1f);
}

// inferred: starts state 10 (breath)
void Em203GreaterDaemon::fn_8028F998() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 10;
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
    fn_8016E970(6);
    m560 = 29;
    m590 = lbl_8087F048->fn_800F8548();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x66, 0.0f, 1, 0, 1, 0.1f);
    m15D0 = m14D0;
    if (m15D0 != 0) {
        m638 = m15D0;
    }
}

// inferred: starts state 11 (absorb)
void Em203GreaterDaemon::fn_8028FA60() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 11;
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
    fn_8016E970(6);
    m560 = 29;
    m590 = lbl_8087F048->fn_800F8548();
    m14B4 = 0;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x14A, 1.0f, 0, 0, 1, 0.1f);
    fn_80292DB4();
    m15D0 = m14CC;
    if (m15D0 != 0) {
        m638 = m15D0;
    }
}

// inferred: starts state 12 (drains Arganan) and shows its message
void Em203GreaterDaemon::fn_8028FB30() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m1630 == 0) {
        return;
    }
    m58C = 12;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x13F, 0, 0, 1.0f);
    wchar_t text[256];
    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xCD), m60->mName);
    lbl_8087F048->fn_80109828(text);
}

// inferred: starts state 13 (dives to the centre of the arena)
void Em203GreaterDaemon::fn_8028FC28() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 13;
    ResetState_unk();
    m153C = 0;
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x15E, 0, 0, 1.0f);
    atn::Vector3 target = m1978;
    target.y = 200.0f;
    atn::VecAssign_unk(m151C, target - mPos);
    atn::Vector3 dir(m151C.x, 0.0f, m151C.z);
    dir.Normalize_unk();
    m151C -= dir * 55.0f;
}

// inferred: starts state 15 (claws)
void Em203GreaterDaemon::fn_8028FDB0() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 15;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x15F, 0, 0, 1.0f);
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    dir.y = 0.0f;
    dir.Normalize_unk();
    m1534 = mRot.y;
    m1538 = dir.ToRotation_unk().y;
}

// inferred: starts state 16 (turns and walks to the target)
void Em203GreaterDaemon::fn_80290088() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 16;
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m1510 = 0.0f;
    m15D4 = 0;
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    dir.y = 0.0f;
    dir.Normalize_unk();
    float angle = atn::WrapAngle_unk(dir.ToRotation_unk().y - mRot.y);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    if (angle < 0.0f) {
        mMotion.fn_80097C08(0, 0x158, 0.0f, 0, 1, 1, 0.1f);
    } else {
        mMotion.fn_80097C08(0, 0x159, 0.0f, 0, 1, 1, 0.1f);
    }
    m1534 = mRot.y;
    m1538 = dir.ToRotation_unk().y;
}

// inferred: starts state 21 (grand attack)
void Em203GreaterDaemon::fn_8029055C() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 21;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    m14B8 = 0;
    m14B4 = 0;
    PlayMotion_unk(0x13F, 0, 0, 0.8f);
    fn_80232B7C(0, 0);
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(&m1574, 0, 0, mPos, mRot, color, -1, -1, 1, 1.0f);
}

// inferred: position of a character (name invented)
static inline const atn::Vector3& PosOf_unk(const CharaTask* chara) {
    return chara->mPos;
}

// inferred: aims the breath: rotation from the head (10 units forward) to the target (m1534/m1538)
void Em203GreaterDaemon::fn_80290674() {
    atn::Vector3 from;
    atn::Vector3 front(0.0f, 0.0f, 10.0f);
    atn::Matrix3x4 m = fn_800109E0(mRot);
    PSMTXMultVec(m.m, &front, &front);
    atn::Vector3 rot;
    atn::VecAssign_unk(from, mPos + front);
    rot = (PosOf_unk(m14B0) - from).ToRotationZ_unk();
}

// inferred: default homing parameters, as the constructor of DaemonHoming_unk (name invented)
static inline void InitHoming_unk(HomingParam_unk& p) {
    p.mTarget = 0;
    p.mAccel = 0.0f;
    p.m08 = -1.0f;
    p.mMaxSpeed = 10.0f;
    p.mTurn = 0.09424778f;
    p.mTime = 300.0f;
    p.mDelay = 5.0f;
    p.mNode = 0;
    p.mCount = -1;
}

// inferred: fires the homing lasers of the absorb at every free party member, from the neck
void Em203GreaterDaemon::fn_80290AB4() {
    if (m14CC == 0) {
        return;
    }
    const atn::Model& model = mMotion;
    int i = 0;
    for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = p->mNext) {
        HomingParam_unk param;
        atn::Vector3 pos = ((atn::Matrix3x4*)model.GetNodeMtx_unk("spine"))->GetTrans_unk();
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 m(model.GetNodeMtx_unk("spine"));
        m.m[0][3] = 0.0f;
        m.m[1][3] = 0.0f;
        m.m[2][3] = 0.0f;
        PSMTXMultVec(m.m, &offset, &offset);
        pos += offset;
        int count = lbl_8087F8A0->mCount;
        // inferred: first value overwritten at once: the int to float slots of the stack alternate (0x208, 0x210) with every
        // conversion written, and the original uses 0x208, 0x210, 0x210: one more was written here
        float angle = count;
        angle = 360.0f / count * i;
        atn::Vector3 dir(10.0f, 0.0f, 2.0f);
        Mtx rz;
        PSMTXRotRad(rz, 'z', 0.017453292f * angle);
        PSMTXMultVec(rz, &dir, &dir);
        atn::Matrix3x4 turn = fn_800109E0(mRot);
        PSMTXMultVec(turn.m, &dir, &dir);
        InitHoming_unk(param);
        if (lbl_8087F8A0->mHead->mFlag28) {
            if (p != lbl_8087F8A0->mHead) {
                continue;
            }
            param.mTarget = lbl_8087F8A0->mHead;
        } else {
            param.mTarget = p->CanAct_unk() ? p : lbl_8087F8A0->mHead;
        }
        param.mDelay = 10.0f;
        param.mAccel = 0.3f;
        param.mMaxSpeed = m199C;
        param.mTime = (float)m14CC->m5C;
        param.mTurn = 0.017453292f * m19A0;
        lbl_8087F048->fn_800F8574(this, m14CC, &pos, &dir, &param, 0x504, 0, 0.0f, 1.0f);
        i++;
    }
}

// inferred: turns `v` by the matrix (name invented)
static inline void TurnMtx_unk(atn::Vector3& v, const atn::Matrix3x4& m) {
    PSMTXMultVec((MtxPtr)m.m, &v, &v);
}
// inferred: rotation around z (name invented)
static inline atn::Matrix3x4 RotZ_unk(float angle) {
    atn::Matrix3x4 m;
    PSMTXRotRad(m.m, 'z', angle);
    return m;
}
// inferred: fires the special breath at `target` (grand attack; angle: rotation of the shot)
void Em203GreaterDaemon::fn_8029101C(PlayerTask* target, float angle) {
    if (m14E4 == 0) {
        return;
    }
    atn::Matrix3x4 m(GetModel_unk()->GetNodeMtx_unk("chin"));
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    atn::Vector3 pos = ((atn::Matrix3x4*)GetModel_unk()->GetNodeMtx_unk("chin"))->GetTrans_unk();
    atn::Vector3 dir(2.0f, 0.0f, 2.0f);
    TurnMtx_unk(dir, RotZ_unk(angle));
    TurnMtx_unk(dir, fn_800109E0(mRot));
    DaemonHoming_unk param;
    param.mTarget = target;
    param.mDelay = 10.0f;
    param.mAccel = 0.6f;
    param.mMaxSpeed = m199C;
    param.mTime = (float)m14CC->m5C;
    param.mTurn = atn::DegToRad_unk(m19A0);
    lbl_8087F048->fn_800F8574(this, m14E4, &pos, &dir, &param, 4, 0, 0.0f, 1.0f);
}

// inferred: sets the magic in use (m15D0, and the one of CharaTask when it is not null)
int Em203GreaterDaemon::fn_80291390(HitInfo_unk* skill) {
    m15D0 = skill;
    if (skill != 0) {
        m638 = skill;
        return 1;
    }
    return 0;
}

// inferred: counts the chant of the magic m15D0; nonzero when it is over
int Em203GreaterDaemon::fn_802913B0() {
    mFB8 = 0.0f;
    mFBC = 0.0f;
    if (m15D0 == 0) {
        return 1;
    }
    if (m15D4 > m15D0->mC0) {
        return 1;
    }
    m15D4++;
    mFB8 = (float)m15D4;
    mFBC = (float)m15D0->mC0;
    return 0;
}

// inferred: position above the spine (head of the hate lines)
atn::Vector3 Em203GreaterDaemon::vf58() {
    return ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk() + atn::Vector3(0.0f, 5.0f, 0.0f);
}

// inferred: clears the hate lines
void Em203GreaterDaemon::fn_802914F8() {
    for (int i = 0; i < 6; i++) {
        m1674[i].Clear_unk();

    }
}

// inferred: matrices of the hate lines (names invented): *this = rot_z * rot_y * rot_x, m = m * rot, m = m * scale
static inline atn::Matrix3x4& SetRotZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
    return m;
}
static inline void MulRotZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 r;
    PSMTXConcat(m.m, SetRotZYX_unk(r, rot).m, t.m);
    m = t;
}
static inline void MulScaleV_unk(atn::Matrix3x4& m, const atn::Vector3& scale) {
    Mtx t;
    Mtx s;
    PSMTXScale(s, scale.x, scale.y, scale.z);
    PSMTXConcat(m.m, s, t);
    __MtxCopy(m.m, t);
}
static inline void MulScale_unk(atn::Matrix3x4& m, float x, float y, float z) {
    MulScaleV_unk(m, atn::Vector3(x, y, z));
}
static inline void SetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    m.m[0][3] = v.x;
    m.m[1][3] = v.y;
    m.m[2][3] = v.z;
}

// inferred: sets the hate line `index` from the spine of the daemon to the head of `chara` (kind:
// nonzero for the red line) and starts its effects
// logica revisada 2026-12-23
void Em203GreaterDaemon::fn_802915F4(CharaTask* chara, int index, int kind) {
    atn::Vector3 head = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
    atn::Vector3 target = GetNodePos_unk(chara->GetModel_unk()->GetNodeMtx_unk("spine1"));
    m1674[index].m70 = chara;
    m1674[index].m00 = target - head;
    PSVECNormalize(&m1674[index].m00, &m1674[index].m00);
    m1674[index].m00 *= 30.0f;
    m1674[index].m0C.SetIdentity();
    MulRotZYX_unk(m1674[index].m0C, m1674[index].m00.ToRotation_unk());
    SetTrans_unk(m1674[index].m0C, target);
    atn::Vector3 dir = target - head;
    atn::Vector3 rot = dir.ToRotationZ_unk();
    float len = dir.Length_unk();
    m1674[index].m3C.SetIdentity();
    SetTrans_unk(m1674[index].m3C, head);
    MulRotZYX_unk(m1674[index].m3C, rot);
    MulScale_unk(m1674[index].m3C, 1.0f, 1.0f, len);
    fn_80232B7C(m1674, 0);
    if (kind != 0) {
        lbl_8087F3C0->fn_8023A680(&m1944.m0C, -1, 5, &m1674[index].m0C, 0, 0, 0, 0, -1, 1, 1.0f);
    } else {
        lbl_8087F3C0->fn_8023A680(&m192C.m0C, -1, 5, &m1674[index].m0C, 0, 0, 0, 0, -1, 1, 1.0f);
    }
    lbl_8087F3C0->fn_8023A680(&m192C.m00, -1, 5, &m1674[index].m3C, 0, 0, 0, 0, -1, 1, 1.0f);
}

// inferred: draws the hate lines of the current target mode (m1640: 0 none, 1 Arganan, 2 every free
// party member, 3 the leader)
void Em203GreaterDaemon::fn_8029207C() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m1640 == 0) {
        m14A8 |= 0x4000000;
    } else if (m1640 == 1 || m1640 == 3) {
        m14A8 &= ~0x4000000;
        fn_802915F4(m14B0, 0, m1640 == 3);
    } else if (m1640 == 2) {
        m14A8 &= ~0x4000000;
        int i = 0;
        for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = p->mNext) {
            if (p->CanAct_unk() && (p->mStatus.m0C & 0x100) != 0x100 && p != m1630) {
                fn_802915F4(p, i, 1);
                i++;
            }
        }
    }
}

// inferred: updates the hate lines (matrices from the head to each character, effects shown while
// vfE4 is set)
// logica revisada 2026-12-23
void Em203GreaterDaemon::fn_802921F8() {
    for (unsigned int i = 0; i < 6; i++) {
        if (m1674[i].m70 == 0) {
            continue;
        }
        atn::Vector3 head = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
        atn::Vector3 target = GetNodePos_unk(m1674[i].m70->mMotion.GetNodeMtx_unk("spine1"));
        m1674[i].m00 = target - head;
        atn::Vector3 dir = target - head;
        atn::Vector3 rot = dir.ToRotationZ_unk();
        float len = dir.Length_unk() / 50.0f;
        m1674[i].m0C.SetIdentity();
        MulRotZYX_unk(m1674[i].m0C, m1674[i].m00.ToRotation_unk());
        SetTrans_unk(m1674[i].m0C, target);
        m1674[i].m3C.SetIdentity();
        SetTrans_unk(m1674[i].m3C, head);
        MulRotZYX_unk(m1674[i].m3C, rot);
        MulScale_unk(m1674[i].m3C, 3.0f, 3.0f, len);
        if (vfE4()) {
            if (m1674[i].m6C == 0) {
                lbl_8087F3C0->mSystem.mReplaying = 1;
                fn_80232B7C(&m1674[i], 0);
                lbl_8087F3C0->fn_8023A680(&m195C.m00, -1, 5, &m1674[i].m3C, 0, 0, 0, 0, -1, 1, 1.0f);
                lbl_8087F3C0->fn_8023A680(&m195C.m0C, -1, 5, &m1674[i].m0C, 0, 0, 0, 0, -1, 1, 2.0f);
                lbl_8087F3C0->fn_8023A680(&m195C.m00, -1, 5, &m1674[i].m3C, 0, 0, 0, 0, -1, 1, 1.0f);
                lbl_8087F3C0->mSystem.mReplaying = 0;
            }
            m1674[i].m6C = 1;
        } else {
            m1674[i].m6C = 0;
        }
    }
}

// inferred: chooses the route points of the flight: the nearest FlyPoint and the one two places after it
int Em203GreaterDaemon::fn_80292C9C() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m14F4.size() == 0) {
        return 0;
    }
    float best = 1.0e16f;
    int nearest = -1;
    for (unsigned int i = 0; i < m14F4.size(); i++) {
        float dist = fn_801C3910(m14F4[i]->mPos - mPos);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    unsigned int next = nearest + 2;
    if (next >= m14F4.size()) {
        next -= m14F4.size() - 1;
    }
    m152C = m14F4[nearest];
    m1530 = m14F4[next];
    return 1;
}

// inferred: chooses the HoverPoint farthest from the leader and moves towards it
// inferred: returns 0 without HoverPoints and 1 otherwise (li r3 at both exits); the leader copy starts as the
// zero vector
int Em203GreaterDaemon::fn_80292DB4() {
    if (m14E8.size() == 0) {
        return 0;
    }
    atn::Vector3 leader;
    atn::VecAssign_unk(leader, lbl_807C7030);
    leader = lbl_8087F8A0->mHead->mPos;
    int far = -1;
    float best = 0.0f;
    for (unsigned int i = 0; i < m14E8.size(); i++) {
        float dist = fn_801C3910(m14E8[i]->mPos - mPos);
        if (dist > best) {
            far = i;
            best = dist;
        }
    }
    (void)leader;
    float a = atn::WrapAngle_unk((m1978 - m14E8[far]->mPos).ToRotationZ_unk().y);
    float b = atn::WrapAngle_unk((m1978 - mPos).ToRotationZ_unk().y);
    (void)a;
    (void)b;
    m1530 = m14E8[far];
    atn::VecAssign_unk(m151C, m1530->mPos - mPos);
    m151C.y = 0.0f;
    return 1;
}

// inferred: the four points of the claws (left and right shoulder, head, chin)
void Em203GreaterDaemon::vfCC(atn::Vector3* out, const atn::Vector3& dir) {
    out[0] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightshoulder"))->GetTrans_unk();
    out[1] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine1"))->GetTrans_unk();
    out[2] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftshoulder"))->GetTrans_unk();
    out[3] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine"))->GetTrans_unk();
    (void)dir;
}

atn::Vector3 Em203GreaterDaemon::vfD0(float angle) {
    return ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
}

atn::Vector3 Em203GreaterDaemon::vfD8(CharaTask* target) {
    atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    pos.y += 5.0f;
    pos += Front_unk(mRot.y) * 7.0f;
    return pos;
}

float Em203GreaterDaemon::vfE0(const atn::Vector3& dir) {
    return 0.94247788f + mRot.y;
}

// inferred: dead function (the linker removed it) with the strings of the debug menu, the last ones of the pool (0x807456B9)
void Em203GreaterDaemonMenu_unk(atn::MindowsFolder* parent, int* values) {
    atn::MindowsFolder* group = parent->fn_8008937C("em203_GreaterDaemon");
    group->fn_80087994("DebugDisp", &values[0], 0, 0);
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
