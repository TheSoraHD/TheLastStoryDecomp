#ifndef GAME_TRANSMTX_UNK_H
#define GAME_TRANSMTX_UNK_H

#include "math/Vec.h"

extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);

// inferred: translation matrix by value (defined in game/BattleTask.cpp at 0x800F80A8; the other units that use
// it inline it and emit a weak copy the linker drops). Formerly copied in every unit (permuta-20261207)
extern "C" inline atn::Matrix3x4 fn_800F80A8(const atn::Vector3* pos) {
    atn::Matrix3x4 m;
    PSMTXTrans(m.m, pos->x, pos->y, pos->z);
    return m;
}

#endif
