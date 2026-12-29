#ifndef GAME_AIMRESULT_UNK_H
#define GAME_AIMRESULT_UNK_H

#include "atn/RenderManager.h"
#include "math/Vec.h"

// inferred: result of a query (28 bytes: three -1 and four 0) that Em206EggMonster::fn_802C5F5C and
// LastCocoonImago::fn_8045EDEC build and never read: the original keeps the seven dead stores
// (0x802C5FD4-0x802C5FEC, 0x8045EE5C-0x8045EE74) and the bigger frame. Names invented
struct AimResult_unk {
    AimResult_unk() : m00(-1), m04(-1), m08(-1), m0C(0), m10(0), m14(0), m18(0) {}
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
    int m18;
};

// inferred: nothing blocks the line from `from` to `to`, stopped `radius` before it (game/GameEventScript.cpp)
extern "C" int fn_803ABE54(const atn::Vector3* from, const atn::Vector3* to, float radius);

// inferred: screen position of `pos`
static inline atn::Vector3 ToScreen_unk(const atn::Vector3& pos) {
    atn::Vector3 r = atn::RenderManager::instance_->GetScreenPosition(pos);
    return r;
}

#endif
