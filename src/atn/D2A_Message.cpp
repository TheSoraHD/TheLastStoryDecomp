#include "atn/D2A_Message.h"
#include "atn/D2A_Manager.h"
#include "std/string_substr.h"
#include "std/vector.h"
#include "atn/DrawHelper.h"
#include "atn/WordWrap_unk.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash

// inferred: functions of the string tables (automatic names)
extern "C" void fn_801F0670(atn::D2A_StringTable_unk* table, int key, std::basic_string<wchar_t> value, int arg);
extern "C" std::basic_string<wchar_t> fn_801F0758(atn::D2A_StringTable_unk* table, int key);

#include "atn/D2A_MsgPiece_unk.h"

// inferred: text helpers of other files (automatic names)
extern "C" float fn_801F1418(wchar_t c, const wchar_t** text, float size);
extern "C" float fn_801F14FC(const wchar_t* text, float size, int arg1, int font, float spacing); // inferred: width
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

// inferred: current text at frame `frame` (one entry; same loop as UpdateAnim_unk of D2A_Common; name invented)
static inline void UpdateText_unk(D2A_TextParam_unk& text, int frame) {
    for (int i = 0; i < 1; i++) {
        text.mValue[i] = fn_801F0758(&text.mTables[i], frame);
    }
}

D2A_Message::D2A_Message(D2A_Data* owner, int id)
    : D2A_Common(owner, id), mFont(1), mAlign(0), mLineSpace(2.0f) {
    mType = 1;
    char name[0x20];
    sprintf(name, "string%04d\0", id);
    mText.mId = fn_800DC6B4(name);
    mText.fn_801F25E0(0, std::basic_string<wchar_t>(L"MESSAGE"), 0, 1);
    UpdateText_unk(mText, 0);
}

// inferred: the text goes by value here and in fn_801F0670 (the copy is the temporary of the argument)
void D2A_TextParam_unk::fn_801F25E0(int key, std::basic_string<wchar_t> value, int index, int arg) {
    fn_801F0670(&mTables[index], key, value, arg);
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
template std::basic_string<wchar_t> std::basic_string<wchar_t>::substr(std::basic_string<wchar_t>::size_type pos,
    std::basic_string<wchar_t>::size_type n) const;

namespace atn {

// inferred: ARGB colour of the text, one local per channel, in the order r, g, b, a (0x801F31FC)
static inline unsigned int MsgArgb_unk(const D2A_DrawColor& c) {
    unsigned int r = MsgToU8_unk(c.r);
    unsigned int g = MsgToU8_unk(c.g);
    unsigned int b = MsgToU8_unk(c.b);
    unsigned int a = MsgToU8_unk(c.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}
// inferred: whether the text has an outline (name invented)
static inline int HasOutline_unk(const D2A_Message* message) { return message->mOutline; }

typedef std::basic_string<wchar_t> MsgLine_unk;
// inferred: moves [first, last) behind the elements of the new storage as raw bytes. A byte difference: (data + size) - data
// is not folded (0x801F2C44), as in std/vector_wstring_push_unk.h
static inline void AppendLines_unk(std::__vec_storage_unk<MsgLine_unk>& buf, MsgLine_unk* first, MsgLine_unk* last) {
    int n = ((char*)last - (char*)first) / (int)sizeof(MsgLine_unk);
    memcpy(buf.mData + buf.mSize, first, n * sizeof(MsgLine_unk));
    memset(first, 0, n * sizeof(MsgLine_unk));
    buf.mSize += n;
}
// inferred: std::vector<std::wstring>::reserve. The size in an enum: the original gives the address of the list r28
// (0x801F2C1C), before the count (r17, 0x801F2C54); with an integer the size is propagated and they are swapped
enum LineCount_unk { kLineCountNone_unk = 0, kLineCountMax_unk = 0x7fffffff };
static inline void ReserveLines_unk(std::vector<MsgLine_unk>& lines, unsigned int n) {
    if (lines.mCap < n) {
        std::__vec_storage_unk<MsgLine_unk> buf;
        buf.mData = std::__vec_alloc_sel_unk<MsgLine_unk>::alloc(n);
        buf.mCap = n;
        LineCount_unk size = (LineCount_unk)lines.mSize;
        MsgLine_unk* first = lines.mData;
        MsgLine_unk* last = first + (unsigned int)size;
        AppendLines_unk(buf, first, last);
        std::__vec_swap_unk(lines.mCap, buf.mCap);
        std::__vec_swap_unk(lines.mData, buf.mData);
        std::__vec_swap_unk(lines.mSize, buf.mSize);
    }
}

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
        ReserveLines_unk(sLines, 30);
        sLinesReady = true;
    } else {
        sLines.clear();
    }
    fn_800E0000(&sLines, mText.mValue[0].data(), 100000.0f, rect.w, 1, mFont, 0.0f, fn_801F1418);
    for (unsigned int i = 0; i < sLines.size(); i++) {
        std::basic_string<wchar_t>::size_type pos = sLines[i].rfind(L'\r');
        if (pos != std::basic_string<wchar_t>::npos) {
            sLines[i] = sLines[i].substr(0, pos);
        }
    }
    for (unsigned int i = 0; i < sLines.size(); i++) {
        float x = 0.0f;
        float width = fn_801F14FC(sLines[i].data(), rect.w, 1, mFont, 0.0f);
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
                unsigned int oc = MsgArgb_unk(outlineColor);
                int outlined = HasOutline_unk(this);
                unsigned int c = MsgArgb_unk(color);
                lbl_8087EEB0->fn_80061824(x, rect.y, rect.z, rect.w, rect.h, text, c, 1, mFont, 0.0f, outlined,
                    m0E, outline.x, outline.y, oc);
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
