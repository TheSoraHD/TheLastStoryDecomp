#ifndef GMK_GIMMICKEFFECT_UNK_H
#define GMK_GIMMICKEFFECT_UNK_H

// inferred: effects of the gimmicks (file name invented)
#include "atn/EffectManager.h"

// inferred: plays an effect at the model (name invented)
static inline void PlayEfp_unk(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model) {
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

#endif
