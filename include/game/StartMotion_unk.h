#ifndef GAME_STARTMOTION_UNK_H
#define GAME_STARTMOTION_UNK_H

#include "atn/Model_unk.h"

// inferred: starts `motion` on the first track, alone: the same four steps in some 300 places of the enemies, so the
// original shared them (names invented). `force` starts it again if it is already on; `blend` is what the blend moves in
// a frame
static inline void StartMotion_unk(atn::Model& model, int motion, int loop, int force, float speed = 1.0f, float blend = 0.1f) {
    model.m34C = 1;
    model.mTracks[0].m20 = 1.0f;
    model.mTracks[0].m0C = speed;
    model.fn_80097C08(0, motion, 0.0f, loop, force, 1, blend);
}

// codegen: the same with the speed set after the motion
static inline void StartMotionB_unk(atn::Model& model, int motion, int loop, int force, float speed = 1.0f, float blend = 0.1f) {
    model.m34C = 1;
    model.mTracks[0].m20 = 1.0f;
    model.fn_80097C08(0, motion, 0.0f, loop, force, 1, blend);
    model.mTracks[0].m0C = speed;
}

// inferred: starts a motion with a blend already at `rate` (1.0f: at once), as StartMotion_unk
static inline void BlendMotion_unk(atn::Model& model, int motion, float rate, int loop, int force,
                                    float speed = 1.0f, float blend = 0.1f) {
    model.m34C = 1;
    model.mTracks[0].m20 = 1.0f;
    model.mTracks[0].m0C = speed;
    model.fn_80097C08(0, motion, rate, loop, force, 1, blend);
}

// codegen: BlendMotion_unk with the speed set after the motion
static inline void BlendMotionB_unk(atn::Model& model, int motion, float rate, int loop, int force,
                                     float speed = 1.0f, float blend = 0.1f) {
    model.m34C = 1;
    model.mTracks[0].m20 = 1.0f;
    model.fn_80097C08(0, motion, rate, loop, force, 1, blend);
    model.mTracks[0].m0C = speed;
}

#endif
