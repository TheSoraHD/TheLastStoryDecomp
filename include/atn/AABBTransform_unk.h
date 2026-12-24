#ifndef ATN_AABBTRANSFORM_UNK_H
#define ATN_AABBTRANSFORM_UNK_H

// inferred: box of a transformed box (weak copy 0x8008F5F8 in atn/Model.cpp; inlined in atn/Model and
// atn/ModelInstance fn_8009EE30)
#include "atn/AABB_unk.h"

extern "C" void PSMTXMultVecArray(const Mtx, const atn::Vector3*, atn::Vector3*, unsigned int);

// inferred: bounding box of `box` transformed by `m` (its eight corners)
inline atn::AABB_unk fn_8008F5F8(const atn::AABB_unk& box, const atn::Matrix3x4& m) {
    float maxZ = box.mMax.z;
    float maxY = box.mMax.y;
    float maxX = box.mMax.x;
    float minX = box.mMin.x;
    float minY = box.mMin.y;
    float minZ = box.mMin.z;
    atn::Vector3 corners[8];
    corners[0] = atn::Vector3(maxX, maxY, maxZ);
    corners[1] = atn::Vector3(minX, maxY, maxZ);
    corners[2] = atn::Vector3(maxX, minY, maxZ);
    corners[3] = atn::Vector3(minX, minY, maxZ);
    corners[4] = atn::Vector3(maxX, maxY, minZ);
    corners[5] = atn::Vector3(minX, maxY, minZ);
    corners[6] = atn::Vector3(maxX, minY, minZ);
    corners[7] = atn::Vector3(minX, minY, minZ);
    PSMTXMultVecArray(m.m, corners, corners, 8);
    atn::Vector3 max(corners[0]);
    atn::Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[1].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[2].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[3].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[4].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[5].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[6].x);
    __VecMinMax(&min.x, &max.x, &min.x, &max.x, &corners[7].x);
    return atn::AABB_unk(min, max);
}

#endif
