#ifndef ATN_SOFTKEYBOARDU_H
#define ATN_SOFTKEYBOARDU_H

// Kept out of atn/SoftKeyboardBase.h: the inline setters instantiate boost::function members and
// change the order of the weak copies of atn/SoftKeyboardBase_wchar_t_0.cpp.
#include "atn/SoftKeyboardBase.h"

namespace atn {

// The setters are members of the class template: the original emits their copies behind the
// boost::bind/boost::function templates (0x80503AB8-0x80504A40), in order of first use.
template <class T, int N>
inline void SoftKeyboardBase<T, N>::fn_80503AB8(int row, int col, const Key& key) {
    mKeys[row][col] = key;
    mKeys[row][col].m00 = 1;
}
template <class T, int N>
inline void SoftKeyboardBase<T, N>::fn_80503B04(unsigned int len) {
    m2420 = len;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::MoveFunc_unk SoftKeyboardBase<T, N>::fn_80503B0C(const MoveFunc_unk& f) {
    MoveFunc_unk old(m2428);
    m2428 = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::KeyFunc_unk SoftKeyboardBase<T, N>::fn_80503D38(const KeyFunc_unk& f) {
    KeyFunc_unk old(m243C);
    m243C = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::KeyFunc_unk SoftKeyboardBase<T, N>::fn_80503F64(const KeyFunc_unk& f) {
    KeyFunc_unk old(m2450);
    m2450 = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::Func_unk SoftKeyboardBase<T, N>::fn_80504190(const Func_unk& f) {
    Func_unk old(m2464);
    m2464 = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::Func_unk SoftKeyboardBase<T, N>::fn_805043BC(const Func_unk& f) {
    Func_unk old(m2478);
    m2478 = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::Func_unk SoftKeyboardBase<T, N>::fn_805045E8(const Func_unk& f) {
    Func_unk old(m248C);
    m248C = f;
    return old;
}
template <class T, int N>
inline typename SoftKeyboardBase<T, N>::DrawFunc_unk SoftKeyboardBase<T, N>::fn_80504814(const DrawFunc_unk& f) {
    DrawFunc_unk old(m24A0);
    m24A0 = f;
    return old;
}

// atn::SoftKeyboardU (RTTI/vtable 0x80792D70, src/atn/SoftKeyboardU.cpp): the keyboard of the
// multiplayer name entry (MP::SoftKeyboard).
class SoftKeyboardU : public SoftKeyboardBase<wchar_t, 0> {};

} // namespace atn

#endif
