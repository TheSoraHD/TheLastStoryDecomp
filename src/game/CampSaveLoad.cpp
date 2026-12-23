#include "game/CampSaveLoad.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "game/GameSaveData.h"
#include "atn/D2A_TaskApi_unk.h"
#include "game/GameTask.h"
#include "macros.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "MP/SaveLoad.h"
#include "game/TutorialTask.h"
#include "game/GameLoadTask.h"
#include "db/MapIdTable_unk.h"
#include "game/GameConfig_unk.h"
#include "game/GameSaveBackground.h"
#include "game/GameLoadBackground.h"
#include "atn/GraphicsDevice.h"
#include "atn/DrawHelper.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/TextTable_unk.h"
#include "std/string_members.h"

extern "C" unsigned long strlen(const char* s);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

// inferred: creates a d2anime task playing `path` (returns the task)
// inferred: creates a d2anime task (other variant of fn_801F3FF8, no extra argument)


extern "C" GameTask* lbl_8087F430;

extern "C" GameConfig_unk* lbl_8087F0A8; // inferred: game settings

extern "C" int fn_803BEB54(SaveSlot_unk* slot); // inferred: nonzero if the slot is empty

// inferred: pad input (lbl_8087EF70); names invented
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
extern "C" int fn_800A55AC(void* pad, int port, int button); // inferred: button repeated
static inline int IsTriggered_unk(int button) {
    return lbl_8087EF70 != 0 ? fn_800A555C(lbl_8087EF70, 0, button) : 0;
}
static inline bool IsRepeated_unk(int button) {
    return lbl_8087EF70 != 0 ? fn_800A55AC(lbl_8087EF70, 0, button) : 0;
}


// inferred: plays a system sound effect
extern "C" atn::SoundRef fn_80117228(int id);
// inferred: creates a message window task

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
// inferred: 2D point of a d2anime pane (names invented)
// inferred: position of the pane `hash` of `layout`
// inferred: sets the value `index` of the pane `name` (name invented)
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
extern "C" int fn_800DC1DC(const wchar_t* s); // inferred: wide string to int

// inferred: slot chosen in the save menu (-1: none); read by 0x8039BDB4
extern "C" int lbl_8087D990;
int lbl_8087D990 = -1;

// inferred: separators of atn::CsvU (declared in atn/Csv.h)
extern "C" wchar_t lbl_8077A0A8[3] = L" \t";


MenuSaveTask* MenuSaveTask::sInstance;
MenuLoadTask* MenuLoadTask::sInstance;

MenuSaveTask* MenuSaveTask::fn_8011770C(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) MenuSaveTask(parent);
    }
    return sInstance;
}

// inferred: not inline (its literals are in the pool); inlined into fn_8011770C
MenuSaveTask::MenuSaveTask(atn::Task* parent) : CampSaveLoad(parent) {
    mMode = 0;
    (m70 = fn_801F3FF8(this, "/data/d2anime/save_select.d2a", 0))->fn_800D246C(1);
    m4C = GameSaveTask::fn_803B7944(this, lbl_8087F430 != 0 ? (GameSaveBackground*)lbl_8087F430->m5634 : 0);
    m4C->mD64 = 0;
}

MenuSaveTask::~MenuSaveTask() {
    if (sInstance != 0) {
        sInstance = 0;
    }
}

void MenuSaveTask::vf20() {
    lbl_8087D990 = m150 != 0 ? m128 : -1;
}

// inferred: defined after the constructor (its literal follows "load_select" in the pool)
static inline GameLoadTask* StartLoad_unk(atn::Task* parent);

MenuLoadTask* MenuLoadTask::fn_80117914(atn::Task* parent, GameLoadTask* data, GameLoadBackground* bg) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) MenuLoadTask(parent, data);
    }
    return sInstance;
}

// inferred: not inline (its literals are in the pool); inlined into fn_80117914
MenuLoadTask::MenuLoadTask(atn::Task* parent, GameLoadTask* data) : CampSaveLoad(parent) {
    mMode = 1;
    (m70 = fn_801F3FF8(this, "/data/d2anime/load_select.d2a", 0))->fn_800D246C(1);
    m50 = data;
    if (data == 0) {
        m50 = StartLoad_unk(this);
    } else if (data->mD60 == 0) {
        data->fn_803B8758(-1);
    }
    m50->mD64 = 0;
}

// inferred: creates the task that loads the save data; name invented
static inline GameLoadTask* StartLoad_unk(atn::Task* parent) {
    // inferred: a 2-byte literal (00 00), not merged with ""
    GameLoadTask::Option arg("\0", 1);
    return GameLoadTask::fn_803B27F8(parent, arg);
}

MenuLoadTask::~MenuLoadTask() {
    if (sInstance != 0) {
        sInstance = 0;
    }
}

// inferred: d2animes of a save slot; name invented
static inline void LoadSlot_unk(CampSaveLoad* self, int i, const char* clearPath) {
    self->m74[i] = 0;
    self->m94[i] = fn_801F3FF8(self, "/data/d2anime/save_select_icon.d2a", 0);
    self->m94[i]->fn_800D246C(1);
    self->mB4[i] = fn_801F3FF8(self, "/data/d2anime/save_select_nodata.d2a", 0);
    self->mB4[i]->fn_800D246C(1);
    self->mF4[i] = D2A_TaskInstance32_unk::Create(self, clearPath);
    self->mF4[i]->fn_800D246C(1);
    self->mD4[i] = 0;
}

CampSaveLoad::CampSaveLoad(atn::Task* parent)
    : atn::Task(parent), m4C(0), m50(0), m54(0), m128(1), m138(0), m13C(0), m148(0), m150(0), m154(0), m158(0),
      m15C(0), m160(0), m164(0), m168(0), m16C(0), m170(0), m174(0), m4B0(0), m4B4(0) {
    m4AC.fn_80470364("/preload/saveload.pk", 0, 0, 1);
    m130 = 0;
    m12C = 0;
    m134 = 0;
    if (lbl_8087F0A8 != 0) {
        m174 = lbl_8087F0A8->m1140;
        m128 = lbl_8087F0A8->m113C - 1;
    }
    m178 = 0;
    (m58 = fn_801F3FF8(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0))->fn_800D246C(1);
    (m5C = fn_801F3FF8(this, "/data/d2anime/save_info_bar.d2a", 0))->fn_800D246C(1);
    (m60 = fn_801F3FF8(this, "/data/d2anime/camp_info.d2a", 0))->fn_800D246C(1);
    (m64 = fn_801F3FF8(this, "/data/d2anime/camp_info2.d2a", 0))->fn_800D246C(1);
    (m68 = fn_801F3FF8(this, "/data/d2anime/camp_info5.d2a", 0))->fn_800D246C(1);
    (mArrows[0].mTask = fn_801F3FF8(this, "/data/d2anime/save_arrow_l.d2a", 0))->fn_800D246C(1);
    mArrows[0].mPressed = 0;
    (mArrows[1].mTask = fn_801F3FF8(this, "/data/d2anime/save_arrow_r.d2a", 0))->fn_800D246C(1);
    mArrows[1].mPressed = 0;
    (m6C = fn_801F3FF8(this, "/data/d2anime/camp_cursor.d2a", 0))->fn_800D246C(1);
    for (int i = 0; i < 8; i++) {
        LoadSlot_unk(this, i, "/data/d2anime/save_select_clear.d2a");
    }
    (m114 = fn_801F3FF8(this, "/data/d2anime/save_select_icon2.d2a", 0))->fn_800D246C(1);
    m4B8.vf0C("database/saveload/story_log_message_xx.u16");
    m4C8 = 0.0f;
}

CampSaveLoad::~CampSaveLoad() {
    mEntries.Free_unk();
}

// inferred: map of a save slot (db/MapIdTable_unk)
extern "C" MapId_unk* fn_8021771C(int type, int map, int point);
extern "C" int strcmp(const char* a, const char* b);
// inferred: plays a d2anime (as in game/MenuCommonTask.cpp)
extern "C" void fn_804A3AF0(atn::Task* anime, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3B60(atn::Task* layout, int arg1, int repeat, float frame, float speed);
// inferred: sets the value of the pane `name` of the layout of `anime` (name invented)
inline void SetPane_unk(atn::D2A_Task* anime, const char* name, float value) {
    anime->mData.m10.fn_801FECE0(fn_800DC6B4(name), value);
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device (screen size)

// inferred: layout of a task through two accessors (allocated after the text of the same call); names invented
static inline atn::D2A_Layout_unk* LayoutOf1_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(atn::D2A_Task* task) {
    return LayoutOf1_unk(&task->mData);
}
// inferred: sets a float value of the pane `name` of a layout (name invented)
inline void SetLayoutFloat_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}

// inferred: save of the slot `i`; name invented
static inline GameSaveSlot_unk* SaveSlotOf_unk(CampSaveLoad* self, int i) {
    return (GameSaveSlot_unk*)&self->GetData_unk()->mSlots[i];
}
int CampSaveLoad::vf0C() {
    if (m54 == 0) {
        m54 = 1;
    } else if (m54 == 1) {
        if (m50 == 0 || (m50->mFlags & 2) != 2 || m50->fn_803B87A8() == 0) {
            for (int i = 0; i < 17; i++) {
                GameSaveSlot_unk* slot = SaveSlotOf_unk(this, i);
                if (slot->fn_803BEAB4() != 0) {
                    MapId_unk* map = fn_8021771C(slot->m30, slot->m32, slot->m31);
                    if (map != 0 && strcmp(map->m70, "\0") != 0) {
                        std::string path("data/texture/");
                        path += map->m70;
                        path += ".texture";
                        mTextures[i].fn_800D5908(path.c_str());
                    }
                }
            }
            m54 = 2;
        }
    } else if (fn_800D3FA4() != 0 && m4B8.fn_80473F50() == 0) {
        fn_8011B8D4((const wchar_t*)m4B8.fn_80470580(), (unsigned int)m4B8.fn_8047059C() >> 1);
        fn_804A3AF0(m70, 1, 0, 0.0f, 1.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m70), "arrowR", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m70), "arrowL", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m70), "frameOn", 0.0f);
        for (int i = 0; i < 2; i++) {
            fn_804A3AF0(mArrows[i].mTask, 1, 0, 0.0f, 1.0f);
        }
        fn_804A3AF0(m58, 1, 1, 0.0f, 1.0f);
        fn_804A3AF0(m5C, 1, 0, 0.0f, -2.0f);
        fn_804A3AF0(m60, 1, 0, 0.0f, -2.0f);
        fn_804A3AF0(m64, 1, 0, 0.0f, -2.0f);
        fn_804A3AF0(m68, 1, 0, 0.0f, -2.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m64), "frameOn", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m68), "frameOn", 0.0f);
        fn_804A3AF0(m6C, 1, 1, 0.0f, 1.0f);
        for (int i = 0; i < 8; i++) {
            fn_804A3AF0(m94[i], 1, 0, 0.0f, 0.0f);
            fn_804A3AF0(mB4[i], 1, 0, 0.0f, 0.0f);
            fn_804A3B60(mF4[i], 1, 0, 0.0f, 0.0f);
            m94[i]->mFlags |= 4;
            mB4[i]->mFlags |= 4;
            mF4[i]->mFlags |= 4;
        }
        fn_804A3AF0(m114, 1, 0, 0.0f, 0.0f);
        fn_80119030(0, 0);
        m138 = 1;
        m4C8 = 0.0f;
        if (m128 < 0) {
            m134 = 0;
            m12C = 0;
            m130 = 0;
        } else {
            m134 = m128 / 8;
            m12C = m128 % 8 % 4;
            m130 = m128 % 8 / 4;
        }
        for (int i = 1; i < 9; i++) {
            int slot = i + m134 * 8;
            fn_8011B018(slot, GetSlot_unk(slot));
        }
        m4AC.fn_80470528();
        return 1;
    }
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x391) > 0) {
        lbl_8087EEB0->fn_80060D58(0.0f, 0.0f, 100.0f, (float)lbl_8087EEE0->mWidth, (float)lbl_8087EEE0->mHeight,
                                  0xFF000000);
    }
    return 0;
}

// inferred: sets the text of the pane `name` of the layout of `anime` (name invented)
inline void SetPaneText_unk(atn::D2A_Task* anime, const char* name, const wchar_t* text) {
    anime->mData.m10.fn_801FEE08(fn_800DC6B4(name), text);
}
extern "C" void fn_800D2338(atn::Task* task); // inferred: removes the task


// inferred: sets a text or a value of the pane `name` of a layout (names invented)
static inline void SetLayoutText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
static inline void SetLayoutValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}


// inferred: holds an arrow on its last frames while it is pressed (name invented)
static inline void UpdateArrow_unk(CampArrow_unk& arrow) {
    atn::D2A_Task* task = arrow.mTask;
    if (task->mFrame >= 15.0f) {
        if (arrow.mPressed != 0) {
            task->mSpeed = 1.0f;
            if (task->IsEnd_unk()) {
                arrow.mPressed = 0;
            }
        } else {
            task->mFrame = 15.0f;
            task->mSpeed = 0.0f;
        }
    }
}

void CampSaveLoad::vf10() {
    int prev = m128;
    m128 = m134 * 8 + m130 * 4 + m12C + 1;
    if (m134 == 2) {
        m128 = 0;
    }
    if (prev != m128) {
        m4C8 = 0.0f;
    }
    if (lbl_8087EF70 == 0) {
        return;
    }
    float warning = 0.0f;
    if (m164 > 0) {
        if (m164 != 45) {
            warning = 1.0f;
        }
        m164--;
    }
    if (m70 != 0) {
        SetPane_unk(m70, "dispWarning", warning);
    }
    for (int i = 0; i < 2; i++) {
        UpdateArrow_unk(mArrows[i]);
    }
    switch (m13C) {
    case 0:
        if (m70->mFrame >= 15.0f) {
            fn_80119030(1, 0);
        }
        break;
    case 1:
        fn_801191A8();
        break;
    case 3:
        fn_8011979C();
        break;
    case 4:
        fn_8011968C();
        break;
    case 5:
        fn_8011999C();
        break;
    case 6:
        if (IsTriggered_unk(4) || IsTriggered_unk(5)) {
            fn_80119030(7, 0);
        }
        break;
    case 9:
        if (IsTriggered_unk(4) || IsTriggered_unk(5)) {
            fn_80117228(1);
            fn_80119030(1, 0);
        }
        break;
    }
    if (m70 != 0) {
        if (mMode == 0) {
            SetPaneText_unk(m70, "titleName", L"SAVE DATA");
        } else {
            SetPaneText_unk(m70, "titleName", L"LOAD DATA");
        }
    }
    fn_8011AD38();
    if (m178 != 0 && m178->IsFlag_unk(2)) {
        m178->fn_800D246C(0);
        if (m178->mState == 4) {
            fn_800D2338(m178);
            m178 = 0;
        }
    }
}

extern "C" int fn_800A55D4(void* pad, int port, int button); // inferred: button held
// inferred: button held (name invented)
inline int IsHeld_unk(int button) {
    return lbl_8087EF70 != 0 ? fn_800A55D4(lbl_8087EF70, 0, button) : 0;
}
// inferred: name invented (as SetLayoutValue_unk)
inline void SetLayoutValue2_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FEDBC(fn_800DC6B4(name), index, value);
}
// inferred: text of a pane (returned by value)
extern "C" std::basic_string<wchar_t> fn_800A4450(void* pane, int a, int b);
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font manager
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2); // text width

// inferred: extra draw parameters of a pane (the color at 0x08; names invented)
struct CampDrawWork_unk {
    float m00;
    float m04;
    atn::Color mColor;
};

// inferred: text of the story for the act and chapter of a save; name invented
static inline const wchar_t* FindStory_unk(CampSaveLoad* self, GameSaveSlot_unk* save) {
    int act = save->m74;
    int chapter = save->m7C;
    const wchar_t* text = 0;
    for (unsigned int i = 0; i < self->mEntries.size(); i++) {
        CampSaveLoadEntry_unk& entry = self->mEntries[i];
        if (entry.m00 <= act && act < entry.m04) {
            if (entry.m08 <= 0 && text == 0) {
                text = entry.m0C.c_str();
            } else if (entry.m08 == chapter) {
                text = entry.m0C.c_str();
            }
        }
    }
    return text;
}
// inferred: draw parameters of the "StoryLog" pane; name invented
static inline void GetLogParams_unk(atn::D2A_Task* bar, atn::D2A_DrawRect* rect, atn::Color* color, atn::D2A_DrawExtra* extra,
                                    CampDrawWork_unk* work) {
    bar->GetDrawParams_unk(fn_800DC6B4("StoryLog"), rect, color, extra, work);
}
// inferred: story text of the selected slot, 0 when it is empty or damaged; name invented
static inline const wchar_t* StoryText_unk(CampSaveLoad* self) {
    GameSaveSlot_unk* save = (GameSaveSlot_unk*)self->GetSlot_unk(self->m128);
    bool used = (bool)save->fn_803BEAB4();
    if (used) {
        used = !fn_803BEB54((SaveSlot_unk*)save);
    }
    return used ? FindStory_unk(self, save) : 0;
}
// inferred: draws the story log of the selected slot, scrolling in the "StoryLog" pane
void CampSaveLoad::vf14() {
    fn_80119F0C();
    fn_8011A4D0();
    if (m60 != 0) {
        if (m13C == 4 && m170 != 2) {
            m60->mSpeed = 2.0f;
        } else {
            m60->mSpeed = -2.0f;
        }
    }
    m4C8 += IsHeld_unk(9) ? 3.0f : 1.5f;
    float scroll = m4C8 < 50.0f ? 0.0f : m4C8 - 50.0f;
    const wchar_t* text = StoryText_unk(this);
    if (text != 0) {
        atn::D2A_DrawRect rect;
        atn::Color color;
        atn::D2A_DrawExtra extra;
        CampDrawWork_unk work;
        GetLogParams_unk(m5C, &rect, &color, &extra, &work);
        float scale = 0.05f;
        float width = fn_8006EF48(lbl_8087EEC8, rect.w, fn_800A4450(m5C->mData.m10.fn_801FEC74("logText"), 0, 0).data(), 1, 1, 0.0f);
        SetLayoutValue2_unk(LayoutOf_unk(m5C), "logColor", 0, 0.0f);
        unsigned int color2 = work.mColor.ToU32();
        lbl_8087EEB0->fn_80061AE4(text, color.ToU32(), 1, 1, 0, 1, color2, rect.x - scroll, rect.y, rect.z,
                                  rect.w, rect.h, 0.0f, work.m00, work.m04, rect.x - width * scale, width, scale);
        if (scroll > fn_8006EF48(lbl_8087EEC8, rect.w, text, 1, 1, 0.0f)) {
            m4C8 = 0.0f;
        }
    } else {
        SetLayoutValue2_unk(LayoutOf_unk(m5C), "logColor", 0, 0.0f);
    }
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x391) > 0) {
        lbl_8087EEB0->fn_80060D58(0.0f, 0.0f, 100.0f, (float)lbl_8087EEE0->mWidth, (float)lbl_8087EEE0->mHeight,
                                  0xFF000000);
    }
}

void CampSaveLoad::fn_80119030(int state, int arg) {
    m140 = m13C;
    m13C = state;
    m144 = arg;
    switch (state) {
    case 0:
        fn_80117228(0x1F);
        vf1C();
        break;
    case 3:
        if (m16C == 0) {
            m148 = 0;
            if (mMode == 1 && m174 == 0 && fn_8011BBD0(m128)) {
                (m178 = TutorialPopup::fn_805BC6C8(this, 0x1B5, 0))->fn_800D246C(1);
                if (lbl_8087F0A8 != 0) {
                    lbl_8087F0A8->m1140 = 1;
                }
                m174 = 1;
            }
        } else {
            m148 = 1;
        }
        break;
    case 5:
        m14C = 0;
        break;
    case 7:
        vf20();
        if (mMode == 0 && lbl_8087F430 != 0 && m4B0 == 0) {
            lbl_8087F430->fn_8036E964();
        }
        break;
    case 6:
    case 8:
        m150 = 1;
        break;
    }
}

void CampSaveLoad::vf1C() {}

void CampSaveLoad::vf20() {}

extern "C" const wchar_t* fn_80116FC0(int a, int id); // inferred: system text
extern "C" int fn_800A58D0(void* pad, int port);      // inferred: nonzero with the classic controller
// inferred: the "delete" button of the current pad (name invented)
inline int IsDeleteTriggered_unk() {
    if (lbl_8087EF70 == 0) {
        return 0;
    }
    return fn_800A58D0(lbl_8087EF70, 0) ? IsTriggered_unk(0xE) : IsTriggered_unk(0xF);
}

// inferred: text of the warning of the camp info panel (name invented)
static inline void SetWarningText_unk(CampSaveLoad* menu, const wchar_t* text) {
    SetLayoutText_unk(LayoutOf_unk(menu->m60), "warning_msg", text);
}

// inferred: state 1: choice of the slot
void CampSaveLoad::fn_801191A8() {
    if (IsTriggered_unk(4)) {
        if (mMode == 1) {
            if ((&m50->mSlots[m128])->fn_803BEAB4() == 0) {
                fn_80117228(11);
            } else {
                m16C = 0;
                fn_80117228(1);
                fn_80119030(3, 0);
            }
        } else {
            m16C = 0;
            fn_80117228(1);
            fn_80119030(3, 0);
        }
    } else if (IsTriggered_unk(5)) {
        if (lbl_8087F430 != 0) {
            if (lbl_8087F430->fn_80370174(0x391) > 0) {
                m16C = 2;
                fn_80117228(2);
                fn_80119030(3, 0);
            } else {
                fn_80117228(0x20);
                fn_80119030(7, 0);
            }
        } else {
            fn_80117228(0x20);
            fn_80119030(7, 0);
        }
    } else if (IsDeleteTriggered_unk()) {
        if (((GameSaveSlot_unk*)GetSlot_unk(m128))->fn_803BEAB4() == 0) {
            fn_80117228(11);
        } else if (m128 == 0) {
            fn_80119030(4, 1);
            fn_80117228(11);
            if (m60 != 0) {
                SetWarningText_unk(this, fn_80116FC0(1, 0x11A));
            }
            m170 = 1;
        } else {
            m16C = 1;
            fn_80117228(1);
            fn_80119030(3, 0);
        }
    } else {
        int page = m134;
        fn_8011B570();
        if (page != m134) {
            int prev = m128;
            m128 = m134 * 8 + m130 * 4 + m12C + 1;
            if (m134 == 2) {
                m128 = 0;
            }
            if (prev != m128) {
                m4C8 = 0.0f;
            }
            int d = m134 - page;
            if (__abs(d) > 1) {
                d = -d;
            }
            if (d > 0) {
                mArrows[1].mTask->mFrame = 15.0f;
                mArrows[1].mPressed = 1;
            } else {
                mArrows[0].mTask->mFrame = 15.0f;
                mArrows[0].mPressed = 1;
            }
            if (m134 == 2) {
                fn_8011B018(0, GetSlot_unk(0));
                GameSaveSlot_unk empty;
                for (int i = 2; i < 9; i++) {
                    fn_8011B018(i + m134 * 8, (SaveSlot_unk*)&empty);
                }
            } else {
                for (int i = 1; i < 9; i++) {
                    int slot = i + m134 * 8;
                    fn_8011B018(slot, GetSlot_unk(slot));
                    m74[i - 1]->mFrame = 15.0f;
                }
            }
        }
    }
}

void CampSaveLoad::fn_8011968C() {
    if (IsTriggered_unk(4) || IsTriggered_unk(5)) {
        if (m128 == 0 || mMode != 1 || m16C != 0 || m170 != 2) {
            fn_80119030(1, 0);
            fn_80117228(2);
        } else {
            m16C = 1;
            fn_80117228(1);
            fn_80119030(3, 0);
        }
        m170 = 0;
    }
}

void CampSaveLoad::fn_8011979C() {
    if (IsTriggered_unk(4)) {
        if (m148 == 0) {
            if (m16C == 0) {
                if (lbl_8087F0A8 != 0) {
                    lbl_8087F0A8->m113C = m128;
                }
                if (mMode == 0) {
                    m4C->fn_803B7FC8(m128);
                } else {
                    m50->fn_803B3270(m128);
                }
                fn_80119030(5, 0);
                fn_80117228(1);
            } else if (m16C == 2) {
                fn_80119030(7, 0);
                fn_80117228(1);
            } else {
                if (mMode == 0) {
                    m4C->fn_803B807C(m128);
                } else {
                    m50->fn_803B3310(m128);
                }
                fn_80119030(5, 0);
                fn_80117228(1);
            }
        } else {
            fn_80119030(1, 0);
            fn_80117228(2);
        }
    } else if (IsTriggered_unk(5)) {
        fn_80119030(1, 0);
        fn_80117228(2);
    } else {
        m154 = m148;
        m158 = 2;
        fn_8011B3D8(1);
        m148 = m154;
    }
}

// inferred: out-of-line destructor of the save elements (weak copy, emitted here)
extern "C" GameSaveData_unk* lbl_8087F460; // inferred: current save data (game/GameSaveData_unk)



// inferred: state 5: waits for the save, load or delete (m16C) of the slot m128
void CampSaveLoad::fn_8011999C() {
    m14C++;
    if (m16C == 0) {
        if (mMode == 0) {
            GameSaveLoadBackgroundCommon* bg = (GameSaveLoadBackgroundCommon*)m4C->mD70;
            if (bg->m154 != 0) {
                return;
            }
            if (bg->fn_803B8144() == 0) {
                fn_8011B018(m128, (SaveSlot_unk*)&m4C->mSlots[m128]);
                fn_80119030(6, 0);
                fn_80117228(12);
            } else {
                fn_80119030(4, 1);
                fn_80117228(11);
                if (m60 != 0) {
                    SetWarningText_unk(this, fn_80116FC0(1, 0x11C));
                }
                m170 = 1;
            }
        } else {
            GameSaveLoadBackgroundCommon* bg = (GameSaveLoadBackgroundCommon*)m50->m14F60;
            if (bg->m154 != 0) {
                return;
            }
            if (bg->fn_803B8144() != 0) {
                fn_80119030(4, 1);
                fn_80117228(11);
                if (m60 != 0) {
                    SetWarningText_unk(this, fn_80116FC0(1, 0x11E));
                }
                m170 = 1;
            } else {
                m50->fn_803B2FBC(m128);
                if (fn_803BEB54(GetSlot_unk(m128)) != 0 || lbl_8087F460->fn_803BE854() != 0) {
                    fn_80119030(4, 1);
                    fn_80117228(11);
                    if (m64 != 0) {
                        SetLayoutFloat_unk(LayoutOf_unk(m64), "ynOn", 0.0f);
                        SetLayoutFloat_unk(LayoutOf_unk(m64), "checkSubType", 0.0f);
                        SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x11B));
                    }
                    if (lbl_8087F460 != 0) {
                        delete lbl_8087F460;
                        lbl_8087F460 = 0;
                    }
                    m170 = 2;
                } else {
                    fn_80119030(8, 0);
                    fn_80117228(12);
                }
            }
        }
    } else if (mMode == 0) {
        GameSaveLoadBackgroundCommon* bg = (GameSaveLoadBackgroundCommon*)m4C->mD70;
        if (bg->m154 != 0) {
            return;
        }
        if (bg->fn_803B8144() == 0) {
            fn_8011B018(m128, (SaveSlot_unk*)&m4C->mSlots[m128]);
            fn_80119030(9, 0);
            fn_80117228(12);
        } else {
            fn_80119030(4, 1);
            fn_80117228(11);
            if (m60 != 0) {
                SetWarningText_unk(this, fn_80116FC0(1, 0x120));
            }
            m170 = 1;
        }
    } else {
        GameSaveLoadBackgroundCommon* bg = (GameSaveLoadBackgroundCommon*)m50->m14F60;
        if (bg->m154 != 0) {
            return;
        }
        if (bg->fn_803B8144() == 0) {
            fn_8011B018(m128, (SaveSlot_unk*)&m50->mSlots[m128]);
            fn_80119030(9, 0);
            fn_80117228(12);
        } else {
            fn_80119030(4, 1);
            fn_80117228(11);
            if (m60 != 0) {
                SetWarningText_unk(this, fn_80116FC0(1, 0x120));
            }
            m170 = 1;
        }
    }
}

MP::SaveElemB_unk::~SaveElemB_unk() {}

extern "C" int fn_8006BA30(); // inferred: language of the game
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: swprintf
extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text

// inferred: sets a text of a layout with every argument by reference (name invented; approved by the user
// 2026-12-01 only for the am/pm text of fn_80119F0C: no hand-written inline gives its registers)
template <class Layout, class Name, class Text>
static inline void SetText_unk(const Layout& layout, const Name& name, const Text& text) {
    SetLayoutText_unk(layout, name, text);
}

// inferred: fills the info bar (m5C) with the slot m128: map, act, level, date and play time
void CampSaveLoad::fn_80119F0C() {
    if (m5C == 0) {
        return;
    }
    GameSaveSlot_unk* save = (GameSaveSlot_unk*)GetSlot_unk(m128);
    if (save->fn_803BEAB4() != 0) {
    if (fn_803BEB54((SaveSlot_unk*)save) == 0) {
        m5C->mSpeed = 2.0f;
        MapId_unk* map = fn_8021771C(save->m30, save->m32, save->m31);
        if (map != 0) {
            SetLayoutText_unk(&m5C->mData.m10, "mapName", map->mName);
            m5C->SetNumber_unk("act", save->m74 / 100000, 0);
            void* pane = m5C->mData.m10.fn_801FEC74("string0017_01(1)");
            if (pane != 0) {
                float w = fn_8006EF48(lbl_8087EEC8, 16.0f, fn_800A4450(pane, 0, 0).data(), 1, 4, 0.0f);
                SetLayoutValue_unk(&m5C->mData.m10, "pos0007", 0, -100.0f + w);
            }
        }
        int level = save->mParty.mCharas[0].mLevel;
        for (int i = 0; i < 7; i++) {
            if (save->mParty.mCharas[i].mId == 1) {
                level = save->mParty.mCharas[i].mLevel;
                break;
            }
        }
        m5C->SetNumber_unk("level", level, 0);
        if (mMode == 1) {
            SetLayoutText_unk(&m5C->mData.m10, "saveloadType", fn_80116FC0(0, 0x2777));
        } else {
            SetLayoutText_unk(&m5C->mData.m10, "saveloadType", fn_80116FC0(0, 0x2776));
        }
        wchar_t text[0x100];
        wchar_t date[0x100];
        switch (fn_8006BA30()) {
        case 2:
            fn_800DD3FC(date, L"%d.%d.%d", save->m14, save->m18 + 1, save->m1C);
            break;
        case 4:
            fn_800DD3FC(date, L"%d-%d-%d", save->m14, save->m18 + 1, save->m1C);
            break;
        default:
            fn_800DD3FC(date, L"%d/%d/%d", save->m14, save->m18 + 1, save->m1C);
            break;
        }
        fn_800DD3FC(text, L"%s %2d:%02d", date, save->m10, save->m0C);
        SetLayoutText_unk(&m5C->mData.m10, "day", text);
        m5C->SetText_unk("time", (int)"");
        float hour = save->m10; // inferred: unused (the original keeps the dead int to float conversion)
        m5C->SetText_unk("ampm", (int)"");
        int sec = save->m70 / 30;
        int min = sec / 60;
        fn_800DD3FC(text, L"%d:%02d:%02d", min / 60, min % 60, sec % 60);
        SetLayoutText_unk(&m5C->mData.m10, "playTime", text);
    } else {
        m5C->mSpeed = 2.0f;
        SetLayoutText_unk(&m5C->mData.m10, "mapName", L"");
        m5C->SetNumber_unk("act", 0, 0);
        m5C->SetNumber_unk("level", 0, 0);
        if (mMode == 1) {
            SetLayoutText_unk(&m5C->mData.m10, "saveloadType", fn_80116FC0(0, 0x2777));
        } else {
            SetLayoutText_unk(&m5C->mData.m10, "saveloadType", fn_80116FC0(0, 0x2776));
        }
        SetLayoutText_unk(&m5C->mData.m10, "day", L"");
        SetLayoutText_unk(&m5C->mData.m10, "time", L"0:00");
        // inferred: the am/pm mark goes through SetText_unk (arguments by reference; registers of the original)
        SetText_unk(&m5C->mData.m10, "ampm", lbl_8087F1E4->Get_unk(0x38D));
        m5C->SetText_unk("playTime", (int)"0:00:00");
    }
    } else {
        m5C->mSpeed = -2.0f;
    }
}

// inferred: confirmation window (m64/m68), button icons (m58) and cursor (m6C) of the states 3-9
void CampSaveLoad::fn_8011A4D0() {
    if (m64 == 0 || m58 == 0) {
        return;
    }
    int newer = 0;
    m58->FreezeTask();
    m6C->FreezeTask();
    SetLayoutText_unk(LayoutOf_unk(m58), "string0001(1)", L"");
    SetLayoutText_unk(LayoutOf_unk(m58), "string0002(1)", L"");
    m58->SetParam2_unk("btnUv", lbl_8087F0A8->mInput.fn_80124C6C(0));
    m58->SetParam2_unk("btnUvMask", lbl_8087F0A8->mInput.fn_80124C6C(0));
    SetLayoutValue_unk(LayoutOf_unk(m58), "pos0001(2)", 2, 12.0f);
    SetLayoutValue_unk(LayoutOf_unk(m58), "pos0007(2)", 4, -101.0f);
    SetLayoutValue_unk(LayoutOf_unk(m58), "pos0007(2)", 0, 320.0f);
    SetLayoutValue_unk(LayoutOf_unk(m58), "pos0007(2)", 1, 230.0f);
    if (m13C == 3) {
        GameSaveSlot_unk* save = (GameSaveSlot_unk*)GetSlot_unk(m128);
        if (m16C == 0) {
            if (mMode == 1) {
                newer = fn_8011BBD0(m128);
                if (newer == 0) {
                    SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x11D));
                }
            } else if (save->fn_803BEAB4() != 0) {
                SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x114));
            } else {
                SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x115));
            }
        } else if (m16C == 2) {
            SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x119));
        } else {
            SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x116));
        }
        atn::D2A_Task* window = m64;
        if (newer != 0) {
            window = m68;
        }
        SetPane_unk(window, "ynOn", 1.0f);
        SetPane_unk(window, "checkSubType", 0.0f);
        window->mSpeed = 2.0f;
        if (window->IsEnd_unk()) {
            m6C->MeltTask();
            char name[0x40];
            sprintf(name, "cursor_point%d", m148 + 1);
            atn::D2A_DrawRect rect = window->fn_801F4E8C(fn_800DC6B4(name));
            SetLayoutValue_unk(LayoutOf_unk(m6C), "cursor_pos", 0, rect.x);
            SetLayoutValue_unk(LayoutOf_unk(m6C), "cursor_pos", 1, rect.y);
            SetLayoutValue_unk(LayoutOf_unk(m6C), "cursor_pos", 4, rect.z);
            SetLayoutFloat_unk(LayoutOf_unk(m6C), "wRate", rect.w);
            SetLayoutFloat_unk(LayoutOf_unk(m6C), "hRate", rect.h);
        }
    } else if (m13C == 4) {
        if (m170 != 2) {
            m64->mSpeed = -2.0f;
            m68->mSpeed = -2.0f;
        } else {
            m64->mSpeed = 2.0f;
            m68->mSpeed = -2.0f;
        }
    } else if (m13C == 5) {
        std::basic_string<wchar_t> msg;
        if (m16C == 0) {
            if (mMode == 0) {
                msg = fn_80116FC0(0, 200);
            } else {
                msg = fn_80116FC0(0, 201);
            }
        } else {
            msg = fn_80116FC0(0, 202);
        }
        SetLayoutFloat_unk(LayoutOf_unk(m64), "ynOn", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m64), "checkSubType", 0.0f);
        SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", msg.c_str());
    } else if (m13C == 6) {
        SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x118));
        m64->mSpeed = 2.0f;
        SetLayoutFloat_unk(LayoutOf_unk(m64), "ynOn", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m64), "checkSubType", 0.0f);
        if (m64->IsEnd_unk()) {
            m58->MeltTask();
        }
    } else if (m13C == 9) {
        SetLayoutText_unk(LayoutOf_unk(m64), "check_msg", fn_80116FC0(1, 0x11F));
        m64->mSpeed = 2.0f;
        SetLayoutFloat_unk(LayoutOf_unk(m64), "ynOn", 0.0f);
        SetLayoutFloat_unk(LayoutOf_unk(m64), "checkSubType", 0.0f);
        if (m64->IsEnd_unk()) {
            m58->MeltTask();
        }
    } else {
        m64->mSpeed = -2.0f;
        m68->mSpeed = -2.0f;
    }
}

// inferred: frame of a save slot, its current frame and the last one; names invented
static inline atn::D2A_Task* IconOf_unk(CampSaveLoad* self, int i) {
    return self->m74[i];
}
static inline float FrameOf_unk(atn::D2A_Task* t) {
    return t->mFrame;
}
static inline float EndOf_unk(atn::D2A_Task* t) {
    return t->mData.mEndFrame;
}
void CampSaveLoad::fn_8011AD38() {
    atn::D2A_Task* layout = m70;
    for (int i = 0; i < 8; i++) {
        char name[0x40];
        sprintf(name, "save_data%02d", i);
        atn::D2A_DrawRect pos = layout->fn_801F4E8C(fn_800DC6B4(name));
        pos.w = 1.0f;
        pos.h = 1.0f;
        (m74[i])->fn_801F4728("basePoint", &pos);
        mF4[i]->SetValues1_unk("basePoint", *(atn::D2A_DrawRect*)&pos);
        atn::D2A_Task* frame = IconOf_unk(this, i);
        float cur = FrameOf_unk(frame);
        float end = EndOf_unk(frame);
        if (m13C == 0) {
            frame->mFrame = MIN(15.0f, cur + 1.0f);
        } else if ((m128 - 1) % 8 == i) {
            frame->mFrame = MAX(15.0f, MIN(end, cur + 1.0f));
        } else if (m128 == 0 && i == 0) {
            frame->mFrame = MAX(15.0f, MIN(end, cur + 1.0f));
            SetPaneValue_unk(&m74[i]->mData.m10, "basePoint", 0, 270.0f);
            SetPaneValue_unk(&m74[i]->mData.m10, "basePoint", 1, 160.0f);
            SetPaneValue_unk(&m74[i]->mData.m10, "basePoint", 2, 1.5f);
            SetPaneValue_unk(&m74[i]->mData.m10, "basePoint", 3, 1.5f);
            mF4[i]->SetValue1_unk("basePoint", 0, 270.0f);
            mF4[i]->SetValue1_unk("basePoint", 1, 160.0f);
            mF4[i]->SetValue1_unk("basePoint", 2, 1.5f);
            mF4[i]->SetValue1_unk("basePoint", 3, 1.5f);
        } else {
            frame->mFrame = MAX(15.0f, cur - 1.0f);
        }
        mF4[i]->mFlags |= 4;
        if (mD4[i] != 0 && m74[i]->mFrame >= 15.0f) {
            mF4[i]->mFlags &= ~4;
        }
    }
}


// inferred: shows the save slot `index` in its frame (index - 1) % 8: icon, number, play time and map thumbnail,
// or the "no data" panel
void CampSaveLoad::fn_8011B018(int index, SaveSlot_unk* slot) {
    int i = index == 0 ? 0 : (index - 1) % 8;
    GameSaveSlot_unk* save = (GameSaveSlot_unk*)slot;
    if (save->fn_803BEAB4() != 0) {
        atn::D2A_Task* icon = index == 0 ? m114 : m94[i];
        icon->SetNumber_unk("indexStr", index, -2);
        wchar_t text[0x100];
        int sec = save->m70 / 30;
        int min = sec / 60;
        fn_800DD3FC(text, L"%d:%02d:%02d", min / 60, min % 60, sec % 60);
        SetPaneText_unk(icon, "dayStr", text);
        MapId_unk* map = fn_8021771C(save->m30, save->m32, save->m31);
        if (map != 0 && strcmp(map->m70, "\0") != 0) {
            std::string path = "data/texture/";
            path += map->m70;
            path += ".texture";
            icon->fn_801F4D80("thumbnail", path.c_str());
        }
        m74[i] = icon;
        icon->MeltTask();
        mB4[i]->FreezeTask();
        mD4[i] = save->m78 != 0;
        if (i == 0) {
            if (index == 0) {
                m94[i]->FreezeTask();
            } else {
                m114->FreezeTask();
            }
        }
    } else {
        mB4[i]->SetNumber_unk("indexStr", index, -2);
        m74[i] = mB4[i];
        m94[i]->FreezeTask();
        mB4[i]->MeltTask();
        mD4[i] = 0;
        if (i == 0) {
            m114->FreezeTask();
        }
    }
    if (index >= 17) {
        m74[i]->FreezeTask();
    } else {
        m74[i]->MeltTask();
    }
}

// inferred: either of two buttons repeated (name invented)
static inline bool IsRepeated2_unk(int a, int b) {
    bool r = IsRepeated_unk(a);
    if (!r) {
        r = IsRepeated_unk(b);
    }
    return r;
}

void CampSaveLoad::fn_8011B3D8(int wrap) {
    if (IsRepeated2_unk(0, 0x1A)) {
        if (--m154 < 0) {
            if (wrap) {
                m154 = m158 - 1;
            } else {
                m154 = 0;
            }
        }
        fn_80117228(3);
    } else if (IsRepeated2_unk(1, 0x19)) {
        m154++;
        if (m154 >= m158) {
            if (wrap) {
                m154 = 0;
            } else {
                m154 = m158 - 1;
            }
        }
        fn_80117228(3);
    }
}

// inferred: the load menu shows a third page of a single row (name invented)
static inline bool IsSinglePage_unk(CampSaveLoad* menu) {
    return menu->mMode == 1 && menu->m134 == 2;
}

// inferred: moves the cursor on the slot grid: two columns (m130), four rows (m12C) per page (m134); the load
// menu has a third page with one row
void CampSaveLoad::fn_8011B570() {
    if (IsRepeated2_unk(0, 0x1A)) {
        if (--m130 < 0) {
            m130 += 2;
        }
        fn_80117228(3);
    } else if (IsRepeated2_unk(1, 0x19)) {
        if (++m130 >= 2) {
            m130 -= 2;
        }
        fn_80117228(3);
    } else if (IsRepeated2_unk(3, 0x18)) {
        m12C++;
        if ((IsSinglePage_unk(this) ? 1 : 4) <= m12C) {
            m134 = (m134 + 1) % ((mMode == 1) + 2);
            m12C = 0;
        }
        fn_80117228(3);
    } else if (IsRepeated2_unk(2, 0x17)) {
        if (--m12C < 0) {
            int last = (mMode == 1) + 1;
            m134 = m134 > 0 ? m134 - 1 : last;
            m12C = IsSinglePage_unk(this) ? 0 : 3;
        }
        fn_80117228(3);
    }
    if (mMode == 1 && m134 == 2) {
        m12C = 0;
        m130 = 0;
    }
}

void CampSaveLoad::fn_8011B8D4(const wchar_t* text, int length) {
    atn::CsvU csv(text, length);
    int count = 0;
    while (csv.fn_8005BBF8()) {
        if (wcscmp(csv.fn_8005B9CC(), L"") == 0) {
            int a = fn_800DC1DC(csv.fn_8005B9CC());
            int b = fn_800DC1DC(csv.fn_8005B9CC());
            if (a > 0 && b > 0) {
                count++;
            }
        }
    }
    mEntries.Resize_unk(count, 0);
    int i = 0;
    csv.SetData(text, length);
    while (csv.fn_8005BBF8()) {
        if (wcscmp(csv.fn_8005B9CC(), L"") == 0) {
            int a = fn_800DC1DC(csv.fn_8005B9CC());
            int b = fn_800DC1DC(csv.fn_8005B9CC());
            int c = fn_800DC1DC(csv.fn_8005B9CC());
            if (a > 0 && b > 0) {
                CampSaveLoadEntry_unk& entry = mEntries[i];
                entry.m00 = a;
                entry.m04 = b;
                entry.m08 = c;
                entry.m0C = csv.fn_8005B9CC();
                i++;
            }
        }
    }
}

int CampSaveLoad::fn_8011BBD0(int slot) {
    if (m4B4 != 0) {
        return 0;
    }
    int result = 0;
    SaveSlot_unk* s = GetSlot_unk(slot);
    SaveSlot_unk* cur = GetSlot_unk(0);
    SaveDate_unk* date = &s->m08;
    if (fn_803BEB54(cur)) {
        result = 0;
    } else if (slot == 0) {
        result = 0;
    } else if (date->m14 < cur->m08.m14) {
        result = 1;
    } else if (cur->m08.m14 == date->m14) {
        if (date->mSec + (date->mMin + (date->mHour + (date->mDay + 1) * 24) * 60) * 60 <=
            cur->m08.mSec + (cur->m08.mMin + (cur->m08.mHour + (cur->m08.mDay + 1) * 24) * 60) * 60) {
            result = 1;
        }
    }
    return result;
}

// inferred: instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in
// the pool (the linker drops the copy), as in atn/FileList.cpp
template std::string::basic_string(const std::string& str, std::string::size_type pos, std::string::size_type n);
