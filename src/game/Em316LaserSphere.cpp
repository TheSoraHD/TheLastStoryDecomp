#include "game/GameConfig_unk.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "atn/RenderSetting_unk.h"
#include "game/Em316LaserSphere.h"
#include "atn/Csv.h"
#include "atn/Material_unk.h"
#include "game/CharaManager.h"
#include "game/EnemyManager.h"
#include "game/HitInfo_unk.h"
#include "game/PlayerTask.h"
#include "chr/ControlChant.h"
#include "math/Vec.h"
#include "atn/Segment_unk.h"
#include "game/HitUtil_unk.h"
#include "math/VecAssign_unk.h"
#include "chr/ControlBase.h"
#include "chr/ControlReflectLaser.h"
#include "game/BattleCharaTask.h"
#include "std/string.h"
#include "std/vector.h"
#include "std/string_members.h"
#include <boost/tokenizer.hpp>
#include "atn/ColliBase.h"
#include "game/BattleTask.h"

namespace std {
// inferred: insertion of one pointer (weak copy 0x8031ACC0): the steps of vector<T>::__insert_one_unk of std/vector.h. The
// capacity is read through a reference in the test and in the dead growth (r30, 0x8031ACE0), the address of the element
// is an iterator returned by value (addi r28, r28, 4 at 0x8031AD68) and the ranges are copied by their size in bytes
// (0x8031AF10). Names invented.
typedef vector<Em316LaserSphere*> LaserVector_unk;
struct LaserIter_unk {
    Em316LaserSphere* const* mPtr;
    LaserIter_unk(Em316LaserSphere* const* p) : mPtr(p) {}
    LaserIter_unk& operator++() {
        ++mPtr;
        return *this;
    }
};
inline LaserIter_unk __laser_iter_unk(Em316LaserSphere* const& x) {
    return LaserIter_unk(&x);
}
inline const unsigned int& __laser_cap_unk(const LaserVector_unk* v) {
    return v->mCap;
}
inline void __laser_recommend_unk(unsigned int cap, const unsigned int& n) {
    unsigned int max = (unsigned int)-1 / sizeof(void*);
    if (cap < max / 3) {
        cap += __vec_max_unk<unsigned int>((cap + 1) * 3 / 5, n);
    } else if (cap < max / 3 * 2) {
        cap += __vec_max_unk<unsigned int>((cap + 1) / 2, n);
    } else {
        cap = max;
    }
}
// inferred: a template so that its message goes to the file pool (as in std/vector.h)
template <class V>
bool __laser_expand_by_unk(V* v, unsigned int n) {
    const unsigned int& cap = __laser_cap_unk(v);
    if (n > (unsigned int)-1 / sizeof(void*) - cap) {
        __msl_error("vector length error");
    }
    __laser_recommend_unk(cap, n);
    return false;
}
inline Em316LaserSphere** __laser_copy_unk(Em316LaserSphere** first, Em316LaserSphere** last, Em316LaserSphere** dst) {
    unsigned int bytes = (last - first) * sizeof(void*);
    memmove(dst, first, bytes);
    return (Em316LaserSphere**)((char*)dst + bytes);
}
// inferred: defined at the end of the file, where the original has it
template <>
Em316LaserSphere** LaserVector_unk::__insert_one_unk(Em316LaserSphere** pos, Em316LaserSphere* const& x, const bool&);
} // namespace std


extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
extern "C" int atoi(const char* s);
extern "C" int rand();
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
// inferred: effect manager (class unknown), global instance at 0x8087F3C0
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
class BattleTask;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
// inferred: debug menu entries (as in game/CharaTask.cpp)
extern "C" int fn_800DC12C(const char* s); // inferred: string to int
// inferred: state (6, 0x8C) = the player reflecting the laser (chr::ControlReflectLaser); accessors of the
// character and its control (weak copies 0x80318F90, 0x80319998)
extern "C" inline chr::ControlBase* fn_80318F90(CharaTask* chara) {
    return chara->mControl.get();
}
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);

// inferred: sound effects of the sphere (laser, laser end, ?, death); name invented
static const char* const sSounds_unk[] = {"SE_EM601_006", "SE_EM601_002", "SE_EM601_006", "SE_EM601_004"};

// inferred: alpha range of the trail models (.sdata 0x8087DC48/0x8087DC4C); names invented
static float sOne_unk = 1.0f;
// inferred: the original keeps the zero in .sdata, which MWCC only does with explicit_zero_data (approved
// exception, only around the zero definition; without it the variable goes to .sbss).
#pragma push
#pragma explicit_zero_data on
static float sZero_unk = 0.0f;
#pragma pop
static int sFirstCount_unk = 1; // inferred: count of a new group of spheres (fn_803176D0)

// inferred: shared by all the spheres: set once the targets have been shared this frame (lbl_8087F3F4)
// and the last angle (lbl_8087F3F0); names invented
static float sAngle_unk = atn::DegToRad_unk(70.0f);
static int sShared_unk;

// inferred: translation of a matrix (name invented)
inline atn::Vector3 GetTrans_unk(const Mtx m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: linear interpolation with the offset added last (atn::Lerp_unk adds `a` first); name invented
inline atn::Vector3 LaserLerp_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

// inferred: the three components are zero (written with branches, not as a bool inline); name invented
inline int IsZero3_unk(const atn::Vector3& v) {
    int zero = 0;
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
        zero = 1;
    }
    return zero;
}

#include "math/Color4f_unk.h"
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);

// inferred: plays `efp` on `model` with default placement (as CoffinEffect_unk of game/Em315Coffin.cpp)
inline void LaserEffect_unk(atn::EfpFile* efp, atn::Model* model) {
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

inline void Em316LaserSphere::SetAppear_unk(const atn::Vector3& pos, const atn::Vector3& offset) {
    m14D8 = pos + offset;
    m14E4 = pos + offset;
    mPos = m14E4;
}

inline void Em316LaserSphere::SetState_unk(int state) {
    m14BC = 0;
    m14C0 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = state;
    fn_8016E970(3);
}

// inferred: the tests of fn_80316F74 (bits 3 and 9 of the status flags); name invented
// inferred: asserts of the debug build, empty in release: they only count for the inline budget (with them
// vf10 goes over it and calls fn_80316E38, fn_80316F74, fn_80316F9C... out of line, as the original)
#define SPHERE_ASSERT_UNK(x) ((void)0)
extern "C" inline int fn_80316F74(CharaStatus* status) {
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0); SPHERE_ASSERT_UNK(status != 0);
    return (status->m0C & 8) == 8 || (status->m0C & 0x200) == 0x200;
}

// NONMATCHING: the tokenizer loop (same open case as LastCocoonChrysalis, docs/inlining.md)
Em316LaserSphere::Em316LaserSphere(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B8(0), m14BC(0), m14C0(0), m14C4(0), m14C8(0), m14CC(1), m14D0(-1),
      m14D4(0), m14D8(0.0f, 0.0f, 0.0f), m14E4(0.0f, 0.0f, 0.0f), m14F0(0.25f), m14F4(0.0f, 0.0f, 0.0f),
      m1500(25.0f), m1520(0), m1524(0), m153C(0), m1540(0.0f, 0.0f, 0.0f), m155C(0.0f, 0.0f, 0.0f),
      m1568(0.0f, 0.0f, 0.0f), m1574(60), m1578(0), m15B4(0), m1C84(60), m1C88(15), m1C90(0), m1C94(0),
      m1C98(4), m1C9C(8) {
    std::string dir("database/chara/special/");
    std::string name("db_em601_00_00.csv");
    std::string params(info->m2C);
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    Tokenizer tok(params, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tok.begin(); it != tok.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        } else if (strncmp(it->c_str(), "target=", 7) == 0) {
            m14D0 = fn_800DC12C(it->c_str() + 7);
        }
    }
    std::string path = fn_8006AFF8(dir, name);
    m14B0.vf0C(path.c_str());
    m1550.LoadRequest("ef_uc066.efp");
    m1584.LoadRequest("ef_sk043c_01.eff");
    m1590.LoadRequest("ef_sk043a.efp");
    m159C.LoadRequest("ef_sk043g_01.eff");
    m15A8.LoadRequest("ef_sk043g_02.eff");
    for (int i = 0; i < 3; i++) {
        ((atn::Model*)&m1648[i])->fn_8008AD4C("em316_00_bs00.model", 0);
    }
    mFlag21 = 1;
}

int Em316LaserSphere::vf0C() {
    atn::ModelBase* models = m1648;
    for (int i = 0; i < 3; i++) {
        if (models[i].GetModel_unk()->fn_8008B140() != 0) {
            return 0;
        }
    }
    if (fn_8013655C() == 0 && m14B0.fn_80473F50() == 0 && m1550.IsLoading() == 0 &&
        m1584.IsLoading() == 0 && m1590.IsLoading() == 0 && m159C.IsLoading() == 0 &&
        m15A8.IsLoading() == 0) {
        atn::MindowsFolder* group = m1C8C.Load("Bit");
        group->fn_80087994("DebugDisp", &m1C90, 0, 0);
        group->fn_800874C8("LaserWait", &m1C84, 1, 10000, 1, 0, 0);
        group->fn_800874C8("MoveWait", &m1C88, 1, 10000, 1, 0, 0);
        group->fn_80087994("DebugLog", &m1C94, 0, 0);
        group->fn_8008771C("AppearMoveRate", &m14F0, 0.01f, 0.99f, 0.1f, 0, 0);
        group->fn_800874C8("ActionMode", &m58C, 1, 100, 1, 0, 0);
        group->fn_80087E9C("Pos", &mPos, 1.0f, 100.0f, 1.0f, 0, 0);
        if (m14B0.fn_80470580() != 0) {
            atn::Csv csv((const char*)m14B0.fn_80470580(), m14B0.fn_8047059C());
            do {
                const char* key = csv.fn_8005B9CC();
                if (strcmp(key, "LaserID") == 0) {
                    m157C = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "TackleID") == 0) {
                    m1580 = fn_80219E6C(atoi(csv.fn_8005B9CC()));
                } else if (strcmp(key, "MoveWait") == 0) {
                    m1C88 = atoi(csv.fn_8005B9CC());
                } else if (strcmp(key, "LaserWait") == 0) {
                    m1C84 = atoi(csv.fn_8005B9CC());
                }
            } while (csv.fn_8005BBF8());
        }
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC21D;
        mStatus.m18 |= 0x2880000;
        if (m14D0 <= 0) {
            m14D4 = lbl_8087F8A0->mHead;
        } else {
            m14D4 = lbl_8087F8A0->Find_unk(m14D0);
        }
        m54C |= 0x200;
        for (int i = 0; i < 3; i++) {
            atn::Model* model = models[i].GetModel_unk();
            model->fn_80094D88(3, 0, 0, 0, 0);
            float t = (float)(i + 1) / 4.0f;
            float a = sOne_unk + t * (sZero_unk - sOne_unk);
            atn::Model::Float4_unk color;
            color.m00 = 1.0f;
            color.m04 = 1.0f;
            color.m08 = 1.0f;
            color.m0C = a;
            model->mMtx.m38 = color;
            m1648[i].mFlags |= 0x10;
        }
        return 1;
    }
    return 0;
}

// inferred: matrix of a model (weak copy 0x80266154, first emitted by game/Em201ZanGurgFinal; as in
// gmk/Cannonball.cpp)
// inferred: largest of three values (as in game/Gun.cpp)
inline float LaserMax3_unk(const atn::Vector3& v) {
    float yz = v.y > v.z ? v.y : v.z;
    return v.x > yz ? v.x : (v.y > v.z ? v.y : v.z);
}
inline float LaserColumn_unk(const atn::Matrix3x4& m, int i) {
    atn::Vector3 v(m.m[0][i], m.m[1][i], m.m[2][i]);
    return PSVECMag(&v);
}
// inferred: sets the world matrix of a model and its largest scale axis (weak copy 0x80316E38, called by
// gmk/Cannonball.cpp and gmk/FlamingArrow.cpp; as SetMtx_unk of game/Gun.cpp)
extern "C" inline void fn_80316E38(atn::Model* model, const atn::Matrix3x4* mtx) {
    __MtxCopy(model->mMtx.m, mtx->m);
    float sz = LaserColumn_unk(*mtx, 2);
    float sy = LaserColumn_unk(*mtx, 1);
    float sx = LaserColumn_unk(*mtx, 0);
    atn::Vector3 s(sx, sy, sz);
    model->m54 = LaserMax3_unk(s);
}
// inferred: color of a material (weak copy 0x8000DD98 in Event/Puppeteer_CharaTask)
// inferred: color as four floats (as in game/Em315Coffin.cpp; constructor from GXColor: weak copy 0x8000DD14
// in Event/Puppeteer_CharaTask)
struct ColorF_unk {
    ColorF_unk() {}
    GXColor ToGX() const {
        GXColor c;
        c.r = (unsigned char)(255.0f * r);
        c.g = (unsigned char)(255.0f * g);
        c.b = (unsigned char)(255.0f * b);
        c.a = (unsigned char)(255.0f * a);
        return c;
    }
    float r, g, b, a;
};
extern "C" inline void fn_8000DD14(ColorF_unk* c, const GXColor* g) {
    c->r = g->r / 255.0f;
    c->g = g->g / 255.0f;
    c->b = g->b / 255.0f;
    c->a = g->a / 255.0f;
}
// inferred: sets the color of a material (weak copy 0x80316F9C)
inline float LaserMaxF_unk(float a, float b) {
    return a > b ? a : b;
}
inline float LaserMinF_unk(float a, float b) {
    return a < b ? a : b;
}

// NONMATCHING: 79.53% - over the inline budget as the original now (empty asserts in fn_80316F74), but the
// original calls GetModel_unk once and builds another boost::function. Before: it calls fn_80266154, fn_80316E38, fn_80316F74,
// fn_80316F9C, fn_80316FC0, fn_8000DD14, fn_8000DD98 and the boost::function constructor out of line, while
// here everything is inlined (state functions of the switch included); written to place its strings and
// floats in the pools
// logica revisada 2026-12-23
void Em316LaserSphere::vf10() {
    atn::ModelBase* models = m1648;
    for (int i = 2; i >= 0; i--) {
        atn::Matrix3x4* m;
        if (i == 0) {
            m = mMotion.fn_80266154();
        } else {
            m = (m1648[i - 1].GetModel_unk())->fn_80266154();
        }
        fn_80316E38(models[i].GetModel_unk(), m);
        models[i].GetModel_unk()->CalcMatrixStack(0, atn::ModelNodeCallback_unk(0));
    }
    fn_80317EA0();
    m14C0++;
    m1574--;
    m1520++;
    if (mC58.mC0 == 0 || m14B8 == 0) {
        fn_8016E970(3);
    } else {
        if (m14B8 != 0) {
            switch (m58C) {
            case 7:
            case 12:
                fn_80319384();
                break;
            case 2:
                vfEC();
                break;
            case 6:
                fn_803191FC();
                break;
            case 10:
                fn_803199A4();
                break;
            case 8:
                fn_80319578();
                break;
            case 9:
                fn_8031958C();
                break;
            case 11:
                fn_80318F9C();
                break;
            default:
                fn_80318F98();
                fn_80317EF8();
                break;
            }
        }
        if (m58C != 2 && m58C != 11 && m58C != 12) {
            fn_80318A30();
        }
        if (sShared_unk == 0) {
            fn_803176D0();
            sShared_unk = 1;
        }
        if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000) || mStatus.IsState_unk(0x1000000)) {
            Material_unk* material = mMotion.fn_80092954("em316_light");
            GXColor g = material->fn_8000DD98();
            ColorF_unk c;
            fn_8000DD14(&c, &g);
            c.r = LaserMaxF_unk(0.2f, c.r - 0.1f);
            c.g = LaserMaxF_unk(0.2f, c.g - 0.1f);
            c.b = LaserMaxF_unk(0.2f, c.b - 0.1f);
            GXColor out = c.ToGX();
            material->fn_80316F9C(&out);
        } else {
            Material_unk* material = mMotion.fn_80092954("em316_light");
            GXColor g = material->fn_8000DD98();
            ColorF_unk c;
            fn_8000DD14(&c, &g);
            c.r = LaserMinF_unk(0.6f, 0.1f + c.r);
            c.g = LaserMinF_unk(0.6f, 0.1f + c.g);
            c.b = LaserMinF_unk(0.6f, 0.1f + c.b);
            GXColor out = c.ToGX();
            material->fn_80316F9C(&out);
        }
        for (int i = 2; i >= 0; i--) {
            Material_unk* dst = models[i].GetModel_unk()->fn_80092954("em316_light");
            GXColor col = (mMotion.fn_80092954("em316_light"))->fn_8000DD98();
            dst->fn_80316F9C(&col);
        }
    }
    fn_80318720();
    fn_8014C540();
    fn_80145334();
    fn_80318594();
}

void Em316LaserSphere::vf14() {
    sShared_unk = 0;
    fn_80149A30();
    for (int i = 0; i < 3; i++) {
        atn::Vector3 d = GetTrans_unk(mMotion.mMtx.m) - GetTrans_unk(m1648[i].GetModel_unk()->mMtx.m);
        if (PSVECSquareMag(&d) > 25.0f) {
            m1648[i].GetModel_unk()->fn_8008CD60();
        }
    }
}

void Em316LaserSphere::vf3C(HitMsg_unk* msg, int) {
    msg->m10 *= 0.0f;
    fn_80151448(msg);
    vf40(msg);
}

// inferred: the sphere falls to the height of the target (name invented; stack order of vf40)
static inline void Fall_unk(Em316LaserSphere* s) {
    atn::Vector3 pos = s->fn_80318648(s->m14B8);
    s->m1510 = s->m1504 = s->mPos;
    if (s->m1510.y > pos.y) {
        s->m1510.y = pos.y;
    }
    s->m151C = 0.0f;
}

void Em316LaserSphere::vf40(HitMsg_unk* hit) {
    if ((mStatus.m0C & 0x20) == 0x20) {
        fn_8031A484();
        return;
    }
    HitInfo_unk* data = hit->mData;
    if (data != 0 && (data->m90.mFlags & 0x800000) == 0x800000) {
        SetState_unk(12);
        Fall_unk(this);
        return;
    }
    fn_80319C10();
}

// NONMATCHING: 99.80% - only the offset of "spine1" in @stringBase0 (strings of vf10 not written yet)
// NONMATCHING: 99.69% - stack layout: the original keeps the two sums of the inline at the bottom of the
// frame and the locals of the effect above the rotation; ~12 variants
// inferred: first half of vf80 (names invented): the position, then the rotation from the direction, with the
// stack slots of the original
static inline void Turn_unk(Em316LaserSphere* self, atn::Vector3 rot) {
    rot.fn_80139F60();
    self->mRot = rot;
}
static inline void Appear_unk(Em316LaserSphere* self, const atn::Vector3& pos, const atn::Vector3& offset) {
    int zero = 0;
    self->SetState_unk(6);
    self->m14D8 = pos + offset;
    self->m14E4 = pos + offset;
    self->mPos = self->m14E4;
    if (offset.x == 0.0f && offset.y == 0.0f && offset.z == 0.0f) {
        zero = 1;
    }
    if (!zero) {
        Turn_unk(self, offset);
    }
}

void Em316LaserSphere::vf80(const atn::Vector3& pos, const atn::Vector3& offset) {
    atn::Vector3 epos;
    atn::Vector3 erot;
    Color4f_unk color;
    Appear_unk(this, pos, offset);
    erot.x = 0.0f;
    erot.y = 0.0f;
    erot.z = 0.0f;
    epos.x = 0.0f;
    epos.y = 0.0f;
    epos.z = 0.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(&m1550, &mMotion, 0, epos, erot, color, -1, -1, 1, 1.0f);
    fn_800C31F4(sSounds_unk[0], 0, -1, 1.0f);
}

// inferred: target of a sphere for the sharing (the leader when mFlag28, else the default target); name invented
inline CharaTask* SharedTarget_unk(Em316LaserSphere* sphere) {
    CharaTask* leader = lbl_8087F8A0->mHead;
    if (leader->mFlag28) {
        return leader;
    }
    return sphere->m14D4;
}

// inferred: the character is active, free and not grappled (as IsTarget2_unk of game/Em201ZanGurgFinal.cpp)
inline bool SphereCanAct_unk(CharaTask* c) {
    bool free;
    bool active;
    bool r;
    r = false;
    active = false;
    free = false;
    if ((c->mFlags & 4) != 4 && (c->mFlags & 1) != 1) {
        free = true;
    }
    if (free && (c->mStatus.m0C & 0x20) != 0x20) {
        active = true;
    }
    if (active) {
        bool grappled = false;
        if (c->m55C == 6 && c->m560 == 28) {
            grappled = true;
        }
        if (!grappled) {
            r = true;
        }
    }
    return r;
}

// inferred: shares the targets between the laser spheres (called once per frame): sorts the active spheres
// by the id of their target and gives each one its index (m14C8) and the size of its group (m14CC)
// inferred: derived from std::vector: its destructor tests the vector once more (name invented)
struct SphereCounts_unk : public std::vector<int> {};
void Em316LaserSphere::fn_803176D0() {
    std::vector<Em316LaserSphere*> spheres;
    spheres.clear();
    for (EnemyTask* e = EnemyManager::sInstance->mHead; e != 0; e = e->mNext) {
        if (!SphereCanAct_unk(e)) {
            continue;
        }
        if (e->m146C != 45 && e->m146C != 49) {
            continue;
        }
        Em316LaserSphere* sphere = (Em316LaserSphere*)e;
        Em316LaserSphere** it;
        Em316LaserSphere* other;
        int key;
        Em316LaserSphere** end;
        CharaTask* leader;
        bool inserted;
        inserted = false;
        for (it = spheres.begin(), end = spheres.end(); it != end; ++it) {
            leader = lbl_8087F8A0->mHead;
            unsigned int shared = leader->mFlag28;
            CharaTask* a = shared ? leader : sphere->m14D4;
            key = a->m50;
            other = *it;
            CharaTask* b = shared ? leader : other->m14D4;
            if (b->m50 >= key) {
                spheres.insert(it, sphere);
                inserted = true;
                break;
            }
        }
        if (!inserted) {
            std::vector<Em316LaserSphere*>& l = spheres;
            l.push_back(sphere);
        }
    }
    int last = -1;
    int index = 0;
    SphereCounts_unk counts;
    for (unsigned int i = 0; i < spheres.size(); i++) {
        Em316LaserSphere* sphere = spheres[i];
        if (last != SharedTarget_unk(sphere)->m50) {
            sphere->m14C4 = 0;
            index = 0;
            sphere->m14C8 = 0;
            counts.push_back(sFirstCount_unk);
        } else {
            index++;
            counts[counts.size() - 1]++;
            sphere->m14C4 = 1;
            sphere->m14C8 = index;
        }
        last = SharedTarget_unk(sphere)->m50;
    }
    last = -1;
    int group = -1;
    for (unsigned int i = 0; i < spheres.size(); i++) {
        Em316LaserSphere* sphere = spheres[i];
        if (last != SharedTarget_unk(sphere)->m50) {
            group++;
            sphere->m14CC = counts[group];
        } else {
            sphere->m14CC = counts[group];
        }
        last = SharedTarget_unk(sphere)->m50;
    }
}

void Em316LaserSphere::fn_80317EA0() {
    CharaTask* leader = lbl_8087F8A0->mHead;
    if (leader->mFlag28) {
        mC58.mC8 = (int)mC58.mC4;
        m1454 = 0;
        m14B8 = leader;
        mC58.mC4 = leader;
    } else {
        m1454 = 1;
        m14B8 = mC58.mC4;
    }
    if (m14B8 == 0) {
        m14B8 = m14D4;
    }
}

// inferred: random value between `lo` and `hi` (name invented)
inline float LaserRand_unk(float lo, float hi) {
    return lo + (hi - lo) * ((float)rand() / 32767.0f);
}
// inferred: rotation matrix y, x, z (as ZesyaRotZYX_unk of game/Em101LittleZesya.cpp; name invented)
inline void LaserRotYXZ_unk(atn::Matrix3x4* p, const atn::Vector3& rot) {
    p->SetIdentity();
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(*p, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(*p, 'x', rot.x);
    }
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(*p, 'z', rot.z);
    }
}

// inferred: same from three angles (name invented)
inline void LaserRotAngles_unk(atn::Matrix3x4* p, float x, float y, float z) {
    LaserRotYXZ_unk(p, atn::Vector3(x, y, z));
}
// inferred: random place around `t` at m1500 (zero without a target); name invented
inline atn::Vector3 LaserMovePlace_unk(Em316LaserSphere* self, CharaTask* t) {
    if (t == 0) {
        return lbl_807C7030;
    }
    atn::Vector3 center = self->fn_80318648(t);
    atn::Vector3 ofs(0.0f, 0.0f, self->m1500 * LaserRand_unk(1.0f, 1.2f));
    float roll = 0.0f;
    float yaw = LaserRand_unk(0.0f, 6.2831855f);
    float pitch = LaserRand_unk(0.0f, -0.7853982f);
    atn::Matrix3x4 m;
    LaserRotAngles_unk(&m, pitch, yaw, roll);
    PSMTXMultVec(m.m, &ofs, &ofs);
    return center + ofs;
}

// inferred: state 1: fires when the attack wait (m1574) is over (state 8), otherwise after a random wait moves to
// a random place around the target (state 7)
// NONMATCHING: 90.8% - the original keeps the zero and the random yaw in f31/f30 and one more saved GPR (the
// MoveWait read twice); 4 variants
// inferred: bodies of fn_80317EF8 (names invented; their stack slots are those of inlines)
static inline void StartMove_unk(Em316LaserSphere* self) {
    self->SetState_unk(7);
    self->fn_80318648(self->m14B8);
    self->m1504 = self->mPos;
    self->m1510 = LaserMovePlace_unk(self, self->m14B8);
    self->m151C = 0.0f;
    fn_800C344C(sSounds_unk[2], &self->mPos, 0, -1, 1.0f);
}
static inline void Fire_unk(Em316LaserSphere* self) {
    self->SetState_unk(8);
    fn_80232B7C(self, 0x3E8);
    LaserEffect_unk(&self->m1590, &self->mMotion);
}
void Em316LaserSphere::fn_80317EF8() {
    CharaTask* target = m14B8;
    if (target == 0) {
        return;
    }
    atn::Vector3 spine = fn_80318648(target);
    PSVECMag(&(mPos - spine));
    if (m1574 < 0) {
        Fire_unk(this);
        return;
    }
    int wait = m1C88;
    wait += rand() % m1C88;
    if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
        wait *= 3;
    }
    if (m1520 > wait) {
        StartMove_unk(this);
    }
}

// inferred: sets the segment and radius of a capsule (as in Em204BigMulue; name invented)
static inline void SetCapsule_unk(atn::ColliCapsule& c, const atn::Vector3& a, const atn::Vector3& b, float r) {
    c.m3C = a;
    c.m48 = b;
    c.m54 = r;
}

// inferred: bottom declared first and copied from top; the capsule set through SetCapsule_unk
void Em316LaserSphere::fn_80318594() {
    m620 = m5B0;
    m614 = mPos + m5A4;
    m614.y += m620;
    atn::Vector3 bottom;
    atn::Vector3 top(mPos);
    bottom = top;
    top.y += 0.1f;
    SetCapsule_unk(mColli, bottom, top, m620);
}

atn::Vector3 Em316LaserSphere::fn_80318648(CharaTask* chara) {
    MtxPtr m = chara->GetModel_unk()->GetNodeMtx_unk("spine1");
    atn::Vector3 pos(0.0f, 0.0f, 0.0f);
    if (m != 0) {
        pos = ((atn::Matrix3x4*)m)->GetTrans_unk();
    } else {
        pos = chara->mPos;
        pos.y += 10.0f;
    }
    return pos;
}

// inferred: turns towards "spine1" of the target. Nobody reads `zero`: the original keeps its three dead stores of 0.0f
// (0x8031876C at 0x98, 0x8031877C at 0xC and 0x80318784 at 0x1C of the stack) and its frame of 0x150 bytes
// logica revisada 2026-12-23
void Em316LaserSphere::fn_80318720() {
    CharaTask* target = m14B8;
    if (target != 0) {
        atn::Vector3 zero(0.0f, 0.0f, 0.0f);
        atn::Vector3 pos = fn_80318648(target);
        atn::Vector3 d = pos - mPos;
        PSVECNormalize(&d, &d);
        mRot = d.ToRotation_unk();
    }
}

CharaTask* Em316LaserSphere::fn_80318A30() {
    for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = p->mNext) {
        if (fn_80318AA4(p) != 0) {
            fn_8031A670(p);
            return p;
        }
    }
    return 0;
}

// inferred: the magic `data` of `chara` targets `target` (bullet manager); returns < 0 when not (as in
// game/Em403WarLion.cpp)
extern "C" int fn_80051BC4(const Segment_unk* a, const atn::ColliCapsuleShape_unk* b);

// inferred: `chara` aims at the sphere: the magic it holds (state 6/30) once fired, its magic or skill, or the
// line of its aimed shot crosses the capsule of the sphere
static inline unsigned int IsFlag31_unk(const CharaTask* c) {
    return c->mFlag31;
}
static inline unsigned int IsFlag6_unk(const CharaTask* c) {
    return c->mFlag6;
}

int Em316LaserSphere::fn_80318AA4(CharaTask* chara) {
    if (chara->IsActive_unk()) {
        if (chara->m55C == 6 && chara->m560 == 30) {
            chr::ControlMagic* magic = static_cast<chr::ControlMagic*>(fn_80318F90(chara)); // inferred: state 6/30
            if (chara->mC58.mC4 == this && magic->m1D != 0) {
                Segment_unk line;
                line.mStart = chara->mPos;
                line.mStart.y += 20.0f;
                atn::VecAssign_unk(line.mEnd, line.mStart + magic->vf18() * 200.0f);
                if (fn_80051BC4(&line, (atn::ColliCapsuleShape_unk*)&mColli.m3C)) {
                    return 1;
                }
            }
        } else if (chara->vf78() != 0 || chara->fn_80158CA4() != 0) {
            if (chara->m55C == 6 && chara->m560 == 30) {
                if (chara->mC58.mC4 == this) {
                    return 1;
                }
            } else {
                if (lbl_8087F048->fn_800FBA9C(chara, this, chara->fn_80339F6C(), -1, 0.0f) >= 0) {
                    return 1;
                }
                const float& rot = chara->fn_80158E1C().ToRotation_unk().y;
                if (lbl_8087F048->fn_800FBA9C(chara, this, chara->fn_80339F6C(), -1,
                                atn::WrapAngle_unk(rot - chara->mRot.y)) >= 0) {
                    return 1;
                }
            }
        } else if (IsFlag6_unk(chara) || (IsFlag31_unk(chara) && chara->mC48 != 0)) {
            atn::Vector3 from;
            atn::Vector3 dir;
            ((BattleCharaTask*)chara)->fn_800E932C(&from, &dir, 1);
            Segment_unk line;
            line.mStart = from;
            atn::VecAssign_unk(line.mEnd, from + dir * 200.0f);
            if (fn_80051BC4(&line, (atn::ColliCapsuleShape_unk*)&mColli.m3C)) {
                return 1;
            }
        }
    }
    return 0;
}

void Em316LaserSphere::fn_80318F98() {}

void Em316LaserSphere::fn_80318F9C() {
    if (m14C0 > 90) {
        fn_80319C10();
        int wait = m1C84;
        m1574 = wait + rand() % wait;
        if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
            m1574 *= 2;
        }
    }
}

struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;

void Em316LaserSphere::vfEC() {
    if (m14C0 >= 30) {
        lbl_8087F3C0->fn_80239DAC(this, 1001, 0);
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        mFlag15 = 1;
        fn_801765D8();
    } else {
        atn::ColliResult_unk result;
        Sphere_unk sphere = fn_80176548(mPos);
        unsigned int mask = 0x80000000;
        mask |= 0x80;
        int hit = lbl_8087EE98->fn_8004D388(&result, &sphere.mCenter, &m1540, mask, &mColli, 0, sphere.mRadius);
        m1540.y += m154C;
        if (hit != 0) {
            m1540 *= -0.3f;
            if (mPos.y < result.m10.y) {
                mPos.y = result.m10.y;
                if (atn::Abs_unk(m1540.y) < 0.5f) {
                    atn::VecAssign_unk(m1540, lbl_807C7030);
                }
            }
        }
    }
    mPos += m1540;
}

void Em316LaserSphere::fn_803191FC() {
    if (m14C0 >= 20) {
        mPos = m14E4;
        m1578 = 0;
        int wait = m1C84;
        m1574 = wait + rand() % wait;
        if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
            m1574 *= 2;
        }
        fn_80319C10();
    } else {
        mPos = LaserLerp_unk(mPos, m14E4, m14F0);
    }
}

// inferred: position between m1504 and m1510 (name invented)
static inline void StepTo_unk(Em316LaserSphere* self, float t) {
    self->mPos = LaserLerp_unk(self->m1504, self->m1510, t);
}

void Em316LaserSphere::fn_80319384() {
    float rate = 0.34f;
    if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
        rate *= 0.1f;
    }
    if (mStatus.IsState_unk(0x1000000)) {
        rate *= 0.01f;
    }
    float frame = lbl_8087EFA8->m3A4;
    m151C += rate * frame;
    float t = m151C < 1.0f ? m151C : 1.0f;
    StepTo_unk(this, t);
    if (IsMoveDone_unk()) {
        if (m58C == 12) {
            SetState_unk(11);
            lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
        } else {
            fn_80319C10();
        }
        m1520 = 0;
    }
}

void Em316LaserSphere::fn_80319578() {
    if (m14C0 > 5) {
        fn_80319C90();
    }
}

// inferred: state and sub-state of a character (weak copies 0x80267B20/0x80267B28 of another file, as in
// game/GameUI.cpp)
// inferred: asserts of the debug build, empty in release: with them fn_8031958C goes over the inline budget
// and calls everything out of line as the original (see SPHERE_ASSERT_UNK)
#define SPHERE_ASSERT10_UNK(x)                                                                                 \
    SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); \
    SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x); SPHERE_ASSERT_UNK(x)
#define SPHERE_ASSERT100_UNK(x)                                                                                \
    SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x);              \
    SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x);              \
    SPHERE_ASSERT10_UNK(x); SPHERE_ASSERT10_UNK(x)
extern "C" inline int fn_80267B20(CharaTask* chara) {
    SPHERE_ASSERT100_UNK(chara != 0);
    SPHERE_ASSERT100_UNK(chara != 0);
    SPHERE_ASSERT100_UNK(chara != 0);
    return chara->m55C;
}
extern "C" inline int fn_80267B28(CharaTask* chara) {
    return chara->m560;
}
// inferred: weak copies 0x800F7FA0 and 0x800F7FA8 of another file (as in game/Em203GreaterDaemon.cpp)
extern "C" inline atn::EffectManager* fn_800F7FA0() {
    return lbl_8087F3C0;
}
extern "C" inline void fn_800F7FA8(atn::EffectManager* mgr, void* owner, int arg) {
    fn_80232B7C(owner, arg);
}
// inferred: bullet manager and collision world (weak copies 0x8013A194/0x801404F8 of another file)
inline BattleTask* fn_8013A194() {
    return lbl_8087F048;
}
inline ColliManager_unk* fn_801404F8() {
    return lbl_8087EE98;
}
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
// inferred: translation matrix by value, rotation and scale (weak copies of another file, as in
// game/BattleTask.cpp; by reference here: with the pointer of game/TransMtx_unk.h the sums would be addresses of
// temporaries, warning 10142, permuta-20261207)
extern "C" inline atn::Matrix3x4 fn_800F80A8(const atn::Vector3& pos) {
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, pos.x, pos.y, pos.z);
    return m;
}
extern "C" inline void fn_800F80B8(MtxPtr mtx, const atn::Vector3* rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    MakeRotZYX_unk(p, *rot);
    PSMTXConcat(mtx, p->m, t.m);
    *(atn::Matrix3x4*)mtx = t;
}
extern "C" inline void fn_800F8290(MtxPtr mtx, float x, float y, float z) {
    atn::Vector3 v(x, y, z);
    Mtx s;
    PSMTXScale(s, v.x, v.y, v.z);
    Mtx t;
    PSMTXConcat(mtx, s, t);
    __MtxCopy(mtx, t);
}

// inferred: state 9 (tackle): the laser follows the caught character (or goes straight until it hits a wall)
// for 90 frames; over the inline budget, every inline is called out of line as in the original
void Em316LaserSphere::fn_8031958C() {
    if (m14C0 > 90) {
        fn_80319C10();
        if (fn_80267B20(m15B4) == 6 && fn_80267B28(m15B4) == 0x8C) {
            (static_cast<chr::ControlReflectLaser*>(fn_80318F90(m15B4)))->fn_80319998();
            m15B4 = 0;
        }
        (fn_800F7FA0())->fn_80239DAC(this, 1000, 1);
        (fn_800F7FA0())->fn_80239DAC(this, 1001, 1);
        return;
    }
    atn::Vector3 target;
    if (fn_80267B20(m15B4) == 6 && fn_80267B28(m15B4) == 0x8C) {
        target = *m15B4->fn_8013C38C();
        target.y += 13.0f;
        target += m15B4->fn_8014052C() * 4.0f;
        m155C = target - (mPos + m155C * m5B0);
        float len = m155C.Length_unk() / 50.0f;
        m155C.Normalize_unk();
        atn::Vector3 rot = m155C.ToRotation_unk();
        m15B8 = fn_800F80A8(mPos + m155C * m5B0);
        fn_800F80B8(m15B8.m, &rot);
        m15E8 = m15B8;
        fn_800F8290(m15B8.m, 1.0f, 1.0f, len);
    } else {
        m14C0 = m14C0 < 60 ? 60 : m14C0;
        if (m14C0 % 10 == 0) {
            fn_8013A194()->fn_800F8574(this, m157C, &mPos, &m155C, 0, 0, 0, 0.0f, 1.0f);
        }
        atn::ColliResult_unk result;
        atn::Vector3 from(mPos);
        atn::Vector3 to = from + m155C * 1000.0f;
        if ((fn_801404F8())->fn_8004ED34(&result, &from, &to, 0x80000004, 0, 0) != 0) {
            target = result.m04;
        } else {
            target = to;
        }
    }
    m155C = target - (mPos + m155C * m5B0);
    float len = m155C.Length_unk() / 50.0f;
    m155C.Normalize_unk();
    atn::Vector3 rot = m155C.ToRotation_unk();
    m15B8 = fn_800F80A8(mPos + m155C * m5B0);
    fn_800F80B8(m15B8.m, &rot);
    m15E8 = m15B8;
    fn_800F8290(m15B8.m, 1.0f, 1.0f, len);
    m1618 = fn_800F80A8(target);
    if ((fn_800F7FA0())->fn_80239D58(this, 1001) == 0) {
        fn_800F7FA8(fn_800F7FA0(), this, 1001);
        (fn_800F7FA0())->fn_8023A680(&m1584, -1, 5, &m1618, 0, 0, 0, 0, -1, 1, 1.0f);
    }
}

void Em316LaserSphere::fn_803199A4() {
    if (atn::Abs_unk(m1534 - m1538) <= 0.01f) {
        fn_80319C10();
        return;
    }
    float rate = 0.35f;
    if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
        rate *= 0.1f;
    }
    if (mStatus.IsState_unk(0x1000000)) {
        rate *= 0.01f;
    }
    m1534 = rate * (m1538 - m1534) + m1534;
    atn::Vector3 v(m1528);
    atn::Matrix3x4 rot;
    rot.SetRotationY_unk(m1534);
    PSMTXMultVec(rot.m, &v, &v);
    mPos = fn_80318648(m14B8) + v * 25.0f;
}

void Em316LaserSphere::fn_80319C10() {
    SetState_unk(0);
    lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
    lbl_8087F3C0->fn_80239DAC(this, 1001, 1);
}

// inferred: fires the laser at the target (state 9): the beam goes from the edge of the sphere to "spine1" of the
// target, its matrix is translated, rotated along the beam and scaled to its length (in 50 units)
void Em316LaserSphere::fn_80319C90() {
    int wait = m1C84;
    m1574 = wait + rand() % wait;
    if (fn_80316F74(&mStatus) || mStatus.IsState_unk(0x800000)) {
        m1574 *= 2;
    }
    lbl_8087F3C0->fn_80239DAC(this, 0x3E8, 1);
    SetState_unk(9);
    m1568 = mPos;
    atn::Vector3 spine = fn_80318648(m14B8);
    m155C = spine - mPos;
    PSVECNormalize(&m155C, &m155C);
    m1578 = 0;
    m15B4 = m14B8;
    m155C = spine - (mPos + m155C * m5B0);
    float len = PSVECMag(&m155C) / 50.0f;
    PSVECNormalize(&m155C, &m155C);
    atn::Vector3 rot = m155C.ToRotation_unk();
    m15B8 = fn_800F80A8(mPos + m155C * m5B0);
    fn_800F80B8(m15B8.m, &rot);
    m15E8 = m15B8;
    fn_800F8290(m15B8.m, 1.0f, 1.0f, len);
    fn_80232B7C(this, 0x3E8);
    lbl_8087F3C0->fn_8023A680(&m159C, -1, 5, &m15B8, 0, 0, 0, 0, -1, 1, 1.0f);
    lbl_8087F3C0->fn_8023A680(&m15A8, -1, 5, &m15E8, 0, 0, 0, 0, -1, 1, 1.0f);
}

extern "C" GameConfig_unk* lbl_8087F0A8;

void Em316LaserSphere::fn_8031A484() {
    int zero = 0;
    SetState_unk(2);
    lbl_8087F3C0->fn_80239DAC(this, 1000, 1);
    lbl_8087F3C0->fn_80239DAC(this, 1001, 1);
    fn_800C344C(sSounds_unk[3], &mPos, 0, -1, 1.0f);
    if (m6B8.x == 0.0f && m6B8.y == 0.0f && m6B8.z == 0.0f) {
        zero = 1;
    }
    if (!zero) {
        atn::VecAssign_unk(m1540, m6B8.GetNormalize() * 2.0f);
        m1540.y *= 0.5f;
        if (m1540.y > 0.0f) {
            m1540.y = 0.0f;
        }
    }
    int fps = lbl_8087F0A8->m030;
    float g = -98.1f / (float)(fps * fps);
    float dt = lbl_8087EFA8->m3A4;
    m154C = 1.5f * (g * dt);
    CharaTask* caught = m15B4;
    if (caught != 0 && caught->m55C == 6 && caught->m560 == 0x8C) {
        (static_cast<chr::ControlReflectLaser*>(fn_80318F90(caught)))->fn_80319998();
        m15B4 = 0;
    }
    fn_800EB7A0();
}

// inferred: release-mode assertions of the engine: they only count for the inline budget (docs/inlining.md R5:
// DodgeSide_unk is over it, so it calls fn_80318648 and ToRotation_unk while fn_8031A670 inlines fn_80318648)
#define DODGE_ASSERT_UNK DodgeAssert_unk(); DodgeAssert_unk(); DodgeAssert_unk(); DodgeAssert_unk(); DodgeAssert_unk(); DodgeAssert_unk()
static inline void DodgeAssert_unk() {
    ((void)0);
    ((void)0);
    ((void)0);
}
// inferred: side of the dodge: away from the aim of the character that attacks (m1524); name invented
static inline int DodgeSide_unk(Em316LaserSphere* self) {
    CharaTask* attacker = self->m1524;
    atn::Vector3 spine = self->fn_80318648(self->m14B8);
    atn::Vector3 back;
    back = self->mPos - spine;
    PSVECNormalize(&back, &back);
    DODGE_ASSERT_UNK;
    DODGE_ASSERT_UNK;
    DODGE_ASSERT_UNK;
    int side;
    if (attacker == self->m14B8) {
        atn::Vector3 front = attacker->fn_80158E1C();
        float aim = atn::WrapAngle_unk(front.ToRotation_unk().y);
        float rot = atn::WrapAngle_unk(back.ToRotation_unk().y);
        side = atn::WrapAngle_unk(aim - rot) > 0.0f ? -1 : 1;
    } else {
        atn::Vector3 d;
        d = self->fn_80318648(self->m1524) - self->mPos;
        PSVECNormalize(&d, &d);
        float aim = atn::WrapAngle_unk(d.ToRotation_unk().y);
        atn::Vector3 e;
        e = spine - self->mPos;
        PSVECNormalize(&e, &e);
        float rot = atn::WrapAngle_unk(e.ToRotation_unk().y);
        side = atn::WrapAngle_unk(aim - rot) > 0.0f ? 1 : -1;
    }
    return side;
}

// inferred: dodges the attack of `chara` (state 10, then 7): turns the line from the target by sAngle_unk to the
// side away from the aim of `chara` and moves there
// logica revisada 2026-12-23
void Em316LaserSphere::fn_8031A670(CharaTask* chara) {
    SetState_unk(10);
    lbl_8087F3C0->fn_80239DAC(this, 0x3E8, 1);
    lbl_8087F3C0->fn_80239DAC(this, 0x3E9, 1);
    m1524 = chara;
    m1534 = 0.0f;
    atn::Vector3 dir;
    atn::Vector3 line;
    line = mPos - fn_80318648(m14B8);
    PSVECNormalize(&line, &line);
    m1528 = line;
    m1538 = sAngle_unk * (float)DodgeSide_unk(this);
    dir = m1528;
    Mtx m;
    PSMTXRotRad(m, 'y', m1538);
    PSMTXMultVec(m, &dir, &dir);
    m1504 = mPos;
    atn::VecAssign_unk(m1510, fn_80318648(m14B8) + dir * 25.0f);
    m151C = 0.0f;
    m58C = 7;
}

int Em316LaserSphere::vfE4() {
    return m58C == 8;
}

namespace std {
template <>
Em316LaserSphere** LaserVector_unk::__insert_one_unk(Em316LaserSphere** pos, Em316LaserSphere* const& x,
                                                     const bool&) {
    if (this->mSize < __laser_cap_unk(this) || __laser_expand_by_unk(this, 1)) {
        Em316LaserSphere** last = this->mData + this->mSize;
        LaserIter_unk it = __laser_iter_unk(x);
        if (pos <= it.mPtr && it.mPtr < last) {
            ++it;
        }
        this->mSize++;
        {
            unsigned int n = last - pos;
            Em316LaserSphere** result = last + 1;
            result -= n;
            memmove(result, pos, n * sizeof(void*));
        }
        *pos = *it.mPtr;
    } else {
        Em316LaserSphere** old = this->mData;
        size_type idx = pos - old;
        size_type cap = __grow_cap_unk(1);
        Em316LaserSphere** p = __vec_alloc_sel_unk<Em316LaserSphere*>::alloc(cap);
        this->mData = p;
        this->mCap = cap;
        p[idx] = x;
        if (old != 0) {
            Em316LaserSphere** dst = __laser_copy_unk(old, old + idx, this->mData);
            __laser_copy_unk(old + idx, old + this->mSize, dst + 1);
            ::operator delete(old);
        }
        this->mSize++;
        pos = this->mData + idx;
    }
    return pos;
}
} // namespace std
