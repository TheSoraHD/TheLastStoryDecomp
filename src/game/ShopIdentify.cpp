#include "game/GameConfig_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "game/ShopIdentify.h"
#include "game/Inventory.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "math/Vec.h"
#include "std/string.h"
#include "std/string_members.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/TextTable_unk.h"
#include "game/MenuCommonTask.h"
#include "db/ItemParam_unk.h"
#include "db/WeaponParam_unk.h"

namespace std {
// inferred: own copy of the insert of one element, see its definition below
template <>
ShopIdentifyEntry_unk* vector<ShopIdentifyEntry_unk>::__insert_one_unk(ShopIdentifyEntry_unk* pos,
                                                                              const ShopIdentifyEntry_unk& x,
                                                                              const bool& flag);
} // namespace std

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" ShopD2A_unk* fn_801F3FF8(atn::Task* parent, const char* path, int loop); // inferred: d2anime task
extern "C" atn::SoundRef fn_80117228(int id); // inferred: plays a system sound effect
extern "C" const wchar_t* fn_80116FC0(int a, int id); // inferred: message text
extern "C" const wchar_t* fn_801170C8(int a, int id, const wchar_t* arg); // inferred: formatted message text
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered

namespace atn {
struct D2A_TextParam_unk;
} // namespace atn
extern "C" std::basic_string<wchar_t> fn_800A4450(atn::D2A_TextParam_unk* text, int index, int table); // inferred
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2); // inferred: width

static inline ShopPoint_unk GetPanePos_unk(atn::D2A_Task* layout, const char* name) {
    return layout->fn_801F4E8C(fn_800DC6B4(name));
}
// inferred: texture rectangle (as MenuUV_unk in game/MenuCommonTask.cpp)
typedef atn::Vector4_unk ShopUV_unk; // inferred: texture rectangle
// inferred: sets a texture rectangle (the rectangle is passed by value)
static inline void SetUV_unk(atn::D2A_Task* anime, const char* name, const ShopUV_unk& uv) {
    anime->SetParam2_unk(name, uv);
}
static inline void SetPaneText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
static inline void SetPaneFloat_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
static inline ShopLayout_unk* CreateLayout_unk(atn::Task* parent, const char* path) {
    return D2A_TaskInstance32_unk::Create(parent, path);
}

extern "C" ItemParamEntry_unk* fn_80211480(int id);
extern "C" WeaponParamEntry_unk* fn_80206C50(int id);
extern "C" GameConfig_unk* lbl_8087F0A8;
extern "C" void fn_804A39EC(ShopD2A_unk* anime, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3A68(ShopLayout_unk* layout, int arg1, int repeat, float frame, float speed);
ShopIdentify* ShopIdentify::sInstance;

ShopIdentify* ShopIdentify::fn_80588684(atn::Task* parent, int a, int b) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) ShopIdentify(parent, a, b);
    }
    return sInstance;
}

ShopIdentify::ShopIdentify(atn::Task* parent, int a, int b)
    : ShopBase(parent, 2, a, b), m25C18(0), mTopCursor(0), mCursor(0), mScrollTop(0) {
    (mTop = fn_801F3FF8(this, "/data/d2anime/shop_identify_top_base.d2a", 0))->fn_800D246C(1);
    (mContent = fn_801F3FF8(this, "/data/d2anime/shop_identify_content.d2a", 0))->fn_800D246C(1);
    (mListBase = fn_801F3FF8(this, "/data/d2anime/shop_material_list_base.d2a", 0))->fn_800D246C(1);
    for (int i = 0; i < 10; i++) {
        (mList[i] = CreateLayout_unk(this, "/data/d2anime/shop_material_list.d2a"))->fn_800D246C(1);
    }
    (mResult = fn_801F3FF8(this, "/data/d2anime/shop_identify.d2a", 0))->fn_800D246C(1);
}

ShopIdentify::~ShopIdentify() {
    if (sInstance != 0) {
        sInstance = 0;
    }
}

inline void ShopIdentify::ReadItems_unk() {
    mItems.clear();
    Inventory* party = Inventory::instance_;
    int num = party->fn_8044D560();
    for (int i = 0; i < num; i++) {
        ShopIdentifyEntry_unk entry;
        entry.mIndex = i;
        entry.mItem = party->fn_8044D500(i);
        entry.mDone = 0;
        entry.mPrice = fn_80584F44(fn_80211480(entry.mItem), 1.0f);
        mItems.insert(mItems.begin(), entry);
    }
}

int ShopIdentify::vf0C() {
    if (fn_800D3FA4() && !fn_8057F880()) {
        fn_8057F8F8();
        vf38((const char*)mFile.fn_80470580(), mFile.fn_8047059C());
        ReadItems_unk();
        fn_804A39EC(mTop, 1, 0, 0.0f, 1.0f);
        mTop->mFlags |= 4;
        mContent->fn_800D246C(0);
        mContent->mRepeat = 0;
        mContent->mFlags |= 4;
        fn_804A39EC(mListBase, 1, 0, 0.0f, 0.0f);
        for (int i = 0; i < 10; i++) {
            fn_804A3A68(mList[i], 1, 0, 0.0f, 1.0f);
            mList[i]->mFlags |= 4;
        }
        mResult->fn_800D246C(0);
        mResult->mRepeat = 0;
        mResult->mFlags |= 4;
        m25C18 = 1;
        return 1;
    }
    return 0;
}

void ShopIdentify::vf10() {
    switch (mState) {
    case 0:
        vf28();
        break;
    case 1:
        vf2C();
        break;
    case 2:
        vf30();
        break;
    case 3:
        vf34();
        break;
    case 4:
        fn_8058944C();
        break;
    case 7:
        fn_805895B4();
        break;
    case 8:
        fn_805897D4();
        break;
    case 5:
        fn_8057FF38();
        break;
    case 6:
        fn_805800FC();
        break;
    }
    fn_80580264();
}

void ShopIdentify::vf14() {
    fn_80580DE0();
    mTop->mFlags |= 4;
    fn_80580D80(mContent);
    mListBase->mFlags |= 4;
    for (int i = 0; i < 10; i++) {
        fn_80580DB0(mList[i]);
    }
    mResult->mFlags |= 4;
    switch (mState) {
    case 4: {
        mTop->mFlags &= ~4;
        char name[0x40];
        sprintf(name, "lw_list_text_select%02d", mTopCursor);
        MenuCommonTask::sInstance->fn_804A5824(mTop, name, 0);
        break;
    }
    case 7: {
        fn_80589AF4();
        if (mCursor < (int)mItems.size()) {
            fn_80589DE0(&mItems[mCursor], 1);
        }
        char name[0x40];
        sprintf(name, "list_cursor%d", mCursor - mScrollTop + 1);
        ShopPoint_unk pos = GetPanePos_unk(mListBase, name);
        (MenuCommonTask::sInstance)->fn_804A55FC(mList[mCursor - mScrollTop], 0, &pos, 0);
        break;
    }
    case 8:
        fn_80589AF4();
        if (mCursor < (int)mItems.size()) {
            ShopIdentifyEntry_unk* entry = &mItems[mCursor];
            fn_80589DE0(entry, 0);
            fn_8058A0F0(entry);
        }
        break;
    case 2:
    case 3:
        fn_80589958();
        break;
    case 5:
        fn_80580580();
        break;
    case 6:
        fn_80580690();
        break;
    }
}

void ShopIdentify::vf1C(int state) {
    m25B40 = 1;
    mPrevState = mState;
    mState = state;
    switch (state) {
    case 1:
        m25B40 = 0;
        fn_8057FB20();
        break;
    case 4:
        mScroll.mCursor = mTopCursor;
        mScroll.mCount = 3;
        mScroll.mTop = 0;
        mScroll.mPage = 3;
        break;
    case 7:
        if (mPrevState == 4) {
            ReadItems_unk();
            mCursor = 0;
            mScrollTop = 0;
            mScroll.mTop = 0;
        }
        if (mItems.size() == 0) {
            fn_80117228(11);
            fn_8058181C(1, 11, 0);
            mState = 4;
            vf1C(2);
        } else {
            mScroll.mCursor = mCursor;
            mScroll.mTop = mScrollTop;
            mScroll.mCount = mItems.size();
            mScroll.mPage = 10;
        }
        break;
    case 5:
        mScroll.mCursor = mDC;
        mScroll.mTop = mE0;
        mScroll.mPage = 10;
        fn_80581FD8();
        if (mPrevState == 4) {
            mScroll.mCursor = 0;
            mScroll.mTop = 0;
            mDC = 0;
            mE0 = 0;
        }
        if (m32FC == 0) {
            fn_80117228(11);
            fn_8058181C(1, 10, 0);
            mState = 4;
            vf1C(2);
        }
        break;
    case 6:
        m25B40 = 0;
        m25B24 = 1;
        if (mEntries5C.mData[mDC].m48 != 0) {
            m25B28 = (Inventory::instance_)->fn_804444E8(mEntries5C.mData[mDC].m00);
        } else {
            m25B28 = 1;
        }
        m25B2C->mFrame = 0.0f;
        break;
    case 8:
        m25B40 = 0;
        mResult->mFrame = 0.0f;
        break;
    case 3:
        m25B40 = 0;
        break;
    }
}

void ShopIdentify::vf20(int result) {
    ShopIdentifyEntry_unk* entry = &mItems[mCursor];
    if (result == 3) {
        fn_80117228(28);
        vf1C(8);
        (Inventory::instance_)->fn_8044D6AC(entry->mPrice);
    } else if (result == 5) {
        fn_80584D78(&mEntries5C.mData[mDC], m25B24);
        fn_80581FD8();
        fn_80117228(25);
        vf1C(5);
    } else if (result == 4) {
        int state = fn_805892CC(&mCursor, 1);
        fn_80117228(25);
        vf1C(state);
    } else {
        fn_80117228(1);
        vf1C(7);
    }
}

void ShopIdentify::vf24(int message) {
    if (message == 17) {
        mPrevState = fn_805892CC(&mCursor, 0);
        fn_80117228(25);
    }
}

int ShopIdentify::fn_805892CC(int* cursor, int remove) {
    ShopIdentifyEntry_unk* entry = &mItems[*cursor];
    int money = fn_80584DD8(fn_80211480(entry->mItem), 1, 1.0f, 1.0f, 1.0f);
    if (remove) {
        (Inventory::instance_)->fn_8044441C(entry->mItem, 1);
    }
    Inventory::instance_->AddMoney(money);
    ShopIdentifyEntry_unk* pos = &mItems[*cursor];
    memmove(pos, pos + 1, (mItems.end() - pos - 1) * sizeof(ShopIdentifyEntry_unk));
    if (--mItems.mSize != 0) {
        if (mItems.mSize <= 10) {
            *cursor = *cursor < 9 ? *cursor : 9;
            mScrollTop = 0;
            if ((int)mItems.mSize <= *cursor) {
                *cursor = mItems.mSize - 1;
            }
        } else {
            if ((int)mItems.mSize < *cursor + 10) {
                *cursor = mItems.mSize - 10;
            }
            if ((int)mItems.mSize <= *cursor) {
                *cursor = mItems.mSize - 1;
            }
        }
        return 7;
    }
    return 4;
}

void ShopIdentify::fn_8058944C() {
    fn_805847EC(1);
    mTopCursor = mScroll.mCursor;
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        switch (mTopCursor) {
        case 0:
            fn_80117228(1);
            vf1C(7);
            break;
        case 1:
            fn_80117228(1);
            vf1C(5);
            break;
        case 2:
            fn_80117228(2);
            vf1C(1);
            break;
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        vf1C(1);
    }
}

void ShopIdentify::fn_805895B4() {
    fn_80584808(1);
    mCursor = mScroll.mCursor;
    mScrollTop = mScroll.mTop;
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        Inventory* party = Inventory::instance_;
        ShopIdentifyEntry_unk* entry = &mItems[mCursor];
        int error;
        if (entry->mDone != 0) {
            ItemParamEntry_unk* item = fn_80211480(entry->mItem);
            if (item != 0 && item->fn_80211648() == 0) {
                error = 3;
            } else if ((Inventory::instance_)->fn_804444E8(entry->mItem) <= 0) {
                error = 16;
            } else {
                error = 6;
            }
        } else {
            error = party->mMoney < entry->mPrice;
        }
        if (error == 0) {
            fn_80117228(1);
            fn_80581964(1, 3, 0);
            vf1C(3);
        } else if (error == 6) {
            fn_80117228(1);
            fn_80581964(1, 4, 0);
            vf1C(3);
        } else {
            fn_80117228(11);
            fn_8058181C(1, error, 0);
            vf1C(2);
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        vf1C(4);
    }
}

// inferred: moves up the items after an identified one (name invented; the loop in an inline that takes the
// vector by pointer gives the counter/offset registers of the original)
inline void ShiftIndices_unk(std::vector<ShopIdentifyEntry_unk>* items, const int& index) {
    for (unsigned int i = 0; i < items->size(); i++) {
        if ((*items)[i].mIndex > index) {
            (*items)[i].mIndex--;
        }
    }
}

void ShopIdentify::fn_805897D4() {
    if (mResult->IsEnd_unk()) {
        void* pad = lbl_8087EF70;
        if (fn_800A555C(pad, 0, 4) || fn_800A555C(pad, 0, 5)) {
            mItems[mCursor].mDone = 1;
            int num = (Inventory::instance_)->fn_80444564(mItems[mCursor].mItem);
            ShopIdentifyEntry_unk& item = mItems[mCursor];
            ShiftIndices_unk(&mItems, item.mIndex);
            (Inventory::instance_)->fn_8044D56C(item.mIndex);
            fn_80117228(1);
            if (num >= 10) {
                fn_8058181C(1, 17, 0);
                vf1C(2);
            } else {
                vf1C(7);
            }
        }
    }
}

void ShopIdentify::fn_80589958() {
    if (mPrevState == 4) {
        mTop->mFlags &= ~4;
    } else if (mPrevState == 5) {
        fn_805807A4();
    } else if (mPrevState == 6) {
        fn_805807A4();
        if (m32FC != 0 && mDC < m32FC) {
            ShopEntry5C_unk* entry = &mEntries5C.mData[mDC];
            fn_80581008(entry->m00);
            fn_805811DC(entry->m00);
            fn_80581570(entry->m00, entry->m48);
        }
        fn_805846C0(mA8, mAC[mDC - mE0], mDC, mE0, 1);
    } else if (mPrevState == 7 || mPrevState == 8) {
        fn_80589AF4();
        if (mCursor < (int)mItems.size()) {
            fn_80589DE0(&mItems[mCursor], 1);
        }
        char name[0x40];
        sprintf(name, "list_cursor%d", mCursor - mScrollTop + 1);
        ShopPoint_unk pos = GetPanePos_unk(mListBase, name);
        (MenuCommonTask::sInstance)->fn_804A55FC(mList[mCursor - mScrollTop], 0, &pos, 1);
    }
}

void ShopIdentify::fn_80589AF4() {
    mListBase->mFlags &= ~4;
    fn_80584750(mListBase, mScroll.mTop, mItems.size(), 10);
    ShopPoint_unk pos;
    for (int i = 0; i < 10; i++) {
        char name[0x40];
        sprintf(name, "list_point%d", i + 1);
        pos = GetPanePos_unk(mListBase, name);
        mList[i]->SetValues1_unk("basePos", *(atn::D2A_DrawRect*)&pos);
        mList[i]->SetColor_unk("itemCol", 255.0f, 255.0f, 255.0f);
        int index = i + mScroll.mTop;
        if (index < (int)mItems.size()) {
            ShopIdentifyEntry_unk* entry = &mItems[index];
            int icon;
            ItemParamEntry_unk* item = fn_80211480(entry->mItem);
            if (entry->mDone != 0) {
                mList[i]->SetText_unk("itemName", item->mName);
                mList[i]->SetValue0_unk("showPrice", 0.0f);
                mList[i]->SetValue0_unk("nonePrice", 1.0f);
                mList[i]->SetText_unk("price", L"");
                mList[i]->SetText_unk("num", L"1");
                icon = (Inventory::instance_)->fn_80444BE8(item);
                if (item->fn_80211648() == 0 || (Inventory::instance_)->fn_804444E8(entry->mItem) <= 0) {
                    mList[i]->SetColor_unk("itemCol", 128.0f, 128.0f, 128.0f);
                }
            } else {
                WeaponParamEntry_unk* weapon = fn_80206C50(entry->mItem);
                if (weapon != 0) {
                    mList[i]->SetText_unk("itemName", lbl_8087F1E4->GetPair_unk(weapon->mType + 0xEB));
                } else {
                    mList[i]->SetText_unk("itemName", L"WEAPON");
                }
                mList[i]->SetValue0_unk("showPrice", 1.0f);
                mList[i]->SetValue0_unk("nonePrice", 0.0f);
                mList[i]->SetNumber_unk("price", entry->mPrice, 0);
                mList[i]->SetText_unk("num", L"1");
                icon = (Inventory::instance_)->fn_80444C48();
            }
            ShopUV_unk uv = (Inventory::instance_)->fn_80444C50(icon);
            mList[i]->SetValues2_unk("iconUv", uv);
            mList[i]->mFlags &= ~4;
        }
    }
}

// inferred: text parameter of a pane of a shop layout, the layout read through a reference (name invented)
static inline atn::D2A_TextParam_unk* PaneText_unk(ShopD2A_unk* const& d2a, const char* name) {
    return d2a->mData.m10.fn_801FEC74(name);
}

// inferred: the first text through PaneText_unk and the menu pointer declared first (register order of the
// original)
void ShopIdentify::fn_80589DE0(ShopIdentifyEntry_unk* entry, int help) {
    MenuCommonTask* menu;
    mContent->mFlags &= ~4;
    ((atn::D2A_Task*)mContent)->SetNumber_unk("myMoney", Inventory::instance_->mMoney, 0);
    ItemParamEntry_unk* item = fn_80211480(entry->mItem);
    if (entry->mDone == 0 || (item != 0 && item->fn_80211648() == 0)) {
        SetPaneFloat_unk(&mContent->mData.m10, "showSell", 0.0f);
    } else {
        SetPaneFloat_unk(&mContent->mData.m10, "showSell", 1.0f);
        ((atn::D2A_Task*)mContent)->SetNumber_unk("price", fn_80584DD8(item, 1, 1.0f, 1.0f, 1.0f), 0);
    }
    float width;
    {
        std::basic_string<wchar_t> text = fn_800A4450(PaneText_unk(mContent, "string0012(1)"), 0, 0);
        width = fn_8006EF48(lbl_8087EEC8, 14.0f, text.data(), 1, 1, 0.0f);
    }
    SetPaneValue_unk(&mContent->mData.m10, "pos0011", 0, 175.0f - width - 16.0f);
    {
        std::basic_string<wchar_t> text = fn_800A4450(mContent->mData.m10.fn_801FEC74("string0010(1)"), 0, 0);
        width = fn_8006EF48(lbl_8087EEC8, 14.0f, text.data(), 1, 1, 0.0f);
    }
    SetPaneValue_unk(&mContent->mData.m10, "pos0009", 0, 175.0f - width - 16.0f);
    if (help) {
        if (entry->mDone != 0) {
            ItemParamEntry_unk* info = fn_80211480(entry->mItem);
            if (info != 0) {
                MenuCommonTask::sInstance->fn_804A3C24(info->mText, 0);
            }
        } else {
            menu = MenuCommonTask::sInstance;
            menu->fn_804A3C24(fn_80116FC0(1, 0x15B), 0);
        }
        if (lbl_8087F0A8->mUI.mShowReleadBar2 != 0) {
            MenuCommonTask::sInstance->fn_804A7DD4(entry->mItem);
        }
    }
}

// inferred: text of an entry of the table, read through an accessor (the original reads it twice, with two address
// forms), and layout of a task through two accessors (allocated after the text); names invented
static inline const wchar_t* Ptr_unk(TextTable_unk* t, int i) {
    return t->mStrings[i].mPtr;
}
static inline const wchar_t* TypeName_unk(TextTable_unk* table, int type) {
    return Ptr_unk(table, type) != 0 ? Ptr_unk(table, type) : &lbl_808813D0;
}
static inline atn::D2A_Layout_unk* LayoutOf1_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(atn::D2A_Task* task) {
    return LayoutOf1_unk(&task->mData);
}
void ShopIdentify::fn_8058A0F0(ShopIdentifyEntry_unk* entry) {
    mResult->mFlags &= ~4;
    ItemParamEntry_unk* item = fn_80211480(entry->mItem);
    WeaponParamEntry_unk* weapon = fn_80206C50(entry->mItem);
    std::basic_string<wchar_t> name;
    if (weapon != 0) {
        name = TypeName_unk(lbl_8087F1E4, weapon->mType + 0xEB);
    }
    SetPaneText_unk(LayoutOf_unk(mResult), "before", fn_801170C8(0, 0x2760, name.data()));
    SetPaneText_unk(LayoutOf_unk(mResult), "after", item->mName);
    ShopUV_unk uv = (Inventory::instance_)->fn_80444C50((Inventory::instance_)->fn_80444BE8(item));
    ((atn::D2A_Task*)mResult)->SetParam2_unk("iconUv01", uv);
    float width = fn_8006EF48(lbl_8087EEC8, 14.0f, fn_800A4450(mResult->mData.m10.fn_801FEC74("string0012(1)(1)"), 0, 0).data(), 1, 1, 0.0f);
    SetPaneValue_unk(LayoutOf_unk(mResult), "pos0011", 0, 155.0f - width - 16.0f);
}

void ShopIdentify::vf40() {
    if (mState == 5) {
        fn_80581FD8();
    }
}

int ShopIdentify::vf3C() {
    return 3;
}

namespace std {
// inferred: insert of one element of the list (0x8058A3AC): the generic one of std/vector.h, with the growth check and the
// copy (end by reference) one inline level below; names invented
static inline bool __expand_list_unk(vector<ShopIdentifyEntry_unk>& v, unsigned int n) {
    vector<ShopIdentifyEntry_unk>& list = v;
    return list.__expand_by_unk(n);
}
static inline ShopIdentifyEntry_unk* __copy_list_unk(ShopIdentifyEntry_unk* first, ShopIdentifyEntry_unk* const& last,
                                                     ShopIdentifyEntry_unk* result) {
    return __vec_copy_unk(first, last, result);
}
template <>
ShopIdentifyEntry_unk* vector<ShopIdentifyEntry_unk>::__insert_one_unk(ShopIdentifyEntry_unk* pos,
                                                                              const ShopIdentifyEntry_unk& x,
                                                                              const bool& flag) {
    typedef ShopIdentifyEntry_unk T;
    if (this->mSize < this->mCap || __expand_list_unk(*this, 1)) {
        T* last = this->mData + this->mSize;
        const T* px = &x;
        if (pos <= px && px < last) {
            px++;
        }
        this->mSize++;
        __vec_copy_backward_unk(pos, last, last + 1);
        *pos = *px;
    } else {
        T* old = this->mData;
        size_type idx = pos - old;
        size_type cap = __grow_cap_unk(1);
        this->mData = __vec_alloc_sel_unk<T>::alloc(cap);
        this->mCap = cap;
        this->mData[idx] = x;
        if (old != 0) {
            T* dst = __vec_copy_unk(old, old + idx, this->mData);
            __copy_list_unk(old + idx, old + this->mSize, dst + 1);
            ::operator delete(old);
        }
        this->mSize++;
        pos = this->mData + idx;
    }
    return pos;
}
} // namespace std

// inferred: instantiated here (the linker drops the copy): the two literals of do_replace end the string pool of the
// original (0x80761C6B)
template std::string& std::string::do_replace(std::string::size_type pos, std::string::size_type n1, const char* j1,
                                              const char* j2, std::random_access_iterator_tag tag);
