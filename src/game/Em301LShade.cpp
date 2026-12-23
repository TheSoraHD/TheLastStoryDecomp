#include "game/EnemyManager.h"
#include "db/CharaIdTable_unk.h"
#include "db/BulletParam_unk.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "game/Em301LShade.h"
#include "macros.h"
#include "game/GameCamera.h"
#include "game/GameTask.h"
#include "atn/Csv.h"
#include "atn/Material_unk.h"
#include "atn/Memory.h"
#include "game/CharaManager.h"
#include "game/CharaStatus.h"
#include "std/new.h"
#include "game/FriendManager.h"
#include "game/PlayerTask.h"
#include "game/SkillEffectManager.h"
#include "math/Vec.h"
#include "math/VecAssign_unk.h"
#include "std/string.h"
#include "std/string_members.h"
#include "game/MapTask.h"
#include "game/BattleTask.h"
#include "atn/ColliBase.h"
#include "game/DamageResult_unk.h"
#include "game/GameSceneFind_unk.h"
#include "atn/TextTable_unk.h"
#include "atn/RenderSetting_unk.h"

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_800DC12C(const char* s);   // inferred: string to int
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
// inferred: camera settings block of the field (as CameraParam_unk of chr/ControlBreakOpen.cpp)
struct ShadeCamera_unk {
    atn::Vector3 mPos;
    atn::Vector3 mTarget;
    float mFov;
    int mFlag;
};
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
namespace atn {
class EffectManager;
}
// inferred: copy of the event camera (as CameraMgr_unk::SetParam_unk of chr/ControlBreakOpen.cpp: the two
// vectors through a Vector3 pointer); name invented
inline void SetCamera_unk(GameTask* field, const ShadeCamera_unk& c) {
    const atn::Vector3* src = &c.mPos;
    atn::Vector3* dst = &field->mCamera.m4FC;
    dst[0] = src[0];
    dst[1] = src[1];
    field->mCamera.m514 = c.mFov;
    field->mCamera.m518 = c.mFlag;
}
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" GameTask* lbl_8087F430;
extern "C" GameTask* fn_80121F00();
extern "C" EnemyManager* fn_801A03E0(); // inferred: enemy manager
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text
#include "math/Color4f_unk.h"
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects

extern "C" SkillEffectManager* lbl_8087F9E8;
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: bullet/skill data by id
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;

// inferred: plays an effect on the model (same as in game/Em305Vampire.cpp; names invented)
// inferred: PlayEffect_unk with the manager as a parameter (read first; fn_802D4628)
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

// inferred: same, with the locals declared in the other order (as in game/Em003LesserDaemon.cpp)
static inline void PlayEffectB_unk(atn::EfpFile* efp, atn::Model* model) {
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
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: same as PlayEffect_unk with the manager read last (as in game/Em302KrakenMp.cpp); name invented
static inline void PlayEffect2_unk(atn::EfpFile* efp, atn::Model* model) {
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

// inferred: node position (name invented, as in game/Em209BigGolem.cpp)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

extern "C" int rand();

// inferred: float color converted from/to GXColor (as in game/GimmickCommon.cpp); names invented
struct ShadeColor_unk {
    ShadeColor_unk() {}
    ShadeColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    // inferred: half color of the second material (the products come out as c.a * s ... c.r * s)
    ShadeColor_unk operator*(float s) const { return ShadeColor_unk(r * s, g * s, b * s, a * s); }
    float r, g, b, a;
};
inline void ToColorF_unk(ShadeColor_unk* c, GXColor gx) {
    c->r = gx.r / 255.0f;
    c->g = gx.g / 255.0f;
    c->b = gx.b / 255.0f;
    c->a = gx.a / 255.0f;
}
// inferred: the same conversion returning the color: the second material of each pair (outer) is read
// into the color of the first through a temporary (its stores stay in the original)
inline ShadeColor_unk ToColorV_unk(GXColor gx) {
    ShadeColor_unk c;
    c.r = gx.r / 255.0f;
    c.g = gx.g / 255.0f;
    c.b = gx.b / 255.0f;
    c.a = gx.a / 255.0f;
    return c;
}
// inferred: second color of the material (0x1C)
inline GXColor& MaterialColor2_unk(Material_unk* m) {
    return m->m1C;
}
inline GXColor ToGX_unk(const ShadeColor_unk& c) {
    GXColor gx;
    gx.r = (unsigned char)(255.0f * c.r);
    gx.g = (unsigned char)(255.0f * c.g);
    gx.b = (unsigned char)(255.0f * c.b);
    gx.a = (unsigned char)(255.0f * c.a);
    return gx;
}

// inferred: next character of the player lists (PlayerTask::mNext)
static inline CharaTask* NextChara_unk(CharaTask* chara) {
    return static_cast<PlayerTask*>(chara)->mNext;
}

// inferred: names invented
inline float MIN_unk(float a, float b) {
    return a < b ? a : b;
}
inline float MAX_unk(float a, float b) {
    return a > b ? a : b;
}
inline void Em301LShade::SetState_unk(int state) {
    m14E8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = state;
    fn_8016E970(3);
}

inline void Em301LShade::ShowMessage_unk(int id) {
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(id), m60->mName);
    lbl_8087F048->fn_80109828(text);
}

inline bool Em301LShade::IsMotionEnd_unk() {
    float frame = mMotion.mTracks[0].m08;
    return frame >= mMotion.fn_80097D7C(0);
}

// inferred: same as PlayEffect_unk with the manager read first (name invented)
inline void PlayEffectD_unk(atn::EfpFile* efp, atn::Model* model) {
    atn::EffectManager* mgr = lbl_8087F3C0;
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
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: same as PlayEffect_unk with the locals in the order color, rot, pos and the manager read last
// (name invented)
static inline void PlayEffectC_unk(atn::EfpFile* efp, atn::Model* model) {
    atn::Vector3 rot;
    atn::Vector3 pos;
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


// inferred: names invented
// inferred: flags of a word read by reference (name invented)
static inline bool HasBits_unk(const unsigned int& word, unsigned int bits) {
    return (word & bits) == bits;
}
static inline int IsDown_unk(CharaTask* chara) {
    return chara->IsFlag_unk(4) || HasBits_unk(chara->mFlags, 1);
}
static inline int IsHeld_unk(CharaTask* chara) {
    return chara->m55C == 6 && chara->m560 == 28;
}
static inline bool ShadeFree_unk(CharaTask* chara) {
    return !IsDown_unk(chara) && (chara->mStatus.m0C & 0x20) != 0x20 && !IsHeld_unk(chara);
}
// inferred: random index below `n` (the count is read before rand)
inline unsigned int ShadeRand_unk(unsigned int n) {
    return rand() % n;
}

// inferred: starts the absorb effect of element `kind` (names invented)
inline void Em301LShade::StartAbsorb_unk(int kind) {
    m15E4 = kind;
    vf9C(1);
    lbl_8087F3C0->fn_80239DAC(m15F0, 0, 1);
    fn_80232B7C(m15F0, 0);
    PlayEffectD_unk(&m15F0[m15E4], (atn::Model*)&mMotion);
    m15EC = 300;
    if (m1680.mGlobal >= 0 && fn_805A49E4(&m1680) == 0) {
        fn_805A4A1C(&m1680, 1);
    }
}

// inferred: size of a list by reference, and clear() of MSL written with it (names invented)
template <class V>
static inline const unsigned int& SizeOf_unk(const V& v) { return v.mSize; }
template <class V>
static inline void ClearList_unk(V& v) {
    unsigned int n = SizeOf_unk(v);
    v.mSize = SizeOf_unk(v) - n;
}

Em301LShade::Em301LShade(atn::Task* parent, EnemyInfo_unk* info)
    : SpecialEnemyBase(parent, info), m14D4(0), m14D8(0), m14DC(0), m14E0(1), m14E4(0), m14E8(0), m14EC(0),
      m14F0(10), m14F4(0), m14F8(900), m14FC(0), m1500(0), m1504(0), m1508(0), m150C(0), m152C(1), m1530(0x451),
      m1534(0x450), m1538(0), m1560(0), m1564(0.5f), m1568(0.1f), m156C(0.05f), m1570(0.0f, 0.0f, 0.0f),
      m15B8(0), m15BC(2.0f), m15C0(45.0f), m15C4(33.0f), m15C8(0), m15E8(0), m15EC(0), m1620(0),
      m1624(1), m1628(0), m16AC(0) {
    mFlag22 = 1;
    mStatus.mParamB.m9C |= 0x10;
    std::string dir("database/chara/special/");
    std::string name("db_em301_00_00.csv");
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
    m1650.vf0C(path.c_str());
    m1514.LoadRequest("/effect/ef_sk006a.efp");
    m1520.LoadRequest("/effect/ef_sk006c.efp");
    m1548.LoadRequest("/effect/ef_sk012a.efp");
    m1554.LoadRequest("/effect/ef_sk012c.efp");
    m157C.LoadRequest("/effect/ef_mb001b.eff");
    m1588.LoadRequest("/effect/ef_sk013a.efp");
    m1594.LoadRequest("/effect/ef_sk013d.efp");
    m15A0.LoadRequest("/effect/ef_sk013c.efp");
    m15CC.LoadRequest("/effect/ef_uc020d.efp");
    m15D8.LoadRequest("/effect/ef_uc020a.efp");
    m1608.LoadRequest("/effect/ef_uc015.efp");
    m1614.LoadRequest("ef_bd013.efp");
    m15F0[0].LoadRequest("ef_uc063.efp");
    m15F0[1].LoadRequest("ef_uc064.efp");
    ClearList_unk(m15AC);
    ClearList_unk(m162C);
    ClearList_unk(m1638);
    ClearList_unk(m1644);
}

// The original is over the inline budget (asserts of SpecialFlag_unk::IsSet_unk) and calls every inline
// candidate out of line (Csv ctor, FindPlace_unk, the three push_back, GetNodeMtx_unk, IsSet_unk).
int Em301LShade::vf0C() {
    if (fn_8013655C() == 0 && m1514.IsLoading() == 0 && m1520.IsLoading() == 0 &&
        m1548.IsLoading() == 0 && m1554.IsLoading() == 0 && m157C.IsLoading() == 0 &&
        m1588.IsLoading() == 0 && m1594.IsLoading() == 0 && m15A0.IsLoading() == 0 &&
        m15CC.IsLoading() == 0 && m15D8.IsLoading() == 0 && m1608.IsLoading() == 0 &&
        m1614.IsLoading() == 0 && m15F0[0].IsLoading() == 0 && m15F0[1].IsLoading() == 0 &&
        m1650.fn_80473F50() == 0) {
    if (m1650.fn_80470580() != 0 && fn_80121F00() != 0 && fn_80121F00()->fn_8013C504() != 0) {
        atn::Csv csv((const char*)m1650.fn_80470580(), m1650.fn_8047059C());
        do {
            const char* key = csv.fn_8005B9CC();
            if (strcmp(key, "appear_point") == 0) {
                int id;
                do {
                    id = fn_800DC12C(csv.fn_8005B9CC());
                    gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
                    if (place != 0) {
                        m162C.push_back(place);
                    }
                } while (id != 0);
            } else if (strcmp(key, "first_appear_number") == 0) {
                m1628 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "reinforce_point") == 0) {
                int id;
                do {
                    id = fn_800DC12C(csv.fn_8005B9CC());
                    gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
                    if (place != 0) {
                        m1638.push_back(place);
                    }
                } while (id != 0);
            } else if (strcmp(key, "reinforce_chara") == 0) {
                int id;
                do {
                    id = fn_800DC12C(csv.fn_8005B9CC());
                    EnemyTask* enemy = fn_801A03E0()->Find_unk(id);
                    if (enemy != 0) {
                        m1644.push_back(enemy);
                    }
                } while (id != 0);
            } else if (strcmp(key, "absorb_rate") == 0) {
                m1564 = fn_800DC288(csv.fn_8005B9CC());
            } else if (strcmp(key, "absorb_subtract_rate") == 0) {
                m1568 = fn_800DC288(csv.fn_8005B9CC());
            } else if (strcmp(key, "absorb_min_rate") == 0) {
                m156C = fn_800DC288(csv.fn_8005B9CC());
            } else if (strcmp(key, "swing_skill_id") == 0) {
                m1530 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "shades_skill_id") == 0) {
                m1534 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "damaged_count_max") == 0) {
                m14F0 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "head_objectlock_notify_flag") == 0) {
                fn_805A4980(&m1658.mFlag, &csv);
            } else if (strcmp(key, "disappear_notify_flag") == 0) {
                fn_805A4980(&m1678, &csv);
            } else if (strcmp(key, "hit_magic_notify_flag") == 0) {
                fn_805A4980(&m1680, &csv);
            } else if (strcmp(key, "attack_miss_notify_flag") == 0) {
                fn_805A4980(&m1688, &csv);
            } else if (strcmp(key, "friend_shade_notify_flag") == 0) {
                fn_805A4980(&m1690, &csv);
            } else if (strcmp(key, "absorb_notify_flag") == 0) {
                fn_805A4980(&m1698, &csv);
            } else if (strcmp(key, "reinforce_notify_flag") == 0) {
                fn_805A4980(&m16A0, &csv);
            } else if (strcmp(key, "big_shade") == 0) {
                m14D4 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "dead_type") == 0) {
                m15B8 = fn_800DC12C(csv.fn_8005B9CC());
            } else if (strcmp(key, "dead_camera") == 0) {
                m15BC = fn_800DC288(csv.fn_8005B9CC());
                m15C0 = fn_800DC288(csv.fn_8005B9CC());
                m15C4 = fn_800DC288(csv.fn_8005B9CC());
            }
        } while (csv.fn_8005BBF8());
    }
    mStatus.m18 |= 0x1C0;
    mStatus.m18 |= 0x10000;
    mStatus.m18 |= 0xC219;
    mStatus.m18 |= 0x3800000;
    mStatus.m18 |= 0x4;
    mStatus.m18 |= 0x80000;
    if (m1658.mFlag.IsSet_unk()) {
        m1658.mNode = mMotion.GetNodeMtx_unk("head");
        m1658.mRadius = 5.0f;
        m1658.mEnabled = 1;
    }
    m14D8 = m1628;
    return 1;
    }
    return 0;
}

// push_back is defined out of the class (include/std/vector.h): instantiated here so that it is emitted
// behind vf0C and its "vector length error" goes to the pool before the literals of the next functions
template void std::vector<gs::WarpPoint*>::push_back(gs::WarpPoint* const& x);
template void std::vector<EnemyTask*>::push_back(EnemyTask* const& x);

static inline void ShadeFire_unk(Em301LShade* self, HitInfo_unk* skill) {
    self->fn_80144710();
    BattleTask* mgr = lbl_8087F048;
    atn::Vector3 pos = self->mPos;
    pos.y += 13.0f * self->m540.x;
    mgr->fn_800FAB80(self, skill, self->m590, &pos, &self->mRot, 0, 30, -1, -1, 0.0f, 1.0f);
}
static inline void ShadeFire2_unk(Em301LShade* self, HitInfo_unk* skill) {
    ShadeFire_unk(self, skill);
}
static inline void ShadeMove_unk(Em301LShade* self) {
    atn::Vector3 rot = self->mRot;
    float zero = 0.0f;
    float one = 1.0f;
    if (self->m55C == 6) {
        self->fn_8013A258();
    } else {
        self->fn_8013CB68(rot, 0, zero, self->m568 * one);
    }
}
static inline void ShadeMove2_unk(Em301LShade* self) {
    ShadeMove_unk(self);
}

// inferred: the timer m15E8 is running (name invented; through an inline the original reloads it)
static inline bool HasTimer_unk(const Em301LShade* e) {
    return e->m15E8 > 0;
}

// inferred: turns `rot` towards `target` by at most `step` (name invented)
static inline void TurnY_unk(float& rot, const float& target, float step) {
    float d = atn::WrapAngle_unk(target - rot);
    if ((float)__fabs(d) > step) {
        if (d < 0.0f) {
            rot -= step;
        } else {
            rot += step;
        }
    } else {
        rot = target;
    }
}

void Em301LShade::vf10() {
    if (m58C != 8) {
        m1620 = mC58.mC4;
    }
    if (mC58.mC0 == 0 || mC58.mC4 == 0) {
        fn_8016E970(3);
        m14E8++;
        if (m58C == 7) {
            fn_802D4238();
        }
        if (m58C == 0 && m14E0 == 3) {
            fn_802D3370();
        }
    } else {
        int frame = ++m14E8;
        switch (m58C) {
        case 6:
            if (frame == 60) {
                vf98();
                m15E8 = 0;
                m15EC = 0;
                m15C8 = 0;
            }
            if (m14E8 > 90) {
                m14E8 = 0;
                m590 = lbl_8087F048->fn_800F8548();
                m58C = 0;
                fn_8016E970(3);
            }
            break;
        case 7:
            fn_802D4238();
            break;
        case 8:
            fn_802D4378();
            break;
        case 9:
            fn_802D4628();
            break;
        case 10: {
            HitInfo_unk* skill = fn_80219E6C(m1530);
            float end = mMotion.mTracks[0].m08;
            if (end >= mMotion.fn_80097D7C(0)) {
                m14E8 = 0;
                m590 = lbl_8087F048->fn_800F8548();
                m58C = 0;
                fn_8016E970(3);
            }
            if ((65.0f <= mMotion.GetMotionFrame(0) && mMotion.GetMotionFrame(0) <= 80.0f) ||
                (115.0f <= mMotion.GetMotionFrame(0) && mMotion.GetMotionFrame(0) <= 130.0f)) {
                ShadeFire_unk(this, skill);
            }
            break;
        }
        case 11:
            fn_802D4E9C();
            break;
        case 12:
            fn_802D5020();
            break;
        case 2:
            vfEC();
            break;
        default: {
            fn_8016E970(3);
            ShadeMove2_unk(this);
            fn_802D3370();
            break;
        }
        }
    }
    if (m14D4 != 0 && m1620 != 0) {
        int kind;
        MapTask* map = lbl_8087F430->GetCurrentMap();
        if (map != 0) {
            int camera = map->mCamera;
            kind = m14E0 != 3;
            if (kind != camera) {
                map->fn_804A04AC(kind, 20, -1, 0);
                map->mDefaultCamera = kind;
            }
        }
    }
    m1500++;
    if (HasTimer_unk(this)) {
        m15E8--;
        m15EC--;
        m15EC = m15EC < m15E8 ? m15EC : m15E8;
        if (m15E8 <= 0) {
            lbl_8087F3C0->fn_80239DAC(&m15F0[m15E4], 0, 1);
            vf98();
        }
        if (m15EC <= 0) {
            m1508 = 1;
        }
    {
        ShadeColor_unk c;
        ToColorF_unk(&c, mMotion.fn_80092954("em301_inner")->mColor);
        c.r = m15E4 == 0 ? MIN_unk(1.0f, 0.02f + c.r) : MIN_unk(0.05f, 0.005f + c.r);
        c.g = m15E4 == 0 ? MIN_unk(0.5f, 0.01f + c.g) : MIN_unk(0.2f, 0.01f + c.g);
        mMotion.fn_80092954("em301_inner")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_inner")) = ToGX_unk(c * 0.5f);
        c = ToColorV_unk(mMotion.fn_80092954("em301_outer")->mColor);
        c.r = m15E4 == 0 ? MIN_unk(1.0f, 0.02f + c.r) : MIN_unk(0.05f, 0.005f + c.r);
        c.g = m15E4 == 0 ? MIN_unk(0.5f, 0.01f + c.g) : MIN_unk(0.2f, 0.01f + c.g);
        mMotion.fn_80092954("em301_outer")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_outer")) = ToGX_unk(c * 0.5f);
    }
    } else if (m58C == 2) {
    {
        ShadeColor_unk c;
        ToColorF_unk(&c, mMotion.fn_80092954("em301_inner")->mColor);
        c.r = m15B8 == 0 ? MIN_unk(1.0f, 0.02f + c.r) : MIN_unk(0.05f, 0.005f + c.r);
        c.g = m15B8 == 0 ? MIN_unk(0.5f, 0.01f + c.g) : MIN_unk(0.2f, 0.01f + c.g);
        mMotion.fn_80092954("em301_inner")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_inner")) = ToGX_unk(c * 0.5f);
        c = ToColorV_unk(mMotion.fn_80092954("em301_outer")->mColor);
        c.r = m15B8 == 0 ? MIN_unk(1.0f, 0.02f + c.r) : MIN_unk(0.05f, 0.005f + c.r);
        c.g = m15B8 == 0 ? MIN_unk(0.5f, 0.01f + c.g) : MIN_unk(0.2f, 0.01f + c.g);
        mMotion.fn_80092954("em301_outer")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_outer")) = ToGX_unk(c * 0.5f);
    }
    } else {
    {
        ShadeColor_unk c;
        ToColorF_unk(&c, mMotion.fn_80092954("em301_inner")->mColor);
        c.r = m15E4 == 0 ? MAX_unk(0.0f, c.r - 0.02f) : MAX_unk(0.0f, c.r - 0.005f);
        c.g = m15E4 == 0 ? MAX_unk(0.0f, c.g - 0.01f) : MAX_unk(0.0f, c.g - 0.01f);
        mMotion.fn_80092954("em301_inner")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_inner")) = ToGX_unk(c * 0.5f);
        c = ToColorV_unk(mMotion.fn_80092954("em301_outer")->mColor);
        c.r = m15E4 == 0 ? MAX_unk(0.0f, c.r - 0.02f) : MAX_unk(0.0f, c.r - 0.005f);
        c.g = m15E4 == 0 ? MAX_unk(0.0f, c.g - 0.01f) : MAX_unk(0.0f, c.g - 0.01f);
        mMotion.fn_80092954("em301_outer")->mColor = ToGX_unk(c);
        MaterialColor2_unk(mMotion.fn_80092954("em301_outer")) = ToGX_unk(c * 0.5f);
    }
        if (m58C != 6 && m58C != 7 && m58C != 9) {
            if (++m14F4 >= m14F8) {
                m1508 = 1;
            }
        }
    }
    if (m14D8 == -1) {
        mPos = lbl_807C7030;
        mPos.y -= 10000.0f;
    } else {
        mPos = m162C[m14D8]->mPos;
    }
    mPos.y -= 13.0f * m540.x;
    CharaTask* target = m1620;
    if (target != 0) {
        atn::Vector3 dir = target->mPos - mPos;
        dir.y = 0.0f;
        PSVECNormalize(&dir, &dir);
        atn::Vector3& rot = dir; // inferred: the direction becomes its rotation in place
        rot.fn_80139F60();
        TurnY_unk(mRot.y, rot.y, 0.08726647f);
    }
    fn_8014C540();
    fn_80145334();
    BattleChara_unk* slots = lbl_8087F048->fn_80103F60(this);
    for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
        int i = slots->fn_80108378(c);
        if (c->fn_8016E484() == 0) {
            slots->m128[i] = 0.0f;
        } else {
            slots->m128[i] = 1.0f;
        }
    }
    if (fn_805A4A54(&m1658)) {
        fn_805A4A1C(&m1658.mFlag, 1);
        m1658.mEnabled = 0;
    }
    m150C--;
}

void Em301LShade::vf14() {
    if (m15C8 != 0) {
        return;
    }
    fn_80149A30();
}

void Em301LShade::vf3C(HitMsg_unk* msg, int) {
    if (msg->mData->mId == 10000) {
        fn_80151448(msg);
        vf40(msg);
        return;
    }
    if (m14E0 != 1 || m58C == 9 || m58C == 6 || m58C == 7 || m58C == 12) {
        msg->m68 = 0;
        msg->m90 = 1;
        msg->m84 = 2;
        msg->m8C = 0;
        return;
    }
    if (msg->mData->m74[0] > 0.0f) {
        if (m15E8 <= 0) {
            StartAbsorb_unk(0);
        }
        m15E8 = 450;
    } else if (msg->mData->m74[3] > 0.0f) {
        if (m15E8 <= 0) {
            StartAbsorb_unk(1);
        }
        m15E8 = 450;
    }
    int ok = 0;
    if (m15E8 > 0) {
        ok = 1;
        if (lbl_8087F430->GetCurrentMap()->mId == 3 && msg->mData->mKind == 0 &&
            lbl_8087F430->fn_80370A78(0x6E) == 0) {
            lbl_8087F430->fn_80370AE4(0x6E, 1);
        }
    }
    if (ok == 0) {
        // inferred: the seven element rates of the hit (HitRange_unk as an array)
        for (int i = 0; i < 7; i++) {
            if ((&msg->mData->m74[0])[i] > 0.01f) {
                ok = 1;
                break;
            }
        }
    }
    if (ok == 0 && msg->mAttacker != 0 && msg->mData->mKind == 0 && msg->mAttacker->fn_8014FCC4()) {
        unsigned int flags = msg->mAttacker->fn_801799BC();
        if ((flags & 0x20) == 0x20 || (flags & 0x40) == 0x40 || (flags & 0x200) == 0x200 ||
            (flags & 0x400) == 0x400) {
            ok = 1;
        }
    }
    if (ok == 0) {
        msg->m68 = 0;
        msg->m90 = 1;
        msg->m84 = 2;
        msg->m8C = 0;
        if (m1688.mGlobal >= 0 && fn_805A49E4(&m1688) == 0) {
            fn_805A4A1C(&m1688, 1);
        }
        return;
    }
    // inferred: HitMsg_unk+0x40 is the index of the damage sphere hit (read with a cast, as in
    // game/Em101ElderZesya.cpp, to keep the shared header CharaTask.h unchanged)
    int index = *(int*)&msg->m3C[4];
    atn::Vector3 saved = msg->m1C;
    msg->m1C = m624.mData[index].m04.mCenter;
    atn::Vector3 d = msg->m28 * m624.mData[index].m04.mRadius;
    msg->m1C += d;
    msg->m1C.y += m624.mData[index].m04.mRadius;
    msg->m50 |= 0x10;
    msg->m10 *= 0.0f;
    fn_80151448(msg);
    vf40(msg);
    msg->m1C = saved;
}

void Em301LShade::vf40(HitMsg_unk* hit) {
    m14EC++;
    if ((mStatus.m0C & 0x20) == 0x20) {
        fn_802D57B8();
    }
}

void Em301LShade::vf50() {
    Item14_unk item;
    item.m04.mRadius = m5B0;
    item.m04.mCenter = mPos + m5A4;
    item.m04.mCenter.y += 13.0f * m540.x + item.m04.mRadius;
    m624.push_back(item);
    MtxPtr head = mMotion.GetNodeMtx_unk("head");
    item.m04.mCenter = GetNodePos_unk(head) + m5A4;
    item.m04.mCenter.y += 3.0f;
    m624.push_back(item);
    mFlagB29 = 0;
}

void Em301LShade::vf54() {
    if (m624.mSize != 0) {
        Item14_unk* item = m624.mData;
        item->m04.mCenter = mPos + m5A4;
        m624.mData[0].m04.mCenter.y += 13.0f * m540.x + m624.mData[0].m04.mRadius;
        MtxPtr head = mMotion.GetNodeMtx_unk("head");
        m624.mData[1].m04.mCenter = GetNodePos_unk(head) + m5A4;
        m624.mData[1].m04.mCenter.y += 3.0f;
    }
}

void Em301LShade::vf20() {
    m620 = m5B0;
    m614 = mPos + m5A4;
    m614.y += m620;
    atn::Vector3 a = m614;
    atn::Vector3 b = a;
    b.y += m5B4 - 2.0f * m620;
    mColli.m3C = a;
    mColli.m48 = b;
    mColli.m54 = m620;
}

atn::Vector3 Em301LShade::vf64(int center) {
    atn::Vector3 result = mPos;
    if (center != 0) {
        result = GetNodePos_unk(mMotion.GetNodeMtx_unk("spine"));
    }
    return result;
}

// inferred: release assert of the original (empty; without the two of fn_802D5674 MWCC inlines it into
// fn_802D3370, which the original calls out of line; as in game/ColliAttrManager.cpp)
#define ASSERT_UNK(x) ((void)0)

// inferred: plays a motion on track 0 after stopping it (names invented)
inline void RestartMotion_unk(Em301LShade* e, int motion) {
    ((atn::Model*)&e->mMotion)->fn_80097CCC(0, 0.0f);
    e->mMotion.m34C = 1;
    e->mMotion.mTracks[0].m20 = 1.0f;
    e->mMotion.mTracks[0].m0C = 1.0f;
    e->mMotion.fn_80097C08(0, motion, 0.0f, 0, 0, 1, 0.1f);
}

// inferred: starts state 9 (absorbs, looped motion 0x33) with its effect (names invented)
inline void StartAbsorbAttack_unk(Em301LShade* e) {
    fn_80232B7C(e, 13);
    PlayEffect_unk(&e->m1588, (atn::Model*)&e->mMotion);
    e->SetState_unk(9);
    e->mMotion.m34C = 1;
    e->mMotion.mTracks[0].m20 = 1.0f;
    e->mMotion.mTracks[0].m0C = 1.0f;
    e->mMotion.fn_80097C08(0, 0x33, 0.0f, 1, 0, 1, 0.1f);
    lbl_8087F430->fn_80370AE4(0x32, 3);
}

// inferred: starts state 12 (hides) with the hide kind m1510 (names invented)
inline void StartHide_unk(Em301LShade* e, int kind) {
    e->m1510 = kind;
    e->SetState_unk(12);
    RestartMotion_unk(e, 0x14A);
    e->m15E8 = 0;
    e->m15EC = 0;
}

// inferred: behaviour of the shade by rounds (m14DC: 0 and 2 appear at "first_appear_number", 1 and 3
// at a random point); in each round m14E0 is the phase (0: appears and absorbs if it can, 1: attacks,
// 2: hides, 3: calls the reinforcements)
void Em301LShade::fn_802D3370() {
    if (m14DC == 0) {
        switch (m14E0) {
        case 0:
            if (m14E4 == 0) {
                fn_802D5674(m1628);
            }
            if (m14E4 == 1) {
                if (fn_802D6004()) {
                    StartAbsorbAttack_unk(this);
                }
                m14E0 = 1;
                m14E4 = 0;
                m1500 = 0;
                return;
            }
            break;
        case 1:
            if (fn_802D3C74() == 0) {
                return;
            }
            break;
        case 2:
            if (m14E4 == 0) {
                StartHide_unk(this, 0);
            }
            if (m14E4 == 1) {
                m14E0 = 3;
                m14E4 = 0;
                return;
            }
            break;
        case 3:
            if (fn_802D404C() == 0) {
                m14DC = 1;
                return;
            }
            break;
        }
    } else if (m14DC == 1) {
        switch (m14E0) {
        case 0:
            if (m14E4 == 0) {
                fn_802D5674(rand() % m162C.size());
            }
            if (m14E4 == 1) {
                if (fn_802D6004()) {
                    StartAbsorbAttack_unk(this);
                }
                m14E0 = 1;
                m14E4 = 0;
                m1500 = 0;
                return;
            }
            break;
        case 1:
            if (fn_802D3C74() == 0) {
                return;
            }
            break;
        case 2:
            if (m14E4 == 0) {
                StartHide_unk(this, 3);
            }
            if (m14E4 == 1) {
                m14E0 = 3;
                m14E4 = 0;
                return;
            }
            break;
        case 3:
            if (fn_802D404C() == 0) {
                m14DC = 2;
                return;
            }
            break;
        }
    } else if (m14DC == 2) {
        switch (m14E0) {
        case 0:
            if (m14E4 == 0) {
                fn_802D5674(m1628);
            }
            if (m14E4 == 1) {
                if (fn_802D6004()) {
                    StartAbsorbAttack_unk(this);
                }
                m14E0 = 1;
                m14E4 = 0;
                m1500 = 0;
                return;
            }
            break;
        case 1:
            if (fn_802D3C74() == 0) {
                return;
            }
            break;
        case 2:
            if (m14E4 == 0) {
                StartHide_unk(this, 1);
            }
            if (m14E4 == 1) {
                m14E0 = 3;
                m14E4 = 0;
                return;
            }
            break;
        case 3:
            if (fn_802D404C() == 0) {
                m14DC = 3;
                return;
            }
            break;
        }
    } else if (m14DC == 3) {
        switch (m14E0) {
        case 0:
            if (m14E4 == 0) {
                fn_802D5674(rand() % m162C.size());
            }
            if (m14E4 == 1) {
                if (fn_802D6004()) {
                    StartAbsorbAttack_unk(this);
                }
                m14E0 = 1;
                m14E4 = 0;
                m1500 = 0;
                return;
            }
            break;
        case 1:
            if (fn_802D3C74() == 0) {
                return;
            }
            break;
        case 2:
            if (m14E4 == 0) {
                StartHide_unk(this, 1);
            }
            if (m14E4 == 1) {
                m14E0 = 3;
                m14E4 = 0;
                return;
            }
            break;
        case 3:
            if (fn_802D404C() == 0) {
                m14DC = 2;
                return;
            }
            break;
        }
    }
    m14E4++;
}

// inferred: party members alive and the ones inside the absorb range (38 * scale around the body)
// inferred: squared length of a temporary vector (name invented)
static inline float DistSq_unk(const atn::Vector3& v) {
    return PSVECSquareMag(&v);
}

inline void CountNear_unk(Em301LShade* e, int* outNear, int* outCount) {
    atn::Vector3 center = e->mPos;
    int near = 0;
    int count = 0;
    float radius = 38.0f * e->m540.x;
    center.y += 13.0f * e->m540.x;
    for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
        if ((c->mStatus.m0C & 0x20) != 0x20) {
            count++;
            if (DistSq_unk(c->mPos - center) < radius * radius) {
                near++;
            }
        }
    }
    *outNear = near;
    *outCount = count;
}

// inferred: choice of the next attack (wait state): returns 0 when the shade leaves (hit too often or
// absorbed); after two attacks it waits, with 40% of the party near it absorbs (state 10), otherwise it
// swings (state 8)
int Em301LShade::fn_802D3C74() {
    if (m14E4 == 0) {
        m14EC = 0;
    }
    if (m14EC > m14F0 || m1508 != 0) {
        m14EC = 0;
        m14E0 = 2;
        m14E4 = 0;
        m14F4 = 0;
        return 0;
    }
    if (m1500 > 0) {
        if (m14FC >= 2) {
            SetState_unk(11);
            RestartMotion_unk(this, 0x153);
            m14FC = 0;
        } else {
            int near = 0;
            int count = 0;
            CountNear_unk(this, &near, &count);
            if ((float)near / (float)count >= 0.4f) {
                SetState_unk(10);
                RestartMotion_unk(this, 0x145);
                ShowMessage_unk(0x123);
            } else {
                fn_80232B7C(this, 11);
                PlayEffectB_unk(&m1548, (atn::Model*)&mMotion);
                SetState_unk(8);
                mMotion.m34C = 1;
                mMotion.mTracks[0].m20 = 1.0f;
                mMotion.mTracks[0].m0C = 1.0f;
                mMotion.fn_80097C08(0, 0x142, 0.0f, 0, 0, 1, 0.1f);
                lbl_8087F430->fn_80370AE4(0x32, 2);
                m1538 = 1;
            }
            m14FC++;
        }
        m1500 = 0;
    }
    return 1;
}

int Em301LShade::fn_802D404C() {
    if (mC58.mC0 == 1) {
        for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
            c->mC58.mC4 = 0;
            c->mC58.mC8 = 0;
            lbl_8087F048->fn_80103600(c);
            if (c->m638->fn_8021A888()) {
                c->fn_80160170(c->m638, c->mC58.mC4);
            }
        }
    }
    mC58.mC0 = 0;
    m54C |= 0x2000;
    if (m14E4 == 0) {
        fn_80232B7C(this, 0x15);
        PlayEffectB_unk(&m15D8, (atn::Model*)&mMotion);
        SetState_unk(7);
        ShowMessage_unk(0x121);
    }
    if (m14E4 < 390 && fn_802D7058()) {
        m14E4 = 390;
    }
    if (m14E4 > 450) {
        mC58.mC0 = 1;
        m54C &= ~0x2000;
        m14E0 = 0;
        m14E4 = 0;
        return 0;
    }
    return 1;
}

void Em301LShade::fn_802D4238() {
    if (m14E8 == 30) {
        vf9C(1);
        lbl_8087F3C0->fn_80239DAC(m15F0, 0, 1);
        for (int i = 0; i < 32; i++) {
            SkillEffect* bullet = lbl_8087F9E8->GetBullet_unk(i);
            if (bullet->IsActive_unk() && (bullet->m08 == 0 || bullet->m08->mType != 2)) {
                bullet->fn_805991E0();
            }
        }
        m15C8 = 1;
    }
    if (m14E8 > 60) {
        m14D8 = -1;
        SetState_unk(0);
        if (m1678.mGlobal >= 0) {
            fn_805A4A1C(&m1678, 1);
        }
    }
}

void Em301LShade::fn_802D4378() {
    HitInfo_unk* skill = fn_80219E6C(m1534);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(0);
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    if (m14E8 == 15) {
        m153C = m1620->mPos;
        m153C.y += 1.0f;
        atn::Vector3 to = m153C;
        to.y -= 100.0f;
        atn::ColliResult_unk result;
        if (lbl_8087EE98->fn_8004ED34(&result, &m153C, &to, 0x80000000, 0, 0)) {
            m153C = result.m10;
        }
        CharaTask* target = m1620;
        atn::Vector3 offset(0.0f, 0.0f, 1.0f);
        Mtx m;
        PSMTXRotRad(m, 'y', target->mRot.y);
        PSMTXMultVec(m, &offset, &offset);
        m153C += offset;
        fn_80232B7C(this, 10);
        Color4f_unk color;
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 1.0f;
        lbl_8087F3C0->fn_8023A8B4(&m1554, 0, 0, m153C, lbl_807C7030, color, -1, -1, 1, 1.0f);
    }
    if (m14E8 == 65) {
        lbl_8087F048->fn_800FAB80(this, skill, m590, &m153C, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x115), m60->mName);
        lbl_8087F048->fn_80109828(text);
        fn_800C344C("SE_EM301_002", &m153C, 0, -1, 1.0f);
    }
}

// inferred: state 9 (absorbs the party): binds the targets of m15AC at frame 10, pulls them to the head
// (frames 21-90) and deals the damage (the rate goes down with each absorption, "absorb_subtract_rate",
// down to "absorb_min_rate"), pushes them away and back to state 0
// inferred: accessor of the battle manager (name invented; read before vfAC in fn_802D4628)
static inline BattleTask* Mgr_unk() {
    return lbl_8087F048;
}
void Em301LShade::fn_802D4628() {
    if (m14E8 == 10) {
        m1570 = GetNodePos_unk(GetModel_unk()->GetNodeMtx_unk("head"));
        fn_80232B7C(this, 12);
        for (unsigned int i = 0; i < m15AC.size(); i++) {
            m15AC[i].m10 = GetNodePos_unk(m15AC[i].mChara->GetModel_unk()->GetNodeMtx_unk("hips"));
            m15AC[i].m04 = m15AC[i].m10;
            lbl_8087F3C0->fn_8023A680(&m157C, -1, 6, &m15AC[i].m04, 0, 0, 0, 0, -1, 1, 1.0f);
            PlayEffect_unk(&m15A0, (atn::Model*)&m15AC[i].mChara->mMotion);
        }
    }
    if (m14E8 == 25) {
        fn_80232B7C(this, 15);
        PlayEffectM_unk(lbl_8087F3C0, &m1594, (atn::Model*)&mMotion);
    }
    if (20 < m14E8 && m14E8 <= 90) {
        float t = (m14E8 - 20) / 70.0f;
        for (unsigned int i = 0; i < m15AC.size(); i++) {
            m15AC[i].m04 = m1570 * (t * t) + m15AC[i].m10 * (1.0f - t * t);
            m15AC[i].m04.y = m1570.y * t + (1.0f - t) * m15AC[i].m10.y;
        }
    }
    if (m14E8 > 100) {
        lbl_8087F3C0->fn_80239DAC(this, 12, 0);
        int total = 0;
        DamageResult_unk damage;
        damage.mType = 1;
        CharaTask* chara;
        for (unsigned int i = 0; i < m15AC.size(); i++) {
            chara = m15AC[i].mChara;
            float rate = MAX(m156C, m1564 - m1568 * m1560);
            float life = chara->mStatus.m04;
            total -= (int)(life * rate) + 1;
            int hp = (int)life + 1;
            damage.mDamage = hp;
            chara->mStatus.fn_8012DF7C(hp, 0, 0);
            Mgr_unk()->fn_80108C10(&damage, chara->vfAC(), this, chara, 0, 0);
            lbl_8087F048->fn_80107850((atn::Model*)&chara->mMotion);
            atn::Vector3 dir;
            atn::VecAssign_unk(dir, chara->mRot.ToRotation_unk() * -1.0f);
            dir.y = 0.0f;
            dir.Normalize_unk();
            dir *= 0.01f;
            chara->fn_8015E7A0(dir, -1, 0);
            chara->m13B0 = this;
        }
        if (total < 0) {
            damage.mDamage = total;
            atn::Vector3 pos = fn_80148B0C(0)->m04.mCenter;
            pos += atn::Vector3(0.0f, 15.0f, 0.0f);
            mStatus.fn_8012DF7C(total, 0, 0);
            lbl_8087F048->fn_80108C10(&damage, pos, 0, this, 0, 0);
            m1560++;
        }
        SetState_unk(0);
        if (m1698.mGlobal >= 0) {
            fn_805A4A1C(&m1698, 1);
        }
        if (m1538 != 0) {
            lbl_8087F430->fn_80370AE4(0x32, 2);
        } else {
            lbl_8087F430->fn_80370AE4(0x32, 1);
        }
    }
}

void Em301LShade::fn_802D4E9C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(0);
    }
    if (m14E8 == 15) {
        GameTask* field = lbl_8087F430;
        field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
        field->mCamera.mShake.mLength = 25;
        field->mCamera.mShake.mWidth = 0.2f;
        field->mCamera.mShake.mHeight = 0.2f;
    }
    if (m14E8 == 70) {
        GameTask* field = lbl_8087F430;
        field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
        field->mCamera.mShake.mLength = 40;
        field->mCamera.mShake.mWidth = 1.0f;
        field->mCamera.mShake.mHeight = 1.0f;
        for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
            if ((c->mStatus.m0C & 0x20) != 0x20 && c->mC58.mC0 == 1) {
                c->fn_8016CDB8(40, 0);
            }
        }
        ShowMessage_unk(0x11B);
    }
}

void Em301LShade::fn_802D5020() {
    if (m14E8 == 55) {
        atn::Vector3 pos(0.0f, 13.0f * m540.x, 0.0f);
        fn_80232B7C(this, 0x65);
        Color4f_unk color;
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 1.0f;
        lbl_8087F3C0->fn_8023A8B4(&m1514, (atn::Model*)&mMotion, 0, pos, lbl_807C7030, color, -1, -1, 1, 1.0f);
        ShowMessage_unk(0x11D);
    }
    if (m14E8 == 80) {
        for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
            fn_80232B7C(c, 1000);
            PlayEffect_unk(&m1520, (atn::Model*)&c->mMotion);
        }
    }
    if (m14E8 > 120) {
        if (m152C == 0) {
            fn_802D67F8((int)(3.0f * (1.0f - mStatus.m04 / (float)mStatus.mParamB.m84)));
            if (m1510 == 3 && m16A0.mGlobal >= 0) {
                fn_805A4A1C(&m16A0, 1);
            }
        }
        fn_802D5D18(m1510);
        m152C = 0;
        SetState_unk(0);
    }
}

// inferred: the event camera looks at the head from "dead_camera"; when the death motion ends the
// enemy is removed and the camera and the time scale go back to normal
// NONMATCHING: 99.9% - only the pool offset of "head", which depends on vf0C (0%)
void Em301LShade::vfEC() {
    ShadeCamera_unk c;
    atn::Vector3 dir;
    const atn::Vector3* cam = (const atn::Vector3*)&m15BC;
    c.mPos = *cam;
    atn::Vector3 head = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
    c.mTarget = head;
    c.mFov = 0.7853982f;
    c.mFlag = 0;
    SetCamera_unk(lbl_8087F430, c);
    dir.Set_unk(m15BC - mPos.x, 0.0f, m15C4 - mPos.z);
    atn::Vector3 rot = dir.ToRotationZ_unk();
    mRot.y = rot.y;
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        lbl_8087F430->fn_80370320(0xD0, 0, 0);
        fn_800EE360();
        mFlag15 = 1;
        fn_801765D8();
        GameCamera* sub = &lbl_8087F430->mCamera;
        sub->fn_80389838(sub->m804);
        atn::RenderConfig* game = lbl_8087EFA8;
        MotionBlurParam_unk blur = game->m240;
        blur.mEnabled = 0;
        game->m240 = blur;
        lbl_8087EFA8->m3A4 = 1.0f;
    }
}

void Em301LShade::fn_802D5674(int count) {
    ASSERT_UNK(count >= 0);
    ASSERT_UNK(this != 0);
fn_80232B7C(this, 20);
    PlayEffect_unk(&m15CC, (atn::Model*)&mMotion);
    SetState_unk(6);
    if (count >= (int)m162C.size()) {
        m14D8 = m1628;
    } else {
        m14D8 = count;
    }
    ShowMessage_unk(0x11F);
    m1504 = 0;
    m1508 = 0;
    m15E8 = 0;
    m15EC = 0;
    m14F4 = 0;
}

// inferred: time scale of the render settings through a setter (registers of the blur copy; name invented)
static inline void SetTimeScale_unk(atn::RenderConfig* settings, float scale) {
    settings->m3A4 = scale;
}

// inferred: plays an effect at a position on the model with a scale (name invented)
inline void PlayEffectAt_unk(atn::EfpFile* efp, atn::Model* model, const atn::Vector3& pos, float scale) {
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    atn::EffectManager* mgr = lbl_8087F3C0;
    mgr->fn_8023A8B4(efp, model, 0, pos, lbl_807C7030, color, -1, -1, 1, scale);
}

// inferred: starts state 2 (dead): the death effect (big shade or not), the event camera on the head,
// half speed and the body turned to the camera
void Em301LShade::fn_802D57B8() {
    m14E8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    vf48();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    m58C = 2;
    fn_8016E970(3);
    ((atn::Model*)&mMotion)->fn_80097CCC(0, 0.0f);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x2E, 0.0f, 0, 0, 1, 0.1f);
    fn_80232B7C(this, 1000);
    if (m14D4 != 0) {
        PlayEffect2_unk(&m1614, (atn::Model*)&mMotion);
    } else {
        atn::Vector3 pos(0.0f, 13.0f * m540.x, 0.0f);
        PlayEffectAt_unk(&m1608, (atn::Model*)&mMotion, pos, m540.x);
    }
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80375184() != 0 && mType == 2) {
        lbl_8087F048->fn_801092C8(6, this, 0, 0);
    }
    fn_800EB7A0();
    m15E8 = 0;
    m15EC = 0;
    ShadeCamera_unk c;
    atn::Vector3 dir;
    c.mPos = *(atn::Vector3*)&m15BC;
    atn::Vector3 head = GetNodePos_unk(mMotion.GetNodeMtx_unk("head"));
    c.mTarget = head;
    c.mFov = 0.9599311f;
    c.mFlag = 0;
    SetCamera_unk(lbl_8087F430, c);
    lbl_8087F430->mCamera.fn_80389838(0x13);
    atn::RenderConfig* game = lbl_8087EFA8;
    MotionBlurParam_unk blur = game->m240;
    blur.mEnabled = 1;
    game->m240 = blur;
    SetTimeScale_unk(lbl_8087EFA8, 0.5f);
    lbl_8087F430->fn_80370320(0xD0, 1, 0);
    dir.Set_unk(c.mTarget.x - mPos.x, 0.0f, c.mTarget.z - mPos.z);
    atn::Vector3 rot = dir.ToRotationZ_unk();
    mRot.y = rot.y;
}

// inferred: reinforcement kind 0 seals the first party member of kind 2, kind 1 seals one to three
// random members (sets the status flag 0x100)
void Em301LShade::fn_802D5D18(int kind) {
    int done = 0;
    switch (m1510) {
    case 0:
        for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = NextChara_unk(c)) {
            if (fn_80219558(c->m50) == 2) {
                if ((c->mStatus.m0C & 0x40) != 0x40 && (c->mStatus.m0C & 0x100) != 0x100) {
                    c->mStatus.fn_8013310C(0x100, 0);
                    c->fn_80166D3C(1);
                    done = 1;
                }
                break;
            }
        }
        break;
    case 1: {
        FixedArray_unk<CharaTask*, 16> list;
        for (PlayerTask* c = static_cast<PlayerTask*>(FriendManager::sInstance->fn_8036554C()); c != 0; c = c->mNext) {
            if ((c->mStatus.m0C & 0x100) == 0x100 || (c->mStatus.m0C & 0x40) == 0x40) {
                continue;
            }
            if (ShadeFree_unk(c) && c->fn_8016E484()) {
                if (m14D4 == 0 || fn_80219558(c->m50) == 2 || c->mStatus.m224 > 1) {
                    list.PushBack_unk(c);
                }
            }
        }
        int count = rand() % 3 + 1;
        if (m14D4 != 0) {
            count = rand() % 100 < 60;
        }
        for (int i = 0; i < count; i++) {
            if (!list.empty()) {
                unsigned int index = ShadeRand_unk(list.size());
                list.mData[index]->mStatus.fn_8013310C(0x100, 0);
                list.mData[index]->fn_80166D3C(1);
                list.erase(&list[index]);
                done = 1;
            }
        }
        break;
    }
    }
    if (done && m1690.mGlobal >= 0) {
        fn_805A4A1C(&m1690, 1);
    }
}

// inferred: push_back of the targets, as in std/vector.h with other inline levels (registers and slots of the two
// copies inlined in fn_802D6004): the capacity is chosen as for pointers, the element is built by a helper and the
// fast path goes through the base (names invented)
static inline void MakeTarget_unk(ShadeTarget_unk* p, const ShadeTarget_unk& x) { new (p) ShadeTarget_unk(x); }
namespace std {
template <>
struct __vec_grow_sel_unk<ShadeTarget_unk> {
    static void __alloc_split_unk(vector<ShadeTarget_unk>& v, __vec_split_unk<ShadeTarget_unk>& buf, unsigned int n) {
        v.__alloc_split_unk(buf, n);
    }
};
template <>
inline void __vec_split_unk<ShadeTarget_unk>::__append_n_unk(unsigned int n, const ShadeTarget_unk& x) {
    ShadeTarget_unk* p = mStart + this->mData + this->mSize;
    for (; n != 0; n--, p++) {
        MakeTarget_unk(p, x);
        this->mSize++;
    }
}
template <>
inline void vector<ShadeTarget_unk>::__push_unk(size_type n, const ShadeTarget_unk& x) {
    __vec_imp_unk<ShadeTarget_unk>& base = *this;
    if (n < base.mCap) {
        base.__push_fast_unk(n, x);
        return;
    }
    __expand_by_cap_unk(1, this->mCap);
    __insert_realloc_unk(1, x);
}
}
// inferred: adds a target (one inline level more than a direct push_back, name invented)
static inline void AddTarget_unk(std::vector<ShadeTarget_unk>& list, const ShadeTarget_unk& t) { list.push_back(t); }

// inferred: holds the party members that can be absorbed (flag 0x100) and the bound reinforcements:
// fills m15AC with each character and the position of its "hips"; returns the number held
int Em301LShade::fn_802D6004() {
    ShadeTarget_unk t;
    m15AC.clear();
    for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
        if ((c->mStatus.m0C & 0x100) == 0x100) {
            t.mChara = c;
            atn::Vector3 hips = GetNodePos_unk(c->GetModel_unk()->GetNodeMtx_unk("hips"));
            t.m10 = hips;
            t.m04 = t.m10;
            AddTarget_unk(m15AC, t);
            c->fn_8016CAD0();
        }
    }
    for (unsigned int i = 0; i < m1644.size(); i++) {
        EnemyTask* e = m1644[i];
        if ((e->mStatus.m0C & 0x20) != 0x20 && e->mC58.mC0 != 0) {
            t.mChara = e;
            atn::Vector3 hips = GetNodePos_unk(e->GetModel_unk()->GetNodeMtx_unk("hips"));
            t.m10 = hips;
            t.m04 = t.m10;
            AddTarget_unk(m15AC, t);
            e->fn_8016CAD0();
        }
    }
    return m15AC.size();
}

// inferred: bit 25 of the flag word at 0x12A4 through an accessor (reloaded before it is cleared, as in
// gmk/ReinforcePoint.cpp; name invented)
static inline unsigned int IsFlag25_unk(const CharaTask* chara) {
    return chara->mFlag25;
}

// inferred: element of the reallocation buffer by index (names invented); in fn_802D67F8 the address of the
// start of the buffer is computed before the index (0x802D6A74), which the generic copies of std/vector.h do not
static inline EnemyTask*& BufAt_unk(std::__vec_split_unk<EnemyTask*>* b, unsigned int i) { return b->begin()[i]; }
template <>
inline void std::__vec_split_unk<EnemyTask*>::__append_copies_unk(unsigned int n, EnemyTask* const& x) {
    for (; n != 0; n--) {
        BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}
static inline gs::WarpPoint*& BufAt_unk(std::__vec_split_unk<gs::WarpPoint*>* b, unsigned int i) { return b->begin()[i]; }
template <>
inline void std::__vec_split_unk<gs::WarpPoint*>::__append_copies_unk(unsigned int n, gs::WarpPoint* const& x) {
    for (; n != 0; n--) {
        BufAt_unk(this, this->mSize) = x;
        this->mSize++;
    }
}
// inferred: as the generic one, with the size in bytes in a local (0x802D6AC4)
template <>
inline void std::__vec_split_unk<EnemyTask*>::__push_front_unk(EnemyTask** first, EnemyTask** last) {
    unsigned int bytes;
    unsigned int n = ((char*)last - (char*)first) / (int)sizeof(EnemyTask*);
    mStart -= n;
    bytes = n * sizeof(EnemyTask*);
    memcpy(this->mData + mStart, first, bytes);
    memset(first, 0, bytes);
    this->mSize += n;
}
// inferred: calls the reinforcements: two members of "reinforce_chara" (four the first time) appear at
// the "reinforce_point" places (names invented)
void Em301LShade::fn_802D67F8(int index) {
    if (index < 0 || 3 <= index) {
        return;
    }
    unsigned int n = 2;
    if (m1624 != 0) {
        m1624 = 0;
        n = 4;
    }
    ShadeEnemyList_unk enemies;
    enemies.clear();
    for (unsigned int i = 0; i < n; i++) {
        if (m1644.size() <= i) {
            break;
        }
        ShadeEnemyList_unk& l = enemies;
        l.push_back(m1644[i]);
    }
    ShadePlaceList_unk places;
    places.clear();
    for (unsigned int i = 0; i < n; i++) {
        if (m1638.size() <= i) {
            break;
        }
        places.push_back(m1638[i]);
    }
    for (unsigned int i = 0; i < enemies.size(); i++) {
        if (places.size() <= i) {
            break;
        }
        gs::WarpPoint* place = places[i];
        EnemyTask* e = enemies[i];
        lbl_8087F048->fn_80107850((atn::Model*)&e->mMotion);
        lbl_8087F048->fn_801077A8((atn::Model*)&e->mMotion, (atn::Model*)&e->mMotion);
        fn_80232B7C(e, 1000);
        PlayEffect_unk(&m1520, (atn::Model*)&e->mMotion);
        e->mFlag15 = 0;
        e->fn_80176ACC();
        e->fn_800D246C(0);
        if (IsFlag25_unk(e)) {
            e->mFlag25 = 0;
        }
        e->mStatus.fn_8012D8B8();
        e->m58C = 0;
        e->mC58.mC0 = 1;
        e->fn_8015495C(0, 1, 1, 1);
        e->mPos = place->mPos;
        e->mRot = atn::Vector3(0.0f, place->m14, 0.0f);
        e->fn_80145334();
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x127), m60->mName);
    lbl_8087F048->fn_80109828(text);
}

int Em301LShade::fn_802D7058() {
    for (unsigned int i = 0; i < m1644.size(); i++) {
        EnemyTask* enemy = m1644[i];
        if ((enemy->mStatus.m0C & 0x20) != 0x20 && enemy->mC58.mC0 == 1) {
            return 0;
        }
    }
    for (CharaTask* c = FriendManager::sInstance->fn_8036554C(); c != 0; c = NextChara_unk(c)) {
        if ((c->mStatus.m0C & 0x20) != 0x20 && (c->mStatus.m0C & 0x100) == 0x100) {
            return 0;
        }
    }
    return 1;
}

void Em301LShade::vf108() {}

void Em301LShade::vf104() {}

void Em301LShade::vf100(int state) {}

void Em301LShade::vfFC() {}
