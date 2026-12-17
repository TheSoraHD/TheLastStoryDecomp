#ifndef STD_VECTOR_OBJECT_CAP_UNK_H
#define STD_VECTOR_OBJECT_CAP_UNK_H

// inferred: push_back of std/vector_object_unk.h with the capacity read once in expand_by and passed down to the dead
// growth: where the growth stays (elements copied with the asm of math/Vec.h: the lights of Event/Manager 0x80485028, the
// points of Event/EventParser_unk 0x8057B0D4), the capacity takes the register of the original. A separate header, so
// that the @N labels of the other units do not move. Names invented.

#include "std/vector_object_unk.h"

namespace std {

template <class T>
struct __vec_object_cap_unk {
    static void __recommend_grow_unk(vector<T>& v, unsigned int cap, const unsigned int& n) {
        if (cap < v.max_size() / 3) {
            cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
        } else if (cap < v.max_size() / 3 * 2) {
            cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
        } else {
            cap = v.max_size();
        }
    }
    static void __recommend_unk(vector<T>& v, unsigned int cap, const unsigned int& n) { __recommend_grow_unk(v, cap, n); }
    static bool __expand_by_unk(vector<T>& v, unsigned int n);

    static void __push_unk(vector<T>& v, const T& x) {
        unsigned int n = v.mSize;
        if (n < v.mCap) {
            __vec_object_unk<T>::__push_fast_unk(v, n, x);
        } else if (!__expand_by_unk(v, 1)) {
            __vec_object_unk<T>::__realloc_unk(v, 1, x);
        }
    }
};

// inferred: out of the class so that its message goes to the file pool (as in std/vector.h)
template <class T>
bool __vec_object_cap_unk<T>::__expand_by_unk(vector<T>& v, unsigned int n) {
    unsigned int cap = v.mCap;
    if (n > v.max_size() - cap) {
        __msl_error("vector length error");
    }
    __recommend_unk(v, cap, n);
    return false;
}

} // namespace std

#endif
