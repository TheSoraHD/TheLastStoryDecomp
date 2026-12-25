#ifndef STD_VECTOR_VEC3_UNK_H
#define STD_VECTOR_VEC3_UNK_H

#include "std/vector.h"
#include "std/vector_object_unk.h"
#include "math/Vec.h"

// inferred: asserts of the debug build, empty in release (they only count for the inline budget)
#define MSL_VEC3_ASSERT_UNK(x) ((void)0)

namespace std {

typedef __vec_object_unk<atn::Vector3> __vec3_impl_unk;

// inferred: buffer of the reallocation, built from the allocator of the vector (its zeros are loaded before the
// address of the allocator: 0x8032AD18), and the steps of the reallocation; each inline level decides the stack
// slots of the growth temporaries (0x8032AC8C, 0x8032ACEC, 0x8032AD54). Names invented.
struct __vec3_buf_unk : public __vec_split_base_unk<atn::Vector3> {
    __vec3_buf_unk(__vec_allocator_unk<atn::Vector3>& alloc) : __vec_split_base_unk<atn::Vector3>(&alloc), mStart(0) {}
    unsigned int mStart;
};

inline void __vec3_alloc_unk(vector<atn::Vector3>& v, __vec3_buf_unk& buf, unsigned int n) {
    unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
    buf.mData = __vec_alloc_sel_unk<atn::Vector3>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = v.mSize;
}

inline void __vec3_append_n_unk(__vec3_buf_unk& buf, unsigned int n, const atn::Vector3& x) {
    atn::Vector3* p = buf.mSize + (buf.mStart + buf.mData);
    for (; n != 0; n--, p++) {
        new (p) atn::Vector3(x);
        buf.mSize++;
    }
}
inline void __vec3_append_unk(__vec3_buf_unk& buf, unsigned int n, const atn::Vector3& x) {
    __vec3_append_n_unk(buf, n, x);
}

// inferred: moves [first, last) in front of the stored elements, last one first
inline void __vec3_push_front_unk(__vec3_buf_unk& buf, atn::Vector3* first, atn::Vector3* last) {
    atn::Vector3* p = buf.mStart + buf.mData;
    while (first < last) {
        --last;
        --p;
        new (p) atn::Vector3(*last);
        buf.mStart--;
        buf.mSize++;
    }
}

inline void __vec3_swap_unk(vector<atn::Vector3>& v, __vec3_buf_unk& buf) {
    __vec3_push_front_unk(buf, v.mData, v.mData + v.mSize);
    v.mSize = 0;
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    v.mSize = buf.mSize;
    buf.mSize = 0;
}
inline void __vec3_swap_out_unk(vector<atn::Vector3>& v, __vec3_buf_unk& buf) {
    __vec3_swap_unk(v, buf);
}

inline void __vec3_realloc_n_unk(vector<atn::Vector3>& v, unsigned int n, const atn::Vector3& x) {
    __vec3_buf_unk buf(__vec3_impl_unk::__alloc_ref_unk(v));
    __vec3_alloc_unk(v, buf, n);
    __vec3_append_unk(buf, n, x);
    __vec3_swap_out_unk(v, buf);
}
inline void __vec3_realloc_unk(vector<atn::Vector3>& v, unsigned int n, const atn::Vector3& x) {
    __vec3_realloc_n_unk(v, n, x);
}

inline void __vec3_push_slow_unk(vector<atn::Vector3>& v, const atn::Vector3& x) {
    __vec3_impl_unk::__expand_by_unk(v, 1);
    __vec3_realloc_unk(v, 1, x);
}
inline void __vec3_push_grow_unk(vector<atn::Vector3>& v, const atn::Vector3& x) {
    __vec3_push_slow_unk(v, x);
}

} // namespace std

// inferred: std::vector<atn::Vector3>::push_back (weak copy 0x8032AC1C, first used by game/Em403WarLion.cpp and
// also called by Event/Manager, gmk/CharaPathMove and game/LastCocoonQuadruped). The release-mode assertions
// only count for the inlining budget (R3): Em403WarLion::fn_8032A9F4 is over it in the original and calls
// every member of the vector (docs/inlining.md). Included only by the units that call it.
template <>
inline void std::vector<atn::Vector3>::push_back(const atn::Vector3& x) {
    MSL_VEC3_ASSERT_UNK(this != 0); MSL_VEC3_ASSERT_UNK(&x != 0); MSL_VEC3_ASSERT_UNK(this->mSize <= this->mCap);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1); MSL_VEC3_ASSERT_UNK(1);
    size_type n = this->mSize;
    if (n < this->mCap) {
        __vec3_impl_unk::__push_fast_unk(*this, n, x);
        return;
    }
    __vec3_push_grow_unk(*this, x);
}


#endif
