#ifndef ATN_COLLIMANAGER_UNK_H
#define ATN_COLLIMANAGER_UNK_H

#include "atn/ColliBase.h"
#include "std/new.h"

// The collision world of the game (atn/ColliBaseFunc_unk.cpp); the game reads mResults (gmk/Lemon,
// game/EnemyFieldMagician) and sets m9034 (game/GameTask). The queries are the extern "C" functions
// fn_8004xxxx of that unit. Names invented.

// inferred: fixed array of shapes (count + 0x800 pointers)
struct ColliPtrArray_unk {
    ColliPtrArray_unk() : mCount(0) {}
    // inferred: removes the first occurrence, keeping the order
    void Erase_unk(atn::ColliBase* colli) {
        atn::ColliBase** end = &mData[mCount];
        atn::ColliBase** p = mData;
        while (p != end && *p != colli) {
            p++;
        }
        if (p != end) {
            unsigned int i = p - mData;
            for (; i < mCount - 1; i++) {
                mData[i] = mData[i + 1];
            }
            mCount = mCount - 1;
        }
    }

    unsigned int Size_unk() const { return mCount; }
    // inferred: appends (the element is passed by reference)
    void PushBack_unk(atn::ColliBase* const& colli) {
        new (&mData[mCount]) atn::ColliBase*(colli);
        mCount++;
    }

    unsigned int mCount;
    atn::ColliBase* mData[0x800];
};

// inferred: grid cell range of a query (same form as ColliBase::m10-m18)
struct ColliCell_unk {
    ColliCell_unk() : x(-1), z(-1), size(-1) {}
    int x;
    int z;
    int size;
};

struct Segment_unk;

// inferred: the collision manager (0x9038 bytes, lbl_8087EE98)
struct ColliManager_unk {
    int fn_8004CB70(atn::ColliBase*);
    void fn_8004CBB0(atn::ColliBase*);
    int fn_8004CCA0(atn::ColliResult_unk*, int, const atn::ColliSphereShape_unk*, unsigned int, const atn::ColliBase*, int);
    int fn_8004CD5C(atn::ColliResult_unk*, int, const atn::ColliSphereShape_unk*, unsigned int, const atn::ColliBase*,
                    int, const ColliCell_unk*);
    int fn_8004CF3C(atn::ColliResult_unk*, int, const Segment_unk*, unsigned int, const atn::ColliBase*, int, const ColliCell_unk*);
    void fn_8004D124();
    void fn_8004D258(int, int, int, int, int);
    int fn_8004D314(atn::Vector3*, const atn::Vector3*, const atn::Vector3*, unsigned int, const atn::ColliBase*, int, float);
    int fn_8004D388(atn::ColliResult_unk*, const atn::Vector3*, const atn::Vector3*, unsigned int, const atn::ColliBase*, int, float);
    int fn_8004ECC0(atn::Vector3*, const atn::Vector3*, const atn::Vector3*, unsigned int, const atn::ColliBase*, int);
    int fn_8004ED34(atn::ColliResult_unk*, const atn::Vector3*, const atn::Vector3*, unsigned int, const atn::ColliBase*, int);
    // inferred: the same queries with the points by reference (ControlCharge, ControlMoveCursor, DropItem)
    int fn_8004ECC0(atn::Vector3* hit, const atn::Vector3& from, const atn::Vector3& to, unsigned int mask,
                    const atn::ColliBase* ignore, int attr) {
        return fn_8004ECC0(hit, &from, &to, mask, ignore, attr);
    }
    int fn_8004ED34(atn::ColliResult_unk* result, const atn::Vector3& from, const atn::Vector3& to, unsigned int mask,
                    const atn::ColliBase* ignore, int attr) {
        return fn_8004ED34(result, &from, &to, mask, ignore, attr);
    }
    ColliManager_unk() {
        mBounds.m00 = 0;
        m902C = -1.0f;
        m9030 = 0;
        m9034 = 1;
    }

    ColliPtrArray_unk mAll;    // 0x0000: every shape
    ColliPtrArray_unk mActive; // 0x2004: shapes with flag 1 (rebuilt by fn_8004D124)
    atn::ColliResult_unk mResults[0x100]; // 0x4008
    atn::ColliTreeBounds_unk mBounds; // 0x9008: grid of the collision trees and of the shapes
    float m902C;   // inferred: height limit of the segment hits (used when m9030 is set)
    int m9030;
    int m9034;     // inferred: sets flag 1 of the floor hits
};

extern "C" ColliManager_unk* lbl_8087EE98;

extern "C" void fn_8004C9B4(); // inferred: creates the manager

#endif
