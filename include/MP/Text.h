#ifndef MP_TEXT_H
#define MP_TEXT_H

#include "atn/Task.h"
#include "atn/LH_Binary.h"
#include "atn/ptr_string_base.h"

namespace MP {

// MP::Text (RTTI "MP::Text", vtable 0x80792DC0): texts of the online mode (MP/Text.cpp)
class Text : public atn::Task {
public:
    static Text* fn_80505DD0(atn::Task* parent); // inferred: creates the instance
    Text(atn::Task* parent);
    virtual ~Text();
    virtual int vf0C();
    void fn_80505FC4(const wchar_t* data, unsigned long size); // inferred: reads the texts
    // inferred: text `id` (the menus read it inline: MP/D2AMpMenu*.cpp); name invented
    const wchar_t* Get_unk(int id) { return mTexts[id].mPtr != 0 ? mTexts[id].mPtr : &lbl_808813D0; }

    atn::ptr_string_base<wchar_t, 0> mTexts[0x139]; // 0x48
    atn::LH_Binary mLoader;                          // 0xA10
};

} // namespace MP

extern "C" MP::Text* lbl_8087F86C; // inferred: instance

#endif
