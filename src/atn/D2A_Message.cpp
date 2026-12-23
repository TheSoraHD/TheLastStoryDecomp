#include "atn/D2A_Message.h"
#include "atn/D2A_Manager.h"
#include "std/string_members.h"
#include "std/vector.h"
#include "atn/DrawHelper.h"
#include "atn/WordWrap_unk.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash

// inferred: functions of the string tables (automatic names)
extern "C" void fn_801F0670(atn::D2A_StringTable_unk* table, int key, std::basic_string<wchar_t>& value, int arg);
extern "C" std::basic_string<wchar_t> fn_801F0758(atn::D2A_StringTable_unk* table, int key);

#include "atn/D2A_MsgPiece_unk.h"

// inferred: text helpers of other files (automatic names)
extern "C" float fn_801F1418(wchar_t c, const wchar_t** text, float size);
extern "C" float fn_801F14FC(const wchar_t* text, int arg1, int font, float size, float spacing); // inferred: width
extern "C" void fn_801F1658(std::vector<D2A_MsgPiece_unk>* pieces, std::basic_string<wchar_t>* line);

#include "atn/D2A_IconRect_unk.h"
namespace atn {
class D2A_Manager;
}
extern "C" atn::D2A_Manager* lbl_8087F138;
extern "C" float fn_801F1E7C(int icon, float size); // inferred: width of an icon

namespace atn {
class Font_unk; // inferred: the font of the texts (atn/Font_unk.h)
}
extern "C" atn::Font_unk* lbl_8087EEC8;
// inferred: width of a text (atn/Font_unk.cpp: font, size, text, spacing, proportional, font index)
extern "C" float fn_8006EF48(atn::Font_unk* mgr, float size, const wchar_t* text, int proportional, int font, float spacing);

// inferred: lines of the message being drawn (shared by all messages)
static std::vector<std::basic_string<wchar_t> > sLines;
static bool sLinesReady;

namespace atn {

// inferred: outline parameters filled by D2A_Common::fn_801ED928 (see D2A_Window)
struct D2A_MsgOutline_unk {
    float x;
    float y;
    float r, g, b, a;
};

inline unsigned int MsgToU8_unk(float f) {
    return (f >= 1.0f) ? 255 : (f <= 0.0f) ? 0 : (unsigned int)(f * 255.0f + 0.5f);
}

// NONMATCHING: 96.3% - the original calls fn_801F25E0 out of line (__declspec(noinline) on it); left:
// the copy of the short std::wstring into mText (temporary and registers)
D2A_Message::D2A_Message(D2A_Data* owner, unsigned short id)
    : D2A_Common(owner, id), mFont(1), mAlign(0), mLineSpace(2.0f) {
    mType = 1;
    char name[0x20];
    sprintf(name, "string%04d\0", id);
    mText.mId = fn_800DC6B4(name);
    mText.fn_801F25E0(0, std::basic_string<wchar_t>(L"MESSAGE"), 0, 1);
    mText.mValue[0] = fn_801F0758(&mText.mTables[0], 0);
}

// NONMATCHING: 67.6% (logica comparada con audit/emu.py 2026-12-23) - the original copies a short string word 1, word 0, word 2 and keeps the
// copy address in r31 (one more saved register); same copy constructor as std/string.h otherwise
__declspec(noinline) void D2A_TextParam_unk::fn_801F25E0(int key, const std::basic_string<wchar_t>& value, int index, int arg) {
    ((void)0);
    std::basic_string<wchar_t> copy(value);
    fn_801F0670(&mTables[index], key, copy, arg);
}

D2A_Message::~D2A_Message() {
    if (mFC != 0) {
        (&((D2A_Data*)mFC)->m10)->fn_801FEA9C(&mText);
    }
}

// inferred: registers the text parameter of a message in the layout (name invented; the extra
// inline level gives the register order of the original)
inline void AddMessage_unk(D2A_Layout_unk* layout, D2A_Message* message) {
    layout->mTexts.PushBackRef_unk(message->mText);
}

void D2A_Message::vf0C() {
    fn_801EC784();
    D2A_Data* owner = (D2A_Data*)mFC;
    if (owner != 0) {
        AddMessage_unk(&owner->m10, this);
    }
}

void D2A_Message::vf14() {}

} // namespace atn

// inferred: instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in
// the pool (the linker drops the copy), as in atn/FileList.cpp
template std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>& str,
                                                  std::basic_string<wchar_t>::size_type pos,
                                                  std::basic_string<wchar_t>::size_type n);

namespace atn {

// NONMATCHING: 91.29% (logica revisada 2026-12-23) - same code shape; register allocation differs (this in r21 instead of r31)
// and the reserve keeps the new storage in a register instead of the buffer
void D2A_Message::vf18() {
    D2A_DrawRect rect;
    D2A_DrawColor color;
    D2A_DrawExtra extra;
    D2A_MsgOutline_unk outline;
    fn_801ED928(&rect, &color, &extra, &outline);
    if (rect.y >= 460.0f) {
        return;
    }
    if (!fn_801EDC78()) {
        return;
    }
    D2A_DrawColor outlineColor;
    outlineColor.r = outline.r;
    outlineColor.g = outline.g;
    outlineColor.b = outline.b;
    outlineColor.a = outline.a;
    D2A_Data* owner = (D2A_Data*)mFC;
    if (owner->m9C != 0) {
        if (m0E == 0) {
            owner->m9C(this, &color, 0);
        } else {
            owner->m9C(this, &color, &outlineColor);
        }
    }
    if (color.a <= 0.0f) {
        return;
    }
    outlineColor.a *= color.a;
    if (!sLinesReady) {
        sLines.reserve(30);
        sLinesReady = true;
    } else {
        sLines.clear();
    }
    float size = rect.w;
    fn_800E0000(&sLines, mText.mValue[0].data(), 100000.0f, size, 0.0f, 1, mFont, fn_801F1418);
    for (unsigned int i = 0; i < sLines.size(); i++) {
        std::basic_string<wchar_t>::size_type pos = sLines[i].rfind(L'\r');
        if (pos != std::basic_string<wchar_t>::npos) {
            sLines[i] = sLines[i].substr(0, pos);
        }
    }
    for (unsigned int i = 0; i < sLines.size(); i++) {
        float x = 0.0f;
        float width = fn_801F14FC(sLines[i].data(), 1, mFont, rect.w, 0.0f);
        if (mAlign == 1) {
            x = 0.5f * -width;
        }
        if (mAlign == 2) {
            x = -width;
        }
        x = rect.x + x;
        std::vector<D2A_MsgPiece_unk> pieces;
        pieces.clear();
        fn_801F1658(&pieces, &sLines[i]);
        for (unsigned int j = 0; j < pieces.size(); j++) {
            D2A_MsgPiece_unk* piece = &pieces[j];
            if (piece->mIcon < 0) {
                const wchar_t* text = piece->mText.data();
                unsigned int oc = (MsgToU8_unk(outlineColor.a) << 24) | (MsgToU8_unk(outlineColor.r) << 16) |
                                  (MsgToU8_unk(outlineColor.g) << 8) | MsgToU8_unk(outlineColor.b);
                int outlined = mOutline;
                unsigned int c = (MsgToU8_unk(color.a) << 24) | (MsgToU8_unk(color.r) << 16) |
                                 (MsgToU8_unk(color.g) << 8) | MsgToU8_unk(color.b);
                lbl_8087EEB0->fn_80061824(x, rect.y, rect.z, rect.w, rect.h, 0.0f, outline.x, outline.y, text, c, 1, mFont, outlined, m0E, oc);
                x += fn_8006EF48(lbl_8087EEC8, rect.w, text, 1, mFont, 0.0f);
            } else {
                D2A_IconRect_unk iconRect;
                iconRect.y = rect.y;
                iconRect.w = rect.w;
                iconRect.h = rect.h;
                iconRect.z = rect.z;
                iconRect.x = x;
                lbl_8087F138->fn_801F10E0(piece->mIcon, &iconRect, 255.0f * color.a);
                x += fn_801F1E7C(piece->mIcon, rect.w);
            }
        }
        rect.y += rect.h + mLineSpace;
    }
}

} // namespace atn
