#ifndef GAME_SPIDERHELPERS_UNK_H
#define GAME_SPIDERHELPERS_UNK_H

#include "atn/EffectManager.h"
#include "atn/EffectApi_unk.h"
#include "game/Em202SpiderBase.h"
#include "game/PlayerTask.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"

// Helpers that the spiders (Em202*) share; names invented.
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);

// inferred: front direction of a character, and its dot product with the way to `pos`
static inline atn::Vector3 FrontDir_unk(CharaTask* self) {
    atn::Vector3 fwd(0.0f, 0.0f, 1.0f);
    Mtx m;
    float ry = self->mRot.y;
    PSMTXRotRad(m, 'y', ry);
    PSMTXMultVec(m, &fwd, &fwd);
    return fwd;
}
static inline float FrontDot_unk(CharaTask* self, const atn::Vector3& pos) {
    atn::Vector3 fwd(0.0f, 0.0f, 1.0f);
    Mtx m;
    float ry = self->mRot.y;
    PSMTXRotRad(m, 'y', ry);
    PSMTXMultVec(m, &fwd, &fwd);
    atn::Vector3 d(pos - self->mPos);
    return PSVECDotProduct(&d, &fwd);
}

// inferred: effect `id` of the character on its model
static inline void PlayModelEffect_unk(CharaTask* self, int id, atn::EfpFile* efp) {
    fn_80232B7C(self, id);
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
    lbl_8087F3C0->fn_8023A8B4(efp, &self->mMotion, 0, pos, rot, color, -1, -1, 1, 1.0f);
}

// inferred: mix of two colours
static inline SpiderBaseColor_unk Lerp_unk(const SpiderBaseColor_unk& a, const SpiderBaseColor_unk& b, float t) {
    return (b - a) * t + a;
}

// inferred: vector in the xz plane
inline void SetFlat_unk(atn::Vector3& v, float x, float z) {
    v.z = z;
    v.x = x;
    v.y = 0.0f;
}

#endif
