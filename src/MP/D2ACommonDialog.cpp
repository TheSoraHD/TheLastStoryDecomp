#include "std/vector_string_push_unk.h"
#include "MP/D2ACommonDialog.h"
#include "atn/D2A_Data.h"
#include "game/MenuCommonTask.h"
#include "std/vector.h"
#include "atn/WordWrap_unk.h"
#include "std/string_members.h"

namespace std {
// inferred: wstring elements are moved as raw bytes when push_back reallocates and the buffer
// destroys its elements before releasing them (same as in game/MenuCommonTask.cpp); local to
// this file
template <>
struct __vec_split_unk<basic_string<wchar_t> > : public __vec_storage_unk<basic_string<wchar_t> > {
    enum { __clear_src_unk = 1 }; // inferred: see std/vector.h
    typedef basic_string<wchar_t> T;
    __vec_split_unk(void* alloc) : mAlloc(alloc), mStart(0) {}
    ~__vec_split_unk() {
        T* b = begin();
        T* p = b + this->mSize;
        while (p > b) {
            (--p)->~T();
        }
        this->mSize = 0;
    }
    T* begin() { return this->mData + mStart; }
    void push_back(const T& x) {
        new (begin() + this->mSize) T(x);
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, const T& x) {
        for (; n != 0; n--) {
            push_back(x);
        }
    }
    void __push_front_unk(T* first, T* last) {
        int n = last - first;
        mStart -= n;
        memcpy(this->mData + mStart, first, n * sizeof(T));
        memset(first, 0, n * sizeof(T));
        this->mSize += n;
    }
    void* mAlloc;
    unsigned int mStart;
};
} // namespace std

// inferred: splits a text in lines (see game/MenuCommonTask.cpp)
// inferred: moves a list cursor (game/MenuCommonTask.cpp)
extern "C" void fn_804A436C(int* cursor, int count, int arg2, int wrap, int sound);

namespace MP {

inline float GetFrame_unk(MpD2A_unk* task) { return task->mFrame; }

D2ACommonDialog* D2ACommonDialog::sInstance;

D2ACommonDialog* D2ACommonDialog::fn_804AC430(atn::Task* parent) {
    return sInstance = new ((MemoryTag)1, "", "", 0) D2ACommonDialog(parent);
}

D2ACommonDialog::D2ACommonDialog(atn::Task* parent) : atn::Task(parent), m48(0), m4C(0) {
    m54 = fn_801F3FF8(this, "/data/d2anime/camp_info.d2a", 0);
    m54->fn_800D246C(1);
    m58 = fn_801F3FF8(this, "/data/d2anime/camp_info3.d2a", 0);
    m58->fn_800D246C(1);
    m5C = fn_801F3FF8(this, "/data/d2anime/camp_info4.d2a", 0);
    m5C->fn_800D246C(1);
    m60 = fn_801F3FF8(this, "/data/d2anime/camp_info2.d2a", 0);
    m60->fn_800D246C(1);
    m64 = fn_801F3FF8(this, "/data/d2anime/camp_info7.d2a", 0);
    m64->fn_800D246C(1);
    m68 = fn_801F3FF8(this, "/data/d2anime/online_info_check.d2a", 0);
    m68->fn_800D246C(1);
}

D2ACommonDialog::~D2ACommonDialog() {}

int D2ACommonDialog::vf0C() {
    if (fn_800D3FA4() != 0) {
        SetPaneValue_unk(&m54->mData.m10, "pos0001(1)", 4, -500.0f);
        SetPaneValue_unk(&m58->mData.m10, "pos0001(1)", 4, -800.0f);
        SetPaneValue_unk(&m5C->mData.m10, "pos0001(1)", 4, -1200.0f);
        SetPaneValue_unk(&m60->mData.m10, "pos0001(1)", 4, -300.0f);
        SetPaneValue_unk(&m64->mData.m10, "pos0001(1)", 4, -300.0f);
        SetPaneValue_unk(&m68->mData.m10, "pos0017", 4, -200.0f);
        SetPaneValue_unk(&m68->mData.m10, "pos0007", 4, -200.0f);
        return 1;
    }
    return 0;
}

int D2ACommonDialog::fn_804AC734() {
    if (0.0f != GetFrame_unk(m68) || 0.0f != GetFrame_unk(m60) || 0.0f != GetFrame_unk(m64)) {
        return 0;
    }
    return m4C == 2 || m4C == 4 || m4C == 5;
}

int D2ACommonDialog::fn_804AC79C() {
    if (0.0f != GetFrame_unk(m68) || 0.0f != GetFrame_unk(m60) || 0.0f != GetFrame_unk(m64)) {
        return 0;
    }
    return m4C == 4;
}

int D2ACommonDialog::fn_804AC7EC() {
    if (0.0f != GetFrame_unk(m68) || 0.0f != GetFrame_unk(m60) || 0.0f != GetFrame_unk(m64)) {
        return 0;
    }
    return m4C == 5;
}

void D2ACommonDialog::fn_804AC83C(int repeat, float speed, int type) {
    if (type == 0) {
        Play_unk(m54, repeat, speed);
    } else if (type == 1) {
        Play_unk(m58, repeat, speed);
    } else if (type == 2) {
        Play_unk(m5C, repeat, speed);
    }
    Play_unk(m68, repeat, speed);
    m4C = 1;
    m50 = type;
    m70 = 1;
    m6C = 1;
    m48 = 0;
}

// inferred: SetPaneValue_unk with the layout by reference (taken last, as in the original)
static inline void SetPaneValueRef_unk(atn::D2A_Layout_unk* const& layout, const char* name, int index, float value) {
    SetPaneValue_unk(layout, name, index, value);
}
// inferred: places and plays the window with the cursor
static inline void PlayCursor_unk(D2ACommonDialog* dialog, int repeat, float speed) {
    SetPaneValue_unk(&dialog->m64->mData.m10, "cursor_pos(1)", 1, 9.0f);
    SetPaneValue_unk(&dialog->m64->mData.m10, "pos0009(1)", 1, 27.5f);
    SetPaneValue_unk(&dialog->m64->mData.m10, "pos0002", 1, 9.0f);
    SetPaneValue_unk(&dialog->m64->mData.m10, "pos0004", 1, 30.0f);
    SetPaneValueRef_unk(&dialog->m64->mData.m10, "pos0003", 1, -40.0f);
    Play_unk(dialog->m64, repeat, speed);
}
void D2ACommonDialog::fn_804AC96C(int repeat, float speed, int cursor, int type) {
    if (type == 0) {
        Play_unk(m60, repeat, speed);
    } else if (type == 1) {
        PlayCursor_unk(this, repeat, speed);
    }
    m4C = 3;
    m48 = cursor;
    m50 = type;
    m70 = 2;
    m6C = 2;
}

// inferred: the first text call is written with text, name and layout locals (instruction order of
// the original); the others with the plain helper
void D2ACommonDialog::fn_804ACAF8() {
    Stop_unk(m54);
    Stop_unk(m58);
    Stop_unk(m5C);
    Stop_unk(m60);
    Stop_unk(m64);
    Stop_unk(m68);
    {
        const wchar_t* text = L"";
        const char* name = "select00_text";
        atn::D2A_Layout_unk* layout = &m58->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        atn::D2A_Layout_unk* layout = &m58->mData.m10;
        SetPaneText_unk(layout, "select01_text", L"");
    }
    {
        atn::D2A_Layout_unk* layout = &m58->mData.m10;
        SetPaneText_unk(layout, "select02_text", L"");
    }
    {
        atn::D2A_Layout_unk* layout = &m5C->mData.m10;
        SetPaneText_unk(layout, "select00_text", L"");
    }
    {
        atn::D2A_Layout_unk* layout = &m5C->mData.m10;
        SetPaneText_unk(layout, "select01_text", L"");
    }
    {
        atn::D2A_Layout_unk* layout = &m5C->mData.m10;
        SetPaneText_unk(layout, "select02_text", L"");
    }
    m4C = 0;
}

void D2ACommonDialog::fn_804ACD10() {
    if (m4C == 1 || m4C == 2) {
        if (m50 == 0) {
            m54->mFlags &= ~4;
        } else if (m50 == 1) {
            m58->mFlags &= ~4;
        } else {
            m5C->mFlags &= ~4;
        }
        m68->mFlags &= ~4;
    } else if (m4C != 0) {
        if (m50 == 0) {
            m60->mFlags &= ~4;
        } else {
            m64->mFlags &= ~4;
        }
    }
}

void D2ACommonDialog::fn_804ACDBC() {
    if (m4C == 1 || m4C == 2) {
        if (m50 == 0) {
            m54->mFlags |= 4;
        } else if (m50 == 1) {
            m58->mFlags |= 4;
        } else {
            m5C->mFlags |= 4;
        }
        m68->mFlags |= 4;
    } else if (m4C != 0) {
        if (m50 == 0) {
            m60->mFlags |= 4;
        } else {
            m64->mFlags |= 4;
        }
    }
}

// inferred: sets the text of a pane of a D2A anime (layout taken inside, text by const reference:
// register order of the original)
inline void SetAnimeText_unk(atn::D2A_Task* task, const char* name, const wchar_t* const& text) {
    atn::D2A_Layout_unk* layout = &task->mData.m10;
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}

void D2ACommonDialog::fn_804ACE68() {
    SetAnimeText_unk(m54, "warning_msg", L"");
    SetAnimeText_unk(m60, "check_msg", L"");
    SetAnimeText_unk(m64, "select00_text", L"");
    for (int i = 0; i < 3; i++) {
        char name[0x100] = {0};
        sprintf(name, "select%02d_text", i);
        SetAnimeText_unk(m58, name, L"");
        SetAnimeText_unk(m5C, name, L"");
    }
    SetAnimeText_unk(m5C, "string0007(1)", L"");
    SetAnimeText_unk(m5C, "string0009(1)", L"");
    SetAnimeText_unk(m5C, "string0010(1)", L"");
}

void D2ACommonDialog::fn_804AD000(const wchar_t* text, int line) {
    char name[0x100] = {0};
    if (m4C == 1 || m4C == 2) {
        if (m50 == 0) {
            SetPaneText_unk(&m54->mData.m10, "warning_msg", text);
        } else if (m50 == 1) {
            sprintf(name, "select%02d_text", line);
            SetPaneText_unk(&m58->mData.m10, name, text);
        } else {
            if (line == 3) {
                sprintf(name, "string0007(1)");
            } else if (line == 4) {
                sprintf(name, "string0009(1)");
            } else if (line == 5) {
                sprintf(name, "string0010(1)");
            } else {
                sprintf(name, "select%02d_text", line);
            }
            SetPaneText_unk(&m5C->mData.m10, name, text);
        }
    } else if (m4C != 0) {
        if (m50 == 0) {
            SetPaneText_unk(&m60->mData.m10, "check_msg", text);
        } else {
            SetPaneText_unk(&m64->mData.m10, "select00_text", text);
        }
    }
}

// NONMATCHING: 96.1% (logica comparada con audit/emupath.py 2026-12-23) - the inlined vector<wstring>::push_back differs in registers/scheduling; the
// L"" of the original is a second .sdata literal (lbl_8087E0E8 + 2), not the file pool one
void D2ACommonDialog::fn_804AD1EC(const wchar_t* text) {
    std::vector<std::basic_string<wchar_t> > lines;
    fn_800E0000(&lines, text, 100000.0f, 16.0f, 0.0f, 1, 1, 0);
    while (lines.size() < 6) {
        AddLine_unk(std::basic_string<wchar_t>(L""), &lines);
    }
    for (int i = 0; i < 6; i++) {
        fn_804AD000(lines[i].data(), i);
    }
}

void D2ACommonDialog::fn_804AD738() {
    switch (m4C) {
    default:
        return;
    case 1:
        m4C = 2;
        fn_80117228(1);
        break;
    case 3:
        m4C = 5;
        fn_80117228(2);
        break;
    }
    Play_unk(m54, 0, -1.0f);
    Play_unk(m58, 0, -1.0f);
    Play_unk(m5C, 0, -1.0f);
    Play_unk(m60, 0, -1.0f);
    Play_unk(m68, 0, -1.0f);
    Play_unk(m64, 0, -1.0f);
}

void D2ACommonDialog::vf10() {
    switch (m4C) {
    case 1:
        if (m68->mFrame < 5.0f) {
            break;
        }
    case 3:
        if (m4C == 3 && GetFrame_unk(m60) < 5.0f && m4C == 3 && GetFrame_unk(m64) < 5.0f) {
            break;
        }
        void* pad = lbl_8087EF70;
        fn_804A436C(&m48, m6C, m70, 1, 3);
        int done = 0;
        if (fn_800A555C(pad, 0, 4) != 0) {
            if (m4C == 1) {
                m4C = 2;
            } else if (m4C == 3) {
                m4C = m48 + 4;
            }
            done = 1;
        } else if (fn_800A555C(pad, 0, 5) != 0) {
            if (m4C == 1) {
                m4C = 2;
            } else if (m4C == 3) {
                m4C = 5;
            }
            done = 1;
        }
        if (done != 0) {
            if (m4C == 5) {
                fn_80117228(2);
            } else {
                fn_80117228(1);
            }
            Play_unk(m54, 0, -1.0f);
            Play_unk(m58, 0, -1.0f);
            Play_unk(m5C, 0, -1.0f);
            Play_unk(m60, 0, -1.0f);
            Play_unk(m64, 0, -1.0f);
            Play_unk(m68, 0, -1.0f);
        }
        break;
    }
}

void D2ACommonDialog::vf14() {
    if (MenuCommonTask::sInstance != 0 && m4C == 3) {
        char name[0x40];
        MpRect_unk rect;
        if (m50 == 0) {
            sprintf(name, "cursor_point%d", m48 + 1);
            rect = GetPaneRect_unk(m60, name);
        } else if (m50 == 1) {
            sprintf(name, "cursor_point%d", m48);
            rect = GetPaneRect_unk(m64, name);
        }
        (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &rect, 0);
    }
}

} // namespace MP
