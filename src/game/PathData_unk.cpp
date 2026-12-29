// inferred file name (splits-auto): cubic paths of the events (Event/Path), built from the "pos_x",
// "pos_y", "pos_z" and "rot_y" keys of their points.
#include "Event/Node.h"
#include "Event/Sequence.h"
#include "Event/PathSpline.h"
#include "Event/Path.h"
#include "math/Vec.h"
#include "std/vector.h"

// inferred: cubic of one segment and axis (the class of Event::PathSpline_unk: the weak vector code of the
// spline is shared with game/Em403WarLion.cpp)
using Event::PathCubic_unk;
// inferred: value of the cubic at `u` (this file evaluates it from the highest power)
inline float EvalCubic_unk(const PathCubic_unk& c, float u) { return u * (u * (c.m3 * u + c.m2) + c.m1) + c.m0; }
// inferred: clear of a vector of elements without destructor (as PathVec_unk::Clear_unk)
template <class T>
inline void ClearVec_unk(std::vector<T>& v) {
    unsigned int n = v.mSize;
    unsigned int& size = v.mSize;
    size -= n;
}

// inferred: clear() of a list, with the size read through a reference (as in gmk/CharaPathMove.cpp)
template <class V>
static inline void ClearList_unk(V& v) {
    const unsigned int& size = v.mSize;
    unsigned int n = size;
    v.mSize = size - n;
}

// inferred: std::vector layout (data, size, capacity)
template <class T>
struct PathVec_unk {
    T* Data_unk() { return mData; }
    T& operator[](int i) { return mData[i]; }
    void Clear_unk() {
        unsigned int n = mSize;
        unsigned int& size = mSize;
        size -= n;
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
};

#include "Event/PathSplineInl_unk.h"

using Event::PathPoint_unk;
using Event::PathSpline_unk;
inline void Event::PathSpline_unk::Clear_unk() {
    mNumSegments = 0;
    mLength = 0.0f;
    mStart = lbl_807C7030;
    mEnd = lbl_807C7030;
    ClearVec_unk(mX);
    ClearVec_unk(mY);
    ClearVec_unk(mZ);
    ClearVec_unk(mLengths);
}

// inferred: index of a point of the path, -1 if none (name invented)
static inline int FindPoint_unk(const Event::Path* path, PathPoint_unk* point) {
    for (int i = 0; i < (int)path->mPoints.mSize; i++) {
        if (&path->mPoints[i] == point) {
            return i;
        }
    }
    return -1;
}

// inferred: moves the points [src, end) back to `dst` (std::copy)
static inline PathPoint_unk* Move_unk(PathPoint_unk* src, PathPoint_unk* end, PathPoint_unk* dst) {
    for (; src < end; src++, dst++) {
        *dst = *src;
    }
    return dst;
}

// inferred: hands the points to the spline (inlined at 0x80548860; name invented)
static inline void BuildSpline_unk(Event::PathSpline_unk& s, std::vector<atn::Vector3>& pts) {
    int n = pts.size();
    s.Build_unk(&pts[0], n);
}

// codegen: rebuilds the path from its points (the body of fn_8054875C; here the sizes of the cleared lists are
// read by reference: r0, r4, r0, r8 in fn_80547EA0 and r4, r0, r4, r0 in the function itself; name invented)
static inline void Rebuild_unk(Event::Path* path) {
    if (path->mPoints.mSize >= 2) {
        std::vector<atn::Vector3> pts(path->mPoints.mSize);
        for (int i = 0; i < (int)path->mPoints.mSize; i++) {
            pts[i] = path->mPoints.mData[i].mPos;
        }
        BuildSpline_unk(path->mSpline, pts);
    } else {
        PathSpline_unk& spline = path->mSpline;
        spline.mNumSegments = 0;
        spline.mLength = 0.0f;
        spline.mStart = lbl_807C7030;
        spline.mEnd = lbl_807C7030;
        ClearList_unk(spline.mX);
        ClearList_unk(spline.mY);
        ClearList_unk(spline.mZ);
        ClearList_unk(spline.mLengths);
    }
}

// inferred: removes the point `point` and rebuilds the path
void Event::Path::fn_80547EA0(PathPoint_unk* point) {
    int index = FindPoint_unk(this, point);
    PathPoint_unk* dst = &this->mPoints.mData[index];
    PathPoint_unk* end = &this->mPoints.mData[this->mPoints.mSize];
    if (end - dst - 1 != 0) {
        Move_unk(dst + 1, end, dst);
    }
    this->mPoints.mSize = this->mPoints.mSize - 1;
    Rebuild_unk(this);
}

// inferred: world position at `t` (0..1) along the path
// inferred: const (gives psq_st before the stfs of z in the Vector3 copies from its members)
atn::Vector3 Event::Path::fn_8054856C(float t) const {
    if (this->mPoints.mSize < 2) {
        return lbl_807C7030;
    }
    return this->m04->fn_80541BD8(this->mSpline.GetPos_unk(t));
}

// inferred: rebuilds the path from its points
void Event::Path::fn_8054875C() {
        if (this->mPoints.mSize >= 2) {
            std::vector<atn::Vector3> pts(this->mPoints.mSize);
            for (int i = 0; i < (int)this->mPoints.mSize; i++) {
                pts[i] = this->mPoints.mData[i].mPos;
            }
            BuildSpline_unk(this->mSpline, pts);
        } else {
            this->mSpline.Clear_unk();
        }
    }

// inferred: keys of a path point
static const Event::ParamDef_unk sParamDefs_unk[] = {
    {"pos_x", fn_800DC880("pos_x"), 4, Event::ParamDefault_unk(0.0f)},
    {"pos_y", fn_800DC880("pos_y"), 5, Event::ParamDefault_unk(0.0f)},
    {"pos_z", fn_800DC880("pos_z"), 6, Event::ParamDefault_unk(0.0f)},
    {"rot_y", fn_800DC880("rot_y"), 3, Event::ParamDefault_unk(0.0f)},
};
