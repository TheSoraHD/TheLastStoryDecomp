#ifndef GAME_KRAKENHELPERS_UNK_H
#define GAME_KRAKENHELPERS_UNK_H

#include "atn/EffectApi_unk.h"
#include "atn/EffectManager.h"
#include "atn/Model_unk.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"

// Helpers that the two versions of the kraken share (names invented).
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector

// inferred: white effect at a place of the world
static inline void PlayEffectAt_unk(void* owner, int id, atn::EfpFile* efp, const atn::Vector3& pos, float scale) {
    fn_80232B7C(owner, id);
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(efp, 0, 0, pos, lbl_807C7030, color, -1, -1, 1, scale);
}

// inferred: clears flags of a model
inline void ClearModelFlag_unk(atn::Model* model, unsigned int flag) {
    model->mFlags &= ~flag;
}

#endif
