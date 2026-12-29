#ifndef GAME_THREADMATRIX_UNK_H
#define GAME_THREADMATRIX_UNK_H

#include "game/VecHelpers_unk.h"

// codegen: turns a matrix in place (Em202ForestSpider and Em206EggMonster; every step is an inline of its own: stack order).
static inline void RotateZYX2_unk(atn::Matrix3x4& d, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    MtxPtr dst = d.m;
    p->SetIdentity();
    RotateAxes_unk(*p, rot);
    PSMTXConcat(dst, p->m, t.m);
    d = t;
}

#endif
