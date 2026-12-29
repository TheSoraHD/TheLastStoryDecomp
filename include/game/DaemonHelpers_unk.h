#ifndef GAME_DAEMONHELPERS_UNK_H
#define GAME_DAEMONHELPERS_UNK_H

#include "atn/Model_unk.h"
#include "math/Vec.h"

// Helpers that the units of Em203 share (names invented).

// inferred: frame of the first track
static inline float FrameOf_unk(const atn::Model& model) {
    return model.mTracks[0].m08;
}

// codegen: quotient through an inline (registers of the frame and of the constant in the movement tests)
static inline float Div2_unk(float a, float b) {
    float q = a / b;
    return q;
}

// inferred: `v` divided by `length`
static inline atn::Vector3 Part_unk(const atn::Vector3& v, float length) {
    float inv = 1.0f / length;
    return v * inv;
}

#endif
