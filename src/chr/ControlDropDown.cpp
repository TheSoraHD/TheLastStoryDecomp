#include "atn/RenderSetting_unk.h"
#include "atn/ColliManager_unk.h"
#include "math/VecAssign_unk.h"
#include "chr/ControlDropDown.h"
#include "game/GameVoice.h"
#include "game/GameScene.h"
#include "game/CharaManager.h"
#include "game/GameTask.h"
#include "atn/ColliBase.h"
#include "game/BattleTask.h"

extern "C" int rand();
extern "C" void PSVECCrossProduct(const atn::Vector3* a, const atn::Vector3* b, atn::Vector3* axb);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: length
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0;    // inferred: player manager
namespace MP {
struct Manager2; // MP/Manager2.h
}
extern "C" MP::Manager2* lbl_8087F610;
class BattleTask;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" GameTask* lbl_8087F430;
extern "C" atn::RenderConfig* lbl_8087EFA8;
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;

// inferred: random float in [0, max] (name invented)
static inline float RandTo_unk(float max) {
    return max * ((float)(rand() % 1001) / 1000.0f);
}
// inferred: normalizes unless the vector is (almost) zero; name invented
static inline void SafeNormalize_unk(atn::Vector3* v) {
    if ((float)__fabs(PSVECSquareMag(v)) < 1.1920929e-7f) {
        return;
    }
    PSVECNormalize(v, v);
}

// inferred: vector rotated by a matrix (by value; name invented)
static inline atn::Vector3 RotY_unk(Mtx m, const atn::Vector3& v) {
    atn::Vector3 r(v);
    PSMTXMultVec(m, &r, &r);
    return r;
}

// inferred: the same with the vector first (the arguments are evaluated from right to left)
static inline atn::Vector3 RotYm_unk(const atn::Vector3& v, Mtx m) {
    atn::Vector3 r(v);
    PSMTXMultVec(m, &r, &r);
    return r;
}
// inferred: front direction for a rotation around y (name invented; as in game/ChaserNpc.cpp)
static inline atn::Vector3 Front_unk(const float& ry) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', ry);
    PSMTXMultVec(m, &v, &v);
    return v;
}

namespace chr {

// inferred: speed of the character through an inline (mChara in r6 as in the original; name invented)
static inline float SpeedOf_unk(Chara_unk* chara) {
    return chara->m570;
}

// inferred: the last velocity update through VecAssign_unk (stored z of the temporary)
ControlDropDown::ControlDropDown(Chara_unk* chara, const atn::Vector3& vel)
    : ControlBase(chara), mVel(vel), mFrames(0), mStart(0.0f, 0.0f, 0.0f), mFallSpeed(5.0f), m2C(0), m2D(0),
      mSlowFrames(0) {
    chara->m560 = 0x5A;
    Motion_unk* motion = &mChara->mMotion;
    motion->m34C = 1;
    motion->mTracks[0].m20 = 1.0f;
    motion->mTracks[0].m0C = 1.0f;
    motion->fn_80097C08(0, 0x68, 0.0f, 0, 0, 1, 0.1f);
    m08 = SpeedOf_unk(mChara);
    mVel.y = 0.0f;
    mStart = chara->mPos - vel * 5.0f - mChara->m574 * 3.0f;
    atn::Vector3 v = mChara->m574;
    v.y += -0.015f;
    atn::VecAssign_unk(mChara->m574, v);
}

inline void ControlDropDown::Land_unk(Motion_unk* motion) {
    motion->fn_80097C08(0, 0x69, 0.0f, 0, 0, 1, 0.1f);
    if (!mChara->mFlag3 && lbl_8087F498 != 0 && rand() % 2 == 0) {
        lbl_8087F498->fn_803EA77C(mChara, 0xE, 0, 1.0f, 10.0f);
    }
}

inline void ControlDropDown::End_unk() {
    if ((unsigned int)(mChara->mType - 2) <= 1) {
        mChara->SetHit_unk(0);
        mChara->fn_8015495C(0, 1, 1, 1);
    }
}

// inferred: session manager by reference (the original reads the global again); names invented
static inline MP::Manager2* const& Mp_unk() {
    return lbl_8087F610;
}
// inferred: setters of the position and of the movement of a character (names invented)
static inline void SetPos_unk(CharaTask* c, const atn::Vector3& v) {
    c->mPos = v;
}
static inline void SetMove_unk(CharaTask* c, const atn::Vector3& v) {
    c->m574 = v;
}
// inferred: collision manager (name invented)
static inline ColliManager_unk* Colli_unk() {
    return lbl_8087EE98;
}
// inferred: frames of slow fall before the character is considered landed (name invented)
static inline bool IsOver_unk(const MP::Manager2* mp, int frames) {
    return frames > (mp != 0 ? 25 : 45);
}
// The end tests read the frame with GetMotionFrame (loaded before fn_80097D7C, as in the original).
int ControlDropDown::vf0C() {
    Motion_unk* motion = &mChara->mMotion;
    float speed = 0.0f;
    float scale = 1.0f;
    if (motion->mTracks[0].m00 == 0x68) {
        mFrames++;
        if (mChara->m574.y > -0.01f) {
            Land_unk(motion);
        } else {
            atn::Vector3 v = mChara->m574;
            v += mVel;
            mChara->m574 = v;
        }
        CharaTask* chara = mChara;
        if (chara->mType != 2 && lbl_8087F430 != 0 && (lbl_8087F430->mFlags & 2) == 2) {
            atn::Vector3 d = chara->mPos - mStart;
            int lost = d.y < -500.0f;
            if (IsOver_unk(lbl_8087F610, mSlowFrames)) {
                if (Mp_unk() != 0) {
                    Land_unk(motion);
                    m2D = 1;
                } else {
                    lost = 1;
                }
            }
            if (mChara->mType == 0 && !lost) {
                atn::Vector3 top;
                atn::Vector3 bottom;
                bottom = top = mChara->mPos;
                bottom.y -= 500.0f;
                if (Colli_unk()->fn_8004ED34(0, &top, &bottom, mChara->fn_80179D44() | 0x80000000, 0, 0) == 0) {
                    lost = 1;
                    for (int i = 0; i < 4; i++) {
                        Mtx m;
                        PSMTXRotRad(m, 'y', 1.5707964f * i);
                        bottom = top = mChara->mPos + RotY_unk(m, atn::Vector3(0.0f, 0.0f, 2.0f));
                        bottom.y -= 500.0f;
                        ColliManager_unk* colli = Colli_unk();
                        if (colli->fn_8004ED34(0, &top, &bottom, mChara->fn_80179D44() | 0x80000000, 0, 0)) {
                            lost = 0;
                            break;
                        }
                    }
                }
            }
            if (lost && lbl_8087F430->fn_80370174(0x12B) == 0) {
                SetPos_unk(mChara, mStart);
                SetMove_unk(mChara, lbl_807C7030);
                mVel = lbl_807C7030;
                if (mChara->mType != 0) {
                    CharaTask* leader = lbl_8087F8A0 != 0 ? (CharaTask*)lbl_8087F8A0->mHead : 0;
                    if (leader != 0) {
                        Mtx r;
                        PSMTXRotRad(r, 'y', RandTo_unk(6.2831855f));
                        SetPos_unk(mChara, leader->mPos + RotYm_unk(Front_unk(leader->mRot.y), r) * 5.0f);
                    }
                } else {
                    if (lbl_8087EE98 != 0) {
                        atn::Vector3 fwd = Front_unk(mChara->mRot.y);
                        atn::Vector3 up(0.0f, 1.0f, 0.0f);
                        atn::Vector3 side;
                        PSVECCrossProduct(&up, &fwd, &side);
                        SafeNormalize_unk(&side);
                        atn::ColliResult_unk result;
                        for (int i = 0; i < 4; i++) {
                            float t = 30.0f * (i + 1);
                            if (lbl_8087EE98->fn_8004ED34(&result, &(mStart + up * t), &(mStart + fwd * t - up * t * 2.0f), 0x80000000, 0, 0) &&
                                PSVECDotProduct(&result.m28, &up) >= 0.8660254f) {
                                SetPos_unk(mChara, result.m10);
                                break;
                            }
                            if (lbl_8087EE98->fn_8004ED34(&result, &(mStart + up * t), &(mStart - fwd * t - up * t * 2.0f), 0x80000000, 0, 0) &&
                                PSVECDotProduct(&result.m28, &up) >= 0.8660254f) {
                                SetPos_unk(mChara, result.m10);
                                break;
                            }
                            if (lbl_8087EE98->fn_8004ED34(&result, &(mStart + up * t), &(mStart + side * t - up * t * 2.0f), 0x80000000, 0, 0) &&
                                PSVECDotProduct(&result.m28, &up) >= 0.8660254f) {
                                SetPos_unk(mChara, result.m10);
                                break;
                            }
                            if (lbl_8087EE98->fn_8004ED34(&result, &(mStart + up * t), &(mStart - side * t - up * t * 2.0f), 0x80000000, 0, 0) &&
                                PSVECDotProduct(&result.m28, &up) >= 0.8660254f) {
                                SetPos_unk(mChara, result.m10);
                                break;
                            }
                        }
                    }
                    GameScene* routes = lbl_8087F430 != 0 ? (GameScene*)lbl_8087F430->m10D8 : 0;
                    if (routes != 0) {
                        int point = routes->fn_803C1560(&mChara->mPos, 0, 0, 0, 0, -1.0f);
                        if (point > 0) {
                            SetPos_unk(mChara, routes->fn_803C11A4(point));
                        }
                    }
                }
            }
        }
    } else {
        int end = mFrames < 8;
        if (motion->fn_80097D40(0x69) == 0 || motion->GetMotionFrame(0) >= motion->fn_80097D7C(0) - 5.0f) {
            end = 1;
        }
        if (mChara->mType == 0 && mChara->fn_80178078() > 0.6f &&
            motion->GetMotionFrame(0) >= motion->fn_80097D7C(0) - 5.0f) {
            end = 1;
        }
        if (end) {
            End_unk();
            return 1;
        }
        speed = 0.3f * mVel.Length_unk();
    }
    atn::Vector3 pos = mChara->mPos;
    mChara->vf34(mChara->mRot, m2C, speed, scale);
    mFallSpeed += 0.4f * ((pos.y - mChara->mPos.y) - mFallSpeed);
    float dt = lbl_8087EFA8->m3A4;
    if (mFallSpeed < 0.3f * dt) {
        m2C = 1;
        mSlowFrames++;
    }
    if (motion->mTracks[0].m00 == 0x68) {
        atn::Vector3 from = pos;
        atn::Vector3 to = mChara->mPos;
        if (lbl_8087F048 != 0) {
            lbl_8087F048->fn_8010A308(&from, &to, mChara->m5B0);
        }
    }
    return 0;
}

ControlDropDownQuadruped::ControlDropDownQuadruped(Chara_unk* chara, const atn::Vector3& vel)
    : ControlDropDown(chara, vel) {}

int ControlDropDownQuadruped::vf0C() {
    float frame;
    float speed = 0.0f;
    float scale = 1.6f;
    Motion_unk* motion = &mChara->mMotion;
    frame = motion->mTracks[0].m08;
    if (frame >= motion->fn_80097D7C(0)) {
        End_unk();
        return 1;
    }
    if (motion->mTracks[0].m08 <= 14.0f) {
        atn::Vector3 v = mChara->m574;
        v += mVel;
        mChara->m574 = v;
        speed = 1.0f;
    }
    atn::Vector3 pos = mChara->mPos;
    mChara->vf34(mChara->mRot, 0, speed, scale);
    return 0;
}

} // namespace chr
