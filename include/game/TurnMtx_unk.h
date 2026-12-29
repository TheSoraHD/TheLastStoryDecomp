#ifndef GAME_TURNMTX_UNK_H
#define GAME_TURNMTX_UNK_H

#include "game/TransMtx_unk.h"
#include "game/HitUtil_unk.h"

// inferred: bodies of the two functions declared in game/TransMtx_unk.h, for the units that emit or inline them
extern "C" inline void fn_800F80B8(MtxPtr mtx, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    MakeRotZYX_unk(p, rot);
    PSMTXConcat(mtx, p->m, t.m);
    *(atn::Matrix3x4*)mtx = t;
}
extern "C" inline void fn_800F8290(MtxPtr mtx, float x, float y, float z) {
    atn::Vector3 v(x, y, z);
    Mtx s;
    PSMTXScale(s, v.x, v.y, v.z);
    Mtx t;
    PSMTXConcat(mtx, s, t);
    __MtxCopy(mtx, t);
}

#endif
