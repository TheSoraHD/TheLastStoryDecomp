#ifndef MP_SOFTKEYBOARD_H
#define MP_SOFTKEYBOARD_H

#include "atn/Task.h"
#include "atn/SoftKeyboardU.h"

extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);

// MP::SoftKeyboard (RTTI/vtable 0x80792D38, src/atn/SoftKeyboardU.cpp): name entry of the multiplayer mode
// (lbl_8087F860); the text entered is the one of its atn::SoftKeyboardU
namespace atn {
class D2A_Task;
}

namespace MP {

typedef atn::D2A_Task MpD2A_unk; // as in MP/D2AMpMenu_unk.h (it brings ptr_string_base: not included here)

class SoftKeyboard : public atn::Task {
public:
    typedef atn::SoftKeyboardBase<wchar_t, 0>::Key Key;

    static SoftKeyboard* fn_80502974(atn::Task* parent); // inferred: creates the instance
    SoftKeyboard(atn::Task* parent);
    virtual ~SoftKeyboard();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    void fn_80504C00(); // inferred: shows the name being entered
    void fn_805053F8(); // inferred: opens the keyboard
    void fn_80505418(); // inferred: closes the keyboard
    void fn_80505510(int row, int col, const Key& key);          // inferred: key decided
    void fn_805058E4(int row, int col, const Key& key);          // inferred: empty callback
    void fn_805058E8(int row, int col, const Key& key, int newRow, int newCol, const Key& newKey); // inferred: cursor moved
    void fn_80505970(); // inferred: confirms the name
    void fn_80505AB4(); // inferred: deletes a character
    void fn_80505BB8(); // inferred: cancels
    void fn_80505C1C(int row, int col, const Key& key, int cursor); // inferred: draws a key

    // inferred: sets the text (wcslen + wmemcpy, as the wide static_string assignment; MP/D2AMpMenu)
    void SetText_unk(const wchar_t* text) {
        if (text != mKeyboard.mText.m) {
            wmemcpy(mKeyboard.mText.m, text, wcslen(text) + 1);
        }
    }

    MpD2A_unk* m48;       // inferred: online_name_logo.d2a
    MpD2A_unk* m4C;       // inferred: online_name_base.d2a
    MpD2A_unk* m50[0x26]; // inferred: online_name_key1.d2a, one per key
    MpD2A_unk* mE8[4];    // inferred: online_name_key2/3.d2a (special keys)
    atn::SoftKeyboardU mKeyboard; // 0xF8
    int m25AC;  // inferred: state
    int m25B0;  // inferred: cursor position
    int m25B4;  // inferred: length of the name
    int m25B8;
    int m25BC;
};

} // namespace MP

extern "C" MP::SoftKeyboard* lbl_8087F860;

#endif
