#include "game/GameConfig_unk.h"
#include "game/GameTask.h"
#include "game/LogMessageTask.h"
#include "atn/Memory.h"
#include "std/string.h"
#include "macros.h"
#include "atn/SoundRef.h"
#include "atn/DrawHelper.h"
#include "std/string_members.h"

extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: text of the buffer; the copy of an entry goes through it (0x80478978). Defined here so that the @N labels
// of the other files that include the header do not move
template <int N>
inline const wchar_t* FixedWString_unk<N>::c_str() const {
    return mText;
}

// inferred: colours of the message kinds (names invented)
struct LogColor_unk {
    LogColor_unk() {}
    LogColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    LogColor_unk operator+(const LogColor_unk& o) const;
    LogColor_unk operator-(const LogColor_unk& o) const;
    LogColor_unk operator*(float f) const;
    float r, g, b, a;
};
static const char sSeLog_unk[] = "SE_UICOM_012";
static const char* const sSeLogName_unk = sSeLog_unk;

static LogColor_unk sColor0_unk(0.800000072f, 0.800000072f, 0.800000072f, 1.0f);
static LogColor_unk sColor1_unk(1.0f, 0.800000072f, 0.200000018f, 1.0f);
static LogColor_unk sColor2_unk(1.0f, 0.0f, 0.0f, 1.0f);

LogMessageTask* LogMessageTask::sInstance;

LogMessageTask* LogMessageTask::fn_80478714(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)3, "", "", 0) LogMessageTask(parent);
    }
    return sInstance;
}

// inferred: not inline; auto-inlined in fn_80478714 and stripped by the linker
LogMessageTask::LogMessageTask(atn::Task* parent) : atn::Task(parent), mAlpha(0.0f), mTimer(300) {}

LogMessageTask::~LogMessageTask() {
    sInstance = 0;
}

int LogMessageTask::vf0C() {
    return 1;
}

// inferred: clamps (names invented)
static inline float Max_unk(float a, float b) {
    return a > b ? a : b;
}
inline float Min_unk(float a, float b) {
    return a < b ? a : b;
}

void LogMessageTask::vf10() {
    LogEntry_unk* entry = mEntries.begin();
    while (entry != mEntries.end()) {
        entry->mFrames++;
        if (lbl_8087F0A8->m06C == 2 && entry->mFrames > 150) {
            mEntries.erase(entry);
        } else {
            entry++;
        }
    }
    if (++mTimer > 300) {
        if (mAlpha > 0.0f) {
            mAlpha = Max_unk(mAlpha - 0.1f, 0.0f);
            if (mAlpha <= 0.0f) {
                mEntries.mSize = 0;
            }
        }
    } else if (mAlpha < 1.0f) {
        mAlpha = Min_unk(0.1f + mAlpha, 1.0f);
    }
}

extern "C" GameTask* lbl_8087F430;
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
extern "C" double sin(double x);

inline bool HasFlag_unk(unsigned int flags, unsigned int flag) {
    return (flags & flag) == flag;
}
// inferred: float colour component to a byte (names invented)
inline unsigned int ToByte_unk(float x) {
    return x >= 1.0f ? 255 : (x <= 0.0f ? 0 : (unsigned int)(255.0f * x + 0.5f));
}
inline unsigned int ToRGBA_unk(const LogColor_unk& c) {
    unsigned int r = ToByte_unk(c.r);
    unsigned int g = ToByte_unk(c.g);
    unsigned int b = ToByte_unk(c.b);
    unsigned int a = ToByte_unk(c.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// inferred: a + (b - a) * t of two colours (by value: its temporaries go below the results on the stack); name invented
static inline LogColor_unk Lerp_unk(const LogColor_unk& a, const LogColor_unk& b, float t) {
    return (b - a) * t + a;
}

// inferred: draws the last eight lines (mode 1, sliding and flashing) or every line (mode 2)
void LogMessageTask::vf14() {
    if (lbl_8087F430 == 0 || lbl_8087F430->m54E4 != 0) {
        return;
    }
    if (mAlpha <= 0.0f) {
        return;
    }
    int mode = lbl_8087F0A8->m06C;
    if (mode == 1) {
        unsigned int lines = 8;
        for (unsigned int i = 0; i < 8; i++) {
            if (i >= mEntries.mSize) {
                return;
            }
            LogEntry_unk& entry = mEntries.mData[mEntries.mSize - 1 - i];
            float x = 380.0f;
            if (entry.mFrames < 10) {
                x += 640.0f * ((10 - entry.mFrames) / 10.0f);
            }
            float t = MAX((6 - mTimer) / 6.0f, 0.0f);
            float y = 14.0f * (8 - i) + 30.0f + 14.0f * t;
            LogColor_unk color(0.800000072f, 0.800000072f, 0.800000072f, 1.0f);
            if (!HasFlag_unk(entry.mFlags, 1)) {
                if (10 <= entry.mFrames && entry.mFrames < 40) {
                    int frames = entry.mFrames - 10;
                    if (frames < 5) {
                        color = Lerp_unk(sColor0_unk, sColor1_unk, frames / 5.0f);
                    } else if (5 <= frames && frames < 30) {
                        color = Lerp_unk(sColor1_unk, sColor0_unk, (frames - 5) / 25.0f);
                    }
                }
            } else {
                if (10 <= entry.mFrames && entry.mFrames < 41) {
                    int frames = entry.mFrames - 10;
                    if (frames < 2) {
                        color = Lerp_unk(sColor0_unk, sColor2_unk, frames / 2.0f);
                    } else if (2 <= frames && frames < 4) {
                        color = Lerp_unk(sColor2_unk, sColor0_unk, (frames - 2) / 2.0f);
                    } else if (4 <= frames && frames < 6) {
                        color = Lerp_unk(sColor0_unk, sColor2_unk, (frames - 4) / 2.0f);
                    } else if (6 <= frames && frames < 31) {
                        color = Lerp_unk(sColor2_unk, sColor0_unk, (frames - 6) / 25.0f);
                    }
                    if (frames == 2) {
                        fn_800C31F4(sSeLogName_unk, 0, -1, 0.7f);
                    }
                }
            }
            float a;
            float alpha;
            float fade = (float)sin(0.5f * (3.1415927f * ((float)(lines - i) / (float)lines)));
            alpha = mAlpha;
            a = alpha * fade;
            color.a = a;
            lbl_8087EEB0->fn_80061824(1.0f + x, 1.0f + y, 200.0f, 12.0f, 14.0f, entry.mText.mText,
                ToRGBA_unk(color) & 0xFF000000, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
            lbl_8087EEB0->fn_80061824(x, y, 200.0f, 12.0f, 14.0f, entry.mText.mText, ToRGBA_unk(color), 1, 1,
                0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
        }
    } else if (mode == 2) {
        for (unsigned int i = 0; i < mEntries.mSize; i++) {
            LogEntry_unk& entry = mEntries.mData[i];
            float x = 400.0f;
            float y = 14.0f * i + 85.0f;
            lbl_8087EEB0->fn_80061824(x, y, 200.0f, 12.0f, 14.0f, entry.mText.mText,
                (entry.mKind & 0xFF000000) | 0xCCCCCC, 1, 1, 0.0f, 0, 0, 0.0f, 0.0f, 0xFF000000);
        }
    }
}

extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text
extern "C" int wmemcmp(const wchar_t* a, const wchar_t* b, unsigned long n);
extern "C" void fn_803B3D2C(std::basic_string<wchar_t>* s); // inferred: converts the message tags

void LogMessageTask::fn_8047961C(const wchar_t* text, int kind, int flags, int level) {
    if (lbl_8087F0A8->m06C > 0 && level >= lbl_8087F0A8->mLogMessageLimitLevel && text != 0) {
        if (HasFlag_unk(flags, 2) && mAlpha > 0.25f) {
            bool same = mEntries.size() != 0 &&
                        mEntries[mEntries.mSize - 1].mText == text;
            if (same) {
                return;
            }
        }
        if (mEntries.mSize >= 16) {
            mEntries.erase(mEntries.begin());
        }
        std::basic_string<wchar_t> str(text);
        fn_803B3D2C(&str);
        LogEntry_unk entry;
        entry.mText.Assign_unk(str.c_str());
        entry.mKind = kind;
        entry.mFlags = flags;
        mEntries.push_back(entry);
        mTimer = 0;
    }
}

// inferred: length of a wide text (name invented)
static inline unsigned long TextLength_unk(const wchar_t* s) {
    return wcslen(s);
}
// inferred: reference to a wide text, the empty text for null (0x804796DC); names invented
struct WTextRef_unk {
    WTextRef_unk(const wchar_t* s) : mText(s) {}
    const wchar_t* c_str() const { return mText != 0 ? mText : lbl_808813D0; }
    unsigned long size() const { return wcslen(c_str()); }
    const wchar_t* mText;
};
// inferred: not inline; auto-inlined in fn_8047961C (defined after it, so the address of the temporary is
// kept in a register)
template <int N>
bool FixedWString_unk<N>::operator==(const wchar_t* s) const {
    FixedWString_unk<N> o(s);
    const wchar_t* a = mText;
    WTextRef_unk b(o.mText);
    unsigned long n = MAX(b.size(), TextLength_unk(a));
    return wmemcmp(b.c_str(), a, n) == 0;
}

// inferred: not inline (auto-inlined in vf14, which is defined before them)
LogColor_unk LogColor_unk::operator+(const LogColor_unk& o) const {
    return LogColor_unk(r + o.r, g + o.g, b + o.b, a + o.a);
}
LogColor_unk LogColor_unk::operator-(const LogColor_unk& o) const {
    return LogColor_unk(r - o.r, g - o.g, b - o.b, a - o.a);
}
LogColor_unk LogColor_unk::operator*(float f) const {
    return LogColor_unk(r * f, g * f, b * f, a * f);
}
