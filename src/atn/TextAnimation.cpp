#include "atn/Task.h"
#include "atn/RenderSetting_unk.h"
#include "std/string.h"
#include "std/vector_wstring_push_unk.h"
#include "std/new.h"
#include "atn/Memory.h"
#include "std/string_members.h"
#include "atn/DrawHelper.h"

// atn::TextAnimation (RTTI name): texts that appear character by character (Event/Dialog uses the
// instance lbl_8087F008). Names of the functions are not known; the ones called from other files are
// `extern "C"` with the object as first argument (Event/Dialog declares them that way).

extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" double floor(double x);

// inferred: floorf of MSL (float wrapper of floor; weak copy 0x800DAD48)
inline float floorf(float x) {
    return floor(x);
}

#include "std/vector.h"
namespace std {
// inferred: copy of the lists of times (m60), as in Event/Sequence.cpp: the end of the range goes through an inline
// function (r24, behind the count and the new storage: 0x800DB72C) and the new storage is written through a
// reference (r26, in front of the constants: 0x800DBA38). Names invented.
template <class T>
const T* __copy_end_unk(const vector<T>& v) { return v.mData + v.mSize; }
template <>
inline vector<float>::vector(const vector<float>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const float* first = x.mData;
    const float* last = __copy_end_unk(x);
    size_type n = last - first;
    if (n != 0) {
        __check_length_unk(n);
        vector<float>& self = *this;
        self.mData = __vec_alloc_sel_unk<float>::alloc(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
} // namespace std

#include "atn/TextAnimation.h"

// inferred: the size in a local of its own (as gmk/CharaPathMove.cpp: the loop of ~TextAnimation that destroys m60
// opens r27, 0x800DBE2C, before the loop of m48 takes its registers)
namespace std {
template <>
inline void __vec_storage_unk<Event::PathLengths_unk>::__shrink_unk(unsigned int newSize) {
    unsigned int size = mSize;
    Event::PathLengths_unk* p = mData + size;
    unsigned int n = size - newSize;
    unsigned int& r = mSize;
    r -= n;
    for (; n != 0; n--) {
        --p;
        p->~PathLengths_unk();
    }
}
} // namespace std

namespace std {

// inferred: push_back of elements with a destructor (std/vector_object_unk.h)
template <>
inline void __vec_object_unk<Event::PathLengths_unk>::__construct_unk(Event::PathLengths_unk* p, const Event::PathLengths_unk& x) {
    new (p) vector<float>(x);
}
template <>
inline void __vec_object_unk<Event::PathLengths_unk>::__push_fast_unk(vector<Event::PathLengths_unk>& v, unsigned int n, const Event::PathLengths_unk& x) {
    new (v.mData + n) vector<float>(x);
    v.mSize++;
}
// inferred: the lists of times are moved as raw bytes (memcpy and memset), as the strings
template <>
inline void __vec_object_unk<Event::PathLengths_unk>::__push_front_unk(
    __vec_object_buf_unk<Event::PathLengths_unk>& buf, Event::PathLengths_unk* first, Event::PathLengths_unk* last) {
    __vec_push_front_raw_unk(buf, first, last);
}
template <>
inline void vector<Event::PathLengths_unk>::__push_unk(size_type, const Event::PathLengths_unk& x) {
    __vec_object_unk<Event::PathLengths_unk>::__push_unk(*this, x);
}

template <>
inline void vector<atn::TextAnimEntry_unk>::__push_unk(size_type, const atn::TextAnimEntry_unk& x) {
    __vec_object_unk<atn::TextAnimEntry_unk>::__push_unk(*this, x);
}
} // namespace std

using namespace atn;



static void fn_800D98C8(Vector3* out, float t);
static void fn_800D98F4(Vector3* out, float t);
static void fn_800D9918(Vector3* out, float t);
static void fn_800D993C(Vector3* out, float t);

atn::TextAnimation* lbl_8087F008; // inferred: the instance (.sbss of this unit, 0x8087F008)
TextAnimation::TextAnimation(Task* parent) : Task(parent), mA0(-1), mA4(-1), mA8(5.0f), mAC(0.2f) {
    m90[0] = fn_800D98C8;
    m90[1] = fn_800D98F4;
    m90[2] = fn_800D9918;
    m90[3] = fn_800D993C;
}

// inferred: returns the instance, created on first use
extern "C" TextAnimation* fn_800D94F8(Task* parent) {
    if (lbl_8087F008 == 0) {
        lbl_8087F008 = new ((MemoryTag)1, "", "", 0) TextAnimation(parent);
    }
    return lbl_8087F008;
}

// inferred: clear() of a vector of numbers as in MSL (the size read again by reference)
template <class T> static inline const unsigned int& SizeOf_unk(const std::vector<T>& v) { return v.mSize; }
template <class T> static inline void Clear_unk(std::vector<T>& v) { unsigned int n = SizeOf_unk(v); v.mSize = SizeOf_unk(v) - n; }

// inferred: removes every text
static inline void ClearAll_unk(TextAnimation* self) {
    self->m48.clear();
    self->m54.clear();
    self->m60.clear();
    Clear_unk(self->m6C);
    Clear_unk(self->m78);
    Clear_unk(self->m84);
}

// inferred: last visible character of a text
static inline int Last_unk(const std::vector<int>& v, int i) {
    const int& last = v[i];
    return last;
}

// inferred: element of a list of times
static inline float ValF_unk(const std::vector<float>& v, int i) {
    const float& x = v[i];
    return x;
}

// inferred: length of a text: an inline function of this file with the code of size() (0x800D9890: the weak copy of
// size() itself is in atn/D2A_Manager.cpp, 0x801F1970, and the linker keeps only one). A template: its copy is
// between those of the members of vector. Name invented.
template <class T>
struct TextUtil_unk {
    static unsigned int Length_unk(const std::basic_string<T>& text) { return text.size(); }
};

// inferred: advances the texts one frame
void TextAnimation::fn_800D9560() {
    float step = lbl_8087EFA8->m3A4;
    for (int i = 0; i < (int)this->m48.size(); i++) {
        int len = TextUtil_unk<wchar_t>::Length_unk(this->m48[i].mText);
        if (len <= 0) {
            break;
        }
        for (int j = 0; j < Last_unk(this->m54, i) + 1; j++) {
            float& t = this->m60[i][j];
            float cur = t;
            if (cur < ValF_unk(this->m78, i)) {
                t = cur + step;
            } else {
                t = ValF_unk(this->m78, i);
            }
        }
        if (this->m60[i][Last_unk(this->m54, i)] >= this->m6C[i]) {
            this->m54[i] = Last_unk(this->m54, i) + 1;
            if (this->m54[i] >= len) {
                this->m54[i] = len - 1;
            }
        }
        TextAnimEntry_unk& e = this->m48[i];
        if (e.m44 < e.m04) {
            e.m44 = e.m44 + step;
        } else {
            e.m44 = e.m04;
        }
        if (this->m84[i] > 0) {
            this->m84[i]--;
            if (this->m84[i] <= 0) {
                this->m48[i].m44 = 0.0f;
                this->m54[i] = 0;
                Event::PathLengths_unk unused_unk;
                for (int k = 0; k < (int)this->m60[i].size(); k++) {
                    this->m60[i][k] = 0.0f;
                }
                this->m84[i] = 0;
            }
        }
    }
    if (this->mA4 == 0) {
        this->m48.clear();
        this->m54.clear();
        this->m60.clear();
        Clear_unk(this->m6C);
        Clear_unk(this->m78);
        Clear_unk(this->m84);
    }
    if (this->mA4 >= 0) {
        this->mA4--;
    }
}

static void fn_800D98C8(Vector3* out, float t) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = t;
}

// inferred: default of the per-character vectors (array constructor of fn_800D9960)
TextAnimVec_unk::TextAnimVec_unk() : Vector3(0.0f, 0.0f, 1.0f) {}

static void fn_800D98F4(Vector3* out, float t) {
    out->y = 0.0f;
    out->z = t;
    out->x = -10.0f * (1.0f - t);
}

static void fn_800D9918(Vector3* out, float t) {
    out->y = 0.0f;
    out->z = t;
    out->x = 10.0f * (1.0f - t);
}

static void fn_800D993C(Vector3* out, float t) {
    out->x = 0.0f;
    out->y = 10.0f * (1.0f - t);
    out->z = t;
}

namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font of the game texts
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2);
extern "C" wchar_t* fn_800DC3C8(wchar_t* s, const wchar_t* delim, wchar_t** context); // inferred: wcstok
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);

namespace std {
// inferred: one character in place of the contents (MSL inline, declared in std/string.h)
template <class T, class Tr, class A>
inline basic_string<T, Tr, A>& basic_string<T, Tr, A>::operator=(T c) {
    T* p;
    if (is_long()) {
        mLong.mSize = 1;
        p = mLong.mData;
    } else {
        mShortFlags.mSize = 1;
        p = (T*)this + 1; // inferred: mShort.mData, from `this` (0x800D9ED8)
    }
    p[0] = c;
    p[1] = T();
    return *this;
}

} // namespace std

// inferred: array of `mCount` elements allocated with new[] (two locals of fn_800D9960; name invented)
template <class T>
struct TextAnimArray_unk {
    TextAnimArray_unk() : mCount(0), mData(0) {}
    ~TextAnimArray_unk() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mCount = 0;
    }
    void Resize_unk(int n) {
        if (mData != 0) {
            delete[] mData;
        }
        mCount = n;
        if (n != 0) {
            mData = new ((MemoryTag)0, "", "", 0) T[n];
        } else {
            mData = 0;
        }
    }
    int mCount;
    T* mData;
};

// inferred: appends a character (one level of inline: the iterator tags at sp+0x8 and sp+0xC, 0x800D9E2C)
static inline void TextAnimAppend_unk(std::basic_string<wchar_t>& text, const std::basic_string<wchar_t>& ch) {
    text += ch;
}

// inferred: x and y by the paired-single copy of Vector2, z apart (0x800D9BB0)
static inline void TextAnimSetVec_unk(TextAnimVec_unk& dst, const Vector3& src) {
    (Vector2_unk&)dst = (Vector2_unk&)src;
    dst.z = src.z;
}

// inferred: offset and alpha of the character i: the effect at its time (0..1), faded with mA4 / mA0
static inline void TextAnimEffect_unk(const TextAnimation* self, const TextAnimEntry_unk* entry, int index,
                                      TextAnimArray_unk<TextAnimVec_unk>& offsets, TextAnimArray_unk<float>& alphas,
                                      int i) {
    float t = self->m60[index][i];
    float f;
    if (t <= 0.0f) {
        f = 0.0f;
    } else {
        f = t / self->m78[index];
        f = f <= 1.0f ? f : 1.0f;
    }
    Vector3 v;
    self->m90[entry->mAlign](&v, f);
    TextAnimSetVec_unk(offsets.mData[i], v);
    alphas.mData[i] = offsets.mData[i].z;
    if (self->mA4 >= 0) {
        alphas.mData[i] *= (float)self->mA4 / (float)self->mA0;
    }
}

// inferred: Color::ToU32 with the channel by reference (the copy of the value of atn/Color.h takes the register
// of the constants of the loop: f28-f31, 0x800D9CC0)
static inline unsigned int TextAnimToU8_unk(const float& f) {
    unsigned int u = f >= 1.0f ? 255 : (f <= 0.0f ? 0 : (unsigned int)(f * 255.0f + 0.5f));
    return u;
}
static inline unsigned int TextAnimToU32_unk(const Color& c) {
    unsigned int ur = TextAnimToU8_unk(c.r);
    unsigned int ug = TextAnimToU8_unk(c.g);
    unsigned int ub = TextAnimToU8_unk(c.b);
    unsigned int ua = TextAnimToU8_unk(c.a);
    return (ua << 24) | (ur << 16) | (ug << 8) | ub;
}

// inferred: draws the text `entry` with `count` visible characters: each character gets the offset and the
// alpha of the effect m90[mAlign] at its time, an outline (m24 & 1) or a shadow (m24 & 2), and is drawn four
// times when bold (m24 & 4); the lines are separated by "\n" (also written as the two characters "\\n")
void TextAnimation::fn_800D9960(TextAnimEntry_unk* entry, int count, int index) const {
    float shadow;
    float bold = 0.0f;
    if (entry->m24 & 4) {
        shadow = 1.2f;
        bold = 0.1f;
    } else {
        shadow = 1.0f;
    }
    int len = entry->mText.size();
    if (len != 0) {
        TextAnimArray_unk<TextAnimVec_unk> offsets;
        TextAnimArray_unk<float> alphas;
        offsets.Resize_unk(count);
        alphas.Resize_unk(count);
        if (entry->mAlign < 4 && this->m90[entry->mAlign] != 0) {
            for (int i = 0; i < count; i++) {
                TextAnimEffect_unk(this, entry, index, offsets, alphas, i);
            }
        }
        wchar_t buf[0x100];
        wcscpy(buf, entry->mText.data());
        for (int j = 0; j < len - 1; j++) {
            if (buf[j] == L'\\' && buf[j + 1] == L'n') {
                buf[j + 1] = '\n';
                buf[j] = '\n';
            }
        }
        int line = 0;
        wchar_t* context;
        wchar_t* tok = fn_800DC3C8(buf, L"\n", &context);
        float x = entry->mPos.x;
        while (tok != 0) {
            std::basic_string<wchar_t> text(tok);
            float width = fn_8006EF48(lbl_8087EEC8, entry->mSize, text.data(), 1, 1, 0.0f);
            switch (entry->mKind) {
            case 0:
                x = entry->mPos.x - 0.5f * width;
                break;
            case 2:
                x = entry->mPos.x - width;
                break;
            }
            float pitch = 0.0f; // inferred: spacing between characters (always 0)
            // inferred: never read: the int to float slot of the next conversion is sp+0x288, not sp+0x280
            // (0x800D9D9C), so there is one more conversion before it
            float total = pitch * count;
            float spacing = pitch * (count - 1);
            std::basic_string<wchar_t> done(L"");
            for (int j = 0; j < count; j++) {
                Color color;
                color.r = entry->mColor.r;
                color.g = entry->mColor.g;
                color.b = entry->mColor.b;
                color.a = alphas.mData[(unsigned int)j];
                int a = 255.0f * color.a;
                float ox = offsets.mData[(unsigned int)j].x;
                float oy = offsets.mData[(unsigned int)j].y;
                float px;
                std::basic_string<wchar_t> ch(L"");
                ch = tok[j];
                switch (entry->mKind) {
                case 0:
                    px = ox + (x - 0.5f * (spacing + fn_8006EF48(lbl_8087EEC8, entry->mSize, ch.data(), 1, 1, 0.0f)));
                    break;
                case 1:
                    px = x + ox;
                    break;
                case 2:
                    px = ox + (x - (entry->mSize + spacing));
                    break;
                }
                px += fn_8006EF48(lbl_8087EEC8, entry->mSize, done.data(), 1, 1, 0.0f);
                px = pitch * j + px;
                float py = oy + (entry->mSize * line + entry->mPos.y);
                TextAnimAppend_unk(done, ch);
                if (entry->m24 & 1) {
                    lbl_8087EEB0->fn_80061824(px - shadow, py - shadow, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), a << 24, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px - shadow, py + shadow, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), a << 24, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + shadow, py + shadow, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), a << 24, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + shadow, py - shadow, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), a << 24, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                } else if (entry->m24 & 2) {
                    lbl_8087EEB0->fn_80061824(px + shadow, py + shadow, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), a << 24, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                }
                if (entry->m24 & 4) {
                    lbl_8087EEB0->fn_80061824(px - bold, py - bold, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), TextAnimToU32_unk(color), 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px - bold, py + bold, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), TextAnimToU32_unk(color), 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + bold, py + bold, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), TextAnimToU32_unk(color), 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + bold, py - bold, -1.0f, entry->mSize, entry->mSize,
                        ch.data(), TextAnimToU32_unk(color), 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                } else {
                    lbl_8087EEB0->fn_80061824(px, py, -1.0f, entry->mSize, entry->mSize, ch.data(),
                        TextAnimToU32_unk(color), 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
                }
            }
            line++;
            tok = fn_800DC3C8(0, L"\n", &context);
        }
    }
}

void TextAnimation::vf14() {
    for (int i = 0; i < (int)m48.size(); i++) {
        if (m84[i] == 0) {
            fn_800D9960(&m48[i], m54[i] + 1, i);
        }
    }
}

// inferred: removes every text now (arg 0) or after `arg` frames
void TextAnimation::fn_800DAA3C(int arg) {
    if (arg == 0) {
        ClearAll_unk(this);
        this->mA4 = -1;
    } else {
        this->mA4 = arg;
        this->mA0 = arg;
    }
}


// inferred: adds a text
void TextAnimation::fn_800DAB68(TextAnimEntry_unk* text) {
    TextAnimation* self = this;
    int restart = 0;
    if (text->m40 != 0) {
        for (int i = 0; i < (int)self->m48.size(); i++) {
            if (self->m48[i].mSlot == text->mSlot) {
                restart += (int)self->m78[i] + (TextUtil_unk<wchar_t>::Length_unk(self->m48[i].mText) - 1) * (int)self->m6C[i];
            }
        }
    }
    self->m84.push_back(restart);
    self->m48.push_back(*text);
    self->m48.back().ResetTime_unk();
    self->m54.push_back(0);
    Event::PathLengths_unk times;
    for (int i = 0; i < (int)TextUtil_unk<wchar_t>::Length_unk(text->mText); i++) {
        times.push_back(0.0f);
    }
    self->m60.push_back(times);
    float speed = text->m3C;
    if (speed <= 0.0f) {
        speed = 0.1f;
    }
    float delay = self->mA8 / speed;
    float fade = floorf((self->mA8 * self->mAC) / speed);
    self->m6C.push_back(fade);
    float d = floorf(delay);
    self->m78.push_back(d);
}

// inferred: shows every character of the texts at once
void TextAnimation::fn_800DBC1C() {
    for (int i = 0; i < (int)this->m48.size(); i++) {
        this->m54[i] = this->m48[i].mText.size() - 1;
        this->m84[i] = 0;
        for (int j = 0; j < Last_unk(this->m54, i) + 1; j++) {
            const float& t = this->m78[i];
            this->m60[i][j] = t;
        }
    }
}

// inferred: nonzero when the last character of every text has finished its fade
int TextAnimation::fn_800DBCC8() {
    if (this->m48.size() == 0) {
        return 0;
    }
    for (int i = 0; i < (int)this->m48.size(); i++) {
        float time = this->m60[i][this->m48[i].mText.size() - 1];
        if (time != this->m78[i]) {
            return 0;
        }
    }
    return 1;
}

TextAnimation::~TextAnimation() {
    lbl_8087F008 = 0;
}

int TextAnimation::vf0C() {
    return 1;
}

void TextAnimation::vf10() {}
