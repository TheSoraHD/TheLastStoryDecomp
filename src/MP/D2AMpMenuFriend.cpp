#include "game/GameConfig_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "atn/net/Manager.h"
#include "MP/Manager2.h"
#include "MP/D2AMpMenu_unk.h"
#include "MP/D2ACommonDialog.h"
#include "game/MenuCommonTask.h"
#include "std/vector.h"
#include "game/Input_unk.h"
#include "MP/SaveLoad.h"
#include "MP/D2AMpMenuFriend.h"

extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)


extern "C" GameConfig_unk* lbl_8087F0A8;

extern "C" void fn_804A436C(int* cursor, int count, int arg2, int wrap, int sound);
extern "C" void fn_804A4738(MP::MpD2A_unk* bar, int top, int count, int visible); // inferred: scroll bar
extern "C" void itow(int value, wchar_t* buf, int radix);
extern "C" void fn_800D2338(atn::Task* task);                    // inferred: removes the task

static inline void* GetPad_unk() { return lbl_8087EF70; }
static inline void SetPaneValue3_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}

namespace MP {


D2AMpMenuFriend* D2AMpMenuFriend::sInstance;

D2AMpMenuFriend* D2AMpMenuFriend::fn_804B6988(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) D2AMpMenuFriend(parent);
    }
    return sInstance;
}

D2AMpMenuFriend::D2AMpMenuFriend(atn::Task* parent)
    : atn::Task(parent), m248(0), m2BC(0), m2C0(0), m2C8(0), m2D4(0), m2D8(0), m2DC(0), m2E0(0), m318(-1),
      m31C(0) {
    m2CC[0] = -1;
    m2CC[1] = -1;
    m24C = fn_801F3FF8(this, "/data/d2anime/online_friendlist_logo.d2a", 0);
    Add_unk(m24C);
    m250 = fn_801F3FF8(this, "/data/d2anime/online_friendlist_base.d2a", 0);
    Add_unk(m250);
    m254 = fn_801F3FF8(this, "/data/d2anime/online_friendlist_list.d2a", 0);
    Add_unk(m254);
    for (int i = 0; i < 10; i++) {
        m258[i] = fn_801F3FF8(this, "/data/d2anime/online_friendlist_list.d2a", 0);
        Add_unk(m258[i]);
    }
    m280 = fn_801F3FF8(this, "/data/d2anime/online_friendlist_input_base.d2a", 0);
    Add_unk(m280);
    m284 = fn_801F3FF8(this, "/data/d2anime/online_friendlist_input2.d2a", 0);
    Add_unk(m284);
    for (int i = 0; i < 12; i++) {
        m288[i] = fn_801F3FF8(this, "/data/d2anime/online_friendlist_input1.d2a", 0);
        Add_unk(m288[i]);
        m2E8[i] = 0;
    }
    m2B8 = fn_801F3FF8(this, "/data/d2anime/scroll_bar.d2a", 0);
    Add_unk(m2B8);
    SetAll_unk(1);
}

D2AMpMenuFriend::~D2AMpMenuFriend() {
    mTasks.clear();
    if (sInstance != 0) {
        sInstance = 0;
    }
}

int D2AMpMenuFriend::vf0C() {
    if (fn_800D3FA4() != 0) {
        SetAll_unk(0);
        m2B8->mFlags |= 4;
        fn_804B6F08(1);
        if (lbl_8087F628->mState >= 8) {
            SetTaskText_unk(m250, "string0001(1)", L"");
            SetPaneText_unk(&m250->mData.m10, "string0002(1)", L"");
        }
        return 1;
    }
    return 0;
}

// inferred: name of a friend for the deletion message (name invented; the two reads of the id and the
// list come out in the registers of the original only through this inline)
static inline const wchar_t* FriendName_unk(MpFriendList_unk* list, MpFriendIds_unk& ids, int index) {
    if (list->fn_8050F868(ids[index]) != 0) {
        const wchar_t* str = list->fn_8050F724(ids[index]);
        return str[0] == 0 ? lbl_8087F86C->Get_unk(0x122) : str;
    }
    return lbl_8087F86C->Get_unk(0x120);
}
void D2AMpMenuFriend::fn_804B6F08(int state) {
    if (m2BC != state && state >= 0) {
        int cursor = m2E0;
        m2C0 = m2BC;
        m2E0 = 0;
        m2BC = state;
        fn_804B76F4();
        switch (m2BC) {
        case 1:
            vf1C();
            Rebuild_unk();
            fn_804B9014();
            if (lbl_8087F628->mFriendList.mFriendKey == 0 && m2C0 != 4) {
                D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
                D2ACommonDialog::sInstance->fn_804ACD10();
                D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xF7));
            }
            if (lbl_8087F628->mState >= 8) {
                SetPaneValue2_unk(&m250->mData.m10, "col0068", 1, 153.0f);
                SetPaneValue2_unk(&m250->mData.m10, "col0068", 2, 153.0f);
                SetPaneValue2_unk(&m250->mData.m10, "col0068", 3, 153.0f);
            }
            Play_unk(m24C, 0, 1.0f);
            Play_unk(m250, 0, 1.0f);
            Play_unk(m254, 0, 1.0f);
            for (int i = 0; i < 10; i++) {
                Play_unk(m258[i], 0, 1.0f);
            }
            break;
        case 2:
            m2E0 = cursor;
            Play_unk(m2B8, 0, 1.0f);
            break;
        case 3: {
            m248 = 0;
            D2ACommonDialog::sInstance->fn_804AC96C(0, 1.0f, 1, 0);
            D2ACommonDialog::sInstance->fn_804ACD10();
            D2ACommonDialog::sInstance->mFlags |= 4;
            m2E0 = cursor;
            m318 = cursor;
            wchar_t text[0x100] = {0};
            int index = m318 + m2C8 - 1;
            const wchar_t* name = FriendName_unk(&lbl_8087F628->mFriendList, mIds, index);
            fn_800DD3FC(text, lbl_8087F86C->Get_unk(0xEE), name);
            D2ACommonDialog::sInstance->fn_804AD000(text, 0);
            break;
        }
        case 4:
            m248 = 0;
            m2E4 = 0;
            m2CC[0] = -1;
            m2CC[1] = -1;
            SetPaneValue2_unk(&m284->mData.m10, "col0002(1)", 0, 0.0f);
            SetPaneValue2_unk(&m284->mData.m10, "col0001(1)", 0, 0.0f);
            Play_unk(m24C, 0, 1.0f);
            Play_unk(m280, 0, 1.0f);
            Play_unk(m284, 0, 1.0f);
            for (int i = 0; i < 12; i++) {
                Play_unk(m288[i], 0, 1.0f);
                m2E8[i] = 0;
            }
            Stop_unk(m2B8);
            fn_804B9960();
            break;
        case 5:
            fn_804B9694();
            m320 = 10;
            vf20();
            break;
        }
    }
}

void D2AMpMenuFriend::vf1C() {}

void D2AMpMenuFriend::vf20() {}

void D2AMpMenuFriend::fn_804B76F4() {
    switch (m2C0) {
    case 2:
        if (m2BC != 3) {
            Play_unk(m24C, 0, -1.0f);
            Play_unk(m250, 0, -1.0f);
            Play_unk(m254, 0, -1.0f);
            for (int i = 0; i < 10; i++) {
                Play_unk(m258[i], 0, -1.0f);
            }
        }
        break;
    case 3:
        D2ACommonDialog::sInstance->fn_804ACAF8();
        D2ACommonDialog::sInstance->fn_804ACDBC();
        break;
    case 4:
        m2E4 = 0;
        Play_unk(m24C, 0, -1.0f);
        Play_unk(m280, 0, -1.0f);
        Play_unk(m284, 0, -1.0f);
        for (int i = 0; i < 12; i++) {
            Play_unk(m288[i], 0, -1.0f);
            m2E8[i] = 0;
        }
        break;
    }
}

void D2AMpMenuFriend::vf10() {
    if (m2D4 != 0) {
        m2D4 = 0;
        return;
    }
    switch (m2BC) {
    case 1:
        fn_804B6F08(2);
        m254->mSpeed = 0.0f;
        fn_804B9694();
        m254->mFrame = 10.0f;
        break;
    case 2:
        fn_804B79F4();
        break;
    case 3:
        fn_804B7F88();
        break;
    case 4:
        fn_804B83F4();
        break;
    case 5:
        if (m250->mFrame <= 0.0f) {
            fn_804B6F08(6);
        }
        break;
    }
}

void D2AMpMenuFriend::UpdateScrollBar_unk() {
    MpRect_unk rect;
    MpRect_unk pos = GetPaneRect_unk(m250, "sb_null_0001");
    rect.x = pos.x;
    rect.y = pos.y;
    rect.w = pos.w;
    rect.z = pos.z;
    rect.h = 1.0f;
    m2B8->fn_801F4728("basePos", &rect);
    atn::D2A_Layout_unk* layout = &m2B8->mData.m10;
    SetPaneValue3_unk(layout, "s_hightMax", 197.0f);
}

// inferred: no free slot in the friend list
static inline bool IsListFull_unk() {
    return lbl_8087F628->mFriendList.fn_8050F404() == -1;
}

void D2AMpMenuFriend::fn_804B79F4() {
    if (m31C > 0) {
        m31C--;
    } else {
        lbl_8087F610->fn_804DC858();
        fn_804B9014();
        m31C = 150;
    }
    if (D2ACommonDialog::sInstance->m4C != 0) {
        if (D2ACommonDialog::sInstance->fn_804AC734() != 0) {
            D2ACommonDialog::sInstance->fn_804ACAF8();
            D2ACommonDialog::sInstance->fn_804ACDBC();
        }
        return;
    }
    fn_804B9694();
    int cursor = m2E0;
    int top = m2C8;
    int decide = Decide_unk(&m2E0, 0);
    void* pad = GetPad_unk();
    if (fn_800A55AC(pad, 0, 0x1A) != 0 || fn_800A55AC(pad, 0, 0) != 0) {
        m2E0--;
        if (m2C8 != 0) {
            if (m2E0 < 1) {
                m2E0 = 1;
                m2C8--;
                fn_804B9014();
            }
        } else if (m2E0 < 0) {
            m2E0 = 0;
        }
    }
    if (fn_800A55AC(pad, 0, 0x17) != 0 || fn_800A55AC(pad, 0, 2) != 0) {
        if (m2E0 > 0) {
            int t = m2C8;
            int n = t - 10;
            n = n > 0 ? n : 0;
            m2C8 = n;
            if (n != t) {
                int c = m2E0 - 10 - (t - n);
                m2E0 = c > 1 ? c : 1;
            } else {
                m2E0 = 1;
            }
            fn_804B9014();
        }
    } else if (fn_800A55AC(pad, 0, 0x19) != 0 || fn_800A55AC(pad, 0, 1) != 0) {
        int c = ++m2E0;
        if (c > 10) {
            int t = m2C8;
            if (t + c < mIds.size() + 1) {
                m2C8 = t + 1;
                fn_804B9014();
            }
            m2E0 = 10;
        } else if (c >= mIds.size()) {
            m2E0 = mIds.size();
        }
    }
    if (fn_800A55AC(pad, 0, 0x18) != 0 || fn_800A55AC(pad, 0, 3) != 0) {
        if (m2E0 > 0) {
            if (m2C8 >= (int)(mIds.size() - 10)) {
                m2E0 = mIds.size() < 10 ? mIds.size() : 10;
            }
            if (mIds.size() > 10) {
                int t = m2C8;
                unsigned int n = mIds.size() - 10;
                if (t + 10 < n) {
                    n = t + 10;
                }
                m2C8 = n;
                if ((int)n != t) {
                    int c = m2E0 + 10 - (n - t);
                    m2E0 = c < 10 ? c : 10;
                } else {
                    m2E0 = 10;
                }
            }
            fn_804B9014();
        }
    }
    if (m2E0 != cursor || top != m2C8) {
        fn_80117228(3);
    }
    if (decide == 1) {
        if (m2E0 == 0) {
            if (lbl_8087F628->mState >= 8) {
                D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
                D2ACommonDialog::sInstance->fn_804ACD10();
                D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xF6));
            } else if (IsListFull_unk()) {
                D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
                D2ACommonDialog::sInstance->fn_804ACD10();
                D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xEA));
            } else {
                fn_804B6F08(4);
            }
        }
    } else if (decide == 2) {
        fn_804B6F08(5);
    }
    if ((&lbl_8087F0A8->mInput)->fn_801231D0(0x34) != 0 && m2E0 != 0 && lbl_8087F628->mState < 8) {
        fn_80117228(1);
        fn_804B6F08(3);
    }
    // inferred: same as UpdateScrollBar_unk written out (with a reference to the rect, the stack slots of the original)
    MpRect_unk rect;
    const MpRect_unk& pos = GetPaneRect_unk(m250, "sb_null_0001");
    rect.x = pos.x;
    rect.y = pos.y;
    rect.w = pos.w;
    rect.z = pos.z;
    rect.h = 1.0f;
    m2B8->fn_801F4728("basePos", &rect);
    atn::D2A_Layout_unk* layout = &m2B8->mData.m10;
    SetPaneValue3_unk(layout, "s_hightMax", 197.0f);
}

void D2AMpMenuFriend::fn_804B7F88() {
    if (m248 == 0) {
        if (D2ACommonDialog::sInstance->m4C != 0) {
            if (D2ACommonDialog::sInstance->fn_804AC79C() != 0) {
                if (fn_804B9B68(m48) == 1) {
                    m248 = 1;
                } else {
                    fn_804B6F08(2);
                }
                Rebuild_unk();
                if (m2C8 > 0 && m2C8 + 10 >= mIds.size()) {
                    unsigned int n = mIds.size() - 10;
                    m2C8 = n > 0 ? n : 0;
                }
                fn_804B9014();
                fn_804A4738(m2B8, m2C8, mIds.size(), 10);
                if (mIds.size() == 0) {
                    m2E0 = 0;
                } else if (m2E0 > mIds.size()) {
                    m2E0 = mIds.size();
                }
            } else if (D2ACommonDialog::sInstance->fn_804AC7EC() != 0) {
                fn_804B6F08(2);
                m2E0 = m318;
                m318 = -1;
            }
        }
    } else if (m48[0] == 0 || lbl_8087F610->mSaveLoad == 0 || lbl_8087F610->mSaveLoad->fn_80502848() == 0) {
        fn_80117228(12);
        fn_804B6F08(2);
        if (m48[0] != 0) {
            D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
            D2ACommonDialog::sInstance->fn_804ACD10();
            D2ACommonDialog::sInstance->fn_804AD1EC(m48);
        }
        m248 = 0;
    }
}

// inferred: error code of the friend list
struct FriendError_unk {
    int mCode;
    const int& Get_unk() const { return mCode; }
};

void D2AMpMenuFriend::fn_804B83F4() {
    if (D2ACommonDialog::sInstance->m4C != 0) {
        if (D2ACommonDialog::sInstance->fn_804AC734() != 0) {
            D2ACommonDialog::sInstance->fn_804ACAF8();
            D2ACommonDialog::sInstance->fn_804ACDBC();
            if (lbl_8087F628->mFriendList.mA04 == 0) {
                fn_804B6F08(1);
            }
        }
        return;
    }
    if (m248 == 0) {
        void* pad = GetPad_unk();
        int cursor = m2E4;
        if (fn_800A55AC(pad, 0, 0x1A) != 0 || fn_800A55AC(pad, 0, 0) != 0) {
            m2E8[m2E4]++;
            if (m2E8[m2E4] > 9) {
                m2E8[m2E4] = 0;
            }
            m2CC[0] = 0;
            fn_80117228(3);
        } else if (fn_800A55AC(pad, 0, 0x19) != 0 || fn_800A55AC(pad, 0, 1) != 0) {
            m2E8[m2E4]--;
            if (m2E8[m2E4] < 0) {
                m2E8[m2E4] = 9;
            }
            m2CC[1] = 0;
            fn_80117228(3);
        } else if (fn_800A55AC(pad, 0, 0x17) != 0 || fn_800A55AC(pad, 0, 2) != 0) {
            if (--cursor < 0) {
                cursor = 11;
            }
        } else if (fn_800A55AC(pad, 0, 0x18) != 0 || fn_800A55AC(pad, 0, 3) != 0) {
            if (++cursor >= 12) {
                cursor = 0;
            }
        }
        if (cursor != m2E4) {
            fn_80117228(3);
            m2E4 = cursor;
        }
        if (fn_800A555C(pad, 0, 4) != 0) {
            unsigned long long code = 0;
            for (int i = 0; i < 12; i++) {
                code = code * 10 + m2E8[i];
            }
            lbl_8087F628->mFriendList.fn_8050EBC8(code, 0);
            MpFriendList_unk* list = &lbl_8087F628->mFriendList;
            FriendError_unk error;
            error.mCode = list->mA04;
            if (error.Get_unk() == 0) {
                list->fn_8050EAE8();
                fn_804F7EF0(&lbl_8087F628->mFriendList, 0x9F0);
                m248 = 1;
                fn_804B9694();
                fn_80117228(1);
            } else {
                D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
                D2ACommonDialog::sInstance->fn_804ACD10();
                if (error.Get_unk() == 3) {
                    D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xEC));
                    fn_80117228(11);
                } else if (error.Get_unk() == 1) {
                    D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xED));
                    fn_80117228(11);
                } else if (error.Get_unk() == 2) {
                    D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xF5));
                    fn_80117228(11);
                }
            }
        } else if (fn_800A555C(pad, 0, 5) != 0) {
            for (int i = 0; i < 12; i++) {
                m2E8[i] = 0;
            }
            fn_80117228(2);
            fn_804B6F08(1);
        }
        fn_804B9960();
    } else if (lbl_8087F610->mSaveLoad == 0 || lbl_8087F610->mSaveLoad->fn_80502848() == 0) {
        D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 1);
        D2ACommonDialog::sInstance->fn_804ACD10();
        D2ACommonDialog::sInstance->fn_804AD1EC(lbl_8087F86C->Get_unk(0xEB));
        fn_80117228(12);
        m248 = 0;
    }
    for (int i = 0; i < 2; i++) {
        if (m2CC[i] != -1) {
            int c;
            if (m2CC[i] <= 5) {
                c = m2CC[i] * 0x33;
            } else {
                c = 0xFF - (m2CC[i] - 5) * 0x33;
            }
            float value = c;
            if (i == 0) {
                SetPaneValue2_unk(&m284->mData.m10, "col0002(1)", 0, value);
            } else if (i == 1) {
                SetPaneValue2_unk(&m284->mData.m10, "col0001(1)", 0, value);
            }
            if (++m2CC[i] > 10) {
                m2CC[i] = -1;
            }
        }
    }
}

void D2AMpMenuFriend::vf14() {
    for (unsigned int i = 0; i < mTasks.size(); i++) {
        mTasks[i]->mFlags |= 4;
    }
    switch (m2BC) {
    case 1:
    case 2:
        fn_804B8C54();
        break;
    case 3:
        fn_804B8C54();
        D2ACommonDialog::sInstance->mFlags &= ~4;
        break;
    case 4:
        m24C->mFlags &= ~4;
        m280->mFlags &= ~4;
        for (int i = 0; i < 12; i++) {
            m288[i]->mFlags &= ~4;
        }
        if (D2ACommonDialog::sInstance->m4C == 0) {
            m284->mFlags &= ~4;
        }
        break;
    case 5:
    case 6:
        vf20();
        fn_804B8E14();
        break;
    }
}

void D2AMpMenuFriend::fn_804B8C54() {
    if (MenuCommonTask::sInstance != 0) {
        if (D2ACommonDialog::sInstance->m4C == 0) {
            char name[0x40];
            sprintf(name, "cursor_%04d", m2E0 + 1);
            MpRect_unk rect = GetPaneRect_unk(m250, name);
            (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &rect, 0);
        }
        m24C->mFlags &= ~4;
        m250->mFlags &= ~4;
        m254->mFlags &= ~4;
        for (int i = 0; i < 10; i++) {
            m258[i]->mFlags &= ~4;
        }
        m2B8->mFlags &= ~4;
        SetPaneValue2_unk(&m250->mData.m10, "col0005", 0, 128.0f);
        fn_804A4738(m2B8, m2C8, mIds.size(), 10);
    }
}

void D2AMpMenuFriend::fn_804B8E14() {
    m24C->mFlags &= ~4;
    m250->mFlags &= ~4;
    m254->mFlags &= ~4;
    for (int i = 0; i < 10; i++) {
        m258[i]->mFlags &= ~4;
    }
    SetPaneValue2_unk(&m250->mData.m10, "col0005", 0, 128.0f);
    m320--;
    for (int i = 0; i < 10; i++) {
        int frame = m258[i]->mFrame;
        if (frame == 12) {
            frame = 10;
        }
        if (frame > m320 && frame > 0) {
            m258[i]->mFrame = frame - 1;
        }
    }
}

// inferred: layout of a menu task through two accessors, as the original takes it in some calls (names invented)
static inline atn::D2A_Layout_unk* LayoutOfData_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(MpD2A_unk* task) {
    return LayoutOfData_unk(&task->mData);
}

// inferred: friend list of the network manager, own friend key, and name of a friend or the text of an empty
// name (names invented)
static inline MpFriendList_unk* FriendListOf_unk(atn::net::Manager* m) {
    return &m->mFriendList;
}
static inline unsigned long long FriendKeyOf_unk(const MpFriendList_unk* list) {
    return list->mFriendKey;
}
static inline const wchar_t* FriendName_unk(const wchar_t* name) {
    if (name[0] == 0) {
        return lbl_8087F86C->Get_unk(0x122);
    }
    return name;
}
void D2AMpMenuFriend::fn_804B9014() {
    char name[0x40] = {0};
    int nulls[10] = {12, 20, 25, 30, 35, 40, 45, 50, 55, 61};
    MpRect_unk rect;
    MpFriendList_unk* list = FriendListOf_unk(lbl_8087F628);
    rect = GetPaneRect_unk(m250, "basePoint");
    m254->fn_801F4728("pos0030(1)", &rect);
    SetPaneText_unk(LayoutOf_unk(m254), "string0028(1)", list->mName);
    unsigned long long code = FriendKeyOf_unk(list);
    if (code != 0) {
        m254->SetNumber_unk("code_first", code % 10000, -4);
        m254->SetNumber_unk("code_second", (code / 10000) % 10000, -4);
        m254->SetNumber_unk("code_third", (code / 10000 / 10000) % 10000, -4);
        SetPaneValue3_unk(LayoutOf_unk(m254), "showError", 0.0f);
    } else {
        SetPaneValue3_unk(LayoutOf_unk(m254), "showError", 1.0f);
    }
    SetPaneText_unk(LayoutOf_unk(m254), "string0027(1)",
                    lbl_8087F610->mStateVar.mValue == 7 ? lbl_8087F86C->Get_unk(0x11B) : lbl_8087F86C->Get_unk(0x11F));
    for (int i = 0; i < 10; i++) {
        unsigned int index = i + m2C8;
        sprintf(name, "null_00%02d(1)", nulls[i]);
        rect = GetPaneRect_unk(m250, name);
        (m258[i])->fn_801F4728("pos0030(1)", &rect);
        if (index < mIds.size()) {
            unsigned long long fc = list->fn_8050F764(mIds[index]);
            if (list->fn_8050F868(mIds[index]) == 0) {
                SetPaneText_unk(LayoutOf_unk(m258[i]), "string0028(1)", lbl_8087F86C->Get_unk(0x120));
            } else {
                const wchar_t* str = list->fn_8050F724(mIds[index]);
                SetPaneText_unk(LayoutOf_unk(m258[i]), "string0028(1)", FriendName_unk(str));
            }
            SetPaneValue3_unk(LayoutOf_unk(m258[i]), "showList", 1.0f);
            m258[i]->SetNumber_unk("code_first", fc % 10000, -4);
            m258[i]->SetNumber_unk("code_second", (fc / 10000) % 10000, -4);
            m258[i]->SetNumber_unk("code_third", (fc / 10000 / 10000) % 10000, -4);
            SetPaneValue3_unk(LayoutOf_unk(m258[i]), "showError", 0.0f);
            if (lbl_8087F628->mState >= 8) {
                SetPaneText_unk(LayoutOf_unk(m258[i]), "string0027(1)", lbl_8087F86C->Get_unk(fn_804B988C(mIds[index])));
            } else {
                SetPaneText_unk(LayoutOf_unk(m258[i]), "string0027(1)", L"");
            }
        } else {
            SetPaneValue3_unk(LayoutOf_unk(m258[i]), "showList", 0.0f);
            SetPaneText_unk(LayoutOf_unk(m258[i]), "code_first", L"");
            SetPaneText_unk(LayoutOf_unk(m258[i]), "code_second", L"");
            SetPaneText_unk(LayoutOf_unk(m258[i]), "code_third", L"");
            SetPaneText_unk(LayoutOf_unk(m258[i]), "string0028(1)", L"");
            SetPaneText_unk(LayoutOf_unk(m258[i]), "string0027(1)", L"");
            m258[i]->mSpeed = 0.0f;
            m258[i]->mFrame = 0.0f;
        }
    }
}

void D2AMpMenuFriend::fn_804B9694() {
    char name[0x40] = {0};
    MpFriendList_unk* list = &lbl_8087F628->mFriendList;
    for (int i = 0; i < 10; i++) {
        unsigned int index = i + m2C8;
        if (index >= mIds.size()) {
            break;
        }
        list->fn_8050F7D8(mIds[index]);
        int msg = fn_804B988C(mIds[index]);
        Play_unk(m258[i], 1, 0.0f);
        if (lbl_8087F628->mState >= 8) {
            SetPaneText_unk(LayoutOf_unk(m258[i]), "string0027(1)", lbl_8087F86C->Get_unk(msg));
        } else {
            SetPaneText_unk(LayoutOf_unk(m258[i]), "string0027(1)", L"");
        }
        if (msg == 0x11B) {
            m258[i]->mFrame = 3.0f;
        } else if (msg == 0x11C) {
            m258[i]->mFrame = 12.0f;
        } else {
            m258[i]->mFrame = 10.0f;
        }
    }
}

// inferred: the original calls this function instead of inlining it; the empty statements (release
// asserts) put it over the auto-inline threshold
int D2AMpMenuFriend::fn_804B988C(int id) {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    MpFriendList_unk* list = &lbl_8087F628->mFriendList;
    int state = list->fn_8050F7D8(id);
    if (state == 0) {
        return 0x11B;
    }
    if (list->fn_8050F8A0(id) != 0) {
        return 0x11B;
    }
    if (state == 4 || lbl_8087F610->fn_804DCA4C(id, 1) != 0 || lbl_8087F610->fn_804DCA4C(id, 0) != 0 ||
        lbl_8087F610->fn_804DCA4C(id, 2) != 0) {
        return 0x11C;
    }
    return 0x121;
}

void D2AMpMenuFriend::fn_804B9960() {
    char name[0x40] = {0};
    wchar_t text[0x40] = {0};
    MpRect_unk rect;
    int nulls[12] = {3, 13, 18, 23, 28, 33, 38, 43, 48, 53, 58, 65};
    for (int i = 0; i < 12; i++) {
        sprintf(name, "null_00%02d(1)", nulls[i]);
        rect = GetPaneRect_unk(m280, name);
        (m288[i])->fn_801F4728("pos0003(1)", &rect);
        itow(m2E8[i], text, 10);
        SetPaneText_unk(&m288[i]->mData.m10, "num", text);
        if (i == m2E4) {
            m284->fn_801F4728("pos0003(1)", &rect);
            SetPaneText_unk(&m284->mData.m10, "num", text);
        }
    }
}

unsigned int D2AMpMenuFriend::fn_804B9B68(wchar_t* text) {
    text[0] = 0;
    if (mIds.size() == 0) {
        return 0;
    }
    if (m318 == -1) {
        return 0;
    }
    unsigned int index = m318 + m2C8 - 1;
    if (mIds.size() < index) {
        return 0;
    }
    const wchar_t* name;
    MpFriendList_unk* list = &lbl_8087F628->mFriendList;
    unsigned long long code = list->fn_8050F764(mIds[index]);
    if (list->fn_8050F868(mIds[index]) != 0) {
        const wchar_t* str = list->fn_8050F724(mIds[index]);
        name = str[0] == 0 ? lbl_8087F86C->Get_unk(0x122) : str;
    } else {
        name = lbl_8087F86C->Get_unk(0x120);
    }
    int removed = list->fn_8050EF14(mIds[index], 0);
    list->fn_8050EAE8();
    fn_804F7EF0(list, 0x9F0);
    {
        std::basic_string<wchar_t> str = fn_8050F470(code);
        const wchar_t* codeText = str.data();
        if (removed != 0) {
            fn_800DD3FC(text, lbl_8087F86C->Get_unk(0xEF), codeText, name);
        } else {
            fn_800DD3FC(text, lbl_8087F86C->Get_unk(0xF0), codeText, name);
        }
    }
    m318 = -1;
    return 1;
}

void D2AMpMenuFriend::fn_804B9D40() {
    fn_800D2338(this);
}

} // namespace MP
