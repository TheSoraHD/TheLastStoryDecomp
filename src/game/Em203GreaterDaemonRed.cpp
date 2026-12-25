#include "atn/Mindows_unk.h"
#include "db/CharaIdTable_unk.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "game/Em203GreaterDaemonRed.h"
#include "game/GameTask.h"
#include "game/GameScene.h"
#include "atn/Material_unk.h"
#include "atn/Csv.h"
#include "atn/SoundRef.h"
#include "game/PlayerManager.h"
#include "math/Vec.h"
#include "game/HomingBullet.h"
#include "std/string.h"
#include "std/string_members.h"
#include "game/MapTask.h"
#include "game/BattleTask.h"
#include "math/VecAssign_unk.h"
#include "atn/ColliBase.h"
#include "game/GameSceneFind_unk.h"
#include "game/SkillEffectManager.h"
#include "atn/TextTable_unk.h"
#include "atn/RenderSetting_unk.h"
#include "std/vector_object_unk.h"

namespace std {

// inferred: push_back of elements with their own copy (std/vector_object_unk.h)
template <>
inline void vector<DaemonThunder_unk>::__push_unk(size_type, const DaemonThunder_unk& x) {
    __vec_object_unk<DaemonThunder_unk>::__push_unk(*this, x);
}

template <>
inline void vector<DaemonBolt_unk>::__push_unk(size_type, const DaemonBolt_unk& x) {
    __vec_object_unk<DaemonBolt_unk>::__push_unk(*this, x);
}

} // namespace std

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_800DC12C(const char* s);   // inferred: string to int
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
extern "C" double sqrt(double x);
extern "C" double sin(double x);
// inferred: empty release assert (some functions of the original are not auto-inlined)
#define ASSERT_UNK(x) ((void)0)

extern "C" int rand();

extern "C" GameTask* lbl_8087F430;
// inferred: field accessor (weak copy 0x80121F00 of another file)
extern "C" inline GameTask* fn_80121F00() {
    return lbl_8087F430;
}
extern "C" PlayerManager* lbl_8087F8A0; // inferred: player manager
extern "C" atn::Vector3 lbl_807C7030;   // inferred: zero vector
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text
// inferred: effect manager (class unknown), global instance at 0x8087F3C0
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
#include "math/Color4f_unk.h"
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume); // inferred: plays a sound
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
extern "C" SkillEffectManager* lbl_8087F9E8;
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
// inferred: weak copies of other files, called out of line
extern "C" bool fn_800E0AB0(const IntVector_unk* v);
extern "C" unsigned int fn_800E0AA8(const IntVector_unk* v);
extern "C" float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b); // inferred: dot product
// inferred: bit 2 of the status flags (weak copy 0x8029597C); name invented

// inferred: length in the xz plane (weak copy 0x801C3910, as in chr/ControlMoveCursor.cpp)
static inline float fn_801C3910(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

// NONMATCHING: 99.85% - register swap of the second std::string temporary (known, as in Em203GreaterDaemon)
Em203GreaterDaemonRed::Em203GreaterDaemonRed(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B0(0), m14B4(0), m14B8(0), m14BC(0), m14C0(0), m14C4(2), m14C8(0),
      m14CC(0), m14D0(0), m151C(0), m1520(0), m1524(0), m152C(0.0f), m153C(0), m1540(0), m1558(0.0f, 0.0f, 0.0f),
      m157C(0), m1580(0), m1584(0), m15B8(0), m15E0(0), m15FC(0), m1600(0), m1604(0), m1608(0), m160C(0),
      m1638(0), m163C(0.0f, 0.0f, 0.0f), m1648(0.0f, 0.0f, 0.0f), m166C(0), m1674(3.0f), m1680(10),
      m1684(35), m1688(35), m16A4(100), m16A8(100), m16B0(1.0f), m16B4(1.0f),
      m16C0(0.2f, 0.0f, 0.0f, 1.0f) {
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
    m1660.vf0C(path.c_str());
    m1530.x = 0.0f;
    m1530.y = 0.0f;
    m1530.z = 0.0f;
    m162C.LoadRequest("/effect/ef_mb005c.efp");
    m15E4.LoadRequest("/effect/ef_bs049e.efp");
    for (int i = 0; i < 2; i++) {
        m14D4[i] = 0;
        m14DC[i] = 0;
        m14E4[i] = 0;
        m14EC[i] = 0;
        m14F4[i] = 0;
        m14FC[i] = 0;
    }
    mColli.mFlags &= ~0x80000000;
}

Em203GreaterDaemonRed::~Em203GreaterDaemonRed() {}

int Em203GreaterDaemonRed::vf0C() {
    if (fn_8013655C() == 0 && m1660.fn_80473F50() == 0 && m15BC.IsLoading() == 0 && m15C8.IsLoading() == 0 &&
        m162C.IsLoading() == 0 && m15E4.IsLoading() == 0) {
        fn_80288E30(1.0f);
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC219;
        mStatus.m18 |= 0x3800000;
        GameScene* table = fn_80121F00() != 0 ? fn_80121F00()->fn_8013C504() : 0;
        if (m1660.fn_80470580() != 0 && table != 0) {
            atn::Csv csv((const char*)m1660.fn_80470580(), m1660.fn_8047059C());
            float zero = 0.0f;
            int none = 0;
            do {
                const char* key = csv.fn_8005B9CC();
                if (strcmp(key, "HoverSpeed") == 0) {
                    m1670 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "BulletSpeed") == 0) {
                    m1674 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "LimitAngle") == 0) {
                    m1678 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "StunTime") == 0) {
                    m167C = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandTime") == 0) {
                    m1680 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandAttackTime") == 0) {
                    m1684 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "GrandBreathTime") == 0) {
                    m1688 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderBoltAreaRadius") == 0) {
                    m168C = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderBoltNum") == 0) {
                    m1694 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderBoltMax") == 0) {
                    m1690 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderBrankTime") == 0) {
                    m1698 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderChargeTime") == 0) {
                    m169C = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThunderTimeLag") == 0) {
                    m16A0 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateValueSky") == 0) {
                    m16A4 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateValueGrand") == 0) {
                    m16A8 = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateValueAttHate") == 0) {
                    m16AC = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateRatioSky") == 0) {
                    m16B0 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateRatioGrand") == 0) {
                    m16B4 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "PlayerHateRatioAttHate") == 0) {
                    m16B8 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "RecoverHPRateForStun") == 0) {
                    m16BC = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "FlySkill") == 0) {
                    int skill = none;
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m1504[0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "GroundSkill") == 0) {
                    int skill = none;
                    do {
                        skill = fn_800DC12C(csv.fn_8005B9CC());
                        m1504[1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(key, "StunHPRate") == 0) {
                    float rate = zero;
                    do {
                        rate = fn_800DC288(csv.fn_8005B9CC());
                        m1610.push_back(rate);
                    } while (zero != rate);
                } else if (strcmp(key, "RecoverHPRate") == 0) {
                    float rate = zero;
                    do {
                        rate = fn_800DC288(csv.fn_8005B9CC());
                        m161C.push_back(rate);
                    } while (zero != rate);
                } else if (strcmp(key, "HighInsideHoverPoint") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = table->FindPlace_unk(id);
                        if (place != 0) {
                            m1564.push_back(place);
                        }
                    } while (id != 0);
                } else if (strcmp(key, "HoverDirection") == 0) {
                    int dir = none;
                    do {
                        dir = fn_800DC12C(csv.fn_8005B9CC());
                        m1570.push_back(dir);
                    } while (dir != 0);
                } else if (strcmp(key, "CenterPoint") == 0) {
                    gs::WarpPoint* place = table->FindPlace_unk(fn_800DC12C(csv.fn_8005B9CC()));
                    if (place != 0) {
                        m1558 = place->mPos;
                    }
                } else if (strcmp(key, "LaserID") == 0) {
                    m14D4[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14D4[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "TackleID") == 0) {
                    m14DC[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14DC[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "ClawID") == 0) {
                    m14E4[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14E4[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "BreathID") == 0) {
                    m14EC[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14EC[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "FlareID") == 0) {
                    m14F4[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14F4[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "ThunderBoltID") == 0) {
                    m14FC[0] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                    m14FC[1] = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "LevelOfsBefore") == 0) {
                    m14CC = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "LevelOfsAfter") == 0) {
                    m14D0 = atoi(csv.fn_8005B9CC());
                }
            } while (csv.fn_8005BBF8());
        }
        gs::WarpPoint* center = table != 0 ? table->FindPlace_unk(600) : 0;
        if (center != 0) {
            m1654 = center->mPos;
        } else {
            m1654.Set_unk(0.0f, 0.0f, 0.0f);
        }
        vfF8();
        return 1;
    }
    return 0;
}


// inferred: clears the counters of the state, takes a new bullet id and stops the effects 2000/1000
inline void Em203GreaterDaemonRed::ResetState_unk() {
    m14B4 = 0;
    m14B8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m152C = 0.0f;
    m15B8 = 0;
    lbl_8087F3C0->fn_80239DAC(this, 2000, 1);
    lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
}

// inferred: plays a motion on track 0
inline void Em203GreaterDaemonRed::PlayMotion_unk(int motion, int loop, int arg, float speed) {
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = speed;
    mMotion.fn_80097C08(0, motion, 0.0f, loop, arg, 1, 0.1f);
}

// inferred: back to state 0 (hovering)
inline void Em203GreaterDaemonRed::ToIdle_unk() {
    ResetState_unk();
    m58C = 0;
    fn_8016E970(3);
    PlayMotion_unk(2, 1, 0, 1.5f);
}

// inferred: starts state 12 (lands)
inline void Em203GreaterDaemonRed::StartState12_unk() {
    m58C = 12;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x153, 1, 0, 1.0f);
}

// inferred: keeps the height of the flight at 70
inline void Em203GreaterDaemonRed::AdjustHeight_unk() {
    float target = 70.0f;
    float d = target - mPos.y;
    if (mPos.y > target) {
        if (d < 0.0f) {
            d = -d;
        }
        if (d < 1.635f) {
            mPos.y = 70.0f;
        } else {
            mPos.y -= 1.635f;
        }
    } else if (mPos.y < target) {
        if (d < 0.0f) {
            d = -d;
        }
        if (d < 0.6666667f) {
            mPos.y = 70.0f;
        } else {
            mPos.y += 0.6666667f;
        }
    }
}

// inferred: starts state 13 (takes off to the high hover point farthest from the target)
inline void Em203GreaterDaemonRed::StartState13_unk() {
    ResetState_unk();
    m58C = 13;
    PlayMotion_unk(10, 0, 0, 1.0f);
    fn_8016E970(6);
    m560 = 4;
    SelectHover_unk();
    atn::VecAssign_unk(m1530, m1540->mPos - mPos);
    m15FC = 0;
}

// inferred: route table of the game task, and element of a vector by reference (the original keeps the array and
// the offset across the call and reads the element after it; names invented)
static inline GameScene* TableOfH_unk(GameTask* task) {
    return task->m10D8;
}
static inline gs::WarpPoint*& AtR_unk(gs::WarpPoint** a, unsigned int i) {
    return a[i];
}

// inferred: chooses the high hover point farthest from the target (route point in m1540)
inline int Em203GreaterDaemonRed::SelectHover_unk() {
    if (m1564.size() == 0) {
        return 0;
    }
    float best = 0.0f;
    int far = -1;
    for (unsigned int i = 0; i < m1564.size(); i++) {
        atn::Vector3 target = m14B0->mPos; // the original copies the position every iteration
        atn::Vector3 d = m1564[i]->mPos - target;
        float dist = sqrt(d.x * d.x + d.z * d.z);
        if (dist > best) {
            best = dist;
            far = i;
        }
    }
    if (far < 0 || far >= (int)m1564.size()) {
        return 0;
    }
    fn_8029C564(1);
    // inferred: local that nobody reads (numbers of the array and the offset, r28/r29)
    gs::WarpPoint*& point = m1564[far];
    GameScene* table = TableOfH_unk(lbl_8087F430);
    int index = ((GameScene*)table)->fn_803C1560(&AtR_unk(m1564.begin(), far)->mPos, fn_80179D44(), 0, 1, 1, -1.0f) - 1;
    m1540 = &table->m98[index];
    if (m153C == 0 || m1540 == 0 || m153C == m1540) {
        return 0;
    }
    return 1;
}

// inferred: starts state 22 (down)
inline void Em203GreaterDaemonRed::StartState22_unk() {
    m58C = 22;
    ResetState_unk();
    fn_8016E970(3);
    m590 = lbl_8087F048->fn_800F8548();
    PlayMotion_unk(0x1E2, 1, 0, 1.0f);
}

// inferred: counts the chant of the magic m15B4; nonzero when it is over
inline int Em203GreaterDaemonRed::Chant_unk() {
    mFB8 = 0.0f;
    mFBC = 0.0f;
    if (m15B4 == 0) {
        return 1;
    }
    if (m15B8 > m15B4->mC0) {
        return 1;
    }
    m15B8++;
    mFB8 = (float)m15B8;
    mFBC = (float)m15B4->mC0;
    return 0;
}

// inferred: state 12, on the ground: takes off when it is over (name invented; one inline level more than
// fn_80296268, as the stack of the original shows)
static inline void Land_unk(Em203GreaterDaemonRed* e) {
    if ((e->mStatus.m0C & 4) != 4 && e->m14C8 == 0) {
        e->m14C4 = 5;
        e->StartState13_unk();
    } else {
        e->fn_80296B8C(1);
    }
}

void Em203GreaterDaemonRed::vf10() {
    if (lbl_8087F430->fn_80370A78(0xE6) == 1) {
        lbl_8087F430->fn_80370AE4(0xE6, 2);
        GameTask* field = lbl_8087F430;
        field->mCamera.m834 = 0;
        field->mCamera.mTarget.m00 = 0;
        mPos.z = m1558.z;
        mPos = m1558;
        m1524 = 0;
        m14C8 = 1;
        mRot = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (m58C == 22) {
            StartState22_unk();
            mStatus.fn_8013322C(0x20);
            mStatus.m04 = 1.0f;
        } else {
            StartState12_unk();
            m14C4 = 6;
            CharaTask* player = lbl_8087F8A0->fn_8054A33C(1);
            if (player == 0) {
                player = lbl_8087F8A0->mHead;
            }
            BattleTask* effect = lbl_8087F048;
            effect->fn_800FAB80(player, fn_80219E6C(0x6C2), effect->fn_800F8548(), &mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        }
    }
    m1520--;
    if (m1584 != 0 && fn_8029B704() != 0) {
        m1584 = 0;
        m1580 = 0;
    }
    m14B0 = mC58.mC4;
    if (m14B0 == 0) {
        m14B0 = lbl_8087F8A0->mHead;
    }
    m14B8++;
    if (lbl_8087F8A0 != 0) {
        PlayerTask* player = lbl_8087F8A0->fn_8054A33C(1);
        if (player != 0) {
            if ((mStatus.m0C & 0x20) == 0x20) {
                player->mStatus.m2FC = 1.0f;
            } else {
                player->mStatus.fn_8012F034(0.0002f);
                player->mStatus.m2FC = 3.0f;
            }
        }
    }
    if (m14C8 != 0) {
        mStatus.fn_80133B30(m14CC);
    } else {
        mStatus.fn_80133B30(m14D0);
    }
    if (mC58.mC0 == 0 || m14B0 == 0) {
        fn_8016E970(3);
    } else if (m14B0 != 0) {
        switch (m58C) {
        case 6:
        case 7:
            fn_802953C8();
            AdjustHeight_unk();
            fn_80296DB8();
            break;
        case 9:
            fn_80297474();
            break;
        case 8:
            fn_802953C8();
            fn_80297114();
            break;
        case 10:
            fn_8029795C();
            break;
        case 11:
            fn_80298580();
            break;
        case 14:
            fn_80298850();
            m15FC++;
            break;
        case 15:
            fn_80298B10();
            m15FC++;
            break;
        case 16:
            fn_80298E98();
            m15FC++;
            break;
        case 12:
            Land_unk(this);
            m15FC++;
            break;
        case 13:
            fn_80299134();
            break;
        case 17:
            fn_802992F8();
            break;
        case 19:
            fn_802995D4();
            break;
        case 20:
            fn_802997B8();
            break;
        case 21:
            fn_80299A7C();
            break;
        case 22: // inferred: down (StartState22_unk): nothing while down; the jump table sends it past the switch
            break;
        case 2:
            vfEC();
            break;
        case 23:
            fn_8029A0A8();
            break;
        default:
            fn_802953C8();
            AdjustHeight_unk();
            if (m1520 <= 0) {
                fn_80296268();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
    vfF8();
    MapTask* map = lbl_8087F430 != 0 ? lbl_8087F430->GetCurrentMap() : 0;
    if (map != 0) {
        int kind;
        if (atn::Abs_unk(m14B0->mPos.y - mPos.y) < 20.0f) {
            kind = 1;
        } else {
            kind = 2;
        }
        if (kind != map->mCamera) {
            map->fn_804A04AC(kind, 15, -1, 0);
            map->mDefaultCamera = kind;
        }
    }
}

// inferred: the wing parts hidden after the level up (vf14)
static const char* const lbl_807457C0[12] = {
    "op_backwing_L1",   "op_backwing_L2",   "op_backwing_R1",   "op_backwing_R2",
    "op_frontwing_L1",  "op_frontwing_L2",  "op_frontwing_R1",  "op_frontwing_R2",
    "op_middlewing_L1", "op_middlewing_L2", "op_middlewing_R1", "op_middlewing_R2",
};

void Em203GreaterDaemonRed::vf14() {
    if (m14C8 != 0) {
        mMotion.fn_80092954("em203_bodylight")->mColor = m16C0.ToGX();
        mMotion.fn_80092954("em203_wing1light")->mColor = m16C0.ToGX();
        mMotion.fn_80092954("em203_wing2light")->mColor = m16C0.ToGX();
    } else {
        DaemonColor_unk c(0.5f, 0.5f, 0.5f, 1.0f);
        mMotion.fn_80092954("em203_bodylight")->mColor = c.ToGX();
        mMotion.fn_80092954("em203_wing1light")->mColor = c.ToGX();
        mMotion.fn_80092954("em203_wing2light")->mColor = c.ToGX();
    }
    for (int i = 0; i < 12; i++) {
        mMotion.fn_8009373C(lbl_807457C0[i], m14C8 == 0);
    }
    if (m14C8 != 0) {
        vf9C(1);
    }
    fn_80149A30();
}

// inferred: turns towards the target (yaw limited to 3 degrees a frame)
void Em203GreaterDaemonRed::fn_802953C8() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    atn::Vector3 d(m14B0->mPos.x - mPos.x, 0.0f, m14B0->mPos.z - mPos.z);
    if (d.IsZero_unk()) {
        mRot = lbl_807C7030;
        return;
    }
    float yaw = d.ToRotation_unk().y;
    float diff = atn::WrapAngle_unk(yaw - mRot.y);
    if ((diff < 0.0f ? -diff : diff) <= 0.05235988f) {
        mRot.y = yaw;
    } else if (diff <= 0.0f) {
        mRot.y -= 0.05235988f;
    } else {
        mRot.y += 0.05235988f;
    }
}

void Em203GreaterDaemonRed::vf3C(HitMsg_unk* msg, int) {
    if (m58C == 22 || m58C == 2 || m58C == 23) {
        return;
    }
    bool down = mStatus.fn_8029597C();
    msg->m10 = lbl_807C7030;
    msg->m50 |= 0x10;
    fn_80151448(msg);
    vf40(msg);
    if (msg->mData == 0) {
        return;
    }
    if (m14C8 != 0) {
        return;
    }
    if ((msg->mData->mAC & 0x40000) == 0x40000) {
        if (m14C4 == 6) {
            return;
        }
        m58C = 20;
        ResetState_unk();
        fn_8016E970(6);
        m560 = 4;
        m590 = lbl_8087F048->fn_800F8548();
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 0.5f;
        mMotion.fn_80097C08(0, 0x37, 0.0f, 0, 0, 1, 0.1f);
        m1530 = atn::Vector3(0.0f, -80.0f, 0.0f);
        lbl_8087F3C0->fn_80239DAC(this, -2, 1);
    } else if (down == 0 && mStatus.fn_8029597C()) {
        ResetState_unk();
        m58C = 19;
        fn_8016E970(3);
        PlayMotion_unk(0x37, 0, 0, 1.0f);
        mStatus.fn_80133130(4, 600, 0);
        m14C4 = 6;
    }
}

void Em203GreaterDaemonRed::vf40(HitMsg_unk* hit) {
    if ((mStatus.m0C & 0x20) == 0x20) {
        if (m58C != 22 && m58C != 2) {
            fn_8029B59C();
        }
        mStatus.fn_8013322C(0x20);
        mStatus.m04 = 1.0f;
    }
}

// inferred: translation of a node matrix (name invented)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: the feet points as temporaries, center/head assigned through VecAssign_unk (copies of the
// original) and the radius read into a local before the capsule
void Em203GreaterDaemonRed::vfF8() {
    m620 = m5B0;
    m614 = mPos + m5A4;
    m614.y += m620;
    atn::Vector3 center;
    atn::VecAssign_unk(center, (((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftfoot"))->GetTrans_unk() +
                                ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightfoot"))->GetTrans_unk()) *
                                   0.5f);
    atn::Vector3 head;
    atn::VecAssign_unk(head, ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk());
    float radius = m620;
    mColli.m3C = center;
    mColli.m48 = head;
    mColli.m54 = radius;
}

// inferred: damage spheres on the body
void Em203GreaterDaemonRed::vf50() {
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

void Em203GreaterDaemonRed::vf54() {
    if (m624.mSize != 0) {
        unsigned int i = 0;
        m624[i].m04.mRadius = 25.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("tail"));
        i++;
        m624[i].m04.mRadius = 12.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
        i++;
        m624[i].m04.mRadius = 8.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("rightmiddle1"));
        i++;
        m624[i].m04.mRadius = 8.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("leftmiddle1"));
        i++;
        m624[i].m04.mRadius = 20.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("spine1"));
        i++;
        m624[i].m04.mRadius = 10.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("leftfoot"));
        i++;
        m624[i].m04.mRadius = 10.0f;
        m624[i].m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("rightfoot"));
    }
}

atn::Vector3 Em203GreaterDaemonRed::vf64(int center) {
    atn::Vector3 result = mPos;
    if (center == 0) {
        result = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
    } else {
        result = GetNodePos_unk(mMotion.GetNodeMtx_unk("tail"));
    }
    return result;
}

// inferred: function removed by the linker (no reference in the DOL): its constants 4.0f and 2.0f
// stay in .sdata2 between those of vf64 and fn_80296268. Name and body invented.
float Em203GreaterDaemonRed::Stripped1_unk() {
    float a = 4.0f;
    float b = 2.0f;
    return mMotion.mTracks[0].m08 * a + b;
}

// inferred: chooses the next skill: the first high hover point (state 4/5 of m14C4), FlySkill or
// GroundSkill
// logica comparada con audit/semev.py 2026-12-23
void Em203GreaterDaemonRed::fn_80296268() {
    if (m14B0 == 0) {
        return;
    }
    if (m14C4 == 0) {
        if (SelectHover_unk()) {
            fn_8029A674(0);
        }
        m14C4 = 2;
        m14C0 = 0;
    } else if (m14C4 == 1) {
        if (SelectHover_unk()) {
            fn_8029A674(1);
        }
        m14C4 = 2;
        m14C0 = 1;
    } else if (m14C4 == 6) {
        fn_8029A788();
    } else if (m14C4 == 2) {
        int skill = 0;
        if (m1504[0].mSize != 0) {
            switch (m1504[0].mData[m151C]) {
            case 1:
                m15B4 = m14F4[m14C8];
                if (m15B4 != 0) {
                    StartSkill_unk(8, 1.5f);
                }
                break;
            case 3:
                StartSkill_unk(9, 1.5f);
                m14B4 = 0;
                m15B4 = m14D4[m14C8];
                m638 = m15B4;
                break;
            case 5:
                fn_8029A788();
                break;
            case 4:
                StartSkill_unk(10, 1.0f);
                m15B4 = m14FC[m14C8];
                m638 = m15B4;
                break;
            }
            m151C++;
            if (m151C >= (int)m1504[0].mSize) {
                m151C = 0;
            }
            skill = m1504[0].mData[m151C];
        }
        if (m14C0 == 0) {
            if (skill != 5) {
                m14C4 = 0;
            }
        } else if (m14C0 == 1) {
            if (skill != 5) {
                m14C4 = 1;
            }
        }
    } else if (m14C4 == 4) {
        StartState12_unk();
    } else if (m14C4 == 5) {
        StartState13_unk();
    }
}

// inferred: starts a flying skill (name invented)
inline void Em203GreaterDaemonRed::StartSkill_unk(int state, float speed) {
    m58C = state;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 29;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = speed;
    mMotion.fn_80097C08(0, 0x66, 0.0f, 1, 0, 1, 0.1f);
}

// inferred: chooses the next ground skill (wait: only after GrandAttackTime/GrandBreathTime)
void Em203GreaterDaemonRed::fn_80296B8C(int wait) {
    atn::Vector3 target(*m14B0->fn_8013C38C());
    atn::Vector3 spine = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine"))->GetTrans_unk();
    atn::Vector3 dir = target - spine;
    dir.y = 0.0f;
    float limit;
    float dist = dir.Length_unk();
    if (dist < 0.00001f) {
        dir.Set_unk(0.0f, 0.0f, 1.0f);
        dist = 0.1f;
    } else {
        dir.Normalize_unk();
    }
    int stun = 0;
    if (!fn_800E0AB0(&m1504[1]) && m1504[1][m151C] == 4 && mStatus.fn_8029597C() == 0) {
        stun = 1;
    }
    int next = 0;
    if (stun) {
        fn_8029B24C();
        next = 1;
    } else {
        if (m58C == 15) {
            limit = 0.0f;
        } else {
            limit = 0.5f;
        }
        if (fn_801A03E8(dir, fn_8014052C()) > limit) {
            if (dist <= 40.0f + m14E4[m14C8]->m40) {
                if (wait == 0 || m14B8 > m1684) {
                    fn_8029A928();
                    next = 1;
                }
            } else if (wait == 0 || m14B8 > m1688) {
                fn_8029AF6C();
                next = 1;
            }
        } else {
            fn_8029AC1C();
            next = 1;
        }
    }
    if (next) {
        m151C++;
        if (m151C >= (int)fn_800E0AA8(&m1504[0])) {
            m151C = 0;
        }
    }
}

// inferred: position between a and b by the fraction t; one frame of the hover to m1540 (names invented)
static inline atn::Vector3 LerpV_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline void Hover_unk(Em203GreaterDaemonRed* self) {
    float t = 0.5f * (1.0f + (float)sin(3.1415927f * self->m152C - 1.5707964f));
    self->mPos = LerpV_unk(self->m154C, self->m1540->mPos, t);
}

// inferred: state 6/7 (hovers to the route point m1540)
void Em203GreaterDaemonRed::fn_80296DB8() {
    if (m14B4 == 0) {
        atn::Vector3 point = m1540->mPos;
        fn_801C3910(point - mPos);
        int index = m1540->mIndex;
        if (m1528 == index) {
            atn::VecAssign_unk(m1530, point - mPos);
            ToIdle_unk();
        } else {
            m152C += 1.0f / m1670;
            Hover_unk(this);
            if (m152C >= 1.0f) {
                m1528 = m1540->mIndex;
            }
        }
    } else if (m14B4 == 1) {
        if (m14B8 <= (int)m1670) {
            mPos += m1530 * (1.0f / m1670);
        } else {
            ToIdle_unk();
        }
    }
}

// inferred: state 8 (casts the flare)
// inferred: the normalized direction is dropped, as in the original (the raw difference goes to the bullet)
void Em203GreaterDaemonRed::fn_80297114() {
    if (m14B4 == 0) {
        if (Chant_unk() && mMotion.mTracks[0].m08 >= 28.0f) {
            fn_8016E970(6);
            m560 = 30;
            m14B4 = 1;
            PlayMotion_unk(0x145, 0, 0, 1.0f);
        }
    } else if (m14B4 == 1) {
        float end = mMotion.mTracks[0].m08;
        if (end >= mMotion.fn_80097D7C(0)) {
            ToIdle_unk();
        } else if (mMotion.mTracks[0].m08 >= 31.0f && mMotion.mTracks[0].m08 < 32.0f &&
                   m15B4 == m14F4[m14C8]) {
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xD5), m60->mName);
            lbl_8087F048->fn_80109828(text);
            atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("chin"));
            atn::Vector3 to = m14B0->mPos;
            atn::Vector3 dir = to - pos;
            dir.GetNormalize();
            mStatus.mParamB.m2C = 7.0f;
            m12CC = 0.0f;
            lbl_8087F048->fn_800F8574(this, m15B4, &pos, &dir, 0, 0x100, 0, 0.0f, 1.0f);
        }
    }
}

// inferred: unit vector rotated around y (name invented)
// inferred: same rotation with the angle by value (the angle is loaded before the node position is
// stored; name invented)
static inline atn::Vector3 FrontV_unk(float angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', angle);
    PSMTXMultVec(m, &front, &front);
    return front;
}
static inline atn::Vector3 Front_unk(const float& angle) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(angle);
    PSMTXMultVec(m.m, &front, &front);
    return front;
}

// inferred: shakes the camera (name invented)
static inline void ShakeCamera_unk(int frames, float a, float b) {
    GameTask* field = lbl_8087F430;
    field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
    field->mCamera.mShake.mLength = frames;
    field->mCamera.mShake.mWidth = a;
    field->mCamera.mShake.mHeight = b;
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
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}
// inferred: effect at a skill effect (name invented)
static inline void HitEffect_unk(atn::EfpFile* efp, SkillEffect* skill) {
    Color4f_unk c;
    c.r = 1.0f;
    c.g = 1.0f;
    c.b = 1.0f;
    c.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(efp, 0, 0, skill->m10, skill->m1C, c, -1, -1, 1, 1.0f);
}
// inferred: skill effect `i` or null (name invented)
static inline SkillEffect* BulletAt_unk(SkillEffectManager* manager, unsigned int i) {
    return i >= 32 ? 0 : &manager->mBullets[i];
}
// inferred: state 9 (laser: m14B4 0 chant, 1 fires, 2 back to hovering)
void Em203GreaterDaemonRed::fn_80297474() {
    if (m14B4 == 0) {
        if (Chant_unk() && mMotion.mTracks[0].m08 >= 28.0f) {
            fn_8016E970(6);
            m560 = 30;
            PlayMotion_unk(0x13F, 0, 0, 1.0f);
            m14B4 = 1;
        }
    } else if (m14B4 == 1) {
        float end = mMotion.mTracks[0].m08;
        if (end > mMotion.fn_80097D7C(0)) {
            m14B4 = 2;
            // inferred: blend 1.0f (the original passes the 1.0f of m20 in f1)
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.5f;
            mMotion.fn_80097C08(0, 2, 1.0f, 1, 0, 1, 0.1f);
            m14B8 = 0;
            lbl_8087F3C0->fn_80239DAC(this, 1002, 1);
            m14B4 = 2;
        } else if (mMotion.mTracks[0].m08 >= 10.0f && mMotion.mTracks[0].m08 < 11.0f) {
            if (lbl_8087F430->fn_80370A78(0x97) == 0) {
                lbl_8087F430->fn_80370AE4(0x97, 1);
            }
        } else if (mMotion.mTracks[0].m08 >= 32.0f && mMotion.mTracks[0].m08 < 33.0f) {
            fn_80232B7C(this, 1002);
            atn::Vector3 pos(0.0f, 0.0f, 30.0f);
            Color4f_unk color;
            color.r = 1.0f;
            color.g = 1.0f;
            color.b = 1.0f;
            color.a = 1.0f;
            lbl_8087F3C0->fn_8023A8B4(&m15BC, &mMotion, 0, pos, lbl_807C7030, color, -1, -1, 1, 2.0f);
        } else if (mMotion.mTracks[0].m08 >= 47.0f && mMotion.mTracks[0].m08 < 48.0f) {
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xD9), m60->mName);
            lbl_8087F048->fn_80109828(text);
            lbl_8087F3C0->fn_80239DAC(this, 1002, 1);
            fn_80232B7C(this, 1002);
            StartEffect_unk(&m15C8, &mMotion);
            fn_8029BE7C();
            for (int i = 0; i < 32; i++) {
                SkillEffect* skill = BulletAt_unk(lbl_8087F9E8, i);
                bool active = false;
                if (skill->m04 != 0 && skill->m00 != 3) {
                    active = true;
                }
                if (active && skill->m08->mType == 3) {
                    HitEffect_unk(&m162C, skill);
                }
            }
        }
    } else if (m14B4 == 2) {
        ToIdle_unk();
    }
}

// inferred: empties the list of bolts (size read by reference; name invented)
static inline const unsigned int& BoltCount_unk(const std::vector<DaemonThunder_unk>& v) {
    return v.mSize;
}
static inline void ClearBolts_unk(std::vector<DaemonThunder_unk>& v) {
    unsigned int n = BoltCount_unk(v);
    v.mSize = BoltCount_unk(v) - n;
}

// inferred: state 10 (thunder: m14B4 0 chant, 1 cast, 2 wait, 3 bolts around the target)
void Em203GreaterDaemonRed::fn_8029795C() {
    if (m14C4 != 6) {
        fn_802953C8();
    }
    if (m14B4 == 0) {
        if (Chant_unk() && (m14C4 == 6 || mMotion.mTracks[0].m08 >= 28.0f)) {
            fn_8016E970(6);
            m560 = 30;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            if (m14C4 == 6) {
                mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 0, 1, 0.1f);
            } else {
                mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
            }
            m14B4 = 1;
        }
    } else {
        if (m14B4 == 1) {
            float end;
            if (m14C4 == 6 || (end = mMotion.mTracks[0].m08, end >= mMotion.fn_80097D7C(0))) {
                fn_8016E970(6);
                m560 = 4;
                m14B4 = 2;
                // inferred: assigned again after the clear(); the original gives the 0 r3 and the size r0 (0x80297B24) with
                // the store of m14B8 behind the one of the size
                m14B8 = 0;
                ClearBolts_unk(m15D4);
                m14B8 = 0;
            }
        } else if (m14B4 == 2) {
            if (m14B8 >= m1698) {
                m14B4 = 3;
                m14B8 = 0;
            }
        } else if (m14B4 == 3) {
            if (m1690 * m1694 >= (int)m15D4.mSize && m14B8 % m16A0 == 0) {
                DaemonThunder_unk thunder;
                if (m15D4.mSize == 0) {
                    thunder.mPos = m14B0->mPos;
                    thunder.mFrame = m15E0;
                } else {
                    float step = 2.0f * m168C / 6.0f;
                    int x = rand() % (int)(2.0f * m168C / step);
                    int z = rand() % (int)(2.0f * m168C / step);
                    atn::Vector3 target = m14B0->mPos;
                    GameTask* scene = lbl_8087F430;
                atn::Vector3 dir = scene->mCamera.mCamera.mTarget - target;
                    target += dir * 0.5f;
                    atn::Vector3 pos(target.x - m168C, 0.0f, target.z - m168C);
                    pos.x += step * (float)x;
                    pos.z += step * (float)z;
                    atn::VecAssign_unk(thunder.mPos, pos);
thunder.mFrame = m15E0;
                    fn_80232B7C(this, m15D4.mSize + 999);
                    const atn::Vector3& last = m15D4[m15D4.mSize - 1].mPos;
                    atn::EffectManager* effects = lbl_8087F3C0;
                    effects->fn_8023A8B4(&m15E4, 0, 0, last, mRot, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
                    fn_800C31F4("SE_SP016_001", 0, -1, 1.0f);
                }
                m15D4.push_back(thunder);
            }
            if (m15D4.mSize != 0 && m1690 % m15D4.mSize == 0 && m14B8 > m16A0) {
                m14B8 = 0;
                m14B4 = 2;
            }
        }
        if (mMotion.mTracks[0].m00 == 0x14D || mMotion.mTracks[0].m00 == 0x13F) {
            float end = mMotion.mTracks[0].m08;
            if (end >= mMotion.fn_80097D7C(0)) {
                mMotion.m34C = 1;
                mMotion.mTracks[0].m20 = 1.0f;
                mMotion.mTracks[0].m0C = 1.0f;
                if (m14C4 == 6) {
                    mMotion.fn_80097C08(0, 0x153, 0.0f, 1, 0, 1, 0.1f);
                } else {
                    mMotion.fn_80097C08(0, 2, 0.0f, 1, 0, 1, 0.1f);
                }
            } else if (mMotion.mTracks[0].m08 >= 30.0f && m14C4 == 6) {
                mMotion.mTracks[0].m0C = 0.65f;
            }
        }
    }
    for (unsigned int i = 0; i < m15D4.mSize; i++) {
        if (m15E0 == m169C + m15D4[i].mFrame) {
            lbl_8087F3C0->fn_80239DAC(this, i + 1000, 1);
            BattleTask* effect = lbl_8087F048;
            int id = effect->fn_800F8548();
            effect->fn_800FAB80(this, m14FC[m14C8], id, &m15D4[i].mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
            if (i % 3 == 0) {
                ShakeCamera_unk(5, 1.0f, 3.0f);
                fn_800C31F4("SE_EM203_004", 0, -1, 1.0f);
            }
        } else if (m15E0 == m169C + m15D4[i].mFrame + 30) {
            lbl_8087F3C0->fn_80239DAC(this, i + 2000, 1);
        }
    }
    int max = m1690 * m1694;
    if ((int)m15D4.mSize >= max && m15E0 >= m169C + m15D4[max - 1].mFrame + 30) {
        for (unsigned int i = 0; i < m15D4.mSize; i++) {
            lbl_8087F3C0->fn_80239DAC(this, i + 2000, 1);
            lbl_8087F3C0->fn_80239DAC(this, i + 1000, 0);
        }
        ClearBolts_unk(m15D4);
        if (m14C4 == 6) {
            StartState12_unk();
        } else {
            ToIdle_unk();
        }
        m15E0 = 0;
    }
    m15E0++;
}

// inferred: state 11 (dives on the target)

void Em203GreaterDaemonRed::fn_80298580() {
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    fn_801C3910(dir);

    if (m14B4 == 0) {
        float end = mMotion.mTracks[0].m08;
        if (end >= mMotion.fn_80097D7C(0)) {
            StartState12_unk();
            return;
        }
        if (m14B8 <= 42) {
            float k = 0.023809524f;
            mPos += m1530 * k;
        }
        if (m14DC[m14C8] != 0) {
            if (mMotion.mTracks[0].m08 < 41.0f && mMotion.mTracks[0].m08 >= 40.0f) {
                ShakeCamera_unk(10, 1.0f, 2.0f);
            } else if (mMotion.mTracks[0].m08 < 44.0f) {
                atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
                lbl_8087F048->fn_800FAB80(this, m14DC[m14C8], m590, &pos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
            }
        }
    }
}

// inferred: state 14 (turns to the target and strikes with the claws)
void Em203GreaterDaemonRed::fn_80298850() {
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        StartState12_unk();
        return;
    }
    if (mMotion.mTracks[0].m08 <= 20.0f) {
        mRot.y += atn::WrapAngle_unk(m1548 - m1544) / 20.0f;
    } else if ((mMotion.mTracks[0].m08 > 36.0f && mMotion.mTracks[0].m08 < 40.0f) ||
               (mMotion.mTracks[0].m08 > 56.0f && mMotion.mTracks[0].m08 < 60.0f)) {
        atn::Vector3 spine = GetNodePos_unk(mMotion.GetNodeMtx_unk("spine"));
        spine += Front_unk(mRot.y) * 20.0f;
        lbl_8087F048->fn_800F8C6C(0, 0, this, m14E4[m14C8], m590, 0.0f, 30, -1);
    } else {
        m590 = lbl_8087F048->fn_800F8548();
    }
}

// inferred: state 15 (walks to the target)
void Em203GreaterDaemonRed::fn_80298B10() {
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    dir.y = 0.0f;
    float dist = dir.Length_unk();
    dir.Normalize_unk();
    float frame = mMotion.mTracks[0].m08;
    if (frame > 21.0f && frame <= 38.0f) {
        mRot.y += atn::WrapAngle_unk(m1548 - m1544) / 17.0f;
        if (dist < 70.0f || 90.0f < dist) {
            mPos += dir * 80.0f * 0.2f;
        }
    } else {
        m1548 = dir.ToRotation_unk().y;
    }
    if (frame >= mMotion.fn_80097D7C(0)) {
        fn_80296B8C(0);
    }
}

// inferred: state 16 (breath on the ground: starts the bolts of fn_8029B704)
void Em203GreaterDaemonRed::fn_80298E98() {
    atn::Vector3 target = m14B0->mPos;
    atn::Vector3 dir = target - mPos;
    dir.y = 0.0f;
    dir.Normalize_unk();
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        StartState12_unk();
        return;
    }
    if (mMotion.mTracks[0].m08 <= 28.0001f) {
        fn_802953C8();
    }
    if (m1584 == 0 && mMotion.mTracks[0].m08 > 42.0f) {
        m1584 = 1;
        m1580 = 33;
        m1588 = lbl_8087F048->fn_800F8548();
        atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("chin"));
        pos += Front_unk(mRot.y) * 20.0f;
        pos.y = 0.0f;
        m158C = pos;
        m1598 = mRot;
    }
}

// inferred: state 13 (takes off to the high hover point)
void Em203GreaterDaemonRed::fn_80299134() {
    if (m14B4 == 0) {
        float end = mMotion.mTracks[0].m08;
        if (end > mMotion.fn_80097D7C(0)) {
            m14B4 = 1;
            PlayMotion_unk(0x13F, 0, 0, 1.0f);
        } else if (m14B8 > 25) {
            float k = 0.028571429f;
            mPos += m1530 * k;
        }
    } else if (m14B4 == 1) {
        float end = mMotion.mTracks[0].m08;
        if (end > mMotion.fn_80097D7C(0)) {
            m14C4 = 1;
            ToIdle_unk();
        }
    }
}

// inferred: state 17 (knocked down: falls, then stays stunned for StunTime seconds)
void Em203GreaterDaemonRed::fn_802992F8() {
    if (m14B4 == 0) {
        GameTask* field = lbl_8087F430;
        if (mMotion.mTracks[0].m08 < 24.0f) {
            atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
            if (m1524 == 0) {
                field->mCamera.m834 = this;
                field->mCamera.fn_8026610C(pos, 0.0f, 0);
                m1524 = 1;
            } else {
                field->mCamera.m834 = this;
                atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
            }
        } else if (m1524 != 0) {
            field->mCamera.m834 = 0;
            field->mCamera.mTarget.m00 = 0;
            m1524 = 0;
        }
        float end = mMotion.mTracks[0].m08;
        if (end >= mMotion.fn_80097D7C(0)) {
            PlayMotion_unk(0x1E2, 1, 0, 1.0f);
            m14B8 = 0;
            m14B4 = 1;
        }
        if (mMotion.mTracks[0].m08 < 36.0f && mMotion.mTracks[0].m08 >= 35.0f) {
            ShakeCamera_unk(10, 1.0f, 2.0f);
        }
        mPos.y += m1530.y / mMotion.fn_80097D7C(0);
    } else if (m14B4 == 1 && m14B8 > m167C * 30) {
        StartState12_unk();
    }
}

// inferred: state 19 (stunned)
void Em203GreaterDaemonRed::fn_802995D4() {
    GameTask* field = lbl_8087F430;
    if (mMotion.mTracks[0].m08 < 20.0f) {
        atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
        if (m1524 == 0) {
            field->mCamera.m834 = this;
            field->mCamera.fn_8026610C(pos, 0.0f, 0);
            m1524 = 1;
        } else {
            field->mCamera.m834 = this;
            atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
        }
    } else if (m1524 != 0) {
        field->mCamera.m834 = 0;
        field->mCamera.mTarget.m00 = 0;
        m1524 = 0;
    }
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    }
}

// inferred: quotient through an inline with the operands as parameters (registers of the frame and of the
// constant in the movement tests; name invented)
static inline float Div2_unk(float a, float b) {
    float q = a / b;
    return q;
}

// inferred: state 20 (falls to the ground and goes back up)
void Em203GreaterDaemonRed::fn_802997B8() {
    GameTask* field = lbl_8087F430;
    if (mMotion.mTracks[0].m08 < 30.0f) {
        atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
        if (m1524 == 0) {
            field->mCamera.m834 = this;
            field->mCamera.fn_8026610C(pos, 0.0f, 0);
            m1524 = 1;
        } else {
            field->mCamera.m834 = this;
            atn::VecAssign_unk(field->mCamera.mTarget.mPos, pos);
        }
    } else if (m1524 != 0) {
        field->mCamera.m834 = 0;
        field->mCamera.mTarget.m00 = 0;
        m1524 = 0;
    }
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame <= 20.0f) {
        mPos += m1530 * (1.0f / Div2_unk(20.0f, mMotion.mTracks[0].m0C));
    } else if (20.0f < frame && frame <= 40.0f) {
        mPos -= m1530 * (1.0f / Div2_unk(20.0f, mMotion.mTracks[0].m0C));
    }
}

// inferred: centre point of the arena (name invented; read through an inline, found with the Val_unk probe)
static inline atn::Vector3 CenterOf_unk(const Em203GreaterDaemonRed* self) {
    return self->m1558;
}

// inferred: state 21 (walks to the centre of the arena, then casts the thunder)
// inferred: the centre through CenterOf_unk into a local (Val_unk probe) and the distance test as 10 < dist
void Em203GreaterDaemonRed::fn_80299A7C() {
    atn::Vector3 center = CenterOf_unk(this);
    atn::Vector3 dir = center - mPos;
    dir.y = 0.0f;
    float dist = dir.Length_unk();
    float frame = mMotion.mTracks[0].m08;
    if (frame > 21.0f && frame <= 38.0f) {
        mRot.y += atn::WrapAngle_unk(m1548 - m1544) / 17.0f;
        if (10.0f < dist) {
            dir.Normalize_unk();
            mPos += dir * 50.0f * 0.2f;
        }
    } else {
        atn::Vector3 d(m14B0->mPos.x - mPos.x, 0.0f, m14B0->mPos.z - mPos.z);
        if (!d.IsZero_unk()) {
            m1548 = d.ToRotation_unk().y;
        }
    }
    if (frame >= mMotion.fn_80097D7C(0)) {
        m58C = 10;
        ResetState_unk();
        fn_8016E970(6);
        m560 = 29;
        PlayMotion_unk(0x153, 1, 0, 1.0f);
        m15B4 = m14FC[m14C8];
        m638 = m15B4;
    }
}

// inferred: linear interpolation of two positions (name invented)
static inline atn::Vector3 LerpPos_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

// inferred: state 2 (dead: falls to the ground, then state 22); the fall through LerpPos_unk
void Em203GreaterDaemonRed::vfEC() {
    float end = mMotion.mTracks[0].m08;
    if (end >= mMotion.fn_80097D7C(0)) {
        StartState22_unk();
    } else if (mMotion.GetMotionFrame(0) < mMotion.fn_80097D7C(0) - 10.0f) {
        float t = mMotion.GetMotionFrame(0) / (mMotion.fn_80097D7C(0) - 10.0f);
        mPos = LerpPos_unk(m163C, m1648, t);
    }
}

// inferred: interpolation from a to b, written (b - a) * t + a (name invented)
static inline atn::Vector3 RedMix_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
// inferred: state 23 (finished by `m1638`: slow motion and motion blur, then the event 0x15)
void Em203GreaterDaemonRed::fn_8029A0A8() {
    if (m14B4 >= 2) {
        return;
    }
    float frame;
    MotionBlurParam_unk blur = lbl_8087EFA8->m240;
    blur.mEnabled = 1;
    lbl_8087EFA8->m240 = blur;
    float speed = 1.0f;
    if (m14B4 == 0) {
        if (m14B8 >= 55) {
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 0.5f;
            mMotion.fn_80097C08(0, 0x1E1, 0.0f, 0, 0, 1, 0.01f);
            GameTask* field = lbl_8087F430;
            atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
            field->mCamera.m834 = this;
            field->mCamera.fn_8026610C(pos, 0.0f, 0);
            m14B4 = 1;
        } else if (m14B8 < 40) {
            speed = 0.1f;
        }
    } else {
        GameTask* field = lbl_8087F430;
        atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("neck"));
        field->mCamera.m834 = this;
        field->mCamera.mTarget.mPos = pos;
        frame = mMotion.mTracks[0].m08;
        if (frame > 30.0f) {
            field->mCamera.m834 = 0;
            field->mCamera.mTarget.m00 = 0;
            blur = lbl_8087EFA8->m240;
            blur.mEnabled = 0;
            lbl_8087EFA8->m240 = blur;
            lbl_8087EFA8->m3A4 = 1.0f;
            lbl_8087F430->fn_80370AE4(0x15, 1);
            m14B4++;
        } else if (21.0f <= frame && frame <= 22.0f) {
            lbl_8087F430->fn_80370B78(-1, 10, 0, -5.0f);
            speed = 0.75f;
        } else if (frame < 15.0f) {
            atn::Vector3 d = m1638->mPos - mPos;
            d.y = 0.0f;
            PSVECNormalize(&d, &d);
            mPos -= d * 0.5f;
            mPos.y += 2.5f;
            atn::Vector3 front(0.0f, 0.0f, 1.0f);
            Mtx m;
            PSMTXRotRad(m, 'y', mRot.y);
            PSMTXMultVec(m, &front, &front);
            atn::VecAssign_unk(d, RedMix_unk(front, d, 0.3f));
            if (frame > 10.0f) {
                mMotion.mTracks[0].m0C = 0.25f;
                speed = 0.75f;
            }
        } else {
            mPos.y += 2.5f;
            mMotion.mTracks[0].m0C = 0.25f;
            speed = 0.75f;
        }
    }
    lbl_8087EFA8->m3A4 = speed;
    lbl_8087F430->fn_80370320(0x38D, 0, 0);
}

int Em203GreaterDaemonRed::vf68(CharaTask* attacker) {
    return m58C == 22 ? 9 : 0;
}

void Em203GreaterDaemonRed::vf6C(int kind, CharaTask* other) {
    atn::Vector3 d = mPos - other->mPos;
    d.y = 0.0f;
    PSVECNormalize(&d, &d);
    if (kind == 9) {
        m1638 = other;
        m58C = 23;
        ResetState_unk();
        fn_8016E970(3);
        lbl_8087F430->fn_80370320(0x38D, 0, 0);
    }
}

// inferred: starts the hovering to the route point m1540 (kind 0: state 6, 1: state 7)
void Em203GreaterDaemonRed::fn_8029A674(int kind) {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (kind == 0) {
        m58C = 6;
        m14C0 = 0;
    } else if (kind == 1) {
        m58C = 7;
        m14C0 = 1;
    }
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    PlayMotion_unk(2, 1, 0, 1.5f);
    m154C = mPos;
}


// inferred: starts state 11 (dives on the target)
void Em203GreaterDaemonRed::fn_8029A788() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 11;
    ResetState_unk();
    m15FC = 0;
    fn_8016E970(6);
    m560 = 4;
    PlayMotion_unk(0x15E, 0, 0, 1.0f);
    atn::Vector3 target = m14B0->mPos;
    target.y = 0.0f;
    atn::VecAssign_unk(m1530, target - mPos);
    atn::Vector3 dir(m1530.x, 0.0f, m1530.z);
    dir.Normalize_unk();
    m1530 -= dir * 85.0f;
}

// inferred: yaw from `self` to `other` in the xz plane (name invented)
inline float YawTo_unk(CharaTask* self, CharaTask* other) {
    atn::Vector3 target = other->mPos;
    atn::Vector3 dir = target - self->mPos;
    dir.y = 0.0f;
    dir.Normalize_unk();
    return dir.ToRotation_unk().y;
}

// inferred: starts state 14 (claws)
void Em203GreaterDaemonRed::fn_8029A928() {
    m58C = 14;
    ResetState_unk();
    fn_8016E970(6);
    m560 = 4;
    PlayMotion_unk(0x15F, 0, 0, 1.0f);
    m1544 = mRot.y;
    m1548 = YawTo_unk(this, m14B0);
}

// inferred: starts state 15 (turns and walks to the target)
void Em203GreaterDaemonRed::fn_8029AC1C() {
    m58C = 15;
    ResetState_unk();
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    m1544 = mRot.y;
    m1548 = YawTo_unk(this, m14B0);
    if (atn::WrapAngle_unk(m1548 - m1544) < 0.0f) {
        mMotion.fn_80097C08(0, 0x158, 0.0f, 0, 1, 1, 0.1f);
    } else {
        mMotion.fn_80097C08(0, 0x159, 0.0f, 0, 1, 1, 0.1f);
    }
}

// inferred: starts state 16 (breath on the ground)
void Em203GreaterDaemonRed::fn_8029AF6C() {
    m58C = 16;
    ResetState_unk();
    PlayMotion_unk(0x160, 0, 0, 1.0f);
    m1544 = mRot.y;
    m1548 = YawTo_unk(this, m14B0);
}

// inferred: starts state 21 (walks to the centre of the arena)
void Em203GreaterDaemonRed::fn_8029B24C() {
    ResetState_unk();
    m58C = 21;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    m1544 = mRot.y;
    m1548 = YawTo_unk(this, m14B0);
    if (atn::WrapAngle_unk(m1548 - m1544) < 0.0f) {
        mMotion.fn_80097C08(0, 0x158, 0.0f, 0, 1, 1, 0.1f);
    } else {
        mMotion.fn_80097C08(0, 0x159, 0.0f, 0, 1, 1, 0.1f);
    }
}

// inferred: starts state 2 (dead: falls to the ground under the daemon)
void Em203GreaterDaemonRed::fn_8029B59C() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    m58C = 2;
    ResetState_unk();
    fn_8016E970(3);
    PlayMotion_unk(0x1E1, 0, 0, 1.0f);
    m163C = mPos;
    m1648 = mPos;
    atn::ColliResult_unk result;
    atn::Vector3 from = mPos;
    atn::Vector3 to = mPos;
    from.y += 5.0f;
    to.y -= 10000.0f;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x20000000, 0, 0) != 0) {
        m1648 = result.m10;
    }
}

// inferred: rotation matrix from euler angles, z then y then x (weak copy 0x800109E0 of
// Event/Puppeteer_CharaTask.cpp)
static inline atn::Matrix3x4 fn_800109E0(const atn::Vector3& rot) {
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

// inferred: bolts of the ground breath (from frame 33 to 120); nonzero when they are over
int Em203GreaterDaemonRed::fn_8029B704() {
    if (m14EC[m14C8] == 0) {
        return 1;
    }
    if (m1580 >= 120) {
        return 1;
    }
    if (m1580 >= 33) {
        atn::Vector3 dir(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 m = fn_800109E0(m1598);
        PSMTXMultVec(m.m, &dir, &dir);
        atn::Vector3 pos = m158C + dir * (float)(m1580 - 33);
        BattleTask* battle = lbl_8087F048;
        battle->fn_800FAB80(this, m14EC[m14C8], m1588, &pos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        DaemonBolt_unk bolt;
        bolt.mFrame = m1580 + 1;
        bolt.mPos = pos;
        m15A8.push_back(bolt);
        if (m1580 % 4 == 0) {
            fn_800C344C("SE_MB003_003", &pos, 0, -1, 1.0f);
        }
    }
    for (unsigned int i = 0; i < m15A8.mSize; i++) {
        if (m1580 == m15A8[i].mFrame) {
            ShakeCamera_unk(1, 0.2f, 0.1f);
        }
    }
    m1580++;
    return 0;
}

atn::Vector3 Em203GreaterDaemonRed::vf58() {
    return GetNodePos_unk(mMotion.GetNodeMtx_unk("neck")) + atn::Vector3(0.0f, 0.0f, 0.0f);
}

// inferred: default homing parameters (name invented)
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

// inferred: fires the homing lasers at every free party member, from the spine
void Em203GreaterDaemonRed::fn_8029BE7C() {
    if (m14D4 == 0) {
        return;
    }
    atn::Model* model;
    PlayerTask* leader;
    int i = 0;
    for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = p->mNext) {
        HomingParam_unk param;
        model = &mMotion;
        atn::Vector3 pos = GetNodePos_unk(model->GetNodeMtx_unk("spine"));
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 turn = fn_800109E0(mRot);
        PSMTXMultVec(turn.m, &offset, &offset);
        atn::Matrix3x4 m(model->GetNodeMtx_unk("spine"));
        m.m[0][3] = 0.0f;
        m.m[1][3] = 0.0f;
        m.m[2][3] = 0.0f;
        PSMTXMultVec(m.m, &offset, &offset);
        pos += offset;
        float step = 360.0f / (float)lbl_8087F8A0->mCount;
        atn::Vector3 dir(0.0f, 0.0f, 10.0f);
        Mtx ry;
        PSMTXRotRad(ry, 'y', 1.5707964f);
        PSMTXMultVec(ry, &dir, &dir);
        Mtx rz;
        PSMTXRotRad(rz, 'z', 0.017453292f * (step * (float)i));
        PSMTXMultVec(rz, &dir, &dir);
        atn::Matrix3x4 turn2 = fn_800109E0(mRot);
        PSMTXMultVec(turn2.m, &dir, &dir);
        InitHoming_unk(param);
        leader = lbl_8087F8A0->mHead;
        if (leader->mFlag28) {
            if (p != leader) {
                continue;
            }
            param.mTarget = p;
        } else {
            param.mTarget = p->CanAct_unk() ? (CharaTask*)p : (CharaTask*)leader;
        }
        param.mDelay = 10.0f;
        param.mAccel = 0.3f;
        param.mMaxSpeed = m1674;
        param.mTime = (float)m14D4[m14C8]->m5C;
        param.mTurn = 0.017453292f * m1678;
        lbl_8087F048->fn_800F8574(this, m14D4[m14C8], &pos, &dir, &param, 0x504, 0, 0.0f, 1.0f);
        i++;
    }
}

// inferred: route table of the game task through a getter that takes the task (registers of the original; as
// in game/Em101ElderZesya.cpp; name invented)
static inline GameScene* TableOf_unk(GameTask* task) {
    return task->m10D8;
}

// inferred: the route point nearest to the daemon among the high hover points (m153C)
// NONMATCHING: 99.42% - loop counter registers swapped (r29/r30)
int Em203GreaterDaemonRed::fn_8029C564(int arg) {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m1564.size() == 0) {
        return 0;
    }
    float best = 1.0e16f;
    int nearest = -1;
    for (unsigned int i = 0; i < m1564.size(); i++) {
        atn::Vector3 d = m1564[i]->mPos - mPos;
        float dist = sqrt(d.x * d.x + d.z * d.z);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    GameScene* table = TableOf_unk(lbl_8087F430);
    int index = ((GameScene*)table)->fn_803C1560(&m1564[nearest]->mPos, fn_80179D44(), 0, 1, 1, -1.0f) - 1;
    m153C = &table->m98.mData[index];
    return 1;
}

int Em203GreaterDaemonRed::vfE4() {
    if (m58C == 9 && m14B4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (44.0f <= frame && frame <= 49.0f) {
            return 1;
        }
    } else if (m58C == 8 && m14B4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (30.0f <= frame && frame <= 33.0f) {
            return 1;
        }
    }
    return 0;
}

// inferred: function removed by the linker (no reference in the DOL): its constant 100.0f stays in
// .sdata2 between those of vfE4 and vfE0. Name and body invented.
float Em203GreaterDaemonRed::Stripped2_unk() {
    return 100.0f * mMotion.mTracks[0].m08;
}

// inferred: the four points of the claws (right shoulder, spine1, left shoulder, spine)
void Em203GreaterDaemonRed::vfCC(atn::Vector3* out, const atn::Vector3& dir) {
    out[0] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightshoulder"))->GetTrans_unk();
    out[1] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine1"))->GetTrans_unk();
    out[2] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("leftshoulder"))->GetTrans_unk();
    out[3] = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("spine"))->GetTrans_unk();
    (void)dir;
}

atn::Vector3 Em203GreaterDaemonRed::vfD0(float angle) {
    return ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("neck"))->GetTrans_unk();
}


atn::Vector3 Em203GreaterDaemonRed::vfD8(CharaTask* target) {
    atn::Vector3 pos = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    pos.y += 10.0f;
    pos += Front_unk(mRot.y) * 10.0f;
    return pos;
}

// inferred: dead function (the linker removed it) with the strings of the debug menu, the last ones of the pool
void Em203GreaterDaemonRedMenu_unk(atn::MindowsFolder* parent, int* values) {
    atn::MindowsFolder* group = parent->fn_8008937C("em203_GreaterDaemon");
    group->fn_80087994("DebugDisp", &values[0], 0, 0);
    group->fn_800874C8("LvDownColor", &values[1], 0, 999, 1, 0, 0);
    group->fn_800874C8("GroundWaitTime", &values[2], 0, 999, 1, 0, 0);
    group->fn_800874C8("GroundAttackTime", &values[3], 0, 999, 1, 0, 0);
    group->fn_800874C8("GroundBreathTime", &values[4], 0, 999, 1, 0, 0);
    group->fn_800874C8("PlayerHateValueGround", &values[5], 0, 999, 1, 0, 0);
    group->fn_800874C8("PlayerHateValueGAttHate", &values[6], 0, 999, 1, 0, 0);
    group->fn_800874C8("PlayerHateRatioGround", &values[7], 0, 999, 1, 0, 0);
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
