#ifndef GAME_QUARKHELPERS_UNK_H
#define GAME_QUARKHELPERS_UNK_H

#include "atn/ColliBase.h"
#include "atn/EffectManager.h"
#include "atn/Model_unk.h"
#include "game/GameScene.h"
#include "game/GameTask.h"
#include "game/PlayerList_unk.h"
#include "math/Vec.h"

// Helpers that EnemyQuarkSecond and EnemyQuarkStand share (names invented).
extern "C" double sqrt(double x);

// codegen: the character can be targeted (CharaTask::CanAct_unk; as int expressions, which give the copied
// zero of the original: li r6, 0; mr r5, r6 at 0x8033F24C and 0x80349C84)
inline int QuarkIsOff_unk(CharaTask* c) {
    return (c->mFlags & 4) == 4 || (c->mFlags & 1) == 1;
}
inline int QuarkIsGrabbed_unk(CharaTask* c) {
    return c->m55C == 6 && c->m560 == 28;
}
inline int QuarkCanTarget_unk(CharaTask* c) {
    return QuarkIsOff_unk(c) == 0 && (c->mStatus.m0C & 0x20) != 0x20 && QuarkIsGrabbed_unk(c) == 0;
}

// inferred: front direction of a character
static inline atn::Vector3 QuarkFrontOf_unk(CharaTask* c) {
    atn::Vector3 dir(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(c->mRot.y);
    PSMTXMultVec(m.m, &dir, &dir);
    return dir;
}

// codegen: the same with a plain Mtx and the yaw in a local (scheduling of PSMTXRotRad)
static inline atn::Vector3 QuarkFrontY_unk(CharaTask* c) {
    atn::Vector3 dir(0.0f, 0.0f, 1.0f);
    Mtx m;
    float rotY = c->mRot.y;
    PSMTXRotRad(m, 'y', rotY);
    PSMTXMultVec(m, &dir, &dir);
    return dir;
}

// inferred: shape of a capsule
static inline atn::ColliCapsuleShape_unk QuarkGetCapsule_unk(atn::ColliCapsule& c) {
    atn::ColliCapsuleShape_unk cap;
    cap.mStart = c.m3C;
    cap.mEnd = c.m48;
    cap.mRadius = c.m54;
    return cap;
}
static inline void QuarkSetCapsule_unk(atn::ColliCapsule& c, const atn::ColliCapsuleShape_unk& cap) {
    c.m3C = cap.mStart;
    c.m48 = cap.mEnd;
    c.m54 = cap.mRadius;
}

// inferred: the motion is within `frames` of its end
static inline bool QuarkNearEnd_unk(atn::Model* model, float frames) {
    float end = model->fn_80097D7C(0);
    bool ok = false;
    if (model->mTracks[0].m08 >= end - frames) {
        ok = true;
    }
    return ok;
}

// inferred: distance in the xz plane
static inline float QuarkDistXZ_unk(const atn::Vector3& to, const atn::Vector3& from) {
    atn::Vector3 d(to.x - from.x, to.y - from.y, to.z - from.z);
    return sqrt(d.x * d.x + d.z * d.z);
}

// codegen: place `id` of the route table (`places` declared before the loop: registers)
static inline gs::WarpPoint* QuarkFindPlace_unk(int id) {
    GameScene* table = lbl_8087F430->m10D8;
    gs::WarpPoint* places;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

// inferred: speed of an effect
static inline void QuarkEffectSpeed_unk(atn::EfpFile* efp, float speed) {
    ((atn::EffectManager*)lbl_8087F3C0)->fn_8023A254(efp, 0, speed);
}

#endif
