#ifndef ATN_AABBTRANSFORM_UNK_H
#define ATN_AABBTRANSFORM_UNK_H

// inferred: box of a transformed box (weak copy 0x8008F5F8 in atn/Model.cpp; inlined in atn/Model and
// atn/ModelInstance fn_8009EE30)
#include "atn/AABB_unk.h"

extern "C" void PSMTXMultVecArray(const Mtx, const atn::Vector3*, atn::Vector3*, unsigned int);

// inferred: one corner of a box; name invented
inline atn::Vector3 Corner_unk(const float& x, const float& y, const float& z) {
    return atn::Vector3(x, y, z);
}

// inferred: bounding box of `box` transformed by `m` (its eight corners)
inline atn::AABB_unk fn_8008F5F8(const atn::AABB_unk& box, const atn::Matrix3x4& m) {
    atn::Vector3 corners[8];
    corners[0] = Corner_unk(box.mMax.x, box.mMax.y, box.mMax.z);
    corners[1] = Corner_unk(box.mMin.x, box.mMax.y, box.mMax.z);
    corners[2] = Corner_unk(box.mMax.x, box.mMin.y, box.mMax.z);
    corners[3] = Corner_unk(box.mMin.x, box.mMin.y, box.mMax.z);
    corners[4] = Corner_unk(box.mMax.x, box.mMax.y, box.mMin.z);
    corners[5] = Corner_unk(box.mMin.x, box.mMax.y, box.mMin.z);
    corners[6] = Corner_unk(box.mMax.x, box.mMin.y, box.mMin.z);
    corners[7] = Corner_unk(box.mMin.x, box.mMin.y, box.mMin.z);
    PSMTXMultVecArray(m.m, corners, corners, 8);
    atn::Vector3 max(corners[0]);
    atn::Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &corners[1].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[2].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[3].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[4].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[5].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[6].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[7].x, &min.x, &max.x);
    return atn::AABB_unk(min, max);
}

#endif
