#ifndef GAME_CHASERHELPERS_UNK_H
#define GAME_CHASERHELPERS_UNK_H

#include "math/Color4f_unk.h"
#include "math/Vec.h"

// Helpers that ChaserGuard and ChaserNpc share (names invented).

// inferred: colour as 0xAARRGGBB
static inline unsigned int ToU8_unk(float f) {
    return (f >= 1.0f) ? 255 : (f <= 0.0f) ? 0 : (unsigned int)(f * 255.0f + 0.5f);
}
static inline unsigned int ToArgb_unk(const Color4f_unk& c) {
    unsigned int r = ToU8_unk(c.r);
    unsigned int g = ToU8_unk(c.g);
    unsigned int b = ToU8_unk(c.b);
    unsigned int a = ToU8_unk(c.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// inferred: front direction of a character; `m` is left with its rotation
static inline atn::Vector3 GetFrontOf_unk(Mtx m, CharaTask* chara) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    PSMTXRotRad(m, 'y', chara->mRot.y);
    PSMTXMultVec(m, &v, &v);
    return v;
}

#endif
