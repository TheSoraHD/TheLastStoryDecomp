#include "game/NewCampPartsHint.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "game/GameTask.h"
#include "game/NewCampTask.h"
#include "game/TutorialTask.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "std/string_members.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/TextTable_unk.h"
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" const wchar_t* fn_80116FC0(int a, int id); // inferred: message text
extern "C" atn::SoundRef fn_80117228(int id);        // inferred: plays a system sound effect
extern "C" void fn_800D2338(atn::Task* task);        // inferred: deletes the task
extern "C" void fn_804A436C(int* cursor, int count, int wrap, int step, int arg); // inferred: moves a cursor
extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int a, int b); // inferred: moves a list cursor
extern "C" void fn_804A4930(atn::Task* task, int top, int count, int page); // inferred: scroll bar
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered


static inline atn::D2A_Task* GetD2A_unk(atn::D3Anime* anime) {
    return (atn::D2A_Task*)anime->GetTask();
}


// inferred: functions of NewCampPartsBase (0x8050F93C-0x80512024) still called by their automatic names
extern "C" void fn_805113E8(atn::D3Anime* anime, int a, int b, float c, float d);
extern "C" void fn_805114D4(atn::D3AnimeInstance* anime, int a, int b, float c, float d);


// inferred: field (lbl_8087F430)
extern "C" GameTask* lbl_8087F430;
extern "C" int fn_8021F094();                      // inferred: number of tutorials
#include "db/TutorialTable_unk.h"

extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text

// inferred: category of the list (kind of tutorial and message id)
struct NewCampHintCategory_unk {
    int mKind;
    int mMsg;
};

// inferred: the empty name of the table is the "" at 0x80887838 (.sdata2, inside the split of
// game/NewCampPartsGmk.cpp)
extern "C" const char lbl_80887838[];

static const NewCampPartsFile_unk sFiles[12] = {
    {"shop_board01_0001", "hint_logo.d2a", 0},
    {"item_board01_0001", lbl_80887838, 0},
    {"shop_board03_1001", lbl_80887838, 0},
    {"protector_in_board18_1001", lbl_80887838, 0},
    {"protector_in_board18_1002", lbl_80887838, 0},
    {"shop_board04_1001", "item_menu.d2a", 0},
    {"shop_board04_1002", "item_menu.d2a", 0},
    {"shop_board04_1003", "item_menu.d2a", 0},
    {"shop_board04_1004", "item_menu.d2a", 0},
    {"shop_board04_1005", "item_menu.d2a", 0},
    {"shop_board04_1006", "item_menu.d2a", 0},
    {"shop_board04_1007", "item_menu_all.d2a", 0},
};
static const char* const sBoard = "hint_board";
static const NewCampHintCategory_unk sCategories[7] = {
    {1, 0x16F}, {2, 0x170}, {3, 0x171}, {4, 0x172}, {5, 0x174}, {6, 0x173}, {-1, 0x16E},
};
// inferred: target values of mOpen (0.0f and 1.0f). They are in .sdata, where MWCC does not put a
// variable initialized to zero (it goes to .sbss), so they stay in the automatic split.
// inferred: targets of the opening rate (closed/open; .sdata of this unit, 0x8087E480).
// explicit_zero_data (rule 2 exception): the zero is in .sdata in the original.
extern "C" {
#pragma push
#pragma explicit_zero_data on
float lbl_8087E480 = 0.0f;
#pragma pop
float lbl_8087E484 = 1.0f;
}

static inline NewCampPartsPoint_unk GetPanePos_unk(atn::D2A_Task* layout, const char* name) {
    return layout->fn_801F4E8C(fn_800DC6B4(name));
}
// inferred: set a text/value of the pane `name` (names invented)
static inline void SetPaneText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
static inline void SetPaneFloat_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}

NewCampPartsHint* NewCampPartsHint::fn_80514720(atn::Task* parent) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) NewCampPartsHint(parent);
    }
    return 0;
}

NewCampPartsHint::NewCampPartsHint(atn::Task* parent)
    : NewCampPartsBase(parent), mMode(0), mD8(0), mE0(0), mCategory(0), mCursor(0), mTop(0), mBase(0), mNoItem(0),
      mScroll(0), m128(0), mOpen(1.0f), mMove(292.0f, 0.0f, 0.0f), mOpenOffset(-150.0f, 0.0f, -100.0f) {
    m98 = "hint_board";
    m4C = 12;
    if (m4C > 0) {
        m50.Reset_unk(new ((MemoryTag)1, "", "", 0) NewCampPartsEntry_unk[m4C]);
        fn_8050FB38(m4C, &m50[0], sFiles, 0, 0);
        fn_8050FC88(m4C, &m50[0], 1);
    }
    (mBase = atn::D3Anime::Create(this, "/data/d2anime/item_list_base.d2a", 1))->fn_800D246C(1);
    (mNoItem = atn::D3Anime::Create(this, "/data/d2anime/shop_text_noitem.d2a", 1))->fn_800D246C(1);
    for (int i = 0; i < 10; i++) {
        mItems[i] = atn::D3AnimeInstance::Create(this, "/data/d2anime/hint_tutorial_list.d2a", 1);
        mItems[i]->fn_800D246C(1);
    }
    (mScroll = atn::D3AnimeInstance::Create(this, "scroll_bar.d2a", 1))->fn_800D246C(1);
    m5C.vf0C("camera/ui/shop_camera.xsca");
    mTutorialCol = NewCampColor_unk(0.21568628f, 0.53333336f, 1.0f, 1.0f);
    mTutorialShadow = NewCampColor_unk(0.0f, 0.0f, 0.0f, 1.0f);
    mTipsCol = NewCampColor_unk(0.9372549f, 0.8f, 0.27058825f, 1.0f);
    mTipsShadow = NewCampColor_unk(0.0f, 0.0f, 0.0f, 1.0f);
    mA4 = atn::Vector3(20.0f, -10.0f, -75.0f);
    mTutorial = 0;
    mWait = 0;
}

NewCampPartsHint::~NewCampPartsHint() {}

int NewCampPartsHint::vf4C() {
    return 0;
}

void NewCampPartsHint::vf1C(NewCampScene_unk* scene) {
    fn_8050FD38(scene, m50.mData, sFiles, m4C, sBoard);
    m58 = -1.0f;
    mBase->fn_800D246C(0);
    mNoItem->fn_800D246C(0);
    for (int i = 0; i < 10; i++) {
        mItems[i]->fn_800D246C(0);
    }
    mScroll->fn_800D246C(0);
    m80 = 0;
    m84 = 0;
    m88 = 0;
    m8C = 0;
    mCategory = 0;
    vf3C(0);
}

void NewCampPartsHint::vf10() {
    vf20();
    if (fn_8050FD20()) {
        mOpen = 0.2f * (lbl_8087E480 - mOpen) + mOpen;
    } else {
        mOpen = 0.2f * (lbl_8087E484 - mOpen) + mOpen;
    }
}

void NewCampPartsHint::vf14() {
    int show = 0;
    if (fn_8050FD20() && static_cast<NewCampTask*>(m48)->m11F8 != 1) {
        show = 1;
    }
    vf3C(show);
    atn::Vector3 offset = mMove * 0.0f;
    offset += mOpenOffset * mOpen;
    for (int i = 0; i < m4C; i++) {
        NewCampPartsEntry_unk* entry = &m50[i];
        vf60(entry, 0, 7, 0.0f);
        atn::Matrix3x4 mtx = GetModel_unk(entry->mModel)->mMtx;
        atn::Vector3 pos = mtx.GetTrans_unk() + offset;
        mtx.m[0][3] = pos.x;
        mtx.m[1][3] = pos.y;
        mtx.m[2][3] = pos.z;
        GetModel_unk(entry->mModel)->fn_8009EE30(mtx);
        vf58(entry, "reference");
        vf54(entry, "reference");
        vf5C(entry);
    }
    char name[0x40];
    NewCampPartsPoint_unk pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.w = 0.0f;
    pos.h = 0.0f;
    pos.z = 0.0f;
    NewCampPartsEntry_unk* cat = &m50[mCategory + 5];
    for (int i = 0; i < 7; i++) {
        NewCampPartsEntry_unk* entry = &m50[i + 5];
        if (entry->mAnime->GetTask() != 0) {
            if (mCategory == i) {
                GetD2A_unk(entry->mAnime)->mFrame = 11.0f;
                if (show) {
                    int mode = mMode != 0;
                    sprintf(name, "cursor_point");
                    pos = GetPanePos_unk(cat->mAnime->GetTask(), name);
                    fn_805118B4(cat->mAnime->GetTask(), 0, cat, pos, mode);
                }
            } else {
                GetD2A_unk(entry->mAnime)->mFrame = 10.0f;
            }
        }
    }
    NewCampPartsEntry_unk* base = &m50[1];
    fn_80511258(base, mBase, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    fn_80511258(base, mNoItem, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    fn_805112A8(base, mScroll, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    if (mBase->GetTask() != 0) {
        for (int i = 0; i < 10; i++) {
            if (mItems[i]->GetTask() != 0) {
                sprintf(name, "item_list%d", i + 1);
                pos = GetPanePos_unk(mBase->GetTask(), name);
                mItems[i]->GetTask()->SetValues1_unk("base_point", *(atn::D2A_DrawRect*)&pos);
                fn_805112A8(base, mItems[i], atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
            }
        }
        if (mMode == 1 || mMode == 2) {
            int mode = mMode;
            int index = mCursor - mTop;
            sprintf(name, "item_cursor%d", index + 1);
            pos = GetPanePos_unk(mBase->GetTask(), name);
            fn_805119C8(mItems[index]->GetTask(), 0, base, pos, mode != 1);
        }
        if (mScroll->GetTask() != 0) {
            sprintf(name, "scroll_point");
            pos = GetPanePos_unk(mBase->GetTask(), name);
            mScroll->GetTask()->SetValues1_unk("basePos", *(atn::D2A_DrawRect*)&pos);
            mScroll->GetTask()->SetValue0_unk("s_hightMax", 245.0f);
            fn_804A4930(mScroll->GetTask(), mTop, mList.size(), 10);
        }
    }
}

// inferred: clear() of the list with the size read through a const reference, as the MSL accessor (the
// original keeps `size - size`); names invented
static inline const unsigned int& SizeOf_unk(const NewCampTutorialList_unk& list) { return list.mSize; }
static inline void ClearList_unk(NewCampTutorialList_unk& list) {
    unsigned int n = SizeOf_unk(list);
    list.mSize = SizeOf_unk(list) - n;
}

// inferred: rebuilds the list of the tutorials of the current category
inline void NewCampPartsHint::ReadList_unk() {
    int kind = sCategories[mCategory].mKind;
    ClearList_unk(mList);
    int count = fn_8021F094();
    for (int i = 0; i < count; i++) {
        TutorialEntry_unk* tutorial = fn_8021F0D4(i);
        if (tutorial != 0 && lbl_8087F430->fn_80370174(tutorial->mId) > 0 && tutorial->mCategory < 7 &&
            (kind < 0 || tutorial->mCategory == kind)) {
            mList.push_back(tutorial);
        }
    }
    fn_80516544();
}

// inferred: back to the top of the list of a new category; name invented
inline void NewCampPartsHint::ResetList_unk() {
    mTop = 0;
    mCursor = 0;
    ReadList_unk();
}

// inferred: name and state of the tab of a category (the entries of the board after the first five), as in
// game/NewCampPartsItem; name invented
static inline void ShowCategory_unk(NewCampPartsHint* menu, int category) {
    int index = category + 5;
    NewCampPartsEntry_unk* entry = &menu->m50[index];
    if (entry->mAnime->GetTask() != 0) {
        const wchar_t* text = lbl_8087F1E4->GetPair_unk(sCategories[category].mMsg);
        SetPaneText_unk(&GetD2A_unk(entry->mAnime)->mData.m10, "name", text);
        GetD2A_unk(entry->mAnime)->mSpeed = 0.0f;
        GetD2A_unk(entry->mAnime)->mFrame = 10.0f;
    }
}

void NewCampPartsHint::vf20() {
    if (!m96) {
        return;
    }
    int ready = 1;
    for (int i = 0; i < m4C; i++) {
        if (m50[i].mAnime != 0 && m50[i].mAnime->mState == 1) {
            ready = 0;
            break;
        }
    }
    if (mBase->mState == 1) {
        ready = 0;
    }
    if (mNoItem->mState == 1) {
        ready = 0;
    }
    for (int i = 0; i < 10; i++) {
        if (mItems[i]->mState == 1) {
            ready = 0;
        }
    }
    if (!ready) {
        return;
    }
    for (int i = 0; i < m4C; i++) {
        fn_805113E8(m50[i].mAnime, 1, 0, 0.0f, 0.0f);
    }
    fn_805113E8(mBase, 1, 0, 0.0f, 1.0f);
    fn_805113E8(mNoItem, 0, 0, 0.0f, 1.0f);
    for (int i = 0; i < 10; i++) {
        fn_805114D4(mItems[i], 0, 0, 0.0f, 1.0f);
    }
    fn_805114D4(mScroll, 1, 0, 0.0f, 1.0f);
    for (int i = 0; i < 7; i++) {
        ShowCategory_unk(this, i);
    }
    if (mNoItem->GetTask() != 0) {
        const wchar_t* text = fn_80116FC0(0, 0x2742);
        SetPaneText_unk(&GetD2A_unk(mNoItem)->mData.m10, "message", text);
    }
    if (fn_8050FD20()) {
        vf3C(0);
    }
    ReadList_unk();
    vf48();
    m96 = 0;
}

// inferred: entry of a part (the index by reference; name invented)
static inline NewCampPartsEntry_unk& EntryOf_unk(NewCampPartsBase* parts, const int& i) {
    return parts->m50[i];
}
// inferred: shows or hides the d2anime of an entry (name invented)
static inline void SetVisible_unk(NewCampPartsEntry_unk& entry, int visible) {
    if (entry.mAnime != 0) {
        entry.mAnime->mVisible = visible;
    }
}

void NewCampPartsHint::vf3C(int show) {
    for (int i = 0; i < m4C; i++) {
        if (EntryOf_unk(this, i).m3C) {
            SetVisible_unk(EntryOf_unk(this, i), show);
            if (EntryOf_unk(this, i).mModel != 0) {
                EntryOf_unk(this, i).mModel->mHidden = show == 0;
            }
        }
    }
}

void NewCampPartsHint::vf24() {
    mCursor = 0;
    mTop = 0;
    mCategory = 0;
    fn_80515F28(0);
    if (mTutorial != 0) {
        fn_800D2338(mTutorial);
        mTutorial = 0;
    }
    mWait = 0;
    m128 = 0;
    m96 = 1;
}

void NewCampPartsHint::vf28() {
    m80 = 0;
    mD8 = 0;
    m58 = -1.0f;
    m95 = 0;
    mOpen = 1.0f;
    if (mTutorial != 0) {
        fn_800D2338(mTutorial);
        mTutorial = 0;
    }
    mWait = 0;
    if (m128 != 0) {
        lbl_8087F430->fn_803766E4();
    }
    m128 = 0;
    m96 = 0;
}

void NewCampPartsHint::vf30() {
    mD8 = 0;
    mE0 = 0;
    m80 = 0;
    m84 = 0;
    mMode = 0;
    mOpen = 1.0f;
    m95 = 1;
    mCursor = 0;
    mTop = 0;
    mCategory = 0;
    if (mTutorial != 0) {
        fn_800D2338(mTutorial);
        mTutorial = 0;
    }
    mWait = 0;
    ReadList_unk();
}

void NewCampPartsHint::vf2C() {
    m58 = 1.0f;
    m95 = 0;
    switch (mMode) {
    case 0:
        fn_80516004();
        break;
    case 1:
        fn_8051640C();
        break;
    case 2:
        if (mTutorial == 0) {
            if (--mWait <= 0) {
                fn_80515F28(1);
            }
        } else if (mTutorial->IsFlag_unk(2) && mTutorial->mState == 0) {
            mTutorial->fn_805BA354((const Camera_unk*)&static_cast<NewCampTask*>(m48)->mCamera);
        } else if (mTutorial->mState == 4) {
            fn_800D2338(mTutorial);
            mTutorial = 0;
            mWait = 15;
        }
        break;
    }
}

void NewCampPartsHint::fn_80515F28(int mode) {
    mMode = mode;
    switch (mode) {
    case 0:
        fn_80516544();
        break;
    case 1:
        fn_80516544();
        break;
    case 2:
        fn_80516544();
        if (mCursor < (int)mList.size()) {
            TutorialEntry_unk* tutorial = mList[mCursor];
            if (tutorial->m04 != 0) {
                m128 = 1;
                if (lbl_8087F430 != 0) {
                    lbl_8087F430->fn_803766E4();
                    lbl_8087F430->fn_80376324(mList[mCursor]->mId);
                }
                fn_80515F28(1);
            } else {
                mTutorial = TutorialTask::fn_805B9F50(this, tutorial->mId, 0);
            }
        }
        break;
    }
}

void NewCampPartsHint::fn_80516004() {
    int category = mCategory;
    fn_804A436C(&mCategory, 7, 7, 1, 4);
    if (category != mCategory) {
        ResetList_unk();
    }
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(8);
        ((NewCampTask*)m48)->fn_8052DEEC(0);
        m58 = -1.0f;
    } else if (fn_800A555C(pad, 0, 4)) {
        if (mList.size() == 0) {
            fn_80117228(0xB);
        } else {
            fn_80117228(1);
            fn_80515F28(1);
        }
    }
}

void NewCampPartsHint::fn_8051640C() {
    void* pad = lbl_8087EF70;
    int cursor = mCursor;
    fn_804A4494(&mCursor, &mTop, mList.size(), 10, 1, 3);
    if (cursor != mCursor) {
        fn_80516544();
    }
    if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        fn_80515F28(0);
    } else if (fn_800A555C(pad, 0, 4) && mCursor < (int)mList.size()) {
        if (lbl_8087F430->fn_80370174(mList[mCursor]->mId) >= 1) {
            fn_80117228(1);
            fn_80515F28(2);
        } else {
            fn_80117228(0xB);
        }
    }
}

void NewCampPartsHint::fn_80516544() {
    for (int i = 0; i < 10; i++) {
        D2A_TaskInstance32_unk* task = mItems[i]->GetTask();
        if (task != 0) {
            int visible = 0;
            int index = mTop + i;
            TutorialEntry_unk* tutorial;
            if (index < (int)mList.size() && (tutorial = mList[index]) != 0 &&
                lbl_8087F430->fn_80370174(tutorial->mId) >= 1) {
                task->SetText_unk("item", tutorial->mName.mStr);
                if (tutorial->m04 != 0) {
                    task->SetValues2_unk("iconUvMask", atn::Vector4_unk(0.5f, 0.0f, 1.0f, 1.0f));
                    task->SetColor_unk("iconCol", 200.0f, 230.0f, 255.0f);
                } else {
                    task->SetValues2_unk("iconUvMask", atn::Vector4_unk(0.0f, 0.0f, 0.5f, 1.0f));
                    task->SetColor_unk("iconCol", 244.0f, 233.0f, 192.0f);
                }
                if (mMode == 1 && index == mCursor) {
                    task->SetValue3_unk("pushCol", 255.0f, 0);
                } else {
                    task->SetValue3_unk("pushCol", 0.0f, 0);
                }
                visible = 1;
            }
            mItems[i]->mVisible = visible;
        }
    }
    if (mList.size() != 0) {
        mNoItem->mVisible = 0;
    } else {
        mNoItem->mVisible = 1;
    }
}

void NewCampPartsHint::vf40(atn::MindowsFolder* group) {
    group = group->fn_8008937C(m98.data());
    group->fn_80087E9C("MoveOffset", &mMove, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80088FAC("Tutorial", &mTutorialCol, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_80088FAC("TutorialShadow", &mTutorialShadow, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_80088FAC("Tips", &mTipsCol, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_80088FAC("TipsShadow", &mTipsShadow, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_80087E9C("OpenOffset", &mOpenOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("OffsetPos", &mA4, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("OffsetScl", &mB0, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("LocatorScl", &mBC, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("BasePos", &mC8, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

void NewCampPartsHint::vf48() {
    float frame = 0.0f;
    for (int i = 0; i < m4C; i++) {
        if (m50[i].mAnime != 0 && m50[i].mAnime->GetTask() != 0) {
            SetPaneFloat_unk(&GetD2A_unk(m50[i].mAnime)->mData.m10, "frameOn", frame);
        }
    }
    if (mBase->GetTask() != 0) {
        SetPaneFloat_unk(&GetD2A_unk(mBase)->mData.m10, "frameOn", frame);
    }
}
