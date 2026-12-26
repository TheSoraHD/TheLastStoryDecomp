#ifndef ATN_CAMERAVECTORASSIGN_UNK_H
#define ATN_CAMERAVECTORASSIGN_UNK_H

#include "atn/Camera_unk.h"
#include "std/vector_assign.h"

// inferred: std::vector<atn::Camera>::operator= (weak copy 0x8052EEBC, only used by game/NewCampTask.cpp). Names
// invented.

// inferred: matrix copied from the start of the object, as in the copy constructor of atn::Matrix3x4: one
// instruction less before the loop of the planes, which starts in the next scheduling window (0x8052F1A0)
inline void CopyMatrix_unk(atn::Matrix3x4& to, const atn::Matrix3x4& m) {
    __MtxCopy(*(Mtx*)&to, *(const Mtx*)&m);
}
inline void CopyCamera_unk(atn::Camera& to, const atn::Camera& camera) {
    to.mType = camera.mType;
    to.mProjType = camera.mProjType;
    to.mPos = camera.mPos;
    to.mTarget = camera.mTarget;
    to.mUp = camera.mUp;
    to.mRot = camera.mRot;
    to.mRoll = camera.mRoll;
    to.mTop = camera.mTop;
    to.mBottom = camera.mBottom;
    to.mLeft = camera.mLeft;
    to.mRight = camera.mRight;
    to.mDist = camera.mDist;
    to.mFovy = camera.mFovy;
    to.mAspect = camera.mAspect;
    CopyMatrix_unk(to.mView, camera.mView);
    to.mProj = camera.mProj;
    to.mNear = camera.mNear;
    to.mFar = camera.mFar;
    CopyMatrix_unk(to.mInvView, camera.mInvView);
    to.mFrustum = camera.mFrustum;
}
// inferred: one inline more, as in the construction: the destination of the planes in the first register (0x8052F1A0)
inline void AssignCamera_unk(atn::Camera& to, const atn::Camera& camera) {
    CopyCamera_unk(to, camera);
}

inline void AssignCameras_unk(const atn::Camera* first, const atn::Camera* last, atn::Camera* to) {
    atn::Camera* p = to;
    for (; first < last; ++first, ++p) {
        AssignCamera_unk(*p, *first);
    }
}
inline void AppendCameras_unk(std::vector<atn::Camera>& v, const atn::Camera* first, const atn::Camera* last,
                              atn::Camera* p) {
    for (; first != last; ++first, ++p) {
        new (p) atn::Camera(*first);
        ++v.mSize;
    }
}
inline void ShrinkCameras_unk(std::vector<atn::Camera>& v, unsigned int newSize) {
    unsigned int size = v.mSize;
    unsigned int n = size - newSize;
    atn::Camera* p = v.mData + size;
    v.mSize = size - n;
    for (; n != 0; n--) {
        --p;
        p->~Camera();
    }
}

namespace std {

// inferred: __vec_assign_range_unk of std/vector_assign.h with the loops of the cameras above
template <>
inline void __vec_assign_range_unk(vector<atn::Camera>& v, const atn::Camera* first, const atn::Camera* last) {
    unsigned int n = last - first;
    const unsigned int old = v.mCap;
    unsigned int cap = old;
    if (n > cap) {
        unsigned int need = n - cap;
        __vec_check_room_unk(need, v.max_size() - cap);
        __vec_grow_cap_unk(cap, need, v.max_size());
    } else {
        const atn::Camera* mid = __vec_assign_mid_unk(first, n, v.mSize);
        AssignCameras_unk(first, mid, v.mData);
        if (n < v.mSize) {
            ShrinkCameras_unk(v, n);
        } else if (v.mSize < n) {
            AppendCameras_unk(v, mid, last, v.mData + v.mSize);
        }
        return;
    }
    v.__shrink_unk(0);
    if (v.mData != 0) {
        ::operator delete(v.mData);
        v.mData = 0;
        v.mCap = 0;
    }
    __vec_check_room_unk(cap, v.max_size());
    v.mData = vector<atn::Camera>::__allocate(cap);
    v.mCap = cap;
    AppendCameras_unk(v, first, last, v.mData + v.mSize);
}

} // namespace std

#endif
