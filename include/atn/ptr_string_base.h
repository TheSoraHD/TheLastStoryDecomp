#ifndef ATN_PTR_STRING_BASE_H
#define ATN_PTR_STRING_BASE_H

extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text

namespace atn {
// inferred: pointer to a string owned elsewhere (vptr + pointer; constructor 0x8020C4B0; see
// atn/ptr_string_base_wchar_t_0.cpp); c_str and the assignment are the ones of MP/Text.cpp
template <class T, int N>
class ptr_string_base {
public:
    ptr_string_base() : mPtr(0) {}
    ptr_string_base(const T* p) : mPtr((T*)p) {} // inferred: atn/SoftKeyboardU.cpp
    virtual ~ptr_string_base() {}
    const T* c_str() const { return mPtr != 0 ? mPtr : lbl_808813D0; }
    ptr_string_base& operator=(const ptr_string_base& o) {
        mPtr = (T*)o.c_str();
        return *this;
    }
    T* mPtr;
};
} // namespace atn

#endif
