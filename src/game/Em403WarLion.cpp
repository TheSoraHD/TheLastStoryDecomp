#include "atn/MotionBuffer.h"
#include "atn/LH_Motion.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "game/PlayerManager.h"
#include "atn/RenderSetting_unk.h"
#include "game/GameConfig_unk.h"
#include "game/SkillEffectManager.h"
#include "game/Em403WarLion.h"
#include "Event/PathSpline.h"
#include "atn/LoadHandle.h"
#include "chr/ControlBase.h"
#include "chr/ControlStickByQuark.h"
#include "atn/Memory.h"
#include "game/FriendManager.h"
#include "game/GimmickCommon.h"
#include "game/GimmickManager.h"
#include "gmk/Lemon.h"
#include "math/Vec.h"
#include "macros.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "game/BattleTask.h"
#include "game/GameTask.h"
#include "math/VecAssign_unk.h"
#include "std/vector_vec3_unk.h"
#include "game/GameSceneFind_unk.h"

// inferred: circuit of the war lion around the arena: place id and two flags (names invented)
struct WarLionPlace_unk {
    int mPlace;
    int m04; // inferred: running point (skipped by fn_8032C3CC when 0)
    int m08;
};
extern "C" const WarLionPlace_unk lbl_80749B00[10] = {
    {0x258, 0, 0}, {0x25D, 0, 0}, {0x259, 1, 0}, {0x261, 0, 1}, {0x25A, 1, 0},
    {0x260, 0, 1}, {0x25B, 1, 0}, {0x25F, 0, 1}, {0x25C, 1, 0}, {0x25E, 0, 1},
};

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" GameConfig_unk* lbl_8087F0A8;
// inferred: weak getter 0x8013C504 of game/CharaTask.cpp, inlined here where the budget allows
inline GameScene* GameTask::fn_8013C504() {
    return m10D8;
}
extern "C" GameTask* lbl_8087F430;
// inferred: field accessor (weak copy 0x80121F00, as in game/EnemyJill.cpp)
extern "C" inline GameTask* fn_80121F00() {
    return lbl_8087F430;
}
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
extern "C" double sin(double x);
extern "C" double cos(double x);
// inferred: length of a motion, 30 frames when it is missing (as in game/CharaTask.cpp); name invented
static inline float GetMotionLength_unk(atn::Model* model, int id) {
    atn::LH_Motion* motion = model->fn_80097D40(id);
    float length = motion != 0 ? motion->fn_800A08D4() : 30.0f;
    if (length == 0.0f) {
        length = 1.0f;
    }
    return length;
}
static inline float Clamp01_unk(float x) {
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    return x;
}
extern "C" HitInfo_unk* fn_80219E6C(int id);
// inferred: effect manager (class unknown), global instance at 0x8087F3C0
namespace atn {
class EffectManager;
}
#include "math/Color4f_unk.h"
#include "atn/Copy_unk.h"
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
// inferred: collision world and its ray tests (as in gmk/Cannonball.cpp)
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
ColliManager_unk* fn_801404F8();

// inferred: plays an effect on the model (name invented, as in game/Em002Skelton.cpp)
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

// inferred: starts the state `state` (inlined in every state change; name invented)
inline void Em403WarLion::SetState_unk(int state) {
    m14C4 = 0;
    m14C8 = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m58C = state;
    fn_8016E970(3);
}

Em403WarLion::Em403WarLion(atn::Task* parent, void* data)
    : EnemyTask(parent, data), m14B0(0.0f), m14B4(0.0f), m14B8(0.0f), m14BC(0), m14C0(0), m14C4(0), m14C8(0),
      m14CC(0), m14D0(0), m14D4(0), m14DC(0.0f, 0.0f, 0.0f), m14E8(0.0f, 0.0f, 0.0f), m14F4(0), m1598(0),
      m15CC(0), m15D0(0), m15D4(0), m15D8(0), m15DC(0), m15E0(0), m15E4(0), m15E8(0), m15EC(0), m15F0(0),
      m15F4(0) {
    mFlag22 = 1;
    m1608.mRes = 0;
    m160C = 0;
    mStatus.mParamB.m9C |= 0x10;
    m1524.Reset_unk();
    m15FC.LoadRequest("/effect/ef_bs001a.efp");
    m14A8 |= 0x80000000;
}

Em403WarLion::~Em403WarLion() {}

// inferred: node callbacks of the model (as in game/CharaTask.cpp and game/CharaFaceControl.cpp)
typedef boost::function<void(atn::Matrix3x4*, const atn::NodeChunk&, const atn::ModelNodeCallbackContext&),
                        std::allocator<boost::function_base> >
    NodeCallback_unk;
extern "C" void fn_800F29D0(atn::Model* model, NodeCallback_unk callback);
// inferred: sets the node pose callback (game/Em401_01_WhiteLeoPard.cpp, not decompiled)
extern "C" void fn_8031F2A4(atn::Model* model, boost::function<void(atn::MotionBuffer*, int)> callback);

int Em403WarLion::vf0C() {
    int result = 1;
    if (fn_8013655C() != 0) {
        result = 0;
    }
    if (m1438 != 0 && (m1438->mFlags & 2) != 2) {
        result = 0;
    }
    if (m15FC.IsLoading() != 0) {
        result = 0;
    }
    if (result != 0) {
    mStatus.m18 |= 0x1C0;
    mStatus.m18 |= 0x10000;
    mStatus.m18 |= 0x8219;
    mStatus.m18 |= 0x2800000;
    m56C = 0.125f;
    m500 = 0.8f;
    m508 = 1.0f;
    fn_800F29D0(&mMotion, boost::bind(&Em403WarLion::fn_803258D4, this, _1, _2));
    mMotion.fn_80091CFC("neck");
    mMotion.fn_80091CFC("waist");
    fn_8031F2A4(&mMotion, boost::bind(&Em403WarLion::fn_803256F8, this, _1, _2));
    atn::Vector3 limit(0.7853982f, 0.62831855f, 0.0f);
    mLook.mLimit = limit;
    if (m1438 != 0) {
        m1438->fn_800D246C(0);
        m1438->mFlags |= 4;
    }
    return 1;
    }
    return 0;
}

// inferred: setter of the state (weak copy 0x802657FC of game/Em201ZanGurgFinal.cpp)
extern "C" void fn_802657FC(CharaTask* chara, int state);
// inferred: next character of a manager list (weak copy 0x802A4094)
extern "C" CharaTask* fn_802A4094(CharaTask* chara);
// inferred: model matrix (weak copy 0x80266154)
extern "C" float fn_80011220(float x); // inferred: fabs (weak copy of another helper)
BattleTask* fn_8013A194();

// inferred: singleton accessor (weak copy, also called by game/GameUI.cpp)
extern "C" inline FriendManager* fn_80323C2C() {
    return FriendManager::sInstance;
}

// inferred: atn::DegToRad_unk called out of line by vf10 (over the inline budget); the original links the
// copy of another unit (0x801125F8), so its constant is not in this pool. Declared with its mangled name
extern "C" float DegToRad_unk__3atnFf(float deg);
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
// inferred: Matrix3x4 assignment out of line (weak copy of atn/Model.cpp, 0x8008CD1C)
extern "C" int rand();
// inferred: translation matrix by value (name invented)
inline atn::Matrix3x4 TransMtx_unk(float x, float y, float z) {
    atn::Matrix3x4 m;
    atn::Vector3 v;
    v.Set_unk(x, y, z);
    PSMTXTrans(m.m, v.x, v.y, v.z);
    return m;
}


// inferred: debug menu of the enemy; removed by the linker, only its strings are left in the pool (after
// "waist"), as Em201ZanGurg::fn_DebugMenu_unk. The member is a guess.
void Em403WarLion::fn_DebugMenu_unk() {
    atn::MindowsFolder* group = m1608.Load("em403_war_lion");
    group->fn_80087994("DebugDisp", &m160C, 0, 0);
}

// inferred: over the inline budget: the helpers are called out of line (weak copies emitted after it)
void Em403WarLion::vf10() {
    m14C8++;
    m14BC = mC58.mC4;
    atn::Vector3 pos(mPos);
    atn::Vector3 rot(mRot);
    int raging = IsRaging_unk();
    bool target = true;
    if (mC58.mC0 == 0 || mC58.mC4 == 0) {
        target = false;
    }
    if (!target) {
        fn_8016E970(3);
        fn_802657FC(this, 6);
    } else {
        if (m14CC == 0 && !(m58C - 9U <= 2) && !(m58C - 20U <= 1) && !IsRaging_unk()) {
            int count = 0;
            atn::Vector3 v;
            float angle;
            if (fn_80329ED8(&count, &v, &angle)) {
                if (++m14D0 >= 8) {
                    m14DC = fn_8032A650(&m14FC, 0, 1);
                    atn::Vector3 next = fn_8032A894(m14FC, 0);
                    m14E8 = (next - m14DC).ToRotation_unk();
                    m14CC = 1;
                    m14F8 = rand() % 3 + 4;
                    fn_8032C3CC(&m14F8, m14FC);
                    m14D0 = 0;
                    m15F8 = fn_8013A194()->fn_800F8548();
                } else {
                    m14DC = v;
                    m14E8.Set_unk(0.0f, angle, 0.0f);
                }
                if (m15D4 != 0) {
                    fn_80326F0C();
                    m15D4 = 0;
                } else if (m15D8 != 0) {
                    fn_80327018();
                    m15D8 = 0;
                } else if (m15DC != 0) {
                    fn_80327118();
                    m15DC = 0;
                } else {
                    fn_803271A4();
                }
            }
        }
        if (m14BC != 0) {
            switch (m58C) {
            case 7:
                fn_80327E78();
                break;
            case 8:
                fn_80327EF0();
                break;
            case 9:
                fn_80328270();
                break;
            case 10:
                fn_8032853C();
                break;
            case 21:
                fn_803288C4();
                break;
            case 11:
                fn_803289EC();
                break;
            case 12:
                fn_80328B74();
                break;
            case 13:
                fn_80328C6C();
                break;
            case 14:
                fn_8032932C();
                break;
            case 15:
                fn_8032943C();
                break;
            case 16:
                fn_80329744();
                break;
            case 17:
                fn_80329A20();
                break;
            case 18:
                fn_80329CFC();
                break;
            case 19:
                fn_80329C7C();
                break;
            case 20:
                fn_80329D7C();
                break;
            case 2:
                vfEC();
                break;
            default:
                if (m55C != 6) {
                    fn_803267E8();
                }
                if (m58C == 6) {
                    fn_80327E1C();
                }
                break;
            }
            int state = m58C;
            mFlag24 = 0;
            if (state - 8U <= 7 || state - 20U <= 1 || state == 2) {
                mLook.fn_80129A48(0.3f);
            } else {
                mLook.fn_80129978(m14BC->GetModel_unk(), "neck", lbl_807C7030, 0.3f);
            }
            SetFlagC26_unk(m58C != 20);
        }
    }
    for (CharaTask* c = fn_80323C2C()->fn_8036554C(); c != 0; c = fn_802A4094(c)) {
        BattleChara_unk* ai = fn_8013A194()->fn_80103F60(c);
        if (ai != 0) {
            int i = ai->fn_80108378(this);
            if (i >= 0) {
                if (m14CC - 1U <= 1) {
                    ai->m128[i] = 0.0f;
                } else {
                    ai->m128[i] = 1.0f;
                }
            }
        }
    }
    m14B4 *= 0.8f;
    float turn = (rot.y + m14B4) - mRot.y;
    float max = DegToRad_unk__3atnFf(50.0f);
    if (fn_80011220(turn) > max) {
        turn = max * (turn / fn_80011220(turn));
    }
    m14B4 = turn;
    fn_8014C540();
    fn_80145334();
    m15EC--;
    if (raging != 0 && !IsRaging_unk()) {
        m15D4 = 1;
    }
    m159C = TransMtx_unk(0.0f, 0.0f, 10.0f);
    m159C.fn_80149624(3.1415927f);
    m159C.fn_801495E8(*mMotion.fn_80266154());
}

void Em403WarLion::vf14() {
    fn_80149A30();
    if (lbl_8087F0A8->mDrawCharaColli != 0) {
        lbl_8087EEB0->fn_80063484(20, mPos.x, 3.0f + mPos.y, mPos.z, mRot.y, 0.0f, 12.0f, 1.5707964f, 0xFFFF0000);
    }
}

void Em403WarLion::vf3C(HitMsg_unk* msg, int) {
    if (msg->mData->mId == 10000) {
        fn_80151448(msg);
        vf40(msg);
        return;
    }
    if (m58C == 9 || m58C == 10 || m58C == 19 || m58C == 17 || m58C == 16 || m58C == 20) {
        msg->m10 *= 0.0f;
    }
    if (msg->mData->mId == 0xD0) {
        fn_80151448(msg);
        vf40(msg);
        return;
    }
    msg->m10 *= 0.0f;
    if (m58C == 11 && ((unsigned int)msg->mData->m90.mFlags & 0x4000) == 0x4000) {
        msg->m68 = 0;
        msg->m90 = 1;
        return;
    }
    fn_80151448(msg);
    vf40(msg);
}

void Em403WarLion::vf40(HitMsg_unk* msg) {
    int stop = 0;
    if (m58C == 17) {
        m15CC++;
        if ((mStatus.m0C & 0x20) == 0x20 || m15CC > 3) {
            stop = 1;
        }
    } else if (m58C == 20) {
        m15F4++;
    } else if (m15EC > 0) {
        if (++m15F0 > 5) {
            m15DC = 1;
            m15F0 = 0;
        }
    }
    if (stop) {
        if (m1598 != 0) {
            m1598->fn_8015B238();
            m1598 = 0;
        }
        if (m58C != 9 && m58C != 10 && m58C != 19) {
            m58C = 6;
        }
    }
    if (m58C == 18 && m55C == 6) {
        m58C = 6;
    }
    if (m55C == 6 && m560 == 23) {
        fn_8015E4B0(m6B8, -1);
    }
    if (((unsigned int)msg->mData->m90.mFlags & 0x1000000) == 0x1000000) {
        mStatus.fn_80133130(0x4000, 10, 0);
        mStatus.fn_8013322C(0x1000000);
    }
    if ((mStatus.m0C & 0x4000) == 0x4000) {
        if (((unsigned int)msg->mData->m90.mFlags & 0x4000) == 0x4000 ||
            ((unsigned int)msg->mData->m90.mFlags & 0x1000000) == 0x1000000 ||
            (msg->mAttacker != 0 && msg->mAttacker->mStatus.fn_80133EE8(0x18) != 0)) {
            SetState_unk(20);
            mStatus.fn_8013322C(0x4000);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 0.2f;
            mMotion.fn_80097C08(0, 0x2E, 0.0f, 0, 0, 1, 0.1f);
            m15F4 = 0;
            lbl_8087F048->fn_80107A68(&mMotion);
            lbl_8087F048->fn_801079C0(&mMotion, &mMotion);
            lbl_8087F430->fn_80370AE4(0x5B, 1);
        }
    }
    if ((mStatus.m0C & 0x20) == 0x20) {
        m14C4 = 0;
        m14C8 = 0;
        m590 = lbl_8087F048->fn_800F8548();
        vf48();
        fn_80178A6C();
        fn_8015495C(0, 1, 1, 1);
        fn_8016DA4C();
        m58C = 2;
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x2E, 0.0f, 0, 0, 1, 0.1f);
        if (m1598 != 0) {
            m1598->fn_8016EB48(0, 0, 0);
        }
        fn_800EB7A0();
    }
}

atn::Vector3 Em403WarLion::vf94() {
    atn::Vector3 v(0.0f, 0.0f, -7.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(mRot.y);
    PSMTXMultVec(m.m, &v, &v);
    return v;
}

// inferred: movement of the current mode (own version of CharaTask::fn_80139560)
void Em403WarLion::fn_803241E8() {
    atn::Vector3 rot(mRot);
    float a = 0.0f;
    float b = 1.0f;
    int state = m55C;
    if (state == 0 || state == 5 || state == 9 || mFlag2) {
        rot = mRot;
    } else if (state == 1) {
        rot = mRot;
    } else if (state == 7) {
        if (mStatus.IsState_unk(0x20)) {
            rot = mRot;
        } else {
            mRoute.fn_80126214();
            atn::Vector3 dir(mRoute.m58);
            a = dir.Length_unk();
            if (a > 0.0001f) {
                rot = dir.GetNormalize().ToRotation_unk();
            } else {
                rot = mRot;
            }
        }
    } else if (state == 3) {
        if (m14CC == 0) {
            atn::Vector3 d = m14BC->mPos - mPos;
            a = d.Length_unk();
            if (a < 1e-5f) {
                rot = mRot;
                a = 0.0f;
            } else {
                d.Normalize_unk();
                if (a < 40.0f) {
                    a = 0.0f;
                } else if (a > 55.0f) {
                    a = 0.6f;
                    atn::Vector3 t = mC58.fn_8011BF3C(0) - mPos;
                    rot = t.ToRotationZ_unk();
                    rot.y -= 0.7853982f;
                } else {
                    a = 0.6f;
                    rot = d.ToRotation_unk();
                    rot.y -= 1.5707964f;
                    float diff = atn::WrapAngle_unk(rot.y - mRot.y);
                    if (atn::Abs_unk(diff) >= 1.3089969f) {
                        fn_8016D454(diff);
                        return;
                    }
                }
            }
        }
    } else if (state == 6) {
        fn_8013A258();
        return;
    }
    fn_80324A38(rot, 0, a, b);
}

// inferred: the ground test of the move (attribute 0x1A of the polygon hit); name invented
inline bool WarLionIsLanded_unk(const atn::ColliResult_unk& result) {
    bool landed = false;
    if (result.m34 != 0 && *(unsigned int*)result.m34 == 0x1A) {
        landed = true;
    }
    return landed;
}
// inferred: moves the war lion towards the rotation `target` (own version of CharaTask::fn_8013CB68)
void Em403WarLion::fn_80324A38(const atn::Vector3& target, int arg, float speed, float rate) {
    atn::Vector3 pos(mPos);
    atn::Vector3 rot(mRot);
    float diff = atn::WrapAngle_unk(target.y - rot.y);
    float dt = lbl_8087EFA8->m3A4;
    float cur = rot.y;
    float turn = m56C;
    rate *= dt;
    float k = atn::Abs_unk(diff / 3.1415927f);
    k *= 0.75f;
    turn *= 1.0f + k;
    float step = diff * turn;
    cur += step;
    rot.y = cur;
    m570 *= 0.85f;
    if (m570 < 0.001f) {
        m570 = 0.0f;
    }
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed > 0.4f) {
        float ofs = 0.25f;
        speed = (speed - 0.4f) / 0.6f;
        speed *= rate;
        if (m570 < 0.5f) {
            ofs = 0.0f;
        }
        float angle = atn::Abs_unk(diff / 3.1415927f) - ofs;
        if (angle < 0.0f) {
            angle = 0.0f;
        }
        angle /= 1.0f - ofs;
        speed *= 1.0f - 1.5f * angle;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
    }
    m580 += 0.25f * (0.7f * diff) - 0.4f * m580;
    if (atn::Abs_unk(m580) < 0.001f) {
        m580 = 0.0f;
    }
    m570 += 0.26f * speed - 0.125f * m570;
    vf24();
    m574.x *= 0.3f;
    m574.z *= 0.3f;
    atn::Vector3 move;
    move.x = m570 * (float)sin(rot.y);
    float y = rot.y;
    move.y = 0.0f;
    move.z = m570 * (float)cos(y);
    move.x *= dt;
    move.y *= dt;
    move.z *= dt;
    if (m570 > 1.0f) {
        move.x *= 2.0f;
        move.y *= 2.0f;
        move.z *= 2.0f;
    }
    if ((mStatus.mParamB.m9C & 1u) != 1) {
        int fps = lbl_8087F0A8->m030;
        m574.y += dt * (-98.1f / (float)(fps * fps));
    }
    move += m6B8;
    m6B8.x *= 0.8f;
    m6B8.z *= 0.8f;
    m6B8.y = 0.0f;
    if (m6B8.Length_unk() < 0.1f) {
        m6B8.Set_unk(0.0f, 0.0f, 0.0f);
    }
    move += m574;
    if (move.y < -6.0f) {
        move.y = -6.0f;
    }
    int keepRot = 1;
    atn::Vector3 oldPos(pos);
    atn::ColliResult_unk result;
    Sphere_unk sphere = fn_80176548(pos);
    unsigned int mask = arg != 0 ? 0x80000000 : 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        mask |= 0x80;
    }
    int hit = lbl_8087EE98->fn_8004D388(&result, &sphere.mCenter, &move, mask, &mColli, 0, sphere.mRadius);
    const atn::Vector3& hitPos = result.m10;
    pos = hitPos;
    pos -= m5A4;
    pos.y -= sphere.mRadius;
    if (hit != 0 && oldPos.y - pos.y < 0.95f * -move.y) {
        move.y = 0.0f;
    }
    mFlag3 = WarLionIsLanded_unk(result);
    float lean = 0.0f;
    atn::Vector3 vel(move + (pos - oldPos));
    if (PSVECSquareMag(&vel) > 0.001f && speed > 0.001f) {
        lean = atn::WrapAngle_unk(vel.GetNormalize().ToRotation_unk().y - mRot.y);
    }
    lean *= 2.0f;
    m584 = MAX(MIN(m584 - 0.5f * lean, 1.0471976f), -1.0471976f);
    m584 *= 0.9f;
    if ((m54C & 2) == 2 && pos.y < 0.0f) {
        pos.y = 0.0f;
    }
    mPos = pos;
    if (keepRot) {
        mRot = rot;
    }
    m574 = move;
    m574.x /= dt;
    m574.z /= dt;
}

// inferred: chooses the movement motions (own version of CharaTask::vf24: walk and dash blended by speed)
void Em403WarLion::vf24() {
    if (mFlag6) {
        return;
    }
    if (m55C == 6 && mControl && mControl->vf3C() == 0) {
        return;
    }
    if (m55C == 9 || mFlag2) {
        return;
    }
    if (m55C == 2 && mC58.mMode >= 20 && mC58.mMode <= 22 && !mC58.mDone_unk) {
        return;
    }
    float dt = lbl_8087EFA8->m3A4;
    GetMotionLength_unk(&mMotion, m484[1]);
    GetMotionLength_unk(&mMotion, m484[3]);
    float walkMin = m500;
    float dashMin = m508;
    float rate = m570 / dt;
    float blend;
    float walkSpeed;
    float dashSpeed;
    if (rate < walkMin) {
        blend = rate / walkMin;
        walkSpeed = 1.0f;
        dashSpeed = 0.0f;
    } else if (rate < dashMin) {
        blend = 1.0f;
        dashSpeed = 0.0f;
        walkSpeed = blend + (rate - walkMin) / (dashMin - walkMin);
    } else {
        blend = 2.0f;
        walkSpeed = 0.0f;
        dashSpeed = 1.0f + 0.1f * (rate / dashMin - 1.0f);
    }
    if (PSVECSquareMag(&(atn::RenderManager::instance_->mCamera.mPos - mPos)) > 62500.0f) {
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        if (blend < 0.5f) {
            mMotion.fn_80097C08(0, m484[0], 0.0f, 1, 0, 1, 0.1f);
            mMotion.mTracks[0].m0C = 1.0f;
        } else if (blend < 1.5f) {
            mMotion.fn_80097C08(0, m484[1], 0.0f, 1, 0, 1, 0.1f);
            mMotion.mTracks[0].m0C = walkSpeed;
        } else {
            mMotion.fn_80097C08(0, m484[3], 0.0f, 1, 0, 1, 0.1f);
            mMotion.mTracks[0].m0C = dashSpeed;
        }
        return;
    }
    mMotion.m34C = 3;
    float idle = 1.0f - blend;
    idle = Clamp01_unk(idle);
    mMotion.fn_80097C08(0, m484[0], 0.0f, 1, 0, 1, 0.1f);
    mMotion.mTracks[0].m20 = idle;
    mMotion.mTracks[0].m0C = 1.0f;
    float walk = 1.0f - atn::Abs_unk(1.0f - blend);
    walk = Clamp01_unk(walk);
    mMotion.fn_80097C08(1, m484[1], 0.0f, 1, 0, 1, 0.1f);
    mMotion.mTracks[1].m0C = walkSpeed;
    mMotion.mTracks[1].m20 = walk;
    float dash = blend - 1.0f;
    dash = Clamp01_unk(dash);
    mMotion.fn_80097C08(2, m484[3], 0.0f, 1, 0, 1, 0.1f);
    mMotion.mTracks[2].m0C = dashSpeed;
    mMotion.mTracks[2].m20 = dash;
}

extern "C" void C_QUATRotAxisRad(atn::Quaternion_unk* q, const atn::Vector3* axis, float rad); // inferred: C_QUATRotAxisRad
extern "C" int strcmp(const char* a, const char* b);

// inferred: rotation of a node pose (name invented; read through an inline, found with the Val_unk probe)
static inline atn::Quaternion_unk RotOf_unk(const atn::MotionBuffer& node) {
    return node.m10;
}

// inferred: rotation around the x axis (name invented)
static inline atn::Quaternion_unk QuatRotX_unk(float rad) {
    atn::Quaternion_unk q;
    atn::Vector3 axis(1.0f, 0.0f, 0.0f);
    C_QUATRotAxisRad(&q, &axis, rad);
    return q;
}

// inferred: q = rot * q (name invented)
static inline void PreRotate_unk(atn::Quaternion_unk& q, const atn::Quaternion_unk& rot) {
    PSQUATMultiply(&rot, &q, &q);
}

// inferred: turns the neck and the spine with the lean (node pose callback)
void Em403WarLion::fn_803256F8(atn::MotionBuffer* nodes, int count) {
    for (int i = 0; i < count; i++) {
        const char* name = ((ModelNodeDesc_unk*)mMotion.GetRes_unk()->m48[i])->mName;
        if (strcmp(name, "neck") == 0) {
            if (m648 == 0) {
                atn::Quaternion_unk rot(RotOf_unk(nodes[i]));
                PreRotate_unk(rot, QuatRotX_unk(m580 - 0.7f * m584));
                nodes[i].m10 = rot;
            }
        } else if (strcmp(name, "spine") == 0) {
            if (m648 == 0 && !mFlag31 && !mFlag6) {
                atn::Quaternion_unk rot(nodes[i].m10);
                PreRotate_unk(rot, QuatRotX_unk(0.9f * m580 + m584));
                nodes[i].m10 = rot;
            }
        }
    }
}

// inferred: m = m * rotation(r) z, y, x (as in game/MapPartsModel.cpp; name invented)
static inline atn::Matrix3x4& MakeRotationZYX_unk(atn::Matrix3x4& m, const atn::Vector3& r) {
    m.SetIdentity();
    if (r.z != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'z', r.z);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.y != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'y', r.y);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    if (r.x != 0.0f) {
        Mtx t;
        Mtx a;
        PSMTXRotRad(a, 'x', r.x);
        PSMTXConcat(m.m, a, t);
        __MtxCopy(m.m, t);
    }
    return m;
}

// inferred: turns the neck with the lean and the waist with m14B4 (node matrix callback)
void Em403WarLion::fn_803258D4(atn::Matrix3x4* mtx, const atn::NodeChunk& chunk) {
    // inferred: matrix pointer declared up front (as QuadrupedTask::fn_805688CC; keeps the saved register)
    atn::Matrix3x4* p;
    if (mLook.fn_8012A288(mtx, (ModelNodeDesc_unk*)&chunk) != 0) {
        return;
    }
    const char* name = ((ModelNodeDesc_unk*)&chunk)->mName;
    if (strcmp(name, "neck") == 0) {
        if (m648 == 0) {
            atn::Vector3 pos = mtx->GetTrans_unk();
            mtx->m[0][3] = 0.0f;
            mtx->m[1][3] = 0.0f;
            mtx->m[2][3] = 0.0f;
            Mtx r;
            PSMTXRotRad(r, 'y', m580 - 0.7f * m584);
            PSMTXConcat(r, mtx->m, mtx->m);
            mtx->m[0][3] = pos.x;
            mtx->m[1][3] = pos.y;
            mtx->m[2][3] = pos.z;
        }
    } else if (strcmp(name, "waist") == 0) {
        if (m55C != 8) {
            atn::Vector3 pos = mtx->GetTrans_unk();
            mtx->m[0][3] = 0.0f;
            mtx->m[1][3] = 0.0f;
            mtx->m[2][3] = 0.0f;
            atn::Vector3 rot(0.0f, m14B4, 0.1f * m14B4);
            atn::Matrix3x4 r;
            p = &r;
            p->SetIdentity();
            if (rot.z != 0.0f) {
                atn::Matrix3x4::RotateAxis_unk(*p, 'z', rot.z);
            }
            if (rot.y != 0.0f) {
                atn::Matrix3x4::RotateAxis_unk(*p, 'y', rot.y);
            }
            if (rot.x != 0.0f) {
                atn::Matrix3x4::RotateAxis_unk(*p, 'x', rot.x);
            }
            PSMTXConcat(r.m, mtx->m, mtx->m);
            mtx->m[0][3] = pos.x;
            mtx->m[1][3] = pos.y;
            mtx->m[2][3] = pos.z;
        }
    }
}

// inferred: node position (as in game/Em205Ogre.cpp; name invented)
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: copies through VecAssign_unk, the radius in a local and m620 doubled in place (as QuadrupedTask)
// inferred: places the collision capsule along the body (own version of CharaTask::vf20)
void Em403WarLion::vf20() {
    m620 = m5B0;
    m620 *= 2.0f;
    atn::Vector3 ofs(0.0f, 0.0f, -10.0f);
    atn::Matrix3x4 m;
    MakeRotationZYX_unk(m, mRot);
    PSMTXMultVec(m.m, &ofs, &ofs);
    m614 = mPos + m5A4 + ofs;
    m614.y += m620;
    atn::Vector3 a(mPos.x, mPos.y + m620, mPos.z);
    atn::Vector3 b;
    int tail = mMotion.GetNodeNoByName("tale", 0);
    if (tail > -1) {
        atn::VecAssign_unk(b, GetNodePos_unk(mMotion.mMtx.mNodes.mData[tail].m));
        b.y -= 1.0f;
    } else {
        atn::VecAssign_unk(b, a);
        b.y += m5B4 - 2.0f * m620;
    }
    float radius = m620;
    mColli.m3C = a;
    mColli.m48 = b;
    mColli.m54 = radius;
    mColli.mFlags &= ~0x80000000;
    atn::VecAssign_unk(m148C, GetNodePos_unk(mMotion.GetNodeMtx_unk("neck")));
    m1498 = 5.0f;
}

// inferred: helpers of game/Em204Mulue.cpp (not decompiled): angle wrap to [-180, 180] and radians to
// degrees. Weak copies: fn_803267E8 (over the inline budget) calls them out of line, so their constants
// are pooled right after its own.
extern "C" inline float fn_802A7910(float deg) {
    float d = fmod(deg, 360.0);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d < -180.0f) {
        d += 360.0f;
    }
    return d;
}
extern "C" inline float fn_802A7964(float rad) {
    return 57.295776f * rad;
}
// inferred: stripped helper (only its constant -100 remains in .sdata2 right after 57.295776f); body and
// name invented: what matters is the order of its literal
extern "C" inline float WarLionStripped1_unk(float y) {
    return -100.0f * y;
}

// inferred: two collision spheres, the body and the tail (own version of CharaTask::vf50)
void Em403WarLion::vf50() {
    Item14_unk item;
    item.m04.mRadius = 5.0f;
    item.m04.mCenter = mPos + m5A4;
    item.m04.mCenter.y += 5.0f;
    m624.push_back(item);
    item.m04.mRadius = 5.0f;
    item.m04.mCenter = GetNodePos_unk(mMotion.GetNodeMtx_unk("tale"));
    m624.push_back(item);
    mFlagB29 = 0;
}

void Em403WarLion::vf54() {
    if (m624.mSize != 0) {
        m624.mData[0].m04.mRadius = mColli.m54;
        m624.mData[0].m04.mCenter = mColli.m3C;
        m624.mData[1].m04.mRadius = mColli.m54;
        m624.mData[1].m04.mCenter = mColli.m48;
    }
}

// inferred: chooses the next action of the walk mode (m14CC); the original calls the Vector3 helpers out of
// line (over the inlining budget)
void Em403WarLion::fn_803267E8() {
    if (m15D4 != 0) {
        fn_80326F0C();
        m15D4 = 0;
    } else if (m15D8 != 0) {
        fn_80327018();
        m15D8 = 0;
    } else if (m15DC != 0) {
        fn_80327118();
        m15DC = 0;
    } else if (m14BC != 0) {
        atn::Vector3 target(*m14BC->fn_8013C38C());
        atn::Vector3 d = target - mPos;
        float dist = d.Length_unk();
        if (m14CC == 0) {
            if (m14C8 <= (IsRaging_unk() ? 30 : 180)) {
                return;
            }
            if (dist < 40.0f) {
                if (IsRaging_unk() && rand() % 50 < 30) {
                    m15DC = 1;
                }
                int done = 0;
                if (rand() % 50 < 10) {
                    atn::ColliResult_unk result;
                    atn::Vector3 from(mPos);
                    from.y += 10.0f;
                    atn::Vector3 to = from + d.GetNormalize() * 500.0f;
                    if ((fn_801404F8())->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0) != 0) {
                        result.m04 -= d.GetNormalize() * m620;
                        if ((result.m04 - from).Length_unk() > 80.0f) {
                            m1500 = result.m04;
                            m1500.y = mPos.y;
                            m1518.Set_unk(0.0f, d.ToRotation_unk().y, 0.0f);
                            fn_803279D4();
                            done = 1;
                        }
                    }
                }
                if (done == 0) {
                    fn_80326E60(0);
                }
            } else if (IsRaging_unk()) {
                if (rand() % 3 != 0) {
                    atn::ColliResult_unk result;
                    atn::Vector3 from(mPos);
                    from.y += 10.0f;
                    atn::Vector3 to = from + d.GetNormalize() * 500.0f;
                    if ((fn_801404F8())->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0) != 0) {
                        result.m04 -= d.GetNormalize() * m620;
                        if ((result.m04 - from).Length_unk() > 60.0f) {
                            m1500 = result.m04;
                            m1500.y = mPos.y;
                            m1518.Set_unk(0.0f, d.ToRotation_unk().y, 0.0f);
                            fn_803279D4();
                        }
                    }
                } else {
                    fn_80327118();
                }
            } else {
                atn::Vector3 pos;
                float angle;
                fn_8032A3D4(&pos, &angle, &target, m14BC->GetRot_unk()->y, 20.0f);
                m14DC = pos;
                m14E8.Set_unk(0.0f, angle, 0.0f);
                fn_803271A4();
            }
        } else if (m14CC == 1) {
            if (m15E4 == 0) {
                m15E4 = 1;
                fn_80121F00()->fn_80370AE4(0x5A, 3);
            }
            if (m14F8 <= 0) {
                m14CC = 0;
                m1500 = fn_8032A894(m14FC, &m14FC);
                m1518 = (m1500 - mPos).ToRotation_unk();
                fn_803278B4();
            } else {
                m14F8--;
                fn_8032A9F4(&m1524, m14FC, &m14FC);
                if (m14F8 % 3 == 0) {
                    m15F8 = fn_8013A194()->fn_800F8548();
                }
                fn_803272A8();
            }
        } else if (m14CC == 2) {
            m14CC = 3;
            m1500 = fn_8032A894(m14FC, &m14FC);
            m1518 = (m1500 - mPos).ToRotation_unk();
            fn_803278B4();
        } else if (m14CC == 3) {
            float diff = fn_802A7910(fn_802A7964(d.GetNormalize().ToRotation_unk().y - GetRot_unk()->y));
            (void)WarLionStripped1_unk;
            if (fn_80011220(diff) <= 60.0f && dist < 200.0f) {
                atn::Vector3 from(mPos);
                from.y += 10.0f;
                atn::Vector3 to(target);
                to.y += 10.0f;
                if ((fn_801404F8())->fn_8004ECC0(0, &from, &to, 0x80000000, &mColli, 0) == 0) {
                    m14CC = 4;
                    fn_80327A64();
                }
            }
        } else if (m14CC == 4) {
            m14CC = 0;
            m1598 = 0;
        }
    }
}

void Em403WarLion::fn_80326E60(int fast) {
    SetState_unk(8);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, 0x156, 0.0f, 0, 0, 1, 0.1f);
    mMotion.mTracks[0].m0C = fast ? 2.0f : 1.0f;
}

void Em403WarLion::fn_80326F0C() {
    SetState_unk(9);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
    fn_80232B7C(this, 0x65);
    PlayEffect_unk(&m15FC, &mMotion);
    m15DC = 0;
}

void Em403WarLion::fn_80327018() {
    SetState_unk(10);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
    fn_80232B7C(this, 0x65);
    PlayEffect_unk(&m15FC, &mMotion);
}

void Em403WarLion::fn_80327118() {
    SetState_unk(21);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 0, 1, 0.1f);
}

void Em403WarLion::fn_803271A4() {
    SetState_unk(11);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.5f;
    mMotion.fn_80097C08(0, 0x13F, 0.0f, 0, 0, 1, 0.1f);
    fn_80232B7C(this, 0x65);
    PlayEffect_unk(&m15FC, &mMotion);
}

// inferred: starts running along the path m1524 (state 13)
void Em403WarLion::fn_803272A8() {
    SetState_unk(13);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x142, 0.0f, 0, 1, 1, 0.1f);
    mRot = (m1524.GetPos_unk(1.0f / 27.0f) - m1524.GetPos_unk(0.0f)).ToRotationZ_unk();
}


void Em403WarLion::fn_803278B4() {
    SetState_unk(14);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.0f;
    mMotion.fn_80097C08(0, 0x143, 0.0f, 0, 1, 1, 0.1f);
    mRot = m1518;
    atn::VecAssign_unk(m150C, m1500 - mPos);
    m150C *= 1.0f / mMotion.fn_80097D7C(0);
}

void Em403WarLion::fn_803279D4() {
    SetState_unk(15);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, 0x145, 0.0f, 0, 0, 1, 0.1f);
    mMotion.mTracks[0].m0C = 1.5f;
}

// inferred: jumps on the target and holds it (state 16)
void Em403WarLion::fn_80327A64() {
    SetState_unk(16);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.fn_80097C08(0, 0x145, 0.0f, 0, 0, 1, 0.1f);
    mMotion.mTracks[0].m0C = 1.5f;
    m1574 = mPos;
    m1580 = m14BC->mPos;
    atn::Vector3 d = m1580 - mPos;
    d.y = 0.0f;
    m1580 -= d.GetNormalize() * 10.0f;
    mRot = d.GetNormalize().ToRotation_unk();
    lbl_8087F430->fn_80370AE4(0x5D, 2);
    m1598 = m14BC;
    if (m1598 != 0) {
        m1598->fn_80178208(new ((MemoryTag)3, "", "", 0) chr::ControlMatHoldPre(m1598, this));
    }
}

void Em403WarLion::fn_80327E1C() {
    if (m14CC == 3 && !(m55C - 6U <= 1)) {
        fn_80170A20(m14BC, -1.0f, 0);
    }
    fn_803241E8();
}

void Em403WarLion::fn_80327E78() {
    if (m14C8 > 60) {
        SetState_unk(6);
    } else {
        fn_80324A38(mRot, 0, 0.0f, 0.0f);
    }
}

// inferred: difference of angles in degrees in [-180, 180] (as in game/Em201ZanGurg.cpp; name invented)
static inline float AngleDiffDeg_unk(float a, float b) {
    float d = a - b;
    d = fmod(57.295776f * d, 360.0);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d < -180.0f) {
        d += 360.0f;
    }
    return d;
}

// inferred: roar (state 8): turns towards the target, then attacks with bullet 0x672
// inferred: the maximum turn is 2 degrees through DegToRad_unk (a literal goes first in the fmuls)
void Em403WarLion::fn_80327EF0() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(6);
        return;
    }
    if (mMotion.mTracks[0].m08 < 20.0f) {
        CharaTask* target = m14BC;
        atn::Vector3 d = target->mPos - mPos;
        atn::Vector3 rot = d.GetNormalize().ToRotation_unk();
        float a = fmod(57.295776f * (rot.y - mRot.y), 360.0);
        if (a > 180.0f) {
            a -= 360.0f;
        }
        if (a < -180.0f) {
            a += 360.0f;
        }
        float abs = atn::Abs_unk(a);
        if (abs > atn::DegToRad_unk(2.0f)) {
            a = (a / abs) * atn::DegToRad_unk(2.0f);
        }
        mRot.y += a;
    }
    frame = mMotion.mTracks[0].m08;
    if (frame >= 19.0f && frame <= 26.0f) {
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, fn_80219E6C(0x672), m590, 0.0f, 30, -1);
    }
}

// inferred: comes down at place 0x262 (state 9) and then roars (bullet 0x673)
void Em403WarLion::fn_80328270() {
    if (m14C4 == 0) {
        if (mMotion.mTracks[0].m08 >= 6.0f) {
            m14C4 = 1;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x140, 1.0f, 0, 0, 1, 0.1f);
            atn::ColliResult_unk result;
            atn::Vector3 pos(-18.0f, 30.0f, 600.0f);
            gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(0x262);
            if (place != 0) {
                pos = place->mPos;
            }
            mPos = pos;
            atn::Vector3 to = atn::Vector3(0.0f, -100.0f, 0.0f) + pos;
            if (lbl_8087EE98->fn_8004ED34(&result, &pos, &to, 0x80000000, &mColli, 0) != 0) {
                mPos = result.m10;
            }
        }
    } else if (m14C4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14C4 = 2;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x14A, 0.0f, 0, 0, 1, 0.1f);
        } else if (mMotion.mTracks[0].m08 <= 10.0f) {
            fn_80144710();
            lbl_8087F048->fn_800FAB80(this, fn_80219E6C(0x673), m590, &mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        }
    } else {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            lbl_8087F430->fn_80370AE4(0xCD, 1);
            SetState_unk(6);
        }
    }
}


// inferred: comes down at place 0x262 (state 10), roars and sends message 2 to the gimmick 40 of kind 1
void Em403WarLion::fn_8032853C() {
    if (m14C4 == 0) {
        if (mMotion.mTracks[0].m08 >= 6.0f) {
            m14C4 = 1;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x140, 1.0f, 0, 0, 1, 0.1f);
            atn::ColliResult_unk result;
            atn::Vector3 pos(-18.0f, 30.0f, 600.0f);
            gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(0x262);
            if (place != 0) {
                pos = place->mPos;
            }
            mPos = pos;
            atn::Vector3 to = atn::Vector3(0.0f, -100.0f, 0.0f) + pos;
            if (lbl_8087EE98->fn_8004ED34(&result, &pos, &to, 0x80000000, &mColli, 0) != 0) {
                mPos = result.m10;
            }
        }
    } else if (m14C4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14C4 = 2;
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x14D, 0.0f, 0, 0, 1, 0.1f);
        } else if (mMotion.mTracks[0].m08 <= 10.0f) {
            fn_80144710();
            lbl_8087F048->fn_800FAB80(this, fn_80219E6C(0x673), m590, &mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        }
    } else {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            SetState_unk(6);
        } else {
            frame = mMotion.mTracks[0].m08;
            if (45.0f <= frame && frame <= 47.0f && lbl_8087F430->fn_80370A78(0x5C) < 1) {
                lbl_8087F430->fn_80370AE4(0x5C, 1);
                lbl_8087F9E8->fn_8059C32C(0);
                for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
                    if (g->m50 == 40 && g->m4C == 1) {
                        GimmickMsg_unk msg(2);
                        g->vf40(&msg);
                        break;
                    }
                }
            }
        }
    }
}

void Em403WarLion::fn_803288C4() {
    if (m14C4 == 0) {
        if (mMotion.mTracks[0].m08 >= 40.0f) {
            m14C4 = 1;
            lbl_8087F048->fn_800FAB80(this, fn_80219E6C(0x675), m590, &mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
            GameTask* field = lbl_8087F430;
            field->mCamera.mShake.mFrame %= 2;
            field->mCamera.mShake.mLength = 10;
            field->mCamera.mShake.mWidth = 4.0f;
            field->mCamera.mShake.mHeight = 10.0f;
        }
    } else if (m14C4 == 1) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            SetState_unk(6);
        }
    }
}

void Em403WarLion::fn_803289EC() {
    if (mMotion.mTracks[0].m08 >= 6.0f) {
        if (m15E0 == 0) {
            m15E0 = 1;
            lbl_8087F430->fn_80370AE4(0x5A, 1);
        }
        SetState_unk(12);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.fn_80097C08(0, 0x140, 1.0f, 0, 0, 1, 0.1f);
        mMotion.mTracks[0].m0C = 2.0f;
        atn::ColliResult_unk result;
        mPos = m14DC;
        atn::Vector3 down(0.0f, -100.0f, 0.0f);
        atn::Vector3 to = down + m14DC;
        if (lbl_8087EE98->fn_8004ED34(&result, &m14DC, &to, 0x80000000, &mColli, 0) != 0) {
            mPos = result.m10;
        }
        mRot = m14E8;
        lbl_8087F3C0->fn_80239DAC(this, 0x65, 1);
    }
}

void Em403WarLion::fn_80328B74() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        if (m14CC == 1) {
            SetState_unk(6);
        } else {
            fn_80326E60(1);
        }
    }
}

// inferred: runs along the path m1524 (state 13), bullet 0x674 at frames 5-25 of the motion
void Em403WarLion::fn_80328C6C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(6);
        return;
    }
    mPos = m1524.GetPos_unk((1.0f / 27.0f) * (float)m14C8);
    atn::Vector3 prev = m1524.GetPos_unk((1.0f / 27.0f) * (float)(m14C8 - 1));
    mRot = (mPos - prev).ToRotationZ_unk();
    frame = mMotion.mTracks[0].m08;
    if (frame >= 5.0f && frame <= 25.0f) {
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, fn_80219E6C(0x674), m15F8, 0.0f, 30, -1);
    }
}

void Em403WarLion::fn_8032932C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(6);
        return;
    }
    mPos += m150C;
    float f = mMotion.mTracks[0].m08;
    if (f >= 5.0f && f <= 25.0f) {
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, fn_80219E6C(0x674), m590, 0.0f, 30, -1);
    }
}

// inferred: hit of fn_8004ECC0 with a second vector after it (stack layout of fn_8032943C; name invented)
struct CollHit_unk {
    atn::Vector3 mPos;
    atn::Vector3 m0C;
};

// inferred: hit of the run (an inline: m590 is read before the battle task)
static inline void WarLionHit_unk(int id, HitInfo_unk* info, CharaTask* chara) {
    lbl_8087F048->fn_800F8C6C(0, 0, chara, info, id, 0.0f, 30, -1);
}

// inferred: turns towards m1518, then jumps to m1500 (state 15)
void Em403WarLion::fn_8032943C() {
    if (m14C4 == 0) {
        if (mMotion.mTracks[0].m08 >= 20.0f) {
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.5f;
            mMotion.fn_80097C08(0, 0x20, 0.0f, 1, 1, 1, 0.1f);
            mRot = m1518;
            atn::VecAssign_unk(m150C, (m1500 - mPos).GetNormalize() * 100.0f);
            m150C *= 1.0f / mMotion.fn_80097D7C(0);
            m14C4 = 1;
        } else {
            float d = atn::WrapAngle_unk(m1518.y - mRot.y);
            d *= 0.1f;
            mRot.y += d;
        }
    } else {
        if ((mPos - m1500).Length_unk() < 10.0f) {
            SetState_unk(6);
        } else {
            mPos += m150C;
            fn_80144710();
            WarLionHit_unk(m590, fn_80219E6C(0x674), this);
            CollHit_unk hit;
            atn::Vector3 from(mPos);
            from.y += 15.0f;
            atn::Vector3 to(mPos);
            to.y -= 15.0f;
            if (lbl_8087EE98->fn_8004ECC0(&hit.mPos, &from, &to, 0x80000000, 0, 0) != 0) {
                mPos.y = hit.mPos.y;
            }
        }
    }
}

// inferred: linear interpolation with the step first (fadds of the step and the start; atn::Lerp_unk adds
// them the other way)
static inline atn::Vector3 WarLionLerp_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}

void Em403WarLion::fn_80329744() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        if (m1598 != 0) {
            m1598->fn_8015AF40((int)&m159C);
            SetState_unk(17);
            mMotion.m34C = 1;
            mMotion.mTracks[0].m20 = 1.0f;
            mMotion.mTracks[0].m0C = 1.0f;
            mMotion.fn_80097C08(0, 0x146, 0.0f, 1, 0, 1, 0.1f);
            m1598->fn_8015AF40((int)&m159C);
            m15CC = 0;
        } else {
            SetState_unk(6);
        }
    } else {
        float end = mMotion.fn_80097D7C(0) - 6.0f;
        float f = mMotion.mTracks[0].m08;
        if (f <= end) {
            float t = MIN(1.0f, (mMotion.mTracks[0].m08 - 22.0f) / (end - 22.0f));
            if (0.0f > t) {
                t = 0.0f;
            } else {
                t = MIN(1.0f, (mMotion.mTracks[0].m08 - 22.0f) / (end - 22.0f));
            }
            mPos = WarLionLerp_unk(m1574, m1580, t);
        } else if (m14C4 == 0) {
            m14C4 = 1;
        } else {
            mMotion.mTracks[0].m0C = 1.0f;
            if (m1598 != 0 && m1598->m55C == 6) {
                if (m1598->m560 == 0x6D) {
                    if (f < 50.0f) {
                        mMotion.mTracks[0].m0C = 0.02f;
                    }
                } else if (m1598->m560 == 10) {
                    SetState_unk(18);
                    mMotion.m34C = 1;
                    mMotion.mTracks[0].m20 = 1.0f;
                    mMotion.fn_80097C08(0, 0x148, 0.0f, 0, 0, 1, 0.1f);
                    mMotion.mTracks[0].m0C = 0.7f;
                    m1598 = 0;
                }
            }
        }
    }
}

void Em403WarLion::fn_80329A20() {
    CharaTask* held = m1598;
    if (held == 0 || held->m55C != 6 || held->m560 != 0x6E) {
        int down = 0;
        if (held->m55C == 6 && held->m560 == 10) {
            down = 1;
        }
        SetState_unk(18);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.fn_80097C08(0, 0x148, 0.0f, 0, 0, 1, 0.1f);
        mMotion.mTracks[0].m0C = down ? 0.7f : 1.0f;
        if (m1598->CanAct_unk() && !down) {
            m1598->fn_8015B238();
        }
        m1598 = 0;
    } else if (held->mMotion.mTracks[0].m00 == 0x21D && m14C8 > 90) {
        SetState_unk(19);
        mMotion.m34C = 1;
        mMotion.mTracks[0].m20 = 1.0f;
        mMotion.mTracks[0].m0C = 1.0f;
        mMotion.fn_80097C08(0, 0x147, 0.0f, 0, 0, 1, 0.1f);
        m1598->fn_8015B520();
        m1598 = 0;
    } else if (m15E8 == 0 && m14C8 == 10) {
        if (lbl_8087F430->fn_80370A78(0x5B) < 1) {
            lbl_8087F430->fn_80370AE4(0x5B, 1);
        }
        m15E8 = 1;
    }
}

void Em403WarLion::fn_80329C7C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(6);
    }
}

void Em403WarLion::fn_80329CFC() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        SetState_unk(6);
    }
}

void Em403WarLion::fn_80329D7C() {
    float frame;
    if (m15F4 > 5 || (frame = mMotion.mTracks[0].m08, frame >= mMotion.fn_80097D7C(0))) {
        m15EC = 450;
        m14CC = 0;
        m15DC = 1;
        m15F0 = 0;
        lbl_8087F048->fn_80107A68(&mMotion);
        SetState_unk(6);
    }
}

void Em403WarLion::vfEC() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        vf9C(1);
        mFlag15 = 1;
        fn_800EE360();
    } else {
        m1434 = 0;
    }
}

extern "C" PlayerManager* lbl_8087F8A0;
// inferred: first player through an inline (registers of fn_80329ED8; name invented)
static inline PlayerTask* FirstOf_unk(PlayerManager* players) {
    return players->mHead;
}
// inferred: link of the character lists of the managers (CharaTask + 0x14AC, as in game/CharaTask.cpp)
// inferred: every caller walks the player list (lbl_8087F8A0)
static inline CharaTask* NextChara_unk(CharaTask* chara) {
    return static_cast<PlayerTask*>(chara)->mNext;
}

// inferred: looks for a player that attacks the war lion (magic, arrows or the gun) and gives the
// place where to avoid it; counts the calls in `count` (true after 5)
int Em403WarLion::fn_80329ED8(int* count, atn::Vector3* pos, float* angle) {
    if (++*count > 5) {
        return 1;
    }
    int found = 0;
    float rot = 0.0f;
    atn::Vector3 target(0.0f, 0.0f, 0.0f);
    float dist = 40.0f;
    for (CharaTask* c = FirstOf_unk(lbl_8087F8A0); c != 0; c = NextChara_unk(c)) {
        if (!c->IsActive_unk() || c->vf78() == 0) {
            continue;
        }
        // inferred: the state is read through a copy of the pointer (registers of the original)
        if (atn::Copy_unk(c)->m560 == 4 || c->m560 == 5) {
            if (lbl_8087F048->fn_800FBA9C(c, this, c->m638, -1, 0.0f) < 0) {
                continue;
            }
            found = 1;
            dist = 15.0f;
            target = c->mPos;
            rot = c->mRot.y;
            break;
        } else if (c->m560 == 30) {
            if (c->m638 == 0 || c->m638->mKind != 1) {
                continue;
            }
            atn::Vector3 dir = c->fn_80158E1C().GetNormalize();
            atn::Vector3 from(c->mPos);
            from.y += 20.0f;
            atn::Vector3 to = from + dir * 1000.0f;
            atn::ColliResult_unk result;
            if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0, &c->mColli, 0) == 0) {
                continue;
            }
            atn::ColliBase* obj = result.m38; // inferred: the shape hit; flags bit 1 = a character, m0C its owner
            if ((obj->mFlags & 2) != 2 || obj->m0C != this) {
                continue;
            }
            target = mPos;
            rot = dir.ToRotation_unk().y;
            found = 1;
            dist = 40.0f;
            break;
        } else if (c->m560 == 14) {
            atn::Vector3 dir = c->fn_80158E1C();
            if (lbl_8087F048->fn_800FBE70(c, this, c->m638, -1, &dir, 1, -1) < 0) {
                continue;
            }
            found = 1;
            atn::VecAssign_unk(target, dir);
            rot = c->mRot.y;
            break;
        } else {
            found = 1;
            target = c->mPos;
            rot = c->mRot.y;
            break;
        }
    }
    if (found) {
        fn_8032A3D4(pos, angle, &target, rot, dist);
        return 1;
    }
    return 0;
}

// inferred: dir turned by the matrix (name invented; through an inline the addresses of the copy and of
// dir take the registers of the original)
static inline atn::Vector3 MultVec_unk(const Mtx m, const atn::Vector3& dir) {
    atn::Vector3 v;
    atn::VecAssign_unk(v, dir);
    PSMTXMultVec(m, &v, &v);
    return v;
}

// inferred: best place at distance `dist` on the left or the right of `target` (rotation `rot`):
// the farthest one the war lion can reach; `angle` faces back towards the target
void Em403WarLion::fn_8032A3D4(atn::Vector3* pos, float* angle, const atn::Vector3* target, float rot, float dist) {
    atn::Vector3 dir;
    dir.z = dist;
    atn::ColliResult_unk result;
    atn::Vector3 from = *target;
    dir.x = 0.0f;
    from.y += m620;
    dir.y = 0.0f;
    float best = 0.0f;
    float yaw = mRot.y;
    atn::Vector3 bestPos;
    for (int i = 0; i < 2; i++) {
        float a = rot + 3.1415927f * i - 1.5707964f;
        Mtx m;
        PSMTXRotRad(m, 'y', a);
        atn::Vector3 v = MultVec_unk(m, dir);
        lbl_8087EE98->fn_8004D388(&result, &from, &v, 0x80000000, &mColli, 0, m620);
        v = result.m10;
        atn::Vector3 d = v - from;
        float sq = PSVECSquareMag(&d);
        if (sq > best) {
            yaw = atn::WrapAngle_unk(3.1415927f + a);
            best = sq;
            bestPos = v;
        }
    }
    *pos = bestPos;
    *angle = yaw;
}

// inferred: the point of the circuit with flags (a, b) farthest from the mean position of the players
atn::Vector3 Em403WarLion::fn_8032A650(int* id, int a, int b) {
    atn::Vector3 result(lbl_807C7030);
    atn::Vector3 mean(lbl_807C7030);
    int n = 1;
    for (CharaTask* c = lbl_8087F8A0->mHead; c != 0; c = NextChara_unk(c)) {
        if (c->IsActive_unk()) {
            n++;
            mean += c->mPos;
        }
    }
    float inv = 1.0f / (float)n;
    mean.x *= inv;
    mean.y *= inv;
    mean.z *= inv;
    int found = 0;
    float best = 0.0f;
    for (int i = 0; i < 10; i++) {
        const WarLionPlace_unk* e = &lbl_80749B00[i];
        if (e->m08 == a && e->m04 == b) {
            gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(e->mPlace);
            if (place != 0) {
                atn::Vector3 d = place->mPos - mean;
                float len = PSVECSquareMag(&d);
                if (len > best) {
                    best = len;
                    result = place->mPos;
                    found = place->mId;
                }
            }
        }
    }
    if (id != 0) {
        *id = found;
    }
    return result;
}

// inferred: position of the point after `id` in the circuit (place 600 after the last one)
atn::Vector3 Em403WarLion::fn_8032A894(int id, int* next) {
    atn::Vector3 result(lbl_807C7030);
    int place = 0;
    for (int i = 0; i < 10; i++) {
        if (id == lbl_80749B00[i].mPlace) {
            if (i == 9) {
                place = 600;
            } else {
                place = lbl_80749B00[i + 1].mPlace;
            }
        }
    }
    gs::WarpPoint* p = fn_80121F00()->fn_8013C504()->FindPlace_unk(place);
    if (p != 0) {
        result = p->mPos;
    }
    if (next != 0) {
        *next = place;
    }
    return result;
}

// inferred: helpers of the path (vector of points and natural cubic spline). They are weak copies of
// inline code (C names because gmk/CharaPathMove.cpp, game/PathData_unk.cpp, Event/Manager.cpp,
// Event/ActionActorPosition.cpp, gmk/WindyItem.cpp and game/LastCocoonQuadruped.cpp call them); defined
// at the end of this file in the order of the DOL.
extern "C" void fn_8032AF90(WarLionPath_unk* path, std::vector<atn::Vector3>* pts); // inferred: builds the path
extern "C" void fn_8032B7F0(WarLionPath_unk* path, const float* y, WarLionCubic_unk* out); // inferred: solve
extern "C" float fn_8032C1EC(WarLionPath_unk* path, int i);                 // inferred: segment length

// inferred: instantiated here (weak copies 0x8032AB90 and 0x8032ABA4, right after their first use)
template std::vector<atn::Vector3>::vector();
template std::vector<atn::Vector3>::~vector();
// inferred: weak copy 0x8032B314, right after fn_8032AF90 (99.96%: only the message of __allocate,
// lbl_80779F68, a pool of another file). The resize of the lengths (std::vector<float>, weak copy 0x8032BE88)
// follows fn_8032B7F0 by itself (99.86%: the capacity of the dead __recommend_cap_unk in r28 instead of r31,
// and the message of __allocate, lbl_80775A88)
template void std::vector<WarLionCubic_unk>::resize(unsigned int);

namespace std {
// inferred: length check and dead growth of the resize of the lengths, with the capacity as a size_t (unsigned long):
// it stays in the register of the capacity of the real growth, r31 at 0x8032BED8. The check is in a template and not
// in an inline function: its message is in the string pool of the file. Names invented.
template <class T>
inline void __vec_recommend_unk(const vector<T>* v, unsigned int cap, unsigned int n) {
    if (cap < v->max_size() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v->max_size() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = v->max_size();
    }
}
template <class T>
void __vec_check_append_unk(const vector<T>* v, unsigned int need, unsigned int n) {
    unsigned long cap = v->capacity();
    if (need > v->max_size() - cap) {
        __msl_error("vector length error");
    }
    __vec_recommend_unk(v, cap, n);
}
template <>
inline void vector<float>::resize(size_type n) {
    if (n > this->mSize) {
        size_type count = n - this->mSize;
        if (count > this->mCap || this->mSize > this->mCap - count) {
            __vec_check_append_unk(this, __vec_sum_unk(this, count) - this->mCap, count);
        } else {
            this->__append_n_unk(count);
            return;
        }
        __append_realloc_unk(count);
    } else if (n < this->mSize) {
        this->__shrink_unk(n);
    }
}
} // namespace std

// inferred: builds the spline through the points (one cubic per segment and axis, then the lengths)
// inferred: same code as PathSpline_unk::Build_unk of game/PathData_unk.cpp
inline void WarLionBuild_unk(WarLionPath_unk* path, std::vector<atn::Vector3>& list) {
    int n = list.size();
    path->m00 = n;
    const atn::Vector3* pts = &list[0];
    path->m20.resize(n - 1);
    path->m2C.resize(n - 1);
    path->m38.resize(n - 1);
    Event::PathLengths_unk xs(n);
    Event::PathLengths_unk ys(n);
    Event::PathLengths_unk zs(n);
    for (int i = 0; i < n; i++) {
        xs.begin()[(unsigned long)i] = pts[i].x;
        ys.begin()[(unsigned long)i] = pts[i].y;
        zs.begin()[(unsigned long)i] = pts[i].z;
    }
    fn_8032B7F0(path, xs.begin(), path->m20.begin());
    fn_8032B7F0(path, ys.begin(), path->m2C.begin());
    fn_8032B7F0(path, zs.begin(), path->m38.begin());
    path->m08 = pts[0];
    path->m14 = pts[n - 1];
    path->m04 = 0.0f;
    path->m44.resize(n - 1);
    for (int i = 0; i < n - 1; i++) {
        path->m44[i] = fn_8032C1EC(path, i);
        path->m04 += path->m44[i];
    }
}

extern "C" inline void fn_8032AF90(WarLionPath_unk* path, std::vector<atn::Vector3>* list) {
    WarLionBuild_unk(path, *list);
}

// inferred: number of points of the path, and the coefficients of a segment set at once (names invented)
static inline unsigned int PathCount_unk(const WarLionPath_unk* path) {
    return path->m00;
}
static inline void SetCubic_unk(WarLionCubic_unk* cubic, float a, float b, float c, float d) {
    cubic->m0 = a;
    cubic->m1 = b;
    cubic->m2 = c;
    cubic->m3 = d;
}

// inferred: natural cubic spline with unit spacing: tridiagonal system for the first derivatives `c`, then
// the coefficients of each segment (a + b u + c u^2 + d u^3)
// logica revisada 2026-12-23
extern "C" inline void fn_8032B7F0(WarLionPath_unk* path, const float* y, WarLionCubic_unk* out) {
    Event::PathLengths_unk mu(PathCount_unk(path));
    Event::PathLengths_unk z(PathCount_unk(path));
    Event::PathLengths_unk c(PathCount_unk(path));
    mu[0] = 0.5f;
    for (int i = 1; i < path->m00 - 1; i++) {
        mu[i] = 1.0f / (4.0f - mu[i - 1]);
    }
    mu[path->m00 - 1] = 1.0f / (2.0f - mu[path->m00 - 2]);
    z[0] = 3.0f * (y[1] - y[0]) * mu[0];
    for (int i = 1; i < path->m00 - 1; i++) {
        z[i] = (3.0f * (y[i + 1] - y[i - 1]) - z[i - 1]) * mu[i];
    }
    z[path->m00 - 1] = (3.0f * (y[path->m00 - 1] - y[path->m00 - 2]) - z[path->m00 - 2]) * mu[path->m00 - 1];
    c[path->m00 - 1] = z[path->m00 - 1];
    for (int i = path->m00 - 2; i >= 0; i--) {
        c.begin()[(unsigned long)i] =
            z.begin()[(unsigned long)i] - mu.begin()[(unsigned long)i] * c[i + 1];
    }
    for (int i = 0; i < path->m00 - 1; i++) {
        SetCubic_unk(out, y[0], c[i], 3.0f * (y[1] - y[0]) - 2.0f * c[i] - c[i + 1],
                     2.0f * (y[0] - y[1]) + c[i] + c[i + 1]);
        y++;
        out++;
    }
}

// inferred: length of segment `i` as the sum of 64 chords
extern "C" inline float fn_8032C1EC(WarLionPath_unk* path, int i) {
    float len = 0.0f;
    atn::Vector3 prev = path->Eval_unk(i, 0.0f);
    for (int k = 0; k < 64; k++) {
        float u = (float)(k + 1) / 64.0f;
        atn::Vector3 cur = path->Eval_unk(i, u);
        len += (cur - prev).Length_unk();
        atn::VecAssign_unk(prev, cur);
    }
    return len;
}

// inferred: builds the path m1524 through the place `id` and the two next places of the circuit
int Em403WarLion::fn_8032A9F4(WarLionPath_unk* path, int id, int* next) {
    int second = 0;
    int first = 0;
    atn::Vector3 b(lbl_807C7030);
    atn::Vector3 c(lbl_807C7030);
    atn::Vector3 a(lbl_807C7030);
    for (int i = 0; i < 10; i++) {
        if (id == lbl_80749B00[i].mPlace) {
            int j = i + 1;
            if (j == 10) {
                j = 0;
            }
            first = lbl_80749B00[j].mPlace;
            int k = j + 1;
            if (k == 10) {
                k = 0;
            }
            second = lbl_80749B00[k].mPlace;
            break;
        }
    }
    gs::WarpPoint* place = fn_80121F00()->fn_8013C504()->FindPlace_unk(id);
    if (place != 0) {
        a = place->mPos;
    }
    place = fn_80121F00()->fn_8013C504()->FindPlace_unk(first);
    if (place != 0) {
        b = place->mPos;
    }
    place = fn_80121F00()->fn_8013C504()->FindPlace_unk(second);
    if (place != 0) {
        c = place->mPos;
    }
    std::vector<atn::Vector3> pts;
    pts.push_back(a);
    pts.push_back(b);
    pts.push_back(c);
    fn_8032AF90(path, &pts);
    if (next != 0) {
        *next = second;
    }
    return 1;
}

// inferred: index of `id` in the circuit, then advances `index` to the next running point
int Em403WarLion::fn_8032C3CC(int* index, int id) {
    int i;
    for (i = 0; i < 10; i++) {
        if (id == lbl_80749B00[i].mPlace) {
            break;
        }
    }
    int j = (i + *index * 2) % 10;
    while (lbl_80749B00[j].m04 == 0) {
        (*index)++;
        j = (i + *index * 2) % 10;
    }
    return 1;
}

// NONMATCHING: 99.55% - solo la posicion de su constante en .sdata2 (falta el codigo de ruta del final)
int Em403WarLion::vfE4() {
    if (m58C == 16 && mMotion.mTracks[0].m08 < 42.0f) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 97.50% - solo la posicion de su constante en .sdata2 (falta el codigo de ruta del final)
float Em403WarLion::vf90() {
    return 3.6f;
}
