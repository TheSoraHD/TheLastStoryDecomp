#ifndef ATN_TEXTANIMATION_H
#define ATN_TEXTANIMATION_H

#include "Event/PathSpline.h"
#include "atn/Task.h"
#include "std/string.h"
#include "std/vector.h"
#include "math/Vec.h"
#include "atn/Color.h"

// atn::TextAnimation (RTTI name, atn/TextAnimation.cpp): texts that appear character by character (Event/Dialog
// uses the instance lbl_8087F008)

namespace atn {

// inferred: parameters of a text (same layout as DialogText_unk of Event/Dialog, plus m44)
struct TextAnimEntry_unk {
    unsigned int mSlot;                 // 0x00
    float m04;                          // 0x04: time of the fade in
    std::basic_string<wchar_t> mText;   // 0x08
    Vector2_unk mPos;                   // 0x14: inferred: copied with psq (push_back 0x800DAD6C)
    int mAlign;                         // 0x1C: index of the effect function (m90)
    int mKind;                          // 0x20
    int m24;                            // 0x24: flag 4 = other scale
    Color mColor;                       // 0x28: inferred: copied with lfs/stfs (push_back 0x800DAD6C)
    float mSize;                        // 0x38
    float m3C;                          // 0x3C: characters per second
    int m40;                            // 0x40: nonzero: appended to the previous text of the slot
    float m44;                          // 0x44: fade in time
    // inferred: weak copy 0x800DAD3C (called by fn_800DAB68 on the last text)
    void ResetTime_unk() { m44 = 0.0f; }
};

} // namespace atn

namespace std {
// inferred: the elements are destroyed through clear(), one inline level more than the other vectors
// (registers of atn::TextAnimation::~TextAnimation, 0x800DB050)
template <>
inline __vec_storage_unk<atn::TextAnimEntry_unk>::~__vec_storage_unk() {
    if (mData != 0) {
        clear();
        ::operator delete(mData);
    }
}
} // namespace std

namespace atn {

// inferred: offset, rotation or scale of a character (12 bytes); the default is (0, 0, 1). A Vector3: fn_800D9960
// copies it with psq
struct TextAnimVec_unk : public Vector3 {
    TextAnimVec_unk();
};

// inferred: the effects write a plain Vector3 (fn_800D9960 passes a local without constructor)
typedef void (*TextAnimFunc_unk)(Vector3* out, float t);

// inferred: a vector of int of the class (its destructor has one more level, as Event::PathLengths_unk)
struct TextAnimInts_unk : public std::vector<int> {};

class TextAnimation : public Task {
public:
    TextAnimation(Task* parent);
    virtual ~TextAnimation();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    void fn_800D9560();
    void fn_800D9960(TextAnimEntry_unk*, int, int);
    void fn_800DAA3C(int);
    void fn_800DAB68(TextAnimEntry_unk* text);
    void fn_800DBC1C();
    int fn_800DBCC8();

    std::vector<TextAnimEntry_unk> m48;        // 0x48: texts
    TextAnimInts_unk m54;                      // 0x54: last visible character of each text
    std::vector<Event::PathLengths_unk> m60;     // 0x60: time of each character
    Event::PathLengths_unk m6C;                // 0x6C: delay between characters
    Event::PathLengths_unk m78;                // 0x78: duration of the fade of a character
    TextAnimInts_unk m84;                      // 0x84: frames before the text is restarted
    TextAnimFunc_unk m90[4];                   // 0x90: effects selected by TextAnimEntry_unk::mAlign
    int mA0;                                   // 0xA0
    int mA4;                                   // 0xA4: frames before every text is removed (-1: never)
    float mA8;                                 // 0xA8
    float mAC;                                 // 0xAC
};

} // namespace atn

// inferred: the instance (created by fn_800D94F8)
extern "C" atn::TextAnimation* lbl_8087F008;

#endif
