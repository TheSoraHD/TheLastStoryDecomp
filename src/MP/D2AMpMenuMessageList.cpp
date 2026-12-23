#include "game/GameConfig_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "MP/D2AMpMenu_unk.h"
#include "atn/net/Manager.h"
#include "game/SetConfig.h"
#include "game/Input_unk.h"
#include "atn/DrawHelper.h"

#include "MP/MpMessage_unk.h"
#include "MP/Manager2.h"
#include "MP/D2AMpMenuMessageList.h"
#include "MP/D2AMpMenuLobby.h"

extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)

extern "C" int DWC_GetNumConnectionHost();
extern "C" void fn_800D2338(atn::Task* task); // inferred: removes the task
extern "C" int fn_806A8E70();


extern "C" GameConfig_unk* lbl_8087F0A8;
class GameTask;
extern "C" GameTask* lbl_8087F430;

// inferred: debug text drawing

static inline bool IsRepeated_unk(int button) {
    return lbl_8087EF70 != 0 ? fn_800A55AC(lbl_8087EF70, 0, button) : 0;
}
static inline int IsTriggered_unk(int button) {
    return lbl_8087EF70 != 0 ? fn_800A555C(lbl_8087EF70, 0, button) : 0;
}

namespace MP {


// inferred: const (the store of the __sinit is scheduled after the reload of the return address)
static const unsigned int sCustomData = fn_800DC6B4("CustomData");
D2AMpMenuMessageList* D2AMpMenuMessageList::sInstance;
int D2AMpMenuMessageList::sPage;

D2AMpMenuMessageList* D2AMpMenuMessageList::fn_804C2FF8(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) D2AMpMenuMessageList(parent);
    }
    return sInstance;
}

D2AMpMenuMessageList::D2AMpMenuMessageList(atn::Task* parent)
    : atn::Task(parent), m94(0), m98(0), mA0(0), mA4(0), mA8(0), mAC(0), mB0(0.0f) {
    m48 = fn_801F3FF8(this, "/data/d2anime/online_message_base2.d2a", 0);
    Add_unk(m48);
    m4C = fn_801F3FF8(this, "/data/d2anime/camp_cursor.d2a", 0);
    Add_unk(m4C);
    SetAll_unk(1);
}

D2AMpMenuMessageList::~D2AMpMenuMessageList() {
    m48 = 0;
    mTasks.clear();
    if (sInstance != 0) {
        sInstance = 0;
    }
}

// inferred: the texts of the button marks (body of fn_804C38C0, inlined in the open state)
static inline void ShowTexts_unk(D2AMpMenuMessageList* list, int show) {
    if (SetConfig::sInstance->mControl.mInTacviewType == 0) {
        SetPaneText_unk(&list->m48->mData.m10, "controllerType", show != 0 ? L"$Bu" : L"");
    } else {
        SetPaneText_unk(&list->m48->mData.m10, "controllerType", show != 0 ? L"$Bd" : L"");
    }
    SetPaneText_unk(&list->m48->mData.m10, "string0017(1)", show != 0 ? L"$Br" : L"");
    SetPaneText_unk(&list->m48->mData.m10, "string0030(1)", show != 0 ? L"$Bl" : L"");
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x136) : L"";
        const char* name = "string0031(1)";
        atn::D2A_Layout_unk* layout = &list->m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x137) : L"";
        const char* name = "string0032(1)";
        atn::D2A_Layout_unk* layout = &list->m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x138) : L"";
        const char* name = "string0033(1)";
        atn::D2A_Layout_unk* layout = &list->m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x138) : L"";
        const char* name = "string0034(1)";
        atn::D2A_Layout_unk* layout = &list->m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
}
// inferred: changes the state (one inline level above fn_804C35F0 in the original)
static inline void ChangeState_unk(D2AMpMenuMessageList* list, int state) {
    list->fn_804C35F0(state);
}
int D2AMpMenuMessageList::vf0C() {
    if (fn_800D3FA4() != 0) {
        SetAll_unk(0);
        for (MpD2A_unk** it = &mTasks[0]; it != &mTasks[mTasks.size()]; it++) {
            if (*it != 0) {
                (*it)->mFlags |= 4;
            }
        }
        for (MpD2A_unk** it = &mTasks[0]; it != &mTasks[mTasks.size()]; it++) {
            if (*it != 0) {
                (*it)->mFrame = 0.0f;
            }
        }
        for (MpD2A_unk** it = &mTasks[0]; it != &mTasks[mTasks.size()]; it++) {
            if (*it != 0) {
                (*it)->mSpeed = 1.0f;
            }
        }
        m4C->mRepeat = 1;
        ChangeState_unk(this, 4);
        return 1;
    }
    return 0;
}

// inferred: texts of the open state
static inline void Open_unk(D2AMpMenuMessageList* list) {
    ShowTexts_unk(list, 1);
}
void D2AMpMenuMessageList::fn_804C35F0(int state) {
    if (m94 != state && state >= 0) {
        int prev = m94;
        m98 = prev;
        m94 = state;
        if (prev == 2) {
            Play_unk(m48, 0, -1.0f);
        }
        switch (m94) {
        case 1:
            vf1C();
            Play_unk(m48, 0, 1.0f);
            Open_unk(this);
            mB0 = 0.0f;
            break;
        case 3:
            vf20();
            break;
        }
    }
}

void D2AMpMenuMessageList::vf1C() {}

void D2AMpMenuMessageList::vf20() {}

void D2AMpMenuMessageList::fn_804C38C0(int show) {
    if (SetConfig::sInstance->mControl.mInTacviewType == 0) {
        SetPaneText_unk(&m48->mData.m10, "controllerType", show != 0 ? L"$Bu" : L"");
    } else {
        SetPaneText_unk(&m48->mData.m10, "controllerType", show != 0 ? L"$Bd" : L"");
    }
    SetPaneText_unk(&m48->mData.m10, "string0017(1)", show != 0 ? L"$Br" : L"");
    SetPaneText_unk(&m48->mData.m10, "string0030(1)", show != 0 ? L"$Bl" : L"");
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x136) : L"";
        const char* name = "string0031(1)";
        atn::D2A_Layout_unk* layout = &m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x137) : L"";
        const char* name = "string0032(1)";
        atn::D2A_Layout_unk* layout = &m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x138) : L"";
        const char* name = "string0033(1)";
        atn::D2A_Layout_unk* layout = &m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
    {
        const wchar_t* text = show != 0 ? lbl_8087F86C->Get_unk(0x138) : L"";
        const char* name = "string0034(1)";
        atn::D2A_Layout_unk* layout = &m48->mData.m10;
        layout->fn_801FEE08(fn_800DC6B4(name), text);
    }
}

// NONMATCHING: 99.52% (logica revisada 2026-12-23) - registers
void D2AMpMenuMessageList::vf10() {
    if (mA0 != 0) {
        mA0 = 0;
        return;
    }
    switch (m94) {
    case 1:
        if (D2AMpMenuLobby::sInstance != 0 && D2AMpMenuLobby::sInstance->fn_804C2C14() == 0) {
            D2AMpMenuLobby::sInstance->mD98 = 1;
        }
        if (m48->mFrame >= 10.0f) {
            ChangeState_unk(this, 2);
        }
        break;
    case 2:
        if (D2AMpMenuLobby::sInstance != 0 && D2AMpMenuLobby::sInstance->fn_804C2C14() == 0) {
            D2AMpMenuLobby::sInstance->mD98 = 1;
        }
        fn_804C4530();
        break;
    case 3:
        ChangeState_unk(this, 4);
        break;
    }
}

// NONMATCHING: 88.06% (logica revisada 2026-12-23) - the original materialises the direction conditions as booleans (same open problem
// as CampSaveLoad::fn_8011B3D8)
int D2AMpMenuMessageList::fn_804C4150(int count) {
    int result = 0;
    if (lbl_8087EF70 == 0) {
        return 0;
    }
    int cursor = mAC;
    int page = sPage;
    if (IsRepeated_unk(0) || (lbl_8087F430 == 0 && IsRepeated_unk(0x1A))) {
        if (--mAC < 0) {
            mAC += 10;
        }
        (&lbl_8087F0A8->mInput)->fn_80124BFC(0, 1);
    } else if (IsRepeated_unk(1) || (lbl_8087F430 == 0 && IsRepeated_unk(0x19))) {
        if (++mAC >= 10) {
            mAC -= 10;
        }
        (&lbl_8087F0A8->mInput)->fn_80124BFC(1, 1);
    } else if (IsRepeated_unk(2) || (lbl_8087F430 == 0 && IsRepeated_unk(0x17))) {
        if (--sPage < 0) {
            sPage += 4;
        }
        (&lbl_8087F0A8->mInput)->fn_80124BFC(2, 1);
    } else if (IsRepeated_unk(3) || (lbl_8087F430 == 0 && IsRepeated_unk(0x18))) {
        if (++sPage >= 4) {
            sPage -= 4;
        }
        (&lbl_8087F0A8->mInput)->fn_80124BFC(3, 1);
    }
    if (cursor != mAC || page != sPage) {
        fn_80117228(3);
        mB0 = 0.0f;
    }
    if (IsTriggered_unk(4) != 0) {
        fn_80117228(1);
        (&lbl_8087F0A8->mInput)->fn_80124BFC(4, 1);
        result = 1;
    } else if (IsTriggered_unk(5) != 0) {
        fn_80117228(2);
        (&lbl_8087F0A8->mInput)->fn_80124BFC(5, 1);
        result = 2;
    }
    return result;
}

// NONMATCHING: 99.25% (logica revisada 2026-12-23) - r28/r29 of the texts in the second and later inlined copies of fn_804C35F0 (as vf10)
void D2AMpMenuMessageList::fn_804C4530() {
    atn::net::Manager* data = lbl_8087F628;
    if (data != 0) {
        int count;
        if (data->mC215 == 0) {
            count = data->mFlags.mB12 ? 1 : DWC_GetNumConnectionHost();
        } else {
            count = data->mFlags.mB12 ? 1 : fn_806A8E70();
        }
        if (count > 1 && lbl_8087F610->mStateVar.mValue != 30 && lbl_8087F610->m508 < 90) {
            ChangeState_unk(this, 3);
            return;
        }
    }
    int input = fn_804C4150(10);
    if (lbl_8087EF70 == 0) {
        return;
    }
    if (input == 1 || input == 2) {
        if (input == 1) {
            if (lbl_8087F610->fn_804E82C4(mAC) != 0) {
                ChangeState_unk(this, 3);
            }
        } else {
            ChangeState_unk(this, 3);
        }
    }
    if ((&lbl_8087F0A8->mInput)->fn_801231D0(0x34) != 0) {
        fn_80117228(2);
        ChangeState_unk(this, 3);
    }
}

void D2AMpMenuMessageList::vf14() {
    for (MpD2A_unk** it = &mTasks[0]; it != &mTasks[mTasks.size()]; it++) {
        if (*it != 0) {
            (*it)->mFlags |= 4;
        }
    }
    switch (m94) {
    case 1:
    case 2:
        fn_804C50C0();
        break;
    }
}

// NONMATCHING: 95.54% (logica revisada 2026-12-23) - the original evaluates the float arguments of fn_80061AE4 (pos.x - off, 17.0f,
// -100.0f) before the branch of the text argument; the float registers of scale/width differ
void D2AMpMenuMessageList::fn_804C50C0() {
    float scale = 0.05f;
    float speed = 1.5f;
    float width = 220.0f;
    m48->mFlags &= ~4;
    m48->SetNumber_unk("page", sPage + 1, 0);
    if (m48->mFrame < 2.0f) {
        return;
    }
    char name[0x40];
    sprintf(name, "message_list%02d", mAC + 1);
    MpRect_unk cursor = GetPaneRect_unk(m48, name);
    cursor.w = 2.56f;
    cursor.h = 0.24f;
    cursor.z = -19.0f;
    m4C->fn_801F4728("cursor_pos", &cursor);
    m4C->mFlags &= ~4;
    float scroll;
    if ((mB0 += 1.0f) < 50.0f) {
        scroll = 0.0f;
    } else {
        scroll = (mB0 - 50.0f) * speed;
    }
    MpSaveData_unk* save = &lbl_8087F628->mFriendList.mSave;
    for (int i = 0; i < 10; i++) {
        sprintf(name, "message_list%02d", i + 1);
        MpRect_unk pos = GetPaneRect_unk(m48, name);
        pos.x += 4.0f;
        pos.y += 6.0f;
        MpMessageRef_unk* ref = &save->mMessages[i + sPage * 10];
        MpMessage_unk* msg = lbl_8087F610->Messages_unk().fn_804C54FC(ref->mCategory, ref->mIndex);
        if (msg != 0) {
            const wchar_t* text = msg->mText != 0 ? msg->mText : lbl_808813D0;
            if (text != 0) {
                float off = i == mAC ? scroll : 0.0f;
                float y = pos.y;
                lbl_8087EEB0->fn_80061AE4(msg->mText != 0 ? msg->mText : lbl_808813D0, -1, 1, 1, 0, 1, 0xFF000000, pos.x - off, y, -100.0f, 17.0f, 17.0f, 0.0f, 0.0f, 0.0f, pos.x - width * scale, width, scale);
                if (i == mAC) {
                    float w = fn_8006EF48(lbl_8087EEC8, 17.0f, msg->mText != 0 ? msg->mText : lbl_808813D0, 1, 1, 0.0f);
                    if (scroll > w) {
                        mB0 = 0.0f;
                    }
                }
            }
        }
    }
}
} // namespace MP

namespace MP {

void D2AMpMenuMessageList::fn_804C5638() {
    fn_800D2338(this);
}
} // namespace MP
