#ifndef GAME_BEASTHELPERS_UNK_H
#define GAME_BEASTHELPERS_UNK_H

#include "atn/LH_Motion.h"
#include "atn/Model_unk.h"
#include "atn/MotionBuffer.h"
#include "math/Vec.h"
#include "math/VecAssign_unk.h"

// Steps shared by the four-legged enemies (Em401_01_WhiteLeoPard, Em403WarLion, QuadrupedTask and
// LastCocoonQuadruped); names invented.

// inferred: length of a motion, never 0 (30 frames when the model does not have it)
static inline float GetMotionLength_unk(atn::Model* model, int id) {
    atn::LH_Motion* motion = model->fn_80097D40(id);
    float length = motion != 0 ? motion->fn_800A08D4() : 30.0f;
    if (length == 0.0f) {
        length = 1.0f;
    }
    return length;
}

// inferred: `x` between 0 and 1
static inline float Clamp01_unk(float x) {
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    return x;
}

// inferred: rotations of the nodes as quaternions: the one of a pose, around the x axis, and q = rot * q
extern "C" void C_QUATRotAxisRad(atn::Quaternion_unk* q, const atn::Vector3* axis, float rad);
static inline atn::Quaternion_unk RotOf_unk(const atn::MotionBuffer& node) {
    return node.m10;
}
static inline atn::Quaternion_unk QuatRotX_unk(float rad) {
    atn::Quaternion_unk q;
    atn::Vector3 axis(1.0f, 0.0f, 0.0f);
    C_QUATRotAxisRad(&q, &axis, rad);
    return q;
}
static inline void PreRotate_unk(atn::Quaternion_unk& q, const atn::Quaternion_unk& rot) {
    PSQUATMultiply(&rot, &q, &q);
}

// inferred: `dir` turned by `m`
static inline atn::Vector3 MultVec_unk(const Mtx m, const atn::Vector3& dir) {
    atn::Vector3 v;
    atn::VecAssign_unk(v, dir);
    PSMTXMultVec(m, &v, &v);
    return v;
}

// inferred: the ground test of the move (attribute 0x1A of the polygon hit)
inline bool BeastIsLanded_unk(const atn::ColliResult_unk& result) {
    bool landed = false;
    if (result.m34 != 0 && result.m34->mId == 0x1A) {
        landed = true;
    }
    return landed;
}

#endif
