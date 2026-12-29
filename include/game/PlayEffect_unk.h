#ifndef GAME_PLAYEFFECT_UNK_H
#define GAME_PLAYEFFECT_UNK_H

#include "math/Constants_unk.h"
#include "atn/EffectManager.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"

// inferred: an effect on a model with no offset and a white colour: the same steps in some 40 units of the enemies,
// so the original shared them (name invented)
static inline void PlayEffect_unk(atn::EffectManager* effects, atn::EfpFile* efp, atn::Model* model) {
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
    effects->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// codegen: on the effect manager of the game; the instance is read after the colour is set, not before
static inline void PlayEffect_unk(atn::EfpFile* efp, atn::Model* model, float scale = 1.0f) {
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
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, scale);
}

// codegen: the same with the colour declared first (order of the three locals in the stack)
static inline void PlayEffectB_unk(atn::EfpFile* efp, atn::Model* model, float scale = 1.0f) {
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
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, scale);
}

// inferred: at a place of the world, white
static inline void PlayEffectAt_unk(atn::EfpFile* efp, const atn::Vector3& pos, const atn::Vector3& rot) {
    Color4f_unk color;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(efp, 0, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: the same with the zero vector of the game (lbl_807C7030) as the offset and the rotation
static inline void PlayEffectZero_unk(atn::EfpFile* efp, atn::Model* model, float scale = 1.0f) {
    Color4f_unk color(1.0f, 1.0f, 1.0f, 1.0f);
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, lbl_807C7030, lbl_807C7030, color, -1, -1, 1, scale);
}
// codegen: with the effect manager read after the colour and before the arguments
static inline void PlayEffectZeroB_unk(atn::EfpFile* efp, atn::Model* model, float scale = 1.0f) {
    Color4f_unk color(1.0f, 1.0f, 1.0f, 1.0f);
    atn::EffectManager* mgr = lbl_8087F3C0;
    mgr->fn_8023A8B4(efp, model, 0, lbl_807C7030, lbl_807C7030, color, -1, -1, 1, scale);
}

#endif
