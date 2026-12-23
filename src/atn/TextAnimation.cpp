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

#include "atn/TextAnimation.h"

namespace std {

// inferred: push_back of elements with a destructor (std/vector_object_unk.h)
template <>
inline void vector<atn::TextAnimEntry_unk>::__push_unk(size_type, const atn::TextAnimEntry_unk& x) {
    __vec_object_unk<atn::TextAnimEntry_unk>::__push_unk(*this, x);
}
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

// inferred: advances the texts one frame
void TextAnimation::fn_800D9560() {
    float step = lbl_8087EFA8->m3A4;
    for (int i = 0; i < (int)this->m48.size(); i++) {
        int len = this->m48[i].mText.size();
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
        p = mShort.mData;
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

// NONMATCHING: 87.3% (logica revisada 2026-12-23) - registers, stack slots and the order of the call arguments (the original stores the alpha
// through a frsp)
// inferred: draws the text `entry` with `count` visible characters: each character gets the offset and the
// alpha of the effect m90[mAlign] at its time, an outline (m24 & 1) or a shadow (m24 & 2), and is drawn four
// times when bold (m24 & 4); the lines are separated by "\n" (also written as the two characters "\\n")
void TextAnimation::fn_800D9960(TextAnimEntry_unk* entry, int count, int index) {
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
                float t = this->m60[index][i];
                float f;
                if (t <= 0.0f) {
                    f = 0.0f;
                } else {
                    f = t / this->m78[index];
                    f = f <= 1.0f ? f : 1.0f;
                }
                Vector3 v;
                this->m90[entry->mAlign](&v, f);
                // inferred: the effect writes a plain Vector3 that is copied into the array (psq copy)
                static_cast<Vector3&>(offsets.mData[i]) = v;
                alphas.mData[i] = v.z;
                if (this->mA4 >= 0) {
                    alphas.mData[i] *= (float)this->mA4 / (float)this->mA0;
                }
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
        float pitch = 0.0f; // inferred: spacing between characters (always 0)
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
            float spacing = pitch * (count - 1);
            std::basic_string<wchar_t> done(L"");
            float px;
            for (int j = 0; j < count; j++) {
                float alpha = alphas.mData[j];
                float ox = offsets.mData[j].x;
                float oy = offsets.mData[j].y;
                int a = 255.0f * alpha;
                Color color(entry->mColor.r, entry->mColor.g, entry->mColor.b, alpha);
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
                float py = oy + (entry->mSize * line + entry->mPos.y);
                px = pitch * j + px;
                done += ch;
                if (entry->m24 & 1) {
                    lbl_8087EEB0->fn_80061824(px - shadow, py - shadow, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f, ch.data(),
                                              a << 24, 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px - shadow, py + shadow, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f,
                                              0.0f, ch.data(), a << 24, 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + shadow, py + shadow, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f,
                                              0.0f, ch.data(), a << 24, 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + shadow, py - shadow, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f,
                                              0.0f, ch.data(), a << 24, 1, 1, 0, 0, 0xFF000000);
                } else if (entry->m24 & 2) {
                    lbl_8087EEB0->fn_80061824(px + shadow, py + shadow, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f, ch.data(),
                                              a << 24, 1, 1, 0, 0, 0xFF000000);
                }
                if (entry->m24 & 4) {
                    lbl_8087EEB0->fn_80061824(px - bold, py - bold, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f,
                                              ch.data(), color.ToU32(), 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px - bold, py + bold, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f,
                                              ch.data(), color.ToU32(), 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + bold, py + bold, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f,
                                              ch.data(), color.ToU32(), 1, 1, 0, 0, 0xFF000000);
                    lbl_8087EEB0->fn_80061824(px + bold, py - bold, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f,
                                              ch.data(), color.ToU32(), 1, 1, 0, 0, 0xFF000000);
                } else {
                    lbl_8087EEB0->fn_80061824(px, py, -1.0f, entry->mSize, entry->mSize, 0.0f, 0.0f, 0.0f, ch.data(),
                                              color.ToU32(), 1, 1, 0, 0, 0xFF000000);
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


// NONMATCHING: 99.4% - operandos del mullw; el original llama al destructor de vector<float> por la copia
// 0x8000D844, que symbols.txt llama Event::PathLengths_unk::~PathLengths_unk (Event/Puppeteer_CharaTask)
// inferred: adds a text
void TextAnimation::fn_800DAB68(TextAnimEntry_unk* text) {
    TextAnimation* self = this;
    int restart = 0;
    if (text->m40 != 0) {
        for (int i = 0; i < (int)self->m48.size(); i++) {
            if (self->m48[i].mSlot == text->mSlot) {
                restart += (int)self->m78[i] + (self->m48[i].mText.size() - 1) * (int)self->m6C[i];
            }
        }
    }
    self->m84.push_back(restart);
    self->m48.push_back(*text);
    self->m48.back().ResetTime_unk();
    self->m54.push_back(0);
    Event::PathLengths_unk times;
    for (int i = 0; i < (int)text->mText.size(); i++) {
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

// NONMATCHING: 99.3% - registros (r27-r29) de la destruccion de m48
TextAnimation::~TextAnimation() {
    lbl_8087F008 = 0;
}

int TextAnimation::vf0C() {
    return 1;
}

void TextAnimation::vf10() {}
