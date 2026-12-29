#ifndef GMK_ITEMPICKUP_UNK_H
#define GMK_ITEMPICKUP_UNK_H

// inferred: helpers of the items on the ground (gmk/WindyItem, gmk/RandomItem; file name invented)
#include "math/Vec.h"
#include "game/Inventory.h"

// codegen: small helpers of vf10 (levels of inline from the stack and the registers of the original; names invented)
inline float Distance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).Length_unk();
}
static inline void VecPut_unk(atn::Vector3& d, const atn::Vector3& v) {
    d = v;
}
// inferred: map of the items being added to the inventory (name invented)
inline void SetSource_unk(Inventory* inv, int set, int type, int map, int point) {
    inv->mDB14 = set;
    inv->mDB18 = type;
    inv->mDB1C = map;
    inv->mDB20 = point;
    inv->mDB24 = 0;
    inv->mDB28 = 0;
}
static inline bool IsLook2_unk(int m) {
    int mode = m;
    return mode == 3 || mode == 1 || mode == 4;
}

#endif
