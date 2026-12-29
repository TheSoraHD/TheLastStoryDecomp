#include "math/VecAssign_unk.h"
#include "db/CharaIdTable_unk.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "macros.h"
#include "game/PlayerTask.h"
#include "game/Em202ForestSpider.h"
#include "game/GameTask.h"
#include "atn/Csv.h"
#include "atn/Material_unk.h"
#include "game/CharaStatus.h"
#include "chr/ControlBase.h"
#include "game/EnemyManager.h"
#include "game/GimmickCommon.h"
#include "game/GimmickManager.h"
#include "game/PlayerManager.h"
#include "game/FriendManager.h"
#include "math/Vec.h"
#include "atn/Segment_unk.h"
#include "std/string.h"
#include "std/string_members.h"
#include "game/BattleTask.h"
#include "atn/ColliBase.h"
#include "game/GameSceneFind_unk.h"
#include "atn/TextTable_unk.h"

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" int fn_800DC12C(const char* s);   // inferred: string to int
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" double cos(double x);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" float PSVECSquareMag(const atn::Vector3* v);
extern "C" float PSVECMag(const atn::Vector3* v);
extern "C" void PSVECNormalize(const atn::Vector3* src, atn::Vector3* dst);
extern "C" void PSMTXMultVec(const Mtx m, const atn::Vector3* src, atn::Vector3* dst);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);

extern "C" GameTask* lbl_8087F430;
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
// inferred: player manager (lbl_8087F8A0)
extern "C" PlayerManager* lbl_8087F8A0;
// inferred: next character of the player lists (PlayerTask::mNext)
static inline CharaTask* NextChara_unk(CharaTask* chara) {
    return static_cast<PlayerTask*>(chara)->mNext;
}
// inferred: sends `id` to the gimmicks in a cone (game/SpecialEnemyBase.cpp)
extern "C" void fn_805A5078(atn::Vector3* pos, atn::Vector3* dir, int id, float radius, float angle);
// inferred: segment against sphere test (fn_80050A1C <= radius^2; radius at 0xC, 0x80051B98)
extern "C" int fn_80051B70(const Segment_unk* line, const atn::ColliSphereShape_unk* sphere);
// inferred: zero vector
extern "C" atn::Vector3 lbl_807C7030;
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
extern "C" int fn_800C3118(const char* group); // inferred: nonzero when the sound group is loaded
extern "C" atn::SoundRef fn_800C344C(const char* name, const atn::Vector3& pos, int arg2, int arg3, float volume);
extern "C" double sqrt(double x);
extern "C" HitInfo_unk* fn_80219E6C(int id);  // inferred: skill data
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
// inferred: effect manager (class unknown), global instance at 0x8087F3C0 (as in game/Em202Spider.cpp)
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
#include "math/Color4f_unk.h"
// inferred: effect `efp` on the model (shared with gmk/FlamingArrow, Em315Coffin and the Quark enemies)
extern "C" void fn_80276AE4(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, const atn::Vector3& pos,
                            const atn::Vector3& rot, int a5, int a6, int a7, float scale);
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" const wchar_t lbl_808813D0; // inferred: empty text
// inferred: effect `efp` on a model with no offset (name invented)
static inline void PlayEffect_unk(atn::EfpFile* efp, atn::Model* model) {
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
// inferred: sounds of the spider (pointers kept in .sdata2)
static const char* const sSe_unk = "SE_DG001_014";
static const char* const sSeGroup_unk = "GROUP_DG001";
// inferred: color of the spiders when they are down (game/Em202SpiderBase.cpp)
extern "C" SpiderBaseColor_unk lbl_807C8398;

// inferred: name invented
static inline float Dot_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}

// inferred: front direction of the character (name invented)
static inline atn::Vector3 FrontDir_unk(const atn::Vector3& rot) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(rot.y);
    PSMTXMultVec(m.m, &v, &v);
    return v;
}

// inferred: position of a node (name invented)
static inline atn::Vector3 NodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}
// inferred: vector copy, destination first (name invented)
static inline void Assign_unk(atn::Vector3& d, const atn::Vector3& s) {
    d = s;
}

// inferred: difference on the ground plane (name invented, as in game/Em202Spider.cpp)
static inline void SetFlat_unk(atn::Vector3& v, float x, float z) {
    v.z = z;
    v.x = x;
    v.y = 0.0f;
}

// inferred: the character can be targeted (CanAct_unk with the flags reloaded; name invented)
static inline bool IsTargetable_unk(CharaTask* c) {
    bool ok = false;
    if (c->IsFree_unk()) {
        bool grappled = false;
        if (c->m55C == 6 && c->m560 == 28) {
            grappled = true;
        }
        if (!grappled) {
            ok = true;
        }
    }
    return ok;
}

// inferred: other form of IsTargetable_unk used by vf110 (the flags and the grapple as int tests that return the
// expression: the original copies the 0 of one flag to the other); names invented
static inline int IsInactive_unk(CharaTask* c) {
    return c->IsFlag_unk(4) || c->IsFlag_unk(1);
}
static inline bool CanMove_unk(CharaTask* c) {
    return !IsInactive_unk(c) && !c->mStatus.IsState_unk(0x20);
}
static inline int IsGrappled_unk(CharaTask* c) {
    return c->m55C == 6 && c->m560 == 28;
}
static inline bool IsBindable_unk(CharaTask* c) {
    return CanMove_unk(c) && IsGrappled_unk(c) == 0;
}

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

Em202ForestSpider::Em202ForestSpider(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14BC(0), m14D4(0), m14DC(0), m14E0(0), m14E4(0), m14E8(0), m14EC(0), m14F0(0.0f),
      m14F4(0.0f), m14F8(0), m14FC(1), m1500(0), m1504(30.0f), m1508(0x3F2), m150C(0x3F2), m1510(40.0f),
      m1514(180.0f), m1518(2), m151C(0), m1520(3), m1524(60), m1528(5), m152C(150), m1530(0), m1534(0),
      m18E8(0), m18EC(0), m18F0(0), m18F8(0.0f), m1904(1), m1964(0) {
    mFlag22 = 1;
    mStatus.mParamB.m9C |= 0x10;
    m18FC = 0.8f;
    m1900 = 0x40000000;
    std::string dir("database/chara/special/");
    std::string name("db_em202_02_00.csv");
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
    m1938.vf0C(path.c_str());
    ClearList_unk(m1908);
    ClearList_unk(m14B0);
    ClearList_unk(m14C0);
    m1914.LoadRequest("/effect/ef_bd003.efp");
    m1920.LoadRequest("/effect/ef_uc007.efp");
    m192C.LoadRequest("/effect/ef_sc003_01b.efp");
    for (int i = 0; i < 4; i++) {
        m1538[i].m8C.LoadRequest("/effect/ef_bs006a.efp");
        m1538[i].m98.LoadRequest("/effect/ef_bs006b_01.eff");
        m1538[i].mA4.LoadRequest("/effect/ef_bs006c.efp");
        m1538[i].mB0.LoadRequest("/effect/ef_bs009_01.eff");
        m1538[i].mBC.LoadRequest("/effect/ef_bs010_01.eff");
        m1538[i].mC8.LoadRequest("/effect/ef_bs011.efp");
        m1538[i].mD4.LoadRequest("/effect/ef_uc045.efp");
        m1538[i].mE0.LoadRequest("/effect/ef_bs011d.efp");
    }
}

Em202ForestSpider::~Em202ForestSpider() {}

// inferred: in this copy of push_back the number of elements of the buffer is read once into a local: the
// address of the element comes before the new size (as in game/Em202MothersSpider.cpp)
template <>
inline void std::__vec_split_unk<gs::WarpPoint*>::__append_copies_unk(unsigned int n, gs::WarpPoint* const& x) {
    for (; n != 0; n--) {
        unsigned int size = this->mSize;
        begin()[size] = x;
        this->mSize = size + 1;
    }
}
// inferred: in this copy of push_back the number of elements of the buffer is read once into a local: the
// address of the element comes before the new size (as in game/Em202MothersSpider.cpp)
template <>
inline void std::__vec_split_unk<EnemyTask*>::__append_copies_unk(unsigned int n, EnemyTask* const& x) {
    for (; n != 0; n--) {
        unsigned int size = this->mSize;
        begin()[size] = x;
        this->mSize = size + 1;
    }
}

int Em202ForestSpider::vf0C() {
    int loading = 0;
    for (int i = 0; i < 4; i++) {
        if (m1538[i].m8C.IsLoading() || m1538[i].m98.IsLoading() || m1538[i].mA4.IsLoading() ||
            m1538[i].mB0.IsLoading() || m1538[i].mBC.IsLoading() || m1538[i].mC8.IsLoading() ||
            m1538[i].mD4.IsLoading() || m1538[i].mE0.IsLoading()) {
            loading = 1;
            break;
        }
    }
    if (fn_8013655C() == 0 && (m1438 == 0 || (m1438->mFlags & 2) == 2) && m1914.IsLoading() == 0 &&
        m1920.IsLoading() == 0 && m192C.IsLoading() == 0 && m1938.fn_80473F50() == 0 && loading == 0) {
        if (m1938.fn_80470580() != 0 && lbl_8087F430 != 0 && lbl_8087F430->m10D8 != 0) {
            atn::Csv csv((const char*)m1938.fn_80470580(), m1938.fn_8047059C());
            do {
                const char* key = csv.fn_8005B9CC();
                if (strcmp(key, "AttackDist") == 0) {
                    m1504 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "StopDist") == 0) {
                    m1510 = fn_800DC288(csv.fn_8005B9CC());
                } else if (strcmp(key, "GuardTheta") == 0) {
                    m1514 = fn_800DC288(csv.fn_8005B9CC());
                    if (atn::Abs_unk(m1514 - 180.0f) < 1.1920929e-7f) {
                        m1514 = 179.0f;
                    }
                } else if (strcmp(key, "TackleID") == 0) {
                    m150C = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "AttackID") == 0) {
                    m1508 = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "AttackNum") == 0) {
                    m1518 = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "TackleNum") == 0) {
                    m1520 = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "WaitTime") == 0) {
                    m1524 = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "ReinforceCount") == 0) {
                    m152C = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "ReinforceCenter") == 0) {
                    m14BC = fn_800DC12C(csv.fn_8005B9CC());
                } else if (strcmp(key, "ThreadPoint") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        gs::WarpPoint* place = lbl_8087F430->m10D8->FindPlace_unk(id);
                        if (place != 0) {
                            m14C0.push_back(place);
                        }
                    } while (id != 0);
                } else if (strcmp(key, "ReinforceChara") == 0) {
                    int id;
                    do {
                        id = fn_800DC12C(csv.fn_8005B9CC());
                        EnemyTask* enemy = EnemyManager::sInstance->Find_unk(id);
                        if (enemy != 0) {
                            m14B0.push_back(enemy);
                        }
                    } while (id != 0);
                }
            } while (csv.fn_8005BBF8());
        }
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC219;
        mStatus.m18 |= 0x3800000;
        if (m1438 != 0) {
            m1438->fn_800D246C(0);
            m1438->mFlags |= 4;
        }
        return 1;
    }
    return 0;
}


void Em202ForestSpider::vf10() {
    vfF8();
    if (mStatus.IsState_unk(4)) {
        CharaTask* player = lbl_8087F8A0->fn_8054A33C(5);
        if (player != 0 && IsTargetable_unk(player)) {
            mStatus.fn_80133130(4, 10, 0);
        }
    }
    if (m18F0 > 0) {
        CharaTask* head = lbl_8087F8A0->mHead;
        if (head != 0 && head->m638 != 0) {
            if (head->m55C == 6 && head->m560 == 14) {
                chr::ControlBase* control = head->mControl.get();
                if (control != 0 && control->vf54() != 0 && m1904 != 0) {
                    m1904 = 0;
                    int hit = 0;
                    for (int i = 0; i < 4; i++) {
                        SpiderThread_unk* t = &m1538[i];
                        if (t->m00 != 0) {
                            float radius = 0.7f * head->m638->m58;
                            atn::Model* model = t->m88->GetModel_unk();
                            MtxPtr m = model->GetNodeMtx_unk("spine");
                            atn::Vector3 a = NodePos_unk(m);
                            MtxPtr hm = mMotion.GetNodeMtx_unk("head");
                            atn::Vector3 b = NodePos_unk(hm);
                            atn::Vector3 pos = head->mPos;
                            a.y = 0.0f;
                            b.y = 0.0f;
                            pos.y = 0.0f;
                            Segment_unk seg;
                            Assign_unk(seg.mStart, a);
                            Assign_unk(seg.mEnd, b);
                            atn::ColliSphereShape_unk ball(pos, radius);
                            if (fn_80051B70(&seg, &ball) != 0) {
                                hit = 1;
                            }
                        }
                    }
                    if (hit) {
                        m18F0 = 0;
                        if (m18EC != 0) {
                            m18EC->fn_8015C6A0();
                        }
                        m18EC = 0;
                        m14E0 = 600;
                        fn_80279054();
                        vf150();
                    }
                }
            } else {
                m1904 = 1;
            }
        }
    } else {
        m1904 = 1;
    }
    if (mC58.mC0 == 0 || m14D4 == 0) {
        fn_8016E970(3);
        m58C = 6;
        vfFC();
    } else {
        if (m58C == 0) {
            m58C = 6;
        }
        switch (m58C) {
        case 7:
            vf108();
            break;
        case 8:
            vf10C();
            break;
        case 9:
            vf110();
            break;
        case 10:
            vf114();
            break;
        case 11:
            vf118();
            break;
        case 12:
            vf11C();
            break;
        case 16:
            vf120();
            break;
        case 13:
            vf124();
            break;
        case 14:
            vf128();
            break;
        case 15:
            vf12C();
            break;
        case 2:
            vfEC();
            break;
        case 17:
            vf130();
            break;
        case 18:
            vf134();
            break;
        default:
            vf104();
            if (m58C == 6) {
                vf100();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
    fn_80279280();
    m14DC++;
    if (m14E0 > 0) {
        m14E0--;
    }
    atn::Vector3 bottom = mPos;
    atn::Vector3 top = bottom;
    top.y = mPos.y + m5B0;
    mColli.m3C = bottom;
    mColli.m48 = top;
    mColli.m54 = m5B0;
    m1500++;
    if (m1500 > 10 && (m58C == 6 || m58C == 16)) {
        fn_80277BC0();
        m1500 = 0;
    }
    atn::Vector3 pos = mPos;
    atn::Vector3 fwd = FrontDir_unk(mRot);
    fn_805A5078(&pos, &fwd, 1000, 1.2f * m5B0, 3.1415927f);
}

// inferred: a moved towards b by the fraction t (name invented)
static inline SpiderBaseColor_unk Lerp_unk(const SpiderBaseColor_unk& a, const SpiderBaseColor_unk& b, float t) {
    return (b - a) * t + a;
}

void Em202ForestSpider::vf14() {
    SpiderBaseColor_unk target = m1950;
    if (IsDown_unk()) {
        target = lbl_807C8398;
    }
    SpiderBaseColor_unk c = Lerp_unk(m1940, target, 0.15f);
    m1940 = c;
    mMotion.fn_80092954("em202_body")->mColor = c.ToGX();
    mMotion.fn_80092954("em202_tail")->mColor = m1940.ToGX();
    fn_80149A30();
}

void Em202ForestSpider::vf3C(HitMsg_unk* msg, int) {
    bool down = true;
    unsigned int flags = mStatus.m0C;
    if ((flags & 0x80000) != 0x80000 && (flags & 0x1000000) != 0x1000000) {
        down = false;
    }
    if (!down && m58C != 17) {
        if (m58C != 6) {
            msg->m10 = lbl_807C7030;
        }
        if (msg->mData->mKind != 1) {
            int guard = 0;
            float dot = Dot_unk(msg->m1C - mPos, FrontDir_unk(mRot));
            if (dot > (float)cos(m1514 / 2.0f)) {
                guard = 1;
            }
            if (guard) {
                msg->m10 = lbl_807C7030;
                msg->m48 = 1;
            }
        } else {
            m1534++;
            if (m1534 >= 2) {
                m1530 = 1;
            }
        }
    }
    if (m58C == 18) {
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

void Em202ForestSpider::vf40(HitMsg_unk* msg) {
    if (mStatus.IsState_unk(0x20)) {
        vf164();
        return;
    }
    if (msg->mData != 0 && msg->mData->mId == 0x1791) {
        vf16C();
    }
}

void Em202ForestSpider::vf7C(int arg) {
    vf168();
}

void Em202ForestSpider::vf54() {
    if (m624.mSize != 0) {
        m624[0].m04.mRadius = 1.5f * m5B0;
        m624[0].m04.mCenter = mPos + m5A4;
        m624[0].m04.mCenter.y += 0.5f * m624[0].m04.mRadius;
    }
}

void Em202ForestSpider::vfF8() {
    mC58.mC8 = (int)mC58.mC4;
    switch (m58C) {
    case 9:
    case 10:
    case 11:
        m1454 = 0;
        m14D4 = m18E8;
        break;
    case 15:
    case 16:
        m1454 = 0;
        break;
    default: {
        CharaTask* found;
        CharaTask* c = lbl_8087F8A0->mHead;
        if (c->mFlag28) {
            m1454 = 0;
            m14D4 = c;
        } else {
            found = 0;
            for (; c != 0; c = NextChara_unk(c)) {
                if (m1530 != 0) {
                    if (IsTargetable_unk(c) && c->mStatus.fn_80134270() != 0) {
                        found = c;
                        break;
                    }
                } else {
                    if (IsTargetable_unk(c) && c->mStatus.fn_80134290() != 0) {
                        found = c;
                        break;
                    }
                }
            }
            if (found != 0) {
                m1454 = 0;
                m14D4 = found;
            } else {
                m1454 = 1;
                m14D4 = mC58.mC4;
            }
        }
        break;
    }
    }
    mC58.mC4 = m14D4;
}

// codegen: target and "StopDist" read through inlines (registers of the original; names invented)
static inline CharaTask* TargetOf_unk(const Em202ForestSpider* spider) {
    return spider->m14D4;
}
static inline float StopDistOf_unk(const Em202ForestSpider* spider) {
    return spider->m1510;
}

void Em202ForestSpider::vfFC() {
    float mag = 0.0f;
    float speed = 1.5f;
    atn::Vector3 rot = mRot;
    if (m55C == 7) {
        mRoute.fn_80126214();
        atn::Vector3 dir = mRoute.m58;
        mag = PSVECMag(&dir);
        if (mag > 0.0001f) {
            rot = dir.GetNormalize().ToRotation_unk();
        }
        dir = TargetOf_unk(this)->mPos - mPos;
        dir.y = 0.0f;
        float dist = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        dir.fn_80139F60();
        float yaw = dir.y;
        mRot.y = yaw;
        if (m14F8 != 0) {
            speed *= 2.5f;
        } else if (dist < StopDistOf_unk(this)) {
            speed = 0.0f;
        }
        fn_801426A4(&rot, mag, m568 * speed);
    } else if (m55C == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(rot, 0, mag, m568 * speed);
    }
}

void Em202ForestSpider::vf100() {
    if (m14D4 != 0) {
        if (m14FC > 0) {
            m14FC--;
            if (m14FC == 0) {
                if (m14BC != 0) {
                    vf15C();
                } else {
                    vf158();
                }
                return;
            }
        } else if (fn_8027819C() != 0) {
            m14FC = m152C;
        }
        if (m14DC >= m1524) {
            CharaTask* t = m14D4;
            atn::Vector3 d = t->mPos - mPos;
            float dist = sqrt(d.x * d.x + d.z * d.z);
            if (m14E0 <= 0 && !mStatus.IsState_unk(4)) {
                vf160();
            } else if (dist <= m1504) {
                if (m14E4 % 5 == 0) {
                    vf13C();
                } else {
                    vf140();
                }
            }
        }
    }
}

void Em202ForestSpider::vf104() {
    if (m55C != 6) {
        if (m55C == 7) {
            if (m14D4 != mRoute.mTarget) {
                if (vf154(6) != 0) {
                    return;
                }
                m58C = 6;
                fn_8016E970(3);
            }
        } else {
            if (vf154(6) != 0) {
                return;
            }
            m58C = 6;
            fn_8016E970(3);
            fn_80170A20(m14D4, -1.0f, 0);
        }
    }
    vfFC();
}

void Em202ForestSpider::vfEC() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        if (m1434 > 0) {
            m1434--;
        } else {
            for (unsigned int i = 0; i < m1908.size(); i++) {
                CharaTask* c = m1908[i];
                c->fn_80176ACC();
                c->mPos = mPos;
                c->mF1C = 0;
                c->mFlagB9 = 0;
                c->mMotion.fn_80097C08(0, 0x32, 1.0f, 1, 0, 1, 0.1f);
                c->fn_8015EFAC(10);
            }
            mFlag15 = 1;
            fn_801765D8();
            fn_800EE360();
            fn_800EB7A0();
        }
    } else {
        m1434 = 5;
    }
}

void Em202ForestSpider::vf108() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        vf138();
    } else {
        float f = mMotion.mTracks[0].m08;
        if (f >= 17.0f && f <= 22.0f) {
            int id = m590;
            HitInfo_unk* skill = fn_80219E6C(m1508);
            lbl_8087F048->fn_800F8C6C(0, 0, this, skill, id, 0.0f, 30, -1);
        }
    }
}

void Em202ForestSpider::vf10C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        vf138();
    }
    float f = mMotion.mTracks[0].m08;
    if (f >= 12.0f && f <= 17.0f) {
        int id = m590;
        HitInfo_unk* skill = fn_80219E6C(m150C);
        lbl_8087F048->fn_800F8C6C(0, 0, this, skill, id, 0.0f, 30, -1);
    }
}

// codegen: catch block of vf110 as an inline (the original mirrors its stack slots; name invented)
static inline void CatchOne_unk(Em202ForestSpider* self, CharaTask* c, int idx, int main) {
    self->fn_80278634(c, idx, main);
    atn::Vector3 waist = ((atn::Matrix3x4*)c->GetModel_unk()->GetNodeMtx_unk("waist"))->GetTrans_unk();
    self->m1538[idx].m28.m[0][3] = waist.x;
    self->m1538[idx].m28.m[1][3] = waist.y;
    self->m1538[idx].m28.m[2][3] = waist.z;
    self->m1538[idx].m04 = 1;
    self->m1538[idx].m88->fn_8015C0C0((int)self, self->m1538[idx].m0C);
    atn::Vector3 pos = self->m1538[idx].m28.GetTrans_unk();
    fn_800C344C("SE_EM202_012", pos, 0, -1, 1.0f);
    fn_80232B7C(0, 0);
    fn_80276AE4(lbl_8087F3C0, &self->m1538[idx].mA4, 0, self->m1538[idx].m28.GetTrans_unk(), self->m1538[idx].m10.ToRotation_unk(), -1, -1, 1, 1.0f);
    fn_80232B7C(&self->m1538[idx], 0x66);
    PlayEffect_unk(&self->m1538[idx].mC8, &self->m1538[idx].m88->mMotion);
    fn_80232B7C(&self->m1538[idx], 0x67);
    PlayEffect_unk(&self->m1538[idx].mD4, &self->m1538[idx].m88->mMotion);
}

void Em202ForestSpider::vf110() {
    if (m14D8 == 0) {
        atn::Vector3 d = m18E8->mPos - mPos;
        PSVECNormalize(&d, &d);
        mRot = d.ToRotation_unk();
        if (m14DC > 30) {
            mMotion.fn_80097CCC(0, 0.0f);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x146, 0.0f, 0, 0, 1, 0.1f);
            m14DC = 0;
            m14D8 = 1;
        }
        return;
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        if (m1538[0].m04 != 0) {
            m18EC = m1538[0].m88;
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xB5), m18EC->GetInfo_unk()->mName);
            lbl_8087F048->fn_80109828(text);
            lbl_8087F430->fn_80370AE4(0x6E, m18EC->mType == 0 ? 10 : m18EC->m58);
            vf148();
            return;
        }
        m14E0 = 600;
        fn_80279054();
        vf138();
        return;
    }
    if (m14DC == 15) {
        int next = 1;
        for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
            if (c->IsFlag_unk(4)) {
                continue;
            }
            if (IsBindable_unk(c) || c->mStatus.m224 > 0) {
                int idx = next;
                int main = 0;
                if (c == m18E8) {
                    idx = 0;
                    main = 1;
                }
                if (c->mStatus.IsState_unk(0x20)) {
                    CatchOne_unk(this, c, idx, main);
                } else {
                    fn_80278634(c, idx, main);
                    fn_80232B7C(&m1538[idx], 0x64);
                    lbl_8087F3C0->fn_8023A680(&m1538[idx].m98, -1, 5, &m1538[idx].m28, 0, 0, 0, 0, -1, 1, 1.0f);
                }
                if (c != m18E8) {
                    next++;
                }
            }
        }
    }
}

// inferred: -v component by component (name invented)
inline atn::Vector3 SpiderNeg_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// (state 10, pulls the caught character; flow, calls and constants checked against the original)
void Em202ForestSpider::vf114() {
    int ok = 0;
    CharaTask* c = m18EC;
    if (c->m55C == 6) {
        int state = c->m560;
        if (state == 0x74) {
            m14DC = 0;
            atn::Vector3 d = c->mPos - mPos;
            d.y = 0.0f;
            float target = 1.5707964f + c->mRot.y;
            m18F8 = atn::WrapAngle_unk(d.ToRotationZ_unk().y - target) / 10.0f;
            ok = 1;
        } else if (state == 0x75) {
            atn::Vector3 d = c->mPos - mPos;
            d.y = 0.0f;
            float dist = PSVECMag(&d);
            if (m14DC <= 10) {
                float step = dist - 40.0f;
                atn::Vector3 pos = m18EC->mPos;
                step = MIN(step, 1.5f);
                step = MAX(step, -1.5f);
                atn::Vector3 move = SpiderNeg_unk(d).GetNormalize() * step;
                CharaTask* chara = m18EC;
                chara->mPos = move + pos;
                atn::Vector3 rot = m18EC->mRot;
                rot.y += m18F8;
                m18EC->mRot = rot;
            } else {
                if (dist <= 45.0f) {
                    vf14C();
                    return;
                }
                float step = dist - 40.0f;
                atn::Vector3 pos = m18EC->mPos;
                step = MIN(step, m18FC);
                atn::Vector3 move = SpiderNeg_unk(d).GetNormalize() * step;
                m18EC->mPos = move + pos;
            }
            ok = 1;
        }
    }
    if (ok == 0) {
        m18EC->fn_8015C6A0();
        m18EC = 0;
        m14E0 = 600;
        fn_80279054();
        vf150();
    }
}

void Em202ForestSpider::vf118() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        CharaIdEntry_unk* info = m18EC->m60;
        fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xB7), info->mName);
        lbl_8087F048->fn_80109828(text);
        m14E0 = 600;
        m1908.push_back(m18EC);
        m18EC->fn_801765D8();
        m18EC = 0;
        fn_80279054();
        vf138();
    }
}

void Em202ForestSpider::vf11C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        vf138();
    }
}

void Em202ForestSpider::vf120() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        m14D4 = m14D0;
        switch (m14E8) {
        case 7:
            vf13C();
            break;
        case 8:
            vf140();
            break;
        case 9:
            vf144();
            break;
        default:
            vf138();
            break;
        }
    } else {
        float f = mMotion.mTracks[0].m08;
        if (5.0f <= f && f <= 16.0f) {
            m14EC += 2;
            float d = atn::WrapAngle_unk(m14F4 - m14F0);
            mRot.y = atn::WrapAngle_unk(m14F0 + (float)m14EC * d / 12.0f);
        }
    }
}

void Em202ForestSpider::vf124() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        fn_80277DC4();
        vf138();
    }
}

// inferred: GameScene::FindPlace_unk with the array read inside the loop (as in game/Em202Spider.cpp)
inline gs::WarpPoint* FindForestPlace_unk(int id) {
    GameScene* table = lbl_8087F430->m10D8;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

void Em202ForestSpider::vf128() {
    gs::WarpPoint* place = FindForestPlace_unk(m14BC);
    atn::Vector3 d;
    SetFlat_unk(d, mPos.x - place->mPos.x, mPos.z - place->mPos.z);
    if (PSVECSquareMag(&d) < 100.0f) {
        m14F8 = 0;
        mRot.y = place->m14;
        vf158();
    } else {
        vfFC();
    }
}

void Em202ForestSpider::vf12C() {
    gs::WarpPoint* place = m14CC;
    atn::Vector3 d;
    SetFlat_unk(d, mPos.x - place->mPos.x, mPos.z - place->mPos.z);
    if (PSVECSquareMag(&d) < 100.0f) {
        m14F8 = 0;
        if (vf154(9) == 0) {
            vf144();
        }
    } else {
        vfFC();
    }
}

void Em202ForestSpider::vf134() {
    if (m14DC >= 450) {
        vf138();
    }
}

void Em202ForestSpider::fn_8027688C() {
    m14D8 = 0;
    m14DC = 0;
    m590 = lbl_8087F048->fn_800F8548();
}

void Em202ForestSpider::vf138() {
    fn_8027688C();
    m58C = 6;
    fn_8016E970(3);
    m18F0 = 0;
    m14F8 = 0;
    lbl_8087F3C0->fn_80239DAC(this, 200, 0);
}

void Em202ForestSpider::vf164() {
    fn_8027688C();
    vf48();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    m58C = 2;
    mMotion.fn_80097CCC(0, 0.0f);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x2E, 0.0f, 0, 0, 1, 0.1f);
    if (m18EC != 0) {
        m18EC->fn_8015C6A0();
        m18EC = 0;
        for (int i = 0; i < 4; i++) {
            fn_802790A0(i);
        }
    }
    fn_80232B7C(0, 0);
    PlayEffect_unk(&m1914, &mMotion);
    vf9C(1);
    lbl_8087F3C0->fn_80239DAC(this, 200, 0);
}

extern "C" void fn_80276AE4(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, const atn::Vector3& pos,
                            const atn::Vector3& rot, int a5, int a6, int a7, float scale) {
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, a5, a6, a7, scale);
}

void Em202ForestSpider::vf140() {
    if (vf154(8) == 0) {
        fn_8027688C();
        m58C = 8;
        m14E4++;
        mMotion.fn_80097CCC(0, 0.0f);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x145, 0.0f, 0, 0, 1, 0.1f);
    }
}

void Em202ForestSpider::vf13C() {
    if (vf154(7) == 0) {
        fn_8027688C();
        m58C = 7;
        m14E4++;
        mMotion.fn_80097CCC(0, 0.0f);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
    }
}

void Em202ForestSpider::vf144() {
    fn_8027688C();
    m58C = 9;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, 0x14B, 0.0f, 1, 0, 1, 0.1f);
    mMotion.mTracks[0].m0C = mMotion.fn_80097D7C(0) / 60.0f;
    m18E8 = vf174();
}

CharaTask* Em202ForestSpider::vf174() {
    if (lbl_8087F430 != 0 && lbl_8087F430->m5694 != 0) {
        return m14D4;
    }
    int ids[5] = {5, 2, 4, 0, -1};
    CharaTask* found = 0;
    for (int* p = ids; found == 0 && *p >= 0; p++) {
        found = lbl_8087F8A0->fn_8054A33C(*p);
        if (found == 0 || !found->IsActive_unk()) {
            found = 0;
        }
    }
    if (found == 0) {
        found = m14D4;
    }
    return found;
}

void Em202ForestSpider::vf148() {
    fn_8027688C();
    m58C = 10;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x147, 0.0f, 1, 0, 1, 0.1f);
    m18F0 = m1528;
}

void Em202ForestSpider::vf14C() {
    fn_8027688C();
    m58C = 11;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x148, 0.0f, 0, 0, 1, 0.1f);
    atn::Vector3 d = m18EC->mPos - mPos;
    PSVECNormalize(&d, &d);
    mRot = d.ToRotation_unk();
    m18F0 = 0;
    lbl_8087F3C0->fn_80239DAC(&m1538[0], 103, 1);
    CharaTask* c = m18EC;
    c->mPos = mPos + d * 45.0f;
    m18EC->mRot = d.ToRotation_unk();
    m18EC->fn_8015C3A8((int)this);
    lbl_8087F430->fn_80370AE4(0x79, m18EC->mType == 0 ? 10 : m18EC->m58);
    if (m18EC->mType == 0) {
        lbl_8087F430->fn_80370C6C();
    }
}

void Em202ForestSpider::vf150() {
    fn_8027688C();
    m58C = 12;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x33, 0.0f, 0, 0, 1, 0.1f);
}

int Em202ForestSpider::vf154(int arg) {
    if (m14D4 == 0) {
        return 0;
    }
    if (m58C == 16) {
        return 0;
    }
    m14F0 = mRot.y;
    m14F4 = (m14D4->mPos - mPos).ToRotationZ_unk().y;
    float a = atn::WrapAngle_unk(m14F4 - m14F0);
    if (-0.3926991f < a && a < 0.3926991f) {
        return 0;
    }
    m14EC = 0;
    m14E8 = arg;
    m14D0 = m14D4;
    fn_8027688C();
    m58C = 16;
    mMotion.fn_80097CCC(0, 0.0f);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 2.0f;
    mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 0, 1, 0.1f);
    return 1;
}

void Em202ForestSpider::vf158() {
    fn_8027688C();
    m58C = 13;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, 0x14B, 0.0f, 0, 0, 1, 0.1f);
    mMotion.mTracks[0].m0C = 1.5f;
}

void Em202ForestSpider::vf15C() {
    fn_8027688C();
    m58C = 14;
    m14F8 = 1;
    fn_8017039C(m14BC, 2);
}

void Em202ForestSpider::vf160() {
    fn_8027688C();
    m58C = 15;
    m14F8 = 1;
    m14CC = vf170();
    if (m14CC != 0) {
        fn_8017039C(m14CC->mId, 2);
    } else if (vf154(9) == 0) {
        vf144();
    }
}

// inferred: effect `efp` on the model at its origin (as PlayEffectM_unk of game/em005_doppel_ganger.cpp)
inline void PlayEffectOrigin_unk(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model) {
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

void Em202ForestSpider::vf16C() {
    fn_8027688C();
    m58C = 18;
    fn_8016E970(3);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 0.0f;
    mMotion.fn_80097C08(0, 2, 0.0f, 1, 1, 1, 0.1f);
    fn_80232B7C(this, 200);
    PlayEffectOrigin_unk(lbl_8087F3C0, &m192C, &mMotion);
    BattleTask* mgr = lbl_8087F048;
    atn::Vector3 p = fn_801781B0();
    mgr->fn_80108F38(&p, 0x80);
}

void Em202ForestSpider::vf130() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        vf138();
    }
}

void Em202ForestSpider::vf168() {
    fn_8027688C();
    m58C = 17;
    fn_8016E970(6);
    m560 = 0x16;
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x1DD, 0.0f, 0, 0, 1, 0.05f);
}

int Em202ForestSpider::fn_80277B84(CharaTask* chara) {
    for (unsigned int i = 0; i < m1908.size(); i++) {
        if (m1908[i] == chara) {
            return 1;
        }
    }
    return 0;
}

// inferred: ground points of the arms
static const char* sArmNodes_unk[6] = {"leftbackarm2",  "leftmiddlearm2",  "leftfrontarm2",
                                       "rightbackarm2", "rightmiddlearm2", "rightfrontarm2"};

// inferred: translation of a node matrix (name invented)
static inline atn::Vector3 NodePos2_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: position of a character (name invented)
static inline const atn::Vector3& PosOf_unk(const CharaTask* c) { return c->mPos; }
void Em202ForestSpider::fn_80277BC0() {
    int played = 0;
    for (int i = 0; i < 6; i++) {
        MtxPtr m = mMotion.GetNodeMtx_unk(sArmNodes_unk[i]);
        atn::Vector3 to;
        atn::Vector3 pos = NodePos2_unk(m);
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
                fn_800C344C(sSe_unk, result.m10, 0, -1, 1.0f);
                played = 1;
            }
            fn_80232B7C(0, 0);
            Color4f_unk color;
            color.r = 1.0f;
            color.g = 1.0f;
            color.b = 1.0f;
            color.a = 1.0f;
            lbl_8087F3C0->fn_8023A8B4(&m1920, 0, 0, result.m10, lbl_807C7030, color, -1, -1, 1, 1.0f);
        }
    }
}

// inferred: bit 25 of the character flags read through a const accessor (reloaded before the clear, as in
// game/Em302Kraken.cpp); name invented
static inline unsigned int IsFlag25_unk(const CharaTask* chara) {
    return chara->mFlag25;
}

// inferred: z of a vector by value (the original reads the z of the offset again; name invented)
static inline float SpiderZOf_unk(const atn::Vector3& v) {
    return v.z;
}

void Em202ForestSpider::fn_80277DC4() {
    int count = 0;
    atn::Vector3 off(0.0f, 0.0f, 40.0f);
    for (unsigned int i = 0; i < m14B0.size(); i++) {
        EnemyTask* e = m14B0[i];
        if (e != 0 && (e->mStatus.IsState_unk(0x20) || e->mC58.mC0 == 0)) {
            atn::Matrix3x4 m;
            m.SetRotationY_unk(1.5707964f);
            PSMTXMultVec(m.m, &off, &off);
            float z = mPos.z;
            atn::Vector3 pos(mPos.x + off.x, mPos.y + off.y, z + SpiderZOf_unk(off));
            atn::Vector3 rot(0.0f, off.ToRotation_unk().y, 0.0f);
            e->mFlag15 = 0;
            e->mFlags &= ~4;
            e->fn_80176ACC();
            e->fn_800D246C(0);
            if (IsFlag25_unk(e)) {
                e->mFlag25 = 0;
            }
            e->mStatus.fn_8012D8B8();
            e->m58C = 0;
            e->fn_8015495C(0, 1, 1, 1);
            e->mPos = pos;
            e->mRot = rot;
            e->fn_80145334();
            e->mC58.mC0 = 1;
            e->vf80(pos, off);
            count++;
        }
    }
    if (count > 0) {
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0xB9), m60->mName);
        lbl_8087F048->fn_80109828(text);
    }
}

// codegen: noinline: the original calls it with bl
__declspec(noinline) int Em202ForestSpider::fn_8027819C() {
    unsigned int alive = 0;
    if (m14B0.size() == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < m14B0.size(); i++) {
        EnemyTask* e = m14B0[i];
        if (e != 0 && !e->mStatus.IsState_unk(0x20) && e->mC58.mC0 != 0) {
            alive++;
        }
    }
    return alive <= 1;
}

// inferred: the original first sets the vector to zero (lbl_807C7030), a store that the head position
// overwrites (approved by the user 2026-12-03, rule 2)
void Em202ForestSpider::fn_80278218(atn::Vector3& center) {
    center = lbl_807C7030;
    int n = 1;
    center = lbl_8087F8A0->mHead->mPos;
    for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = NextChara_unk(c)) {
        if (!c->mStatus.IsState_unk(0x20) && c->mC58.mC0 != 0) {
            n++;
            center += c->mPos;
        }
    }
    float scale = 1.0f / (float)n;
    center *= scale;
}

gs::WarpPoint* Em202ForestSpider::vf170() {
    atn::Vector3 center;
    fn_80278218(center);
    gs::WarpPoint* best = 0;
    float bestDist = 0.0f;
    for (unsigned int i = 0; i < m14C0.size(); i++) {
        atn::Vector3 d = center - m14C0[i]->mPos;
        float dist = PSVECSquareMag(&d);
        if (bestDist < dist) {
            bestDist = dist;
            best = m14C0[i];
        }
    }
    return best;
}

int Em202ForestSpider::fn_8027851C(CharaTask* chara) {
    atn::Vector3 from = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    atn::Vector3 to = ((atn::Matrix3x4*)chara->GetModel_unk()->GetNodeMtx_unk("waist"))->GetTrans_unk();
    atn::ColliResult_unk result;
    if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000000, &mColli, 0) != 0) {
        return 0;
    }
    return 1;
}

// codegen: rotation z/y/x and scale of a matrix; every step is an inline of its own, as in game/Em206EggMonster.cpp
// (stack order of the original; names invented)
static inline void ThreadAxes_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
}
static inline void ThreadRotate_unk(atn::Matrix3x4& d, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    MtxPtr dst = d.m;
    p->SetIdentity();
    ThreadAxes_unk(*p, rot);
    PSMTXConcat(dst, p->m, t.m);
    d = t;
}
static inline void ThreadScaleMul_unk(atn::Matrix3x4& m, const atn::Vector3& s) {
    Mtx r;
    PSMTXScale(r, s.x, s.y, s.z);
    atn::Matrix3x4 t;
    PSMTXConcat(m.m, r, t.m);
    m = t;
}
static inline void ThreadScaleBy_unk(atn::Matrix3x4& m, const atn::Vector3& s) {
    ThreadScaleMul_unk(m, s);
}
static inline void ThreadScaleZ_unk(atn::Matrix3x4& m, float z) {
    ThreadScaleBy_unk(m, atn::Vector3(1.0f, 1.0f, z));
}

// inferred: shoots the thread `index` at chara (logica revisada 2026-12-23)
void Em202ForestSpider::fn_80278634(CharaTask* chara, int index, int main) {
    SpiderThread_unk* t = &m1538[index];
    t->m00 = 1;
    t->m0C = main;
    lbl_8087F3C0->fn_80239DAC(t, 100, 1);
    lbl_8087F3C0->fn_80239DAC(t, 101, 1);
    lbl_8087F3C0->fn_80239DAC(t, 103, 0);
    t->m04 = 0;
    t->m08 = 30;
    atn::Vector3 head = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
    atn::Vector3 waist = ((atn::Matrix3x4*)chara->GetModel_unk()->GetNodeMtx_unk("waist"))->GetTrans_unk();
    t->m88 = chara;
    t->m10 = waist - head;
    PSVECNormalize(&t->m10, &t->m10);
    t->m10 *= 60.0f;
    t->m28.SetIdentity();
    ThreadRotate_unk(t->m28, t->m10.ToRotation_unk());
    t->m28.fn_801479E4(head);
    atn::Vector3 d = t->m10;
    PSVECNormalize(&d, &d);
    atn::Vector3 r2 = d.ToRotation_unk();
    float scale = PSVECMag(&d) / 50.0f;
    t->m58.SetIdentity();
    t->m58.fn_801479E4(head);
    ThreadRotate_unk(t->m58, r2);
    ThreadScaleZ_unk(t->m58, scale);
    fn_80232B7C(t, 0x65);
    lbl_8087F3C0->fn_8023A680(&t->mB0, -1, 5, &t->m58, 0, 0, 0, 0, -1, 1, 1.0f);
}

void Em202ForestSpider::fn_80279054() {
    for (int i = 0; i < 4; i++) {
        fn_802790A0(i);
    }
}

void Em202ForestSpider::fn_802790A0(int index) {
    SpiderThread_unk* t = &m1538[index];
    t->m00 = 0;
    t->m0C = 0;
    lbl_8087F3C0->fn_80239DAC(t, 100, 1);
    lbl_8087F3C0->fn_80239DAC(t, 101, 1);
    lbl_8087F3C0->fn_80239DAC(t, 102, 0);
    lbl_8087F3C0->fn_80239DAC(t, 103, 0);
    if (t->m04 != 0) {
        if (t->m88 != 0) {
            if (t->m88 == lbl_8087F8A0->mHead && lbl_8087F430->fn_80370A78(0x73) == 0) {
                lbl_8087F430->fn_80370AE4(0x73, 1);
            }
            if (t->m88->m55C == 6 && t->m88->m560 - 0x74U <= 1) {
                t->m88->fn_8015C6A0();
            }
            if (!t->m88->mFlagB9) {
                fn_80232B7C(0, 0);
                atn::Model* model = t->m88->GetModel_unk();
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
                lbl_8087F3C0->fn_8023A8B4(&t->mE0, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
                fn_80232B7C(0, 0);
                lbl_8087F3C0->fn_8023A680(&t->mBC, -1, 5, &t->m58, 0, 0, 0, 0, -1, 1, 1.0f);
            }
        }
    }
    t->m04 = 0;
    t->m88 = 0;
}

// codegen: accessors of the gimmick list (weak copies 0x80279788-0x802797D4, emitted after fn_80279280 that calls
// them out of line; the GimmickMsg_unk constructor is the one at 0x802797A8)
extern "C" inline GimmickManager* fn_80279790() {
    return GimmickManager::instance_;
}
// codegen: asserts of the debug build, empty in release: with them fn_80279280 goes over the inline budget as the
// original (docs/inlining.md R3)
#define SPIDER_ASSERT_UNK(x) ((void)0)
#define SPIDER_ASSERT10_UNK(x)                                                                                 \
    SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); \
    SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x); SPIDER_ASSERT_UNK(x)
#define SPIDER_ASSERT100_UNK(x)                                                                                \
    SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x);              \
    SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x);              \
    SPIDER_ASSERT10_UNK(x); SPIDER_ASSERT10_UNK(x)
// inferred: state and sub-state of a character (weak copies 0x80267B20/0x80267B28 of another file)
extern "C" inline int fn_80267B20(CharaTask* chara) {
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    SPIDER_ASSERT100_UNK(chara != 0);
    return chara->m55C;
}
extern "C" inline int fn_80267B28(CharaTask* chara) {
    return chara->m560;
}
// codegen: weak copies of other files called out of line below
extern "C" atn::EffectManager* fn_800F7FA0();
extern "C" void fn_800F7FA8(atn::EffectManager* mgr, void* owner, int arg);
extern "C" void fn_8026607C(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, int arg);
extern "C" void fn_800F80B8(atn::Matrix3x4* mtx, const atn::Vector3* rot);
extern "C" void fn_800F8290(atn::Matrix3x4* mtx, float x, float y, float z);
ColliManager_unk* fn_801404F8(); // inferred: collision world
extern "C" float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b); // inferred: dot product
extern "C" int fn_801A03F4(atn::ColliBase* poly);           // inferred: the polygon belongs to a character

// codegen: updates the four threads: a caught character drags the tip; a free tip flies on, breaks the webs of
// the gimmicks of type 1 it crosses and catches the character it hits; then the thread is stretched from the head
// to the tip. Over the inline budget as the original (every inline is called out of line)
void Em202ForestSpider::fn_80279280() {
    for (int i = 0; i < 4; i++) {
        SpiderThread_unk* t = &m1538[i];
        if (t->m00 == 0) {
            continue;
        }
        if (t->m04 != 0) {
            if (t->m88 != 0) {
                atn::Matrix3x4 spine(t->m88->GetModel_unk()->GetNodeMtx_unk("spine"));
                t->m28 = spine;
                int held = 0;
                if (t->m0C == 0) {
                    if (fn_80267B20(t->m88) == 6 &&
                        (fn_80267B28(t->m88) == 0x74 || fn_80267B28(t->m88) == 0x75)) {
                        held = 1;
                    }
                    if (held == 0) {
                        fn_802790A0(i);
                    }
                }
            }
        } else {
            if (--t->m08 < 0) {
                fn_802790A0(i);
                return;
            }
            atn::Vector3 from = t->m28.GetTrans_unk();
            atn::Vector3 to = from + t->m10;
            for (GimmickCommon* g = (fn_80279790())->fn_80279788(); g != 0; g = g->fn_802797D4()) {
                if (g->fn_80279798() == 1) {
                    atn::Vector3 a(from);
                    a.y = 0.0f;
                    atn::Vector3 b(to);
                    b.y = 0.0f;
                    atn::Vector3 c(*g->fn_802797A0());
                    c.y = 0.0f;
                    atn::Vector3 ab = b - a;
                    float lsq = ab.LengthSq_unk();
                    float s = -fn_801A03E8(ab, a - c) / lsq;
                    if (0.0f < s && s < 1.0f) {
                        atn::Vector3 p = a + ab * s;
                        float radius = g->vf58();
                        if ((p - c).Length_unk() < radius && g->vf5C()) {
                            GimmickMsg_unk msg;
                            msg.mType = 4;
                            g->vf40(&msg);
                            (fn_801404F8())->fn_8004D124();
                        }
                    }
                }
            }
            atn::ColliResult_unk result;
            if ((fn_801404F8())->fn_8004ED34(&result, &from, &to, m1900, &mColli, 0) != 0) {
                if (result.m38 != 0 && fn_801A03F4(result.m38)) {
                    if (result.m38->fn_801A0400() == t->m88) {
                        t->m28.fn_801479E4(result.m10);
                        (fn_800F7FA0())->fn_80239DAC(t, 100, 1);
                        t->m04 = 1;
                        t->m88->fn_8015C0C0((int)this, t->m0C);
                        fn_800C344C("SE_EM202_012", t->m28.GetTrans_unk(), 0, -1, 1.0f);
                        fn_800F7FA8(fn_800F7FA0(), 0, 0);
                        fn_80276AE4(fn_800F7FA0(), &t->mA4, 0, t->m28.GetTrans_unk(), t->m10.ToRotation_unk(), -1, -1,
                                    1,
                                    1.0f);
                        fn_800F7FA8(fn_800F7FA0(), t, 0x66);
                        fn_8026607C(fn_800F7FA0(), &t->mC8, t->m88->GetModel_unk(), 1);
                        fn_800F7FA8(fn_800F7FA0(), t, 0x67);
                        fn_8026607C(fn_800F7FA0(), &t->mD4, t->m88->GetModel_unk(), 1);
                    } else {
                        t->m28.fn_801479E4(to);
                    }
                } else {
                    t->m88 = 0;
                    fn_802790A0(i);
                }
            } else {
                t->m28.fn_801479E4(to);
            }
        }
        atn::Vector3 head = ((atn::Matrix3x4*)mMotion.GetNodeMtx_unk("head"))->GetTrans_unk();
        atn::Vector3 d = t->m28.GetTrans_unk() - head;
        atn::Vector3 rot = d.ToRotation_unk();
        float scale = d.Length_unk() / 50.0f;
        t->m58.SetIdentity();
        t->m58.fn_801479E4(head);
        fn_800F80B8(&t->m58, &rot);
        fn_800F8290(&t->m58, 1.0f, 1.0f, scale);
    }
}

void Em202ForestSpider::fn_802797DC() {
    (m1960.Load("em202_FSpider"))->fn_80087994("DebugDisp", &m1964, 0, 0);
}

// codegen: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
