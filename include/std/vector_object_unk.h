#ifndef STD_VECTOR_OBJECT_UNK_H
#define STD_VECTOR_OBJECT_UNK_H

// inferred: push_back of std::vector for elements with a constructor or a destructor of their own (weak copies 0x802ACD3C,
// 0x802AD3D4, 0x801F19D0, 0x800DAD6C; inlined in the readers of Event/EventParser_unk.cpp, 0x80576F70). Same
// algorithm as std/vector.h, split into the helpers of MSL (expand_by, __recommend, __split_buffer, __construct):
// each helper has its own inline level, which decides the stack slots of its temporaries. A separate header: a
// template body in std/vector.h takes @N labels in every unit that includes it. Names invented.
// Use: an explicit specialization of vector<T>::__push_unk that calls __vec_object_unk<T>::__push_unk.

#include "std/vector.h"

namespace std {

// inferred: storage of the buffer: the size is cleared before the end of the range is computed
template <class T>
struct __vec_object_buf_base_unk {
    __vec_object_buf_base_unk(void* alloc) {
        unsigned int* w = (unsigned int*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        mAlloc = alloc;
    }
    ~__vec_object_buf_base_unk() {
        if (mData != 0) {
            unsigned int n = mSize;
            mSize = 0;
            T* p = mData + n;
            for (; n != 0; n--) {
                --p;
                p->~T();
            }
            ::operator delete(mData);
        }
    }
    T* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
};

// inferred: buffer of the reallocation: the elements start at mStart
template <class T>
struct __vec_object_buf_unk : public __vec_object_buf_base_unk<T> {
    __vec_object_buf_unk(__vec_allocator_unk<T>& alloc) : __vec_object_buf_base_unk<T>(&alloc), mStart(0) {}
    ~__vec_object_buf_unk() {
        T* first = this->mData + mStart;
        T* last = first + this->mSize;
        while (last > first) {
            (--last)->~T();
        }
        this->mSize = 0;
    }
    unsigned int mStart;
};

template <class T>
struct __vec_object_unk {
    static __vec_allocator_unk<T>& __alloc_ref_unk(vector<T>& v) { return *(__vec_allocator_unk<T>*)&v.mCap; }
    static void __construct_unk(T* p, const T& x) { new (p) T(x); }

    static void __push_fast_unk(vector<T>& v, unsigned int n, const T& x) {
        new (v.mData + n) T(x);
        v.mSize++;
    }

    // inferred: growth of the capacity for n more elements; dead code in push_back (it stays in the elements copied
    // with the asm of math/Vec.h: 0x802AD3D4, ParseDUID_unk)
    static void __recommend_grow_unk(vector<T>& v, const unsigned int& n) {
        unsigned int cap = v.mCap;
        if (cap < v.max_size() / 3) {
            cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
        } else if (cap < v.max_size() / 3 * 2) {
            cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
        } else {
            cap = v.max_size();
        }
    }
    static void __recommend_unk(vector<T>& v, const unsigned int& n) { __recommend_grow_unk(v, n); }
    static bool __expand_by_unk(vector<T>& v, unsigned int n);

    static void __alloc_buf_unk(vector<T>& v, __vec_object_buf_unk<T>& buf, unsigned int n) {
        unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
        buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
        buf.mCap = cap;
        buf.mStart = v.mSize;
    }
    static void __reserve_buf_unk(vector<T>& v, __vec_object_buf_unk<T>& buf, unsigned int n) {
        __alloc_buf_unk(v, buf, n);
    }

    static void __append_n_unk(__vec_object_buf_unk<T>& buf, unsigned int n, const T& x) {
        T* p = buf.mStart + buf.mData + buf.mSize;
        for (; n != 0; n--, p++) {
            __construct_unk(p, x);
            buf.mSize++;
        }
    }
    static void __append_copies_unk(__vec_object_buf_unk<T>& buf, unsigned int n, const T& x) {
        __append_n_unk(buf, n, x);
    }
    // inferred: moves [first, last) in front of the stored elements, last one first
    static void __push_front_unk(__vec_object_buf_unk<T>& buf, T* first, T* last) {
        T* p = buf.mStart + buf.mData;
        while (first < last) {
            --p;
            --last;
            __construct_unk(p, *last);
            buf.mStart--;
            buf.mSize++;
        }
    }
    static void __swap_unk(vector<T>& v, __vec_object_buf_unk<T>& buf) {
        __vec_swap_unk(v.mCap, buf.mCap);
        __vec_swap_unk(v.mData, buf.mData);
        __vec_swap_unk(v.mSize, buf.mSize);
    }
    static void __swap_out_unk(vector<T>& v, __vec_object_buf_unk<T>& buf) {
        __push_front_unk(buf, v.mData, v.mData + v.mSize);
        // inferred: elements without a destructor are forgotten before the swap (0x800C08DC); the buffer destroys
        // the others
        if (__builtin_trivial_members(T) & 1) {
            v.mSize = 0;
        }
        __swap_unk(v, buf);
    }
    static void __realloc_unk(vector<T>& v, unsigned int n, const T& x) {
        __vec_object_buf_unk<T> buf(__alloc_ref_unk(v));
        __reserve_buf_unk(v, buf, n);
        __append_copies_unk(buf, n, x);
        __swap_out_unk(v, buf);
    }

    // inferred: expand_by reads the capacity again (0x802AD3D4); it never grows in place
    static void __push_unk(vector<T>& v, const T& x) {
        unsigned int n = v.mSize;
        if (n < v.mCap) {
            __push_fast_unk(v, n, x);
        } else if (!__expand_by_unk(v, 1)) {
            __realloc_unk(v, 1, x);
        }
    }
};

// inferred: out of the class so that its message goes to the file pool (as in std/vector.h)
template <class T>
bool __vec_object_unk<T>::__expand_by_unk(vector<T>& v, unsigned int n) {
    if (n > v.max_size() - v.mCap) {
        __msl_error("vector length error");
    }
    __recommend_unk(v, n);
    return false;
}

} // namespace std

#endif
