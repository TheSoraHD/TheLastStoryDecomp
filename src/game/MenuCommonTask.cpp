#include "std/vector_string_push_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Data.h"
#include "db/ItemParam_unk.h"
#include "atn/D2A_Task.h"
#include "db/CharaIdTable_unk.h"
#include "game/MenuCommonTask.h"
#include "atn/Memory.h"
#include "atn/D3AnimeInstance.h"
#include "atn/D2A_Message.h"
#include "std/vector.h"
#include "atn/WordWrap_unk.h"
#include "atn/SoundRef.h"
#include "math/Vec.h"
#include "macros.h"
#include "atn/DrawHelper.h"
#include "std/string_members.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/TextTable_unk.h"
#include "game/GameConfig_unk.h"
#include "atn/D2A_Manager.h"

extern "C" MenuD2A_unk* fn_801F3FF8(atn::Task* parent, const char* path, int arg); // inferred: creates a D2A anime
extern "C" void fn_805115D0(MenuD2A_unk* anime, int arg1, int arg2, float a, float b);
extern "C" void fn_805114D4(atn::Task* anime, int arg1, int arg2, float a, float b);
extern "C" void* lbl_8087EF70; // inferred: pad
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
extern "C" int fn_800A55AC(void* pad, int port, int button); // inferred: button repeated
extern "C" atn::SoundRef fn_80117228(int id);
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
#include "atn/D2APoint_unk.h"
// inferred: sets the value `index` of the pane `name` (name invented)
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
static inline D2APoint_unk GetPanePos_unk(atn::D2A_Task* layout, const char* name) {
    return layout->fn_801F4E8C(fn_800DC6B4(name));
}
static inline void SetPaneValue2_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

MenuCommonTask* MenuCommonTask::sInstance;

MenuCommonTask* MenuCommonTask::fn_804A29C4(atn::Task* parent) {
    if (parent != 0 && sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) MenuCommonTask(parent);
    }
    return sInstance;
}

// inferred: entry cleared by its constructor (built on the stack by the functions that add one; name invented)
struct MenuCommonNewEntry_unk : public MenuCommonEntry_unk {
    MenuCommonNewEntry_unk() {
        m00 = 0;
        m04 = 0;
        memset(m08.mText, 0, sizeof(m08.mText));
    }
};

inline MenuCommonEntries_unk::MenuCommonEntries_unk() {
    MenuCommonEntry_unk* end;
    MenuCommonEntry_unk* p;
    p = mData;
    end = mData + 4;
    do {
        p->m00 = 0;
        p->m04 = 0;
        memset(p->m08.mText, 0, sizeof(p->m08.mText));
        p++;
    } while (p < end);
}

MenuCommonTask::MenuCommonTask(atn::Task* parent)
    : atn::Task(parent), m9C(0), m1EC(0.0f, -15.0f), m1F4(0.9f, 0.9f), m1FC(-7.0f) {
    m4C = 0;
    m50 = fn_801F3FF8(this, "/data/d2anime/camp_info.d2a", 0);
    m50->fn_800D246C(1);
    m54 = 0;
    m58 = fn_801F3FF8(this, "/data/d2anime/camp_info6.d2a", 0);
    m58->fn_800D246C(1);
    m5C = 0;
    m60 = fn_801F3FF8(this, "/data/d2anime/camp_info.d2a", 0);
    m60->fn_800D246C(1);
    m64 = 0;
    m6C = fn_801F3FF8(this, "/data/d2anime/camp_info2.d2a", 1);
    m6C->fn_800D246C(1);
    m70 = fn_801F3FF8(this, "/data/d2anime/camp_cursor.d2a", 1);
    m70->fn_800D246C(1);
    m68 = 0;
    m74 = -1;
    for (int i = 0; i < 4; i++) {
        m78[i] = (MenuCursor_unk*)atn::D3AnimeInstance::Create(this, "/data/d2anime/camp_cursor.d2a", 1);
        m78[i]->fn_800D246C(1);
    }
    int i;
    const char* cursor = "/data/d2anime/camp_cursor.d2a";
    for (i = 0; i < 4; i++) {
        MenuLayout_unk* task = D2A_TaskInstance32_unk::Create(this, cursor);
        m8C[i] = task;
        task->fn_800D246C(1);
    }
    m88 = -1;
    m1C0 = -1;
    m1C4 = 0;
    m1C8 = fn_801F3FF8(this, "/data/d2anime/camp_info_bar.d2a", 1);
    m1C8->fn_800D246C(1);
    m9C = 0;
    m1CC = 0;
    for (int i = 0; i < 2; i++) {
        m1D0[i] = 0;
        m1D8[i] = fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction_opcl.d2a", 0);
        m1D8[i]->fn_800D246C(1);
        m1E0[i] = fn_801F3FF8(this, "/data/d2anime/ui_abtn_reaction_loop.d2a", 0);
        m1E0[i]->fn_800D246C(1);
    }
}

MenuCommonTask::~MenuCommonTask() {
    if (sInstance != 0) {
        sInstance = 0;
    }
}

int MenuCommonTask::vf0C() {
    if (fn_800D3FA4() != 0) {
        fn_805115D0(m50, 1, 0, 0.0f, -3.0f);
        fn_805115D0(m58, 1, 0, 0.0f, -3.0f);
        fn_805115D0(m60, 1, 0, 0.0f, -3.0f);
        fn_805115D0(m6C, 0, 0, 0.0f, 0.0f);
        fn_805115D0(m70, 0, 1, 0.0f, 1.0f);
        for (int i = 0; i < 4; i++) {
            fn_805114D4(m78[i], 0, 1, 0.0f, 1.0f);
        }
        for (int i = 0; i < 4; i++) {
            m8C[i]->fn_800D246C(0);
            m8C[i]->mFlags |= 4;
        }
        fn_805115D0(m1C8, 1, 0, 0.0f, -1.0f);
        for (int i = 0; i < 2; i++) {
            fn_805115D0(m1D8[i], 1, 0, 0.0f, 1.0f);
            fn_805115D0(m1E0[i], 0, 1, 0.0f, 1.0f);
            m1D8[i]->mFlags |= 4;
            m1E0[i]->mFlags |= 4;
            m1D0[i] = 0;
        }
        atn::MindowsFolder* group = m1E8.Load("MenuCommon");
        group->fn_80087BB4("EquipFace Ofs", &m1EC.x, -1000.0f, 1000.0f, 1.0f, 0, 0);
        group->fn_80087BB4("EquipFace Scl", &m1F4.x, -1000.0f, 1000.0f, 1.0f, 0, 0);
        group->fn_8008771C("4:3 Desc Ofs", &m1FC, -1000.0f, 1000.0f, 1.0f, 0, 0);
        return 1;
    }
    return 0;
}

void MenuCommonTask::fn_804A2F98() {
    m4C = 0;
    m54 = 0;
    m64 = 0;
    m68 = 0;
    mFlags &= ~4;
}

inline void MenuCommonTask::ResetInfo_unk() {
    m4C = 0;
    m54 = 0;
    m50->mFrame = 0.0f;
    m50->mSpeed = -6.0f;
    m58->mFrame = 0.0f;
    m58->mSpeed = -6.0f;
    m5C = 0;
    m60->mFrame = 0.0f;
    m60->mSpeed = -6.0f;
    m64 = 0;
    m68 = 0;
    m6C->mFrame = 0.0f;
    m6C->mSpeed = -1.0f;
    m1C0 = -1;
    m1C4 = 0;
    m1C8->mFrame = 0.0f;
    m1C8->mSpeed = -1.0f;
    for (int i = 0; i < 2; i++) {
        m1D8[i]->mFrame = 0.0f;
        m1D8[i]->mFlags |= 4;
        m1E0[i]->mFrame = 0.0f;
        m1E0[i]->mFlags |= 4;
        m1D0[i] = 0;
    }
}

void MenuCommonTask::fn_804A2FBC() {
    for (int i = 0; i < 4; i++) {
        m78[i]->mActive = 0;
    }
    m74 = -1;
    for (int i = 0; i < 4; i++) {
        m8C[i]->mFlags |= 4;
    }
    m88 = -1;
    ResetInfo_unk();
    mFlags |= 4;
}

void MenuCommonTask::fn_804A313C() {
    ResetInfo_unk();
}

void MenuCommonTask::vf10() {
    m9C = 0;
    m48 = 0;
    void* pad = lbl_8087EF70;
    if (m4C != 0) {
        if (m50->IsEnd_unk()) {
            if (fn_800A555C(pad, 0, 4) != 0 || fn_800A555C(pad, 0, 5) != 0) {
                m48 = 1;
            }
        }
    } else if (m54 != 0) {
        if (m58->IsEnd_unk()) {
            if (fn_800A555C(pad, 0, 4) != 0 || fn_800A555C(pad, 0, 5) != 0) {
                m48 = 1;
            }
        }
    } else if (m64 != 0) {
        if (m6C->IsEnd_unk()) {
            if (fn_800A555C(pad, 0, 4) != 0) {
                m48 = 1;
            } else if (fn_800A555C(pad, 0, 5) != 0) {
                m68 = 1;
                m48 = 1;
            } else if (fn_800A55AC(pad, 0, 0x1A) != 0 || fn_800A55AC(pad, 0, 0) != 0 ||
                       fn_800A55AC(pad, 0, 0x19) != 0 || fn_800A55AC(pad, 0, 1) != 0) {
                m68 = m68 == 0;
                fn_80117228(3);
            }
        }
    }
}

// inferred: end test of the menu animes as a non-const inline (the const atn::D2A_Task::IsEnd_unk reloads the frame
// in vf14); name invented
inline bool IsAnimeEnd_unk(atn::D2A_Task* anime) {
    float last = anime->mData.mEndFrame;
    return anime->mFrame >= last;
}

void MenuCommonTask::vf14() {
    if (m48 != 0) {
        m64 = 0;
        m4C = 0;
        m54 = 0;
    }
    if (m4C != 0) {
        m50->mSpeed = 3.0f;
    } else {
        m50->mSpeed = -3.0f;
    }
    if (m54 != 0) {
        m58->mSpeed = 3.0f;
    } else {
        m58->mSpeed = -3.0f;
    }
    if (m5C != 0) {
        m60->mSpeed = 3.0f;
    } else {
        m60->mSpeed = -3.0f;
    }
    m5C = 0;
    m70->mFlags |= 4;
    if (m64 != 0) {
        m6C->mSpeed = 1.0f;
        if (m6C->IsEnd_unk() && m70 != 0) {
            m70->mFlags &= ~4;
            char name[0x40];
            sprintf(name, "cursor_point%d", m68 + 1);
            D2APoint_unk pos = GetPanePos_unk(m6C, name);
            SetPaneValue_unk(&m70->mData.m10, "cursor_pos", 0, pos.x);
            SetPaneValue_unk(&m70->mData.m10, "cursor_pos", 1, pos.y);
            SetPaneValue_unk(&m70->mData.m10, "cursor_pos", 4, pos.z);
            SetPaneValue2_unk(&m70->mData.m10, "wRate", pos.w);
            SetPaneValue2_unk(&m70->mData.m10, "hRate", pos.h);
        }
    } else {
        m6C->mSpeed = -1.0f;
    }
    for (int i = 0; i < 4; i++) {
        m78[i]->mActive = i <= m74;
    }
    m74 = -1;
    for (int i = 0; i < 4; i++) {
        if (i <= m88) {
            m8C[i]->mFlags &= ~4;
        } else {
            m8C[i]->mFlags |= 4;
        }
    }
    m88 = -1;
    m1C8->mSpeed = -1.0f;
    if (m1C0 >= 0) {
        m1C8->mSpeed = 1.0f;
    }
    if (m1C4 != 0) {
        if (m1C8->mFrame >= 9.0f) {
            m1C8->mFrame = 9.0f;
        }
    } else {
        if (m1C8->mFrame >= 10.0f) {
            m1C8->mFrame = 10.0f;
        }
    }
    m1C0 = -1;
    m1C4 = 0;
    if (lbl_8087EEE0->fn_80076FF8() < 1.5f) {
        SetPaneValue2_unk(&m1C8->mData.m10, "ofs", m1FC);
    } else {
        SetPaneValue2_unk(&m1C8->mData.m10, "ofs", 0.0f);
    }
    for (int i = 0; i < 2; i++) {
        bool open = i < m1CC;
        m1D8[i]->mFlags |= 4;
        m1E0[i]->mFlags |= 4;
        if (open) {
            if (m1D8[i]->mFrame >= 8.0f) {
                m1D8[i]->mFrame = 8.0f;
                if (m1D0[i] != 0) {
                    m1D8[i]->mFlags &= ~4;
                } else {
                    m1E0[i]->mFlags &= ~4;
                }
            } else {
                m1D8[i]->mFlags &= ~4;
            }
        } else {
            if (IsAnimeEnd_unk(m1D8[i]) || m1D8[i]->mFrame <= 0.0f) {
                m1D8[i]->mFrame = 0.0f;
                m1E0[i]->mFrame = 0.0f;
            } else {
                m1D8[i]->mFlags &= ~4;
            }
        }
        m1D0[i] = 0;
    }
    m1CC = 0;
}


extern "C" void fn_804A3BD4(atn::D2A_Common* element, atn::D2A_DrawColor* color, void* outlineColor);

// inferred: plays an anime with the menu callback (weak copies of a header helper; names keep the address)
extern "C" void fn_804A39EC(MenuD2A_unk* anime, int arg1, int repeat, float frame, float speed) {
    if (anime != 0) {
        anime->fn_800D246C(0);
        anime->mRepeat = repeat;
        anime->mSpeed = speed;
        anime->mFrame = frame;
        anime->mData.m9C = fn_804A3BD4;
    }
}

extern "C" void fn_804A3A68(MenuLayout_unk* layout, int arg1, int repeat, float frame, float speed) {
    if (layout != 0) {
        layout->fn_800D246C(0);
        layout->mSpeed = speed;
        layout->mLoop = repeat != 0;
        layout->mFrame = frame;
        atn::D2A_Data* data = layout->GetData();
        data->m9C = fn_804A3BD4;
    }
}

extern "C" void fn_804A3AF0(MenuD2A_unk* anime, int arg1, int repeat, float frame, float speed) {
    if (anime != 0) {
        anime->fn_800D246C(0);
        anime->mRepeat = repeat;
        anime->mSpeed = speed;
        anime->mFrame = frame;
    }
}

extern "C" void fn_804A3B60(MenuLayout_unk* layout, int arg1, int repeat, float frame, float speed) {
    if (layout != 0) {
        layout->fn_800D246C(0);
        layout->mSpeed = speed;
        layout->mLoop = repeat != 0;
        layout->mFrame = frame;
    }
}


// inferred: event callback of the menu animes: forwards to the menu task (names keep the address)
extern "C" void fn_804A3BD4(atn::D2A_Common* element, atn::D2A_DrawColor* color, void* outlineColor) {
    if (lbl_8087F138 != 0 && MenuCommonTask::sInstance != 0) {
        if (lbl_8087F138->mInstance != 0) {
            MenuCommonTask::sInstance->fn_804A71F0(lbl_8087F138->mInstance, element, color, outlineColor);
        } else if (lbl_8087F138->mCurrent != 0) {
            MenuCommonTask::sInstance->fn_804A660C(lbl_8087F138->mCurrent, element, color, outlineColor);
        }
    }
}

namespace std {
// inferred: wstring elements are moved as raw bytes when push_back reallocates and the buffer
// destroys its elements before releasing them (fn_804A3C24); local to this file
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


// inferred: shows a description (up to three lines) in the info bar
void MenuCommonTask::fn_804A3C24(const wchar_t* text, int id) {
    if (text == 0) {
        return;
    }
    std::vector<std::basic_string<wchar_t> > lines;
    fn_800E0000(&lines, text, 100000.0f, 16.0f, 0.0f, 1, 1, 0);
    while (lines.size() < 3) {
        lines.push_back(std::basic_string<wchar_t>(L""));
    }
    fn_804A5D34(0, lines[0].data(), lines[1].data(), lines[2].data());
    m1C4 = id;
}

// inferred: info bar helpers (names keep the address)
float MenuCommonTask::fn_804A4264() {
    float frame = m1C8->mFrame;
    return -10.4f * (10.0f - frame);
}

float MenuCommonTask::fn_804A4280() {
    return m1C8->mFrame / 10.0f;
}

// inferred: layout of a task through two accessors (allocated after the text of the same call); names invented
static inline atn::D2A_Layout_unk* LayoutOf1_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(atn::D2A_Task* task) {
    return LayoutOf1_unk(&task->mData);
}
static inline void SetPaneText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: shows a warning in the info window (camp_info.d2a)
void MenuCommonTask::fn_804A4294(const wchar_t* text) {
    SetPaneText_unk(&m50->mData.m10, "warning_msg", text);
    m4C = 1;
}

// inferred: shows a warning in the info window (camp_info6.d2a)
void MenuCommonTask::fn_804A4300(const wchar_t* text) {
    SetPaneText_unk(&m58->mData.m10, "warning_msg", text);
    m54 = 1;
}

// inferred: moves a list cursor with up/down (wrapping or clamping) and plays `sound` when it moved
extern "C" void fn_804A436C(int* cursor, int count, int arg2, int wrap, int sound) {
    if (count > 0) {
        void* pad = lbl_8087EF70;
        int old = *cursor;
        if (fn_800A55AC(pad, 0, 0x1A) != 0 || fn_800A55AC(pad, 0, 0) != 0) {
            if (--*cursor < 0) {
                if (wrap != 0) {
                    *cursor = count - 1;
                } else {
                    *cursor = 0;
                }
            }
        } else if (fn_800A55AC(pad, 0, 0x19) != 0 || fn_800A55AC(pad, 0, 1) != 0) {
            if (++*cursor >= count) {
                if (wrap != 0) {
                    *cursor = 0;
                } else {
                    *cursor = count - 1;
                }
            }
        }
        if (*cursor != old) {
            fn_80117228(sound);
        }
    }
}

// inferred: moves a scrolled list cursor (up/down and page up/down) and plays `sound` when it moved
// inferred: whether the cursor is on the first line shown (inline, name invented)
static inline bool IsFirstLine_unk(int cursor, int top) { return cursor == top; }
extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int arg4, int sound) {
    if (count > 0) {
        int old = *cursor;
        int maxTop = count - page < 0 ? 0 : count - page;
        bool first = IsFirstLine_unk(old, *top);
        bool last;
        int end = *top;
        if (page >= count) {
            end += count;
            last = old == --end;
        } else {
            end += page;
            last = old == --end;
        }
        void* pad = lbl_8087EF70;
        if (fn_800A55AC(pad, 0, 0) != 0 || fn_800A55AC(pad, 0, 0x1A) != 0) {
            (*cursor)--;
            if (first) {
                (*top)--;
            }
            if (*cursor < 0) {
                *cursor = count - 1;
                *top = maxTop;
            }
        } else if (fn_800A55AC(pad, 0, 1) != 0 || fn_800A55AC(pad, 0, 0x19) != 0) {
            (*cursor)++;
            if (last) {
                (*top)++;
            }
            if (*cursor >= count) {
                *cursor = 0;
                *top = 0;
            }
        } else if (fn_800A55AC(pad, 0, 2) != 0 || fn_800A55AC(pad, 0, 0x17) != 0) {
            if (*cursor == 0) {
                *cursor = count - 1;
                *top = maxTop;
            } else {
                *cursor -= page;
                if ((*top -= page) < 0) {
                    *top = 0;
                }
                if (*cursor < 0) {
                    *cursor = 0;
                    *top = 0;
                }
            }
        } else if (fn_800A55AC(pad, 0, 3) != 0 || fn_800A55AC(pad, 0, 0x18) != 0) {
            if (*cursor == count - 1) {
                *cursor = 0;
                *top = 0;
            } else {
                *cursor += page;
                *top += page;
                if (*top > maxTop) {
                    *top = maxTop;
                }
                if (*cursor >= count) {
                    *cursor = count - 1;
                    *top = maxTop;
                }
            }
        }
        if (*cursor != old) {
            fn_80117228(sound);
        }
    }
}


extern "C" void fn_804A473C(MenuD2A_unk* anime, int pos, int count, int page);
// inferred: sets the scroll bar of a d2anime list (wrapper; names keep the address)
extern "C" void fn_804A4738(MenuD2A_unk* anime, int pos, int count, int page) {
    fn_804A473C(anime, pos, count, page);
}

// inferred: scroll bar of a d2anime list: hidden when everything fits, else sized to the visible part
// inferred: track of a pane value of a layout (name invented)
inline void* GetPaneTrack_unk(atn::D2A_Layout_unk* layout, const char* name) {
    return layout->fn_801FEB9C(name);
}
extern "C" void fn_804A473C(MenuD2A_unk* anime, int pos, int count, int page) {
    if (anime != 0) {
        anime->mData.m10.fn_801FEDBC(fn_800DC6B4("col0001"), 0, 0.0f);
        if (count > page) {
            anime->mData.m10.fn_801FEDBC(fn_800DC6B4("col0001"), 0, 255.0f);
            void* track = GetPaneTrack_unk(&anime->mData.m10, "s_hightMax");
            if (track != 0) {
                float max = (((atn::D2A_Track_unk*)track)->mTables)->fn_801F0544(0);
                float unit = max / count;
                float ratio = MIN(max, (float)count / page);
                float bar = MIN(max, max / ratio);
                float height = bar;
                if (bar < 12.0f) {
                    height = 12.0f;
                    max -= height - bar;
                    unit = max / count;
                }
                SetPaneValue2_unk(&anime->mData.m10, "hight", height);
                SetPaneValue2_unk(&anime->mData.m10, "hightUnit", unit);
                SetPaneValue2_unk(&anime->mData.m10, "index", pos);
            }
        }
    }
}

extern "C" void fn_804A4934(MenuLayout_unk* layout, int pos, int count, int page);
// inferred: sets the scroll bar of a layout list (wrapper; names keep the address)
extern "C" void fn_804A4930(MenuLayout_unk* layout, int pos, int count, int page) {
    fn_804A4934(layout, pos, count, page);
}

// inferred: same as fn_804A473C for a layout anime
extern "C" void fn_804A4934(MenuLayout_unk* layout, int pos, int count, int page) {
    if (layout != 0) {
        layout->SetValue3_unk("col0001", 0.0f, 0);
        if (count > page) {
            layout->SetValue3_unk("col0001", 255.0f, 0);
            void* track = layout->GetTrack_unk("s_hightMax");
            if (track != 0) {
                float max = (((atn::D2A_Track_unk*)track)->mTables)->fn_801F0544(0);
                float unit = max / count;
                float ratio = MIN(max, (float)count / page);
                float bar = MIN(max, max / ratio);
                float height = bar;
                if (bar < 12.0f) {
                    height = 12.0f;
                    max -= height - bar;
                    unit = max / count;
                }
                layout->SetValue0_unk("hight", height);
                layout->SetValue0_unk("hightUnit", unit);
                layout->SetValue0_unk("index", pos);
            }
        }
    }
}

extern "C" CharaIdEntry_unk* fn_802091E8(int id); // inferred: character entry of a party member (db/CharaIdTable_unk.cpp)

// inferred: texture rectangle (u0, v0, u1, v1); passed by value to the setters (names invented)
typedef atn::Vector4_unk MenuUV_unk; // inferred: texture rectangle
// inferred: rectangle of the face icon (4 per row) and its four layers; name invented
static inline void SetFace_unk(atn::D2A_Task* anime, CharaIdEntry_unk* item, int cols, int rows) {
    MenuUV_unk uv(0.0f, 0.0f, 0.0f, 0.0f);
    if (item != 0 && item->mIcon > 0 && item->mIcon < cols * rows) {
        int x, y;
        int index = item->mIcon - 1;
        x = index % 4;
        y = index / 4;
        uv = MenuUV_unk(1.0f / cols * x, 1.0f / rows * y, 1.0f / cols * (x + 1), 1.0f / rows * (y + 1));
    }
    anime->SetParam2_unk("faceUV", uv);
    anime->SetParam2_unk("faceMUV", uv);
    anime->SetParam2_unk("faceSubUV", uv);
    anime->SetParam2_unk("faceSubMUV", uv);
}

// inferred: sets the face icon of an item on a d2anime
extern "C" void fn_804A4AEC(MenuD2A_unk* menuAnime, CharaIdEntry_unk* item, int cols, int rows) {
    SetFace_unk((atn::D2A_Task*)menuAnime, item, cols, rows);
}

// inferred: sets the face icon of an item on a layout anime
extern "C" void fn_804A4CE4(MenuLayout_unk* layout, int id, int cols, int rows) {
    CharaIdEntry_unk* item = fn_802091E8(id);
    MenuUV_unk uv(0.0f, 0.0f, 0.0f, 0.0f);
    if (item != 0 && item->mIcon > 0 && item->mIcon < cols * rows) {
        int index = item->mIcon - 1;
        int x = index % 4;
        int y = index / 4;
        uv = MenuUV_unk(1.0f / cols * x, 1.0f / rows * y, 1.0f / cols * (x + 1), 1.0f / rows * (y + 1));
    }
    layout->SetValues2_unk("faceUV", uv);
    layout->SetValues2_unk("faceMUV", uv);
    layout->SetValues2_unk("faceSubUV", uv);
    layout->SetValues2_unk("faceSubMUV", uv);
}


inline atn::D3AnimeInstance* GetCursor_unk(MenuCursor_unk* cursor) {
    return (atn::D3AnimeInstance*)cursor;
}

// inferred: places the next 3D cursor and adds an entry (id in m00)
void MenuCommonTask::fn_804A4EEC(atn::Task* id, const char* name, const atn::Matrix3x4& mtx, int end, float x, float y,
                                 float w, float h, float z) {
    int i = ++m74;
    if (0 <= i && i < 4 && m78[i] != 0) {
        GetCursor_unk(m78[i])->SetMatrix(mtx);
        GetCursor_unk(m78[i])->UpdateMtx();
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 0, x);
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 1, y);
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 4, z);
        GetCursor_unk(m78[i])->GetTask()->SetValue0_unk("wRate", w);
        GetCursor_unk(m78[i])->GetTask()->SetValue0_unk("hRate", h);
        if (end) {
            float frame = GetCursor_unk(m78[i])->GetTask()->GetEndFrame() - 2.0f;
            GetCursor_unk(m78[i])->GetTask()->mFrame = frame;
        }
    }
    if (id != 0 && (unsigned int)m9C < 4) {
        MenuCommonNewEntry_unk entry;
        entry.m00 = (int)id;
        if (name != 0) {
            strcpy(entry.m08.mText, name);
        }
        new (&mA0.mData[m9C]) MenuCommonEntry_unk(entry);
        m9C++;
    }
}

// inferred: same as fn_804A4EEC with the id in m04
void MenuCommonTask::fn_804A5160(atn::Task* id, const char* name, const atn::Matrix3x4& mtx, int end, float x, float y,
                                 float w, float h, float z) {
    int i = ++m74;
    if (0 <= i && i < 4 && m78[i] != 0) {
        GetCursor_unk(m78[i])->SetMatrix(mtx);
        GetCursor_unk(m78[i])->UpdateMtx();
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 0, x);
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 1, y);
        GetCursor_unk(m78[i])->GetTask()->SetValue1_unk("cursor_pos", 4, z);
        GetCursor_unk(m78[i])->GetTask()->SetValue0_unk("wRate", w);
        GetCursor_unk(m78[i])->GetTask()->SetValue0_unk("hRate", h);
        if (end) {
            float frame = GetCursor_unk(m78[i])->GetTask()->GetEndFrame() - 2.0f;
            GetCursor_unk(m78[i])->GetTask()->mFrame = frame;
        }
    }
    if (id != 0 && (unsigned int)m9C < 4) {
        MenuCommonNewEntry_unk entry;
        entry.m04 = (int)id;
        if (name != 0) {
            strcpy(entry.m08.mText, name);
        }
        new (&mA0.mData[m9C]) MenuCommonEntry_unk(entry);
        m9C++;
    }
}

// inferred: places the next 2D cursor and adds an entry (id in m00)
void MenuCommonTask::fn_804A53D4(const void* id, const char* name, const D2APoint_unk* rect, int end) {
    if (this->m88 + 1 < 4) {
        this->m88++;
        if (this->m8C[this->m88] != 0) {
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 0, rect->x);
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 1, rect->y);
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 4, rect->z);
            this->m8C[this->m88]->SetValue0_unk("wRate", rect->w);
            this->m8C[this->m88]->SetValue0_unk("hRate", rect->h);
            if (end) {
                this->m8C[this->m88]->mFrame = this->m8C[this->m88]->GetEndFrame() - 2.0f;
            }
        }
    }
    if (id != 0 && (unsigned int)this->m9C < 4) {
        MenuCommonNewEntry_unk entry;
        entry.m00 = (int)id;
        if (name != 0) {
            strcpy(entry.m08.mText, name);
        }
        new (&this->mA0.mData[this->m9C]) MenuCommonEntry_unk(entry);
        this->m9C++;
    }
}

// inferred: same as fn_804A53D4 with the id in m04
void MenuCommonTask::fn_804A55FC(const void* id, const char* name, const D2APoint_unk* rect, int end) {
    if (this->m88 + 1 < 4) {
        this->m88++;
        if (this->m8C[this->m88] != 0) {
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 0, rect->x);
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 1, rect->y);
            this->m8C[this->m88]->SetValue1_unk("cursor_pos", 4, rect->z);
            this->m8C[this->m88]->SetValue0_unk("wRate", rect->w);
            this->m8C[this->m88]->SetValue0_unk("hRate", rect->h);
            if (end) {
                this->m8C[this->m88]->mFrame = this->m8C[this->m88]->GetEndFrame() - 2.0f;
            }
        }
    }
    if (id != 0 && (unsigned int)this->m9C < 4) {
        MenuCommonNewEntry_unk entry;
        entry.m04 = (int)id;
        if (name != 0) {
            strcpy(entry.m08.mText, name);
        }
        new (&this->mA0.mData[this->m9C]) MenuCommonEntry_unk(entry);
        this->m9C++;
    }
}

extern "C" std::basic_string<wchar_t> fn_800A4450(atn::D2A_TextParam_unk* text, int index, int table); // inferred
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2); // inferred: width

// inferred: places the next 2D cursor on the text pane `name` of a d2anime (the anime is the id of the entry)
void MenuCommonTask::fn_804A5824(atn::D2A_Task* anime, const char* name, int end) {
    if (anime == 0 || name == 0) {
        return;
    }
    atn::D2A_Common* element = anime->mData.fn_801EFA78(fn_800DC6B4(name));
    if (element == 0 || element->mType != 1) {
        return;
    }
    atn::D2A_Message* msg = (atn::D2A_Message*)element;
    D2APoint_unk rect = GetPanePos_unk(anime, name);
    float width;
    {
        std::basic_string<wchar_t> text = fn_800A4450(&msg->mText, 0, 0);
        width = fn_8006EF48(lbl_8087EEC8, rect.w, text.data(), 1, msg->mFont, 0.0f);
    }
    if (msg->mAlign == 1) {
        rect.x -= 0.5f * width + 1.0f;
    } else if (msg->mAlign == 2) {
        rect.x -= 1.0f + width;
    } else {
        rect.x -= 1.0f;
    }
    rect.w = 0.01f * (1.0f + (1.0f + width));
    rect.h = 0.01f * rect.h;
    rect.z = rect.z - 10.0f;
    // inferred: same code as fn_804A53D4 (written again in the original: its strings are in @stringBase0)
    MenuCommonTask* menu = MenuCommonTask::sInstance;
    int id = (int)anime;
    const D2APoint_unk* r = &rect;
    if (menu->m88 + 1 < 4) {
        menu->m88++;
        if (menu->m8C[menu->m88] != 0) {
            menu->m8C[menu->m88]->SetValue1_unk("cursor_pos", 0, r->x);
            menu->m8C[menu->m88]->SetValue1_unk("cursor_pos", 1, r->y);
            menu->m8C[menu->m88]->SetValue1_unk("cursor_pos", 4, r->z);
            menu->m8C[menu->m88]->SetValue0_unk("wRate", r->w);
            menu->m8C[menu->m88]->SetValue0_unk("hRate", r->h);
            if (end) {
                menu->m8C[menu->m88]->mFrame = menu->m8C[menu->m88]->GetEndFrame() - 2.0f;
            }
        }
    }
    if (id != 0 && (unsigned int)menu->m9C < 4) {
        MenuCommonNewEntry_unk entry;
        entry.m00 = (int)id;
        if (name != 0) {
            strcpy(entry.m08.mText, name);
        }
        new (&menu->mA0.mData[menu->m9C]) MenuCommonEntry_unk(entry);
        menu->m9C++;
    }
}

// inferred: adds an entry (id + name) to the array at 0xA0
void MenuCommonTask::fn_804A5B9C(int id, const char* name) {
    if (!(id != 0 && (unsigned int)m9C < 4)) {
        return;
    }
    MenuCommonNewEntry_unk entry;
    entry.m00 = id;
    if (name != 0) {
        strcpy(entry.m08.mText, name);
    }
    new (&mA0.mData[m9C]) MenuCommonEntry_unk(entry);
    m9C++;
}

// inferred: position of the info bar
void MenuCommonTask::fn_804A5CD8(float value) {
    SetPaneValue_unk(&m1C8->mData.m10, "pos0015", 4, value);
}

// inferred: sets the descriptions of the info bar
void MenuCommonTask::fn_804A5D34(int id, const wchar_t* desc0, const wchar_t* desc1, const wchar_t* desc2) {
    m1C0 = id;
    SetPaneText_unk(LayoutOf_unk(m1C8), "desc0", desc0 != 0 ? desc0 : L"");
    SetPaneText_unk(LayoutOf_unk(m1C8), "desc1", desc1 != 0 ? desc1 : L"");
    SetPaneText_unk(LayoutOf_unk(m1C8), "desc2", desc2 != 0 ? desc2 : L"");
    SetPaneText_unk(LayoutOf_unk(m1C8), "desc3", L"");
}

// inferred: placement and contents of the A button prompts (17 types)
struct MenuButtonInfo_unk {
    float mX;     // 16:9
    float mY;
    float mX43;   // 4:3
    float mY43;
    float mZ;
    float mCross; // "crossOn"
    wchar_t mButton[4];
    int mUV;      // inferred: button icon
    int mMsg;     // inferred: action name
};
static const MenuButtonInfo_unk lbl_80757110[17] = {
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10070},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10071},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10072},
    {70.0f, 407.0f, 80.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10073},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10076},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"b", 1, 10074},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"a", 0, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"+", 40, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10036},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10075},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 107},
    {70.0f, 407.0f, 80.0f, 395.0f, 0.0f, 0.0f, L"b", 1, 10074},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10077},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10078},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"a", 0, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 23},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 51, 10079},
};

extern "C" GameConfig_unk* lbl_8087F0A8;
extern "C" const wchar_t* fn_80116FC0(int group, int id); // inferred: message text

// inferred: sets the text of a pane of a menu anime (layout taken inside)
inline void SetMenuText_unk(MenuD2A_unk* task, const char* name, const wchar_t* const& text) {
    atn::D2A_Layout_unk* layout = &task->mData.m10;
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: shows an A button prompt (ui_abtn_reaction_*.d2a)
void MenuCommonTask::fn_804A5E40(int type, atn::Vector3 ofs, int id) {
    if (!(0 <= type && type < 17)) {
        return;
    }
    if (this->m1CC >= 2) {
        return;
    }
    int wide = lbl_8087EEE0->mWide;
    const MenuButtonInfo_unk* info = &lbl_80757110[type];
    float x = wide != 0 ? info->mX : info->mX43;
    float y = wide != 0 ? info->mY : info->mY43;
    this->m1D0[this->m1CC] = id;
    SetPaneValue_unk(&this->m1D8[this->m1CC]->mData.m10, "basePos", 0, x + ofs.x);
    SetPaneValue_unk(&this->m1D8[this->m1CC]->mData.m10, "basePos", 1, y + ofs.y);
    SetPaneValue_unk(&this->m1D8[this->m1CC]->mData.m10, "basePos", 4, info->mZ);
    SetPaneValue2_unk(&this->m1D8[this->m1CC]->mData.m10, "crossOn", info->mCross);
    ((atn::D2A_Task*)this->m1D8[this->m1CC])->SetParam2_unk("btnUv", lbl_8087F0A8->mInput.fn_80124C6C(info->mUV));
    ((atn::D2A_Task*)this->m1D8[this->m1CC])->SetParam2_unk("btnUvMask", lbl_8087F0A8->mInput.fn_80124C6C(info->mUV));
    SetMenuText_unk(this->m1D8[this->m1CC], "buttonStr", info->mButton);
    SetMenuText_unk(this->m1D8[this->m1CC], "action_name", fn_80116FC0(0, info->mMsg));
    SetPaneValue_unk(&this->m1E0[this->m1CC]->mData.m10, "basePos", 0, x + ofs.x);
    SetPaneValue_unk(&this->m1E0[this->m1CC]->mData.m10, "basePos", 1, y + ofs.y);
    SetPaneValue_unk(&this->m1E0[this->m1CC]->mData.m10, "basePos", 4, info->mZ);
    SetPaneValue2_unk(&this->m1E0[this->m1CC]->mData.m10, "crossOn", info->mCross);
    ((atn::D2A_Task*)this->m1E0[this->m1CC])->SetParam2_unk("btnUv", lbl_8087F0A8->mInput.fn_80124C6C(info->mUV));
    ((atn::D2A_Task*)this->m1E0[this->m1CC])->SetParam2_unk("btnUvMask", lbl_8087F0A8->mInput.fn_80124C6C(info->mUV));
    SetMenuText_unk(this->m1E0[this->m1CC], "buttonStr", info->mButton);
    SetMenuText_unk(this->m1E0[this->m1CC], "action_name", fn_80116FC0(0, info->mMsg));
    if (type == 6 || type == 7) {
        this->m1D8[this->m1CC]->mBlend = 0x13;
        this->m1E0[this->m1CC]->mBlend = 0x13;
    } else {
        this->m1D8[this->m1CC]->mBlend = 0x12;
        this->m1E0[this->m1CC]->mBlend = 0x12;
    }
    this->m1CC++;
}

// inferred: shows a confirmation message in camp_info2.d2a
void MenuCommonTask::fn_804A62C8(int type, int noCancel) {
    MenuD2A_unk* anime = m6C;
    if (anime == 0) {
        return;
    }
    switch (type) {
    case 0:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x104));
        break;
    case 1:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x108));
        break;
    case 2:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x109));
        break;
    case 3:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x10A));
        break;
    case 4:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x10B));
        break;
    case 7:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x10C));
        break;
    case 8:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x10E));
        break;
    case 9:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x10F));
        break;
    case 10:
        SetMenuText_unk(m6C, "check_msg", fn_80116FC0(1, 0x110));
        break;
    default:
        SetPaneText_unk(&anime->mData.m10, "check_msg", lbl_8087F1E4->Get_unk(0x36D));
        break;
    }
    m64 = 1;
    m68 = noCancel == 0;
}

// inferred: shows a warning in the info window (third camp_info.d2a)
void MenuCommonTask::fn_804A65A0(const wchar_t* text) {
    SetPaneText_unk(&m60->mData.m10, "warning_msg", text);
    m5C = 1;
}

// inferred: the colours of the menu text are the ones of the HUD (GameUI OnCursor m288C, OnCursorShadow m289C)
#include "game/GameUI.h"

// inferred: 8-bit color packed as ARGB (names invented)
inline unsigned int ColorByte_unk(float f) {
    return f >= 1.0f ? 0xFF : (f <= 0.0f ? 0 : (unsigned int)(255.0f * f + 0.5f));
}
struct MenuColor_unk {
    MenuColor_unk(const float* v, unsigned int alpha = 0) {
        unsigned int r = ColorByte_unk(v[0]);
        unsigned int g = ColorByte_unk(v[1]);
        unsigned int b = ColorByte_unk(v[2]);
        unsigned int a = ColorByte_unk(v[3]);
        mColor = alpha | ((a << 24) | (r << 16) | (g << 8) | b);
    }
    void Get_unk(float* v) const {
        v[0] = 0.003921569f * ((mColor >> 16) & 0xFF);
        v[1] = 0.003921569f * ((mColor >> 8) & 0xFF);
        v[2] = 0.003921569f * (mColor & 0xFF);
        v[3] = 0.003921569f * (mColor >> 24);
    }
    unsigned int mColor;
};
struct MenuColor4_unk {
    MenuColor4_unk(float r, float g, float b, float a) {
        v[0] = r;
        v[1] = g;
        v[2] = b;
        v[3] = a;
    }
    float v[4];
};

// inferred: replaces the default text colors of the registered elements by the colors of the settings
inline void ApplyColors_unk(const float* color, float* outColor, float* outColor2) {
    unsigned int alpha = MenuColor_unk(color).mColor & 0xFF000000;
    unsigned int rgb = MenuColor_unk(color).mColor & 0x00FFFFFF;
    if (rgb == MenuColor_unk(MenuColor4_unk(0.11764706f, 0.11764706f, 0.11764706f, 0.0f).v).mColor ||
        rgb == MenuColor_unk(MenuColor4_unk(0.78431374f, 0.78431374f, 0.78431374f, 0.0f).v).mColor ||
        rgb == MenuColor_unk(MenuColor4_unk(1.0f, 1.0f, 1.0f, 0.0f).v).mColor ||
        rgb == MenuColor_unk(MenuColor4_unk(0.84313726f, 0.8784314f, 0.91764706f, 0.0f).v).mColor) {
        if (lbl_8087F490 != 0) {
            MenuColor_unk c(&lbl_8087F490->m288C.r, alpha);
            c.Get_unk(outColor);
        }
        if (outColor2 != 0 && lbl_8087F490 != 0) {
            MenuColor_unk(&lbl_8087F490->m289C.r).Get_unk(outColor2);
        }
    }
}

// inferred: event of a d2anime: recolors the registered elements (entries with the anime in m00)
void MenuCommonTask::fn_804A660C(void* anime, atn::D2A_Common* element, atn::D2A_DrawColor* drawColor,
                                 void* outlineColor) {
    const atn::D2A_Common* event = element; // inferred: hash of the element name m04, flags m10
    float* color = (float*)drawColor;
    float* color2 = (float*)outlineColor;
    if (anime == 0 || event == 0) {
        return;
    }
    unsigned int hash;
    MenuCommonEntry_unk* entry = mA0.mData;
    int found = 0;
    for (unsigned int i = 0; i < m9C; entry++, i++) {
        if ((void*)entry->m00 == anime) {
            if (entry->m08.mText[0] == 0) {
                if ((event->m10 & 2) == 2) {
                    found = 1;
                }
            } else {
                hash = (unsigned int)event->m04;
                if (hash == fn_800DC6B4(entry->m08.mText)) {
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        return;
    }
    if (color == 0) {
        return;
    }
    ApplyColors_unk(color, color, color2);
}

// inferred: same as fn_804A660C for a layout anime (entries with the layout in m04)
void MenuCommonTask::fn_804A71F0(void* layout, atn::D2A_Common* element, atn::D2A_DrawColor* drawColor,
                                 void* outlineColor) {
    const atn::D2A_Common* event = element; // inferred: hash of the element name m04, flags m10
    float* color = (float*)drawColor;
    float* color2 = (float*)outlineColor;
    if (layout == 0 || event == 0) {
        return;
    }
    unsigned int hash;
    MenuCommonEntry_unk* entry = mA0.mData;
    int found = 0;
    for (unsigned int i = 0; i < m9C; entry++, i++) {
        if ((void*)entry->m04 == layout) {
            if (entry->m08.mText[0] == 0) {
                if ((event->m10 & 2) == 2) {
                    found = 1;
                }
            } else {
                hash = (unsigned int)event->m04;
                if (hash == fn_800DC6B4(entry->m08.mText)) {
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        return;
    }
    if (color == 0) {
        return;
    }
    ApplyColors_unk(color, color, color2);
}

extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf

// inferred: draws the name of an item at the top right
void MenuCommonTask::fn_804A7DD4(int id) {
    ItemParamEntry_unk* item = fn_80211480(id);
    if (item != 0) {
        wchar_t text[0x80];
        float y = 120.0f;
        fn_800DD3FC(text, lbl_8087F1E4->Get_unk(0x36F), item->mName);
        float w = fn_8006EF48(lbl_8087EEC8, 14.0f, text, 1, 1, 0.0f);
        lbl_8087EEB0->fn_80061824(590.0f - w, y, 0.0f, 14.0f, 14.0f, 0.0f, 0.0f, 0.0f, text, -1, 1, 1, 0, 0,
                                  0xFF000000);
    }
}

// fn_804A7EA4 (0x804A7EA4) is the creator of MiniMapTask (it uses the MiniMapTask string pool): the .text
// split of this file ends before it (see notes_G.md)
