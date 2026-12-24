#include "MP/D2AMpMenu_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "MP/D2AMpMenu.h"
#include "MP/D2AMpMenuCockpit.h"
#include "MP/D2AMpMenuResult.h"
#include "MP/D2AMpMenu_unk.h"
#include "atn/TextTable_unk.h"
#include "MP/MpLevel_unk.h"
#include "game/Inventory.h"
#include "atn/DrawHelper.h"
#include "game/GameTask.h"
#include "db/ItemParam_unk.h"
#include "MP/Manager2.h"
#include "game/CharaTask.h"


extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)

#include "db/CharaIdTable_unk.h"

typedef atn::Vector4_unk MpUV_unk; // inferred: texture rectangle
extern "C" ItemParamEntry_unk* fn_80211480(int id);

extern "C" GameTask* lbl_8087F430;



extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
extern "C" void fn_800D2338(atn::Task* task); // inferred: removes the task

#include "MP/MpPoint_unk.h"

namespace MP {



// inferred: const (the store of the __sinit is scheduled after the reload of the return address)
static const unsigned int sCustomData = fn_800DC6B4("CustomData");
D2AMpMenuResult* D2AMpMenuResult::sInstance;

inline void Show_unk(MpD2A_unk* task) {
    task->mFlags &= ~4;
}
D2AMpMenuResult* D2AMpMenuResult::fn_804C566C(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) D2AMpMenuResult(parent);
    }
    return sInstance;
}

D2AMpMenuResult::D2AMpMenuResult(atn::Task* parent)
    : atn::Task(parent), mE4(0), mE8(0), mEC(0), mF0(0), mF4(0), m104(0), m19C(0), m1A0(0) {
    m48 = fn_801F3FF8(this, "/data/d2anime/online_raid_result_base.d2a", 0);
    Add_unk(m48);
    m4C = fn_801F3FF8(this, "/data/d2anime/online_friend_result_base.d2a", 0);
    Add_unk(m4C);
    m50 = fn_801F3FF8(this, "/data/d2anime/online_battlerank_base.d2a", 0);
    Add_unk(m50);
    m54 = fn_801F3FF8(this, "/data/d2anime/online_battlerank2_base.d2a", 0);
    Add_unk(m54);
    m58 = fn_801F3FF8(this, "/data/d2anime/online_connect_base.d2a", 0);
    Add_unk(m58);
    m68 = fn_801F3FF8(this, "/data/d2anime/arena_timeup_xx.d2a", 0);
    Add_unk(m68);
    m6C[0] = fn_801F3FF8(this, "/data/d2anime/arena_win_xx.d2a", 0);
    Add_unk(m6C[0]);
    m6C[1] = fn_801F3FF8(this, "/data/d2anime/arena_lose_xx.d2a", 0);
    Add_unk(m6C[1]);
    m6C[2] = fn_801F3FF8(this, "/data/d2anime/arena_draw_xx.d2a", 0);
    Add_unk(m6C[2]);
    m6C[3] = fn_801F3FF8(this, "/data/d2anime/arena_clear_xx.d2a", 0);
    Add_unk(m6C[3]);
    m6C[4] = fn_801F3FF8(this, "/data/d2anime/arena_failed_xx.d2a", 0);
    Add_unk(m6C[4]);
    mC0 = fn_801F3FF8(this, "/data/d2anime/online_info_check.d2a", 0);
    Add_unk(mC0);
    mC4 = fn_801F3FF8(this, "/data/d2anime/online_item_mark.d2a", 0);
    Add_unk(mC4);
    mC8 = fn_801F3FF8(this, "/data/d2anime/online_rankup_info.d2a", 0);
    Add_unk(mC8);
    for (unsigned int i = 0; i < 3; i++) {
        m5C[i] = fn_801F3FF8(this, "/data/d2anime/online_result.d2a", 0);
        Add_unk(m5C[i]);
        mCC[i] = 0;
        mD8[i] = 1.0f;
    }
    for (int i = 0; i < 8; i++) {
        m80[i] = fn_801F3FF8(this, "/data/d2anime/online_battlerank_list.d2a", 0);
        Add_unk(m80[i]);
        mA0[i] = fn_801F3FF8(this, "/data/d2anime/online_battlerank2_list.d2a", 0);
        Add_unk(mA0[i]);
    }
    SetAll_unk(1);
    D2AMpMenuRankMark::sInstance->fn_804B4770(-1);
}

D2AMpMenuResult::~D2AMpMenuResult() {
    D2AMpMenuRankMark::sInstance->fn_804B4770(-1);
    mTasks.clear();
    if (sInstance != 0) {
        sInstance = 0;
    }
}

int D2AMpMenuResult::vf0C() {
    if (fn_800D3FA4() != 0) {
        SetTaskText_unk(mC0, "desc0", L"");
        SetPaneText_unk(&mC0->mData.m10, "string0001(1)", L"");
        return 1;
    }
    return 0;
}

void D2AMpMenuResult::fn_804C5E1C() {
    SetAll_unk(0);
    fn_804C5E9C(1);
    fn_800D246C(0);
}

// inferred: sets the text of a pane (the layout by reference: it is taken after the text, as in the original)
static inline void SetText2_unk(atn::D2A_Layout_unk* const& layout, const char* name, const wchar_t* text) {
    SetPaneText_unk(layout, name, text);
}
void D2AMpMenuResult::fn_804C5E9C(int state) {
    if (mE4 != state && state >= 0) {
        lbl_8087F610->fn_804EB870();
        mEC = 0;
        mE8 = mE4;
        mE4 = state;
        fn_804C66D0();
        switch (mE4) {
        case 1:
            m1A0 = 210;
            if (lbl_8087F610->m534 != 0) {
                Play_unk(m68, 0, 1.0f);
            } else {
                m1A0 >>= 1;
            }
            break;
        case 2:
            mF0 = lbl_8087F610->m2B80.m04;
            Play_unk(m6C[mF0], 0, 1.0f);
            if ((mF0 == 0 || mF0 == 1 || mF0 == 3) && lbl_8087F430 != 0 && lbl_8087F610->fn_804EB870() != 0 &&
                lbl_8087F610->fn_804EB870()->mRef.mChara != 0) {
                CharaTask* chara = lbl_8087F610->fn_804EB870()->mRef.mChara;
                chara->m54C |= 0x10;
                chara->fn_800D246C(1);
                lbl_8087F430->fn_803729B4(chara);
                m19C = 1;
            }
            D2AMpMenuCockpit::sInstance->fn_804B50C0(3);
            break;
        case 4:
        case 5:
        case 6:
            vf1C();
            D2AMpMenuRankMark::sInstance->fn_804B4678(0, 1.0f, 0);
            D2AMpMenuRankMark::sInstance->fn_804B4700(0);
            if (lbl_8087F610->mMode != 2) {
                Play_unk(m50, 0, 1.0f);
                fn_804C7D7C();
                const wchar_t* text = lbl_8087F86C->Get_unk(0x12B);
                SetText2_unk(&mC0->mData.m10, "string0003(1)", text);
            } else {
                Play_unk(m48, 0, 1.0f);
            }
            for (int i = 0; i < 3; i++) {
                Play_unk(m5C[i], 0, 1.0f);
                mF8[i] = 0;
            }
            Play_unk(mC0, 0, 1.0f);
            fn_800C31F4("SE_UI001_010", 0, -1, 1.0f);
            fn_804C76EC();
            fn_804C7408();
            break;
        case 7: {
            fn_804C822C();
            Play_unk(m54, 0, 1.0f);
            Play_unk(mC4, 0, 1.0f);
            SetText2_unk(&mC0->mData.m10, "string0003(1)", lbl_8087F86C->Get_unk(0x12C));
            if (lbl_8087F610->m2B80.m6AF4 > 0) {
                fn_800C31F4("SE_UI001_011", 0, -1, 1.0f);
                lbl_8087F610->fn_804DA3F4();
            } else {
                fn_800C31F4("SE_UI001_010", 0, -1, 1.0f);
            }
            break;
        }
        case 8:
            Play_unk(mC8, 0, 1.0f);
            D2AMpMenuRankMark::sInstance->fn_804B4700(0);
            fn_800C31F4("SE_UI001_017", 0, -1, 1.0f);
            m1A4 = 150;
            break;
        case 9: {
            Play_unk(m58, 1, 1.0f);
            SetText2_unk(&m58->mData.m10, "cmd01", lbl_8087F86C->Get_unk(0xFD));
            SetText2_unk(&m58->mData.m10, "string0003(1)", lbl_8087F86C->Get_unk(0xFD));
            fn_80117228(10);
            break;
        }
        case 10: {
            Play_unk(m58, 0, 0.0f);
            Play_unk(mC0, 0, 1.0f);
            m58->mFrame = 30.0f;
            SetText2_unk(&m58->mData.m10, "cmd01", lbl_8087F86C->Get_unk(0xFE));
            SetText2_unk(&m58->mData.m10, "string0003(1)", lbl_8087F86C->Get_unk(0xFE));
            fn_80117228(12);
            break;
        }
        case 11:
            vf20();
            Play_unk(m48, 0, -1.0f);
            if (lbl_8087F610->mMode != 2) {
                Play_unk(m50, 0, -1.0f);
                Play_unk(m54, 0, -1.0f);
                Play_unk(mC4, 0, -1.0f);
                for (int i = 0; i < 8; i++) {
                    Play_unk(m80[i], 0, -1.0f);
                    Play_unk(mA0[i], 0, -1.0f);
                }
            }
            for (int i = 0; i < 3; i++) {
                Play_unk(m5C[i], 0, -1.0f);
            }
            break;
        }
    }
}

void D2AMpMenuResult::vf1C() {}

void D2AMpMenuResult::vf20() {}

void D2AMpMenuResult::fn_804C66D0() {
    switch (mE8) {
    case 1:
        Stop_unk(m68);
        break;
    case 4:
    case 7:
        for (int i = 0; i < 3; i++) {
            Stop_unk(m5C[i]);
        }
        D2AMpMenuRankMark::sInstance->fn_804B4770(-1);
        break;
    case 5:
    case 6:
        Stop_unk(m50);
        for (int i = 0; i < 8; i++) {
            Stop_unk(m80[i]);
        }
        D2AMpMenuRankMark::sInstance->fn_804B4770(-1);
        break;
    case 8:
        D2AMpMenuRankMark::sInstance->fn_804B4770(-1);
    case 10:
        Play_unk(mC0, 0, -1.0f);
        break;
    }
}

void D2AMpMenuResult::fn_804C6888(int) {
    SetTaskText_unk(m48, "string0002(1)(1)", L"");
}

// NONMATCHING: 98.26% - loop registers (index/pointer/task) and stack slots of the rect temporaries in
// states 5-7 (tried the index declared first, a task local, the direct call)
// inferred: current frame of an anime
static inline float FrameOf_unk(MpD2A_unk* task) {
    return task->mFrame;
}
// inferred: places the rows of the ranking on the panes of the base
static inline void PlaceRows_unk(D2AMpMenuResult* menu) {
        char name[0x40] = {0};
        MpRect_unk rect;
        menu->fn_804C7408();
        for (int i = 0; i < 8; i++) {
            sprintf(name, "ranking_list%02d", i + 1);
            rect = GetPaneRect_unk(menu->m50, name);
            (menu->m80[i])->fn_801F4728("pos0030(1)(1)(1)", &rect);
        }
}
// inferred: places the rows in the team mode
static inline void PlaceTeamRows_unk(D2AMpMenuResult* menu) {
    PlaceRows_unk(menu);
}
// inferred: places the rows of the rewards
static inline void PlaceItems_unk(D2AMpMenuResult* menu) {
        char name[0x40] = {0};
        MpRect_unk rect;
        menu->fn_804C7408();
        for (int i = 0; i < 8; i++) {
            sprintf(name, "ranking_list%02d", i + 1);
            rect = GetPaneRect_unk(menu->m54, name);
            (menu->mA0[i])->fn_801F4728("pos0030(1)(1)(1)", &rect);
        }
        rect = GetPaneRect_unk(menu->m54, "item_null");
        menu->mC4->fn_801F4728("pos0026(1)", &rect);
}
// inferred: starts a fade of the menu
static inline void StartFade_unk(D2AMpMenu::Work_unk& fade, int mode, int time) {
    fade.m00 = mode;
    fade.m08 = time;
    fade.m04 = 0;
    fade.m0C = 0;
}
void D2AMpMenuResult::vf10() {
    if (m19C != 0 && lbl_8087F430 != 0 && lbl_8087F430->m54E4 != 10) {
        CharaTask* chara = lbl_8087F610->fn_804EB870()->mRef.mChara;
        chara->m54C &= ~0x10;
        chara->fn_800D246C(0);
        m19C = 0;
    }
    if (mF4 != 0) {
        mF4 = 0;
        return;
    }
    switch (mE4) {
    case 1:
        if (--m1A0 <= 0) {
            fn_804C5E9C(2);
        }
        break;
    case 2:
        if (m6C[mF0]->IsEnd_unk() && m19C == 0) {
            int mode = lbl_8087F610->mMode;
            if (mode == 2) {
                fn_804C5E9C(7);
                Play_unk(mC0, 0, 1.0f);
            } else if (mode == 1) {
                fn_804C5E9C(5);
            } else if (mode == 0) {
                fn_804C5E9C(6);
            }
        }
        break;
    case 4:
        fn_804C7408();
        break;
    case 5: {
        PlaceTeamRows_unk(this);
        break;
    }
    case 6: {
        PlaceRows_unk(this);
        break;
    }
    case 7: {
        PlaceItems_unk(this);
        break;
    }
    case 8:
        m1A4--;
        fn_804C7408();
        break;
    case 10:
        fn_804C5E9C(11);
        StartFade_unk(D2AMpMenu::sInstance->m299C, 2, 14);
        break;
    case 11:
        if (FrameOf_unk(mC0) == 0.0f && D2AMpMenu::sInstance->m299C.m04 == D2AMpMenu::sInstance->m299C.m08) {
            fn_804C5E9C(12);
        }
        break;
    }
}

// NONMATCHING: 99.91% - the original loads x (319) before y (42) with the same registers (tried the six
// declaration orders and a precomputed shadow x)
void D2AMpMenuResult::vf14() {
    for (unsigned int i = 0; i < mTasks.size(); i++) {
        mTasks[i]->mFlags |= 4;
    }
    switch (mE4) {
    case 1:
        if (lbl_8087F610->m534 != 0) {
            Show_unk(m68);
        }
        break;
    case 2:
    case 3:
        Show_unk(m6C[mF0]);
        break;
    case 4:
        Show_unk(m5C[0]);
        D2AMpMenuRankMark::sInstance->fn_804B4700(0);
        if (m104 == 0) {
            Show_unk(mC0);
        }
        Show_unk(m48);
        break;
    case 5: {
        Show_unk(m5C[0]);
        D2AMpMenuRankMark::sInstance->fn_804B4700(0);
        if (m104 == 0) {
            Show_unk(mC0);
        }
        Show_unk(m50);
        for (int i = 0; i < 8; i++) {
            Show_unk(m80[i]);
        }
        SetPaneText_unk(&m50->mData.m10, "string0028(1)", L"");
        PPPlayer_unk* player = lbl_8087F610->fn_804EB870();
        const wchar_t* result;
        if (mF0 == 0) {
            result = lbl_8087F86C->Get_unk(0x132);
        } else if (mF0 == 1) {
            result = lbl_8087F86C->Get_unk(0x133);
        } else {
            result = lbl_8087F86C->Get_unk(0x134);
        }
        int id = 0x12E;
        if (player->mFlags.m22 == 2) {
            id = 0x12D;
        }
        wchar_t text[0x100];
        fn_800DD3FC(text, L"%s %s\0", lbl_8087F86C->Get_unk(id), result);
        float size;
        float y;
        float x;
        x = 319.0f;
        y = 42.0f;
        size = 24.0f;
        float w = fn_8006EF48(lbl_8087EEC8, size, text, 1, 5, 0.0f);
        lbl_8087EEB0->fn_80061824(x + 1.0f - 0.5f * w, y, -10.0f, 24.0f, 24.0f, 0.0f, 0.0f, 0.0f, text, 0xFF000000, 1, 5, 0, 0, 0xFF000000);
        w = fn_8006EF48(lbl_8087EEC8, size, text, 1, 4, 0.0f);
        lbl_8087EEB0->fn_80061824(x - 0.5f * w, y, -10.0f, 24.0f, 24.0f, 0.0f, 0.0f, 0.0f, text, 0xFFFFFFFF, 1, 4, 0, 0, 0xFF000000);
        break;
    }
    case 6:
        Show_unk(m5C[0]);
        D2AMpMenuRankMark::sInstance->fn_804B4700(0);
        if (m104 == 0) {
            Show_unk(mC0);
        }
        Show_unk(m50);
        for (int i = 0; i < 8; i++) {
            Show_unk(m80[i]);
        }
        break;
    case 7:
        if (m104 == 0) {
            Show_unk(mC0);
        }
        Show_unk(m54);
        Show_unk(mC4);
        for (int i = 0; i < 8; i++) {
            Show_unk(mA0[i]);
        }
        break;
    case 8:
        Show_unk(mC8);
        break;
    case 9:
        Show_unk(m58);
        break;
    case 10:
        Show_unk(m58);
        Show_unk(mC0);
        break;
    case 11:
        vf20();
        Show_unk(m58);
        Show_unk(mC0);
        break;
    }
}

void D2AMpMenuResult::fn_804C7408() {
    MpRect_unk rect;
    if (mE4 == 8) {
        rect = GetPaneRect_unk(mC8, "rank_null");
        rect.z = -20.0f;
        D2AMpMenuRankMark::sInstance->fn_804B49C0(rect, 0);
        D2AMpMenuRankMark::sInstance->fn_804B49E0(lbl_8087F610->m2B80.m6B00, 0);
        return;
    }
    if (lbl_8087F610->mMode != 2) {
        rect = GetPaneRect_unk(m50, "profile_null(1)(1)");
    } else {
        rect = GetPaneRect_unk(m48, "profile_null01");
    }
    (m5C[0])->fn_801F4728("pos0001(1)(1)(1)", &rect);
    rect = GetPaneRect_unk(m5C[0], "rank_null");
    rect.z = -1.0f;
    D2AMpMenuRankMark::sInstance->fn_804B49C0(rect, 0);
    D2AMpMenuRankMark::sInstance->fn_804B49E0(mCC[0], 0);
    rect = GetPaneRect_unk(m5C[0], "lv_b10(1)");
    if (rect.h != 0.0f) {
        rect.w *= mD8[0];
        SetPaneValue_unk(&m5C[0]->mData.m10, "hp_pos(1)", 2, rect.w);
        mD8[0] = 1.0f;
    }
}

// inferred: layout of a task (two levels: register of the layout in the calls that set a text)
static inline atn::D2A_Layout_unk* LayoutOfData_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(MpD2A_unk* task) {
    return LayoutOfData_unk(&task->mData);
}
// inferred: experience of the next level, read through the session manager (MpLevelTable_unk::GetNext_unk)
static inline int NextExp_unk(MP::Manager2* m, int exp) {
    return m->m610.fn_80507610(exp) != 0 ? m->m610.fn_80507610(exp)->mNext : m->m610.mLevels.mData->mExp;
}
// inferred: result of the game (as an inline call it keeps the register of the original)
static inline PPResult_unk* ResultOf_unk(MP::Manager2* m) {
    return &m->m2B80;
}
void D2AMpMenuResult::fn_804C76EC() {
    unsigned int n = 0;
    char name[0x40] = {0};
    wchar_t text[0x100] = {0};
    MpRect_unk unused1;
    MpPoint_unk unused2[4];
    PPPlayer_unk* local = lbl_8087F610->fn_804EB870();
    PPResult_unk* result = ResultOf_unk(lbl_8087F610);
    PPRanking_unk& list = result->m08;
    for (int i = 0; i < (int)list.size(); i++) {
        if (local->mAid != list[(unsigned int)i].mAid || local->mFlags.m22 != list[(unsigned int)i].mFlags.m22 || list[(unsigned int)i].mFlags.mActive != 1) {
            continue;
        }
        int id1 = lbl_8087F610->fn_804DD280(1);
        int id2 = lbl_8087F610->fn_804DD280(2);
        if (id1 == list[(unsigned int)i].mB0 || id2 == list[(unsigned int)i].mB0) {
            continue;
        }
        PPPlayer_unk* player = &list[(unsigned int)i];
        atn::net::NetPlayerInfo_unk* slot = &lbl_8087F610->m358[list[(unsigned int)i].mAid];
        CharaIdEntry_unk* chara = fn_8020924C(list[(unsigned int)i].mB0 + 700000);
        int gain = lbl_8087F610->fn_804E4D70(player);
        int exp;
        if (player->mFlags.m30) {
            exp = result->m6B00;
        } else {
            exp = slot->m30 + gain;
        }
        int max = lbl_8087F610->m610.fn_80507764(exp);
        if (exp > max) {
            int over = exp - max;
            exp = max;
            gain -= over;
        }
        if (lbl_8087F610->fn_804EB400(player->mRef.mChara) != 0) {
            exp = 0;
            gain = 0;
        }
        mF8[n] = 1;
        const wchar_t* str = lbl_8087F610->fn_804EB480(player) == 0 ? slot->mName : lbl_8087F86C->Get_unk(0x130);
        SetPaneText_unk(LayoutOf_unk(m5C[n]), "string0027(2)", str);
        if (lbl_8087F610->fn_804EB480(player) == 0) {
            str = lbl_8087F610->fn_804FA88C(exp - gain);
        } else {
            str = L"";
        }
        SetPaneText_unk(LayoutOf_unk(m5C[n]), "string0001(1)(1)", str);
        if (chara != 0) {
            SetPaneText_unk(LayoutOf_unk(m5C[n]), "string0007(1)(1)", chara->mName);
        } else {
            SetPaneText_unk(LayoutOf_unk(m5C[n]), "string0007(1)(1)", L"");
        }
        m5C[n]->SetNumber_unk("string0017(1)", list[(unsigned int)i].mE0, 0);
        m5C[n]->SetNumber_unk("string0018(1)", list[(unsigned int)i].mE4, 0);
        fn_800DD3FC(text, L"%d\0", exp);
        SetPaneText_unk(LayoutOf_unk(m5C[n]), "string0020(1)", lbl_8087F610->fn_804EB480(player) == 0 ? text : L"");
        int prev = exp - gain;
        D2AMpMenuRankMark::sInstance->fn_804B47E0(prev, n);
        mCC[n] = prev;
        if (NextExp_unk(lbl_8087F610, prev) > 0) {
            int base = lbl_8087F610->m610.fn_805075C4(prev)->mExp;
            int next = NextExp_unk(lbl_8087F610, prev);
#define MAX_UNK(a, b) ((a) > (b) ? (a) : (b))
#define MIN_UNK(a, b) ((a) < (b) ? (a) : (b))
            mD8[n] = MIN_UNK(MAX_UNK(1.0f - (float)(base - exp) / (float)next, 0.0f), 1.0f);
        }
        if (++n >= 3) {
            break;
        }
    }
    SetPaneText_unk(LayoutOf_unk(mC0), "string0001(1)", L"");
}

void D2AMpMenuResult::fn_804C7C34(int value, int, int) {
    char name[0x40] = {0};
    wchar_t text[0x100] = {0};
    D2AMpMenuRankMark::sInstance->fn_804B47E0(value, 0);
    TextTable_unk* table = lbl_8087F1E4;
    MP::Manager2* session = lbl_8087F610;
    const wchar_t* format = table->Get_unk(0x37B);
    fn_800DD3FC(text, format, session->fn_804FA88C(value));
    SetPaneText_unk(&mC8->mData.m10, "check_msg", text);
    const wchar_t* str = lbl_8087F86C->Get_unk(0x12F);
    const char* pane = "string0002(1)";
    atn::D2A_Layout_unk* layout = &mC8->mData.m10;
    layout->fn_801FEE08(fn_800DC6B4(pane), str);
}

void D2AMpMenuResult::fn_804C7D7C() {
    char name[0x40] = {0};
    wchar_t text[0x100];
    MpRect_unk rect;
    PPResult_unk* result = ResultOf_unk(lbl_8087F610);
    PPRanking_unk& list = result->m08;
    for (int i = 0; i < 8; i++) {
        Stop_unk(m80[i]);
    }
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[(unsigned int)i].mFlags.mActive == 1) {
            PPPlayer_unk* player = &list[(unsigned int)i];
            atn::net::NetPlayerInfo_unk* slot = &lbl_8087F610->m358[player->mAid];
            int gain = lbl_8087F610->fn_804E4D70(player);
            int exp;
            if (player->mFlags.m30) {
                exp = result->m6B00;
            } else {
                exp = slot->m30 + gain;
            }
            int max = lbl_8087F610->m610.fn_80507764(exp);
            if (exp > max) {
                int over = exp - max;
                exp = max;
                gain -= over;
            }
            if (lbl_8087F610->fn_804EB400(player->mRef.mChara) != 0) {
                exp = 0;
                gain = 0;
            }
            if (player != 0) {
                int rank = lbl_8087F610->fn_804E4B44(player);
                if (lbl_8087F610->mMode == 2 || lbl_8087F610->fn_804E4C34() == 0) {
                    SetPaneText_unk(LayoutOf_unk(m80[i]), "string0006(1)", L"");
                } else {
                    m80[i]->SetNumber_unk("string0006(1)", rank + 1, 0);
                }
                const wchar_t* str = lbl_8087F610->fn_804EB480(player) == 0 ? slot->mName : lbl_8087F86C->Get_unk(0x130);
                SetPaneText_unk(LayoutOf_unk(m80[i]), "string0028(1)(1)", str);
                if (lbl_8087F610->fn_804EB480(player) == 0) {
                    str = lbl_8087F610->fn_804FA88C(exp - gain);
                } else {
                    str = L"";
                }
                SetPaneText_unk(LayoutOf_unk(m80[i]), "string0029(1)", str);
                int score = list[(unsigned int)i].mDCScore;
                if (score < 0) {
                    fn_800DD3FC(text, L"\xFF0D%d", -score);
                    SetPaneText_unk(LayoutOf_unk(m80[i]), "string0027(1)", text);
                } else {
                    m80[i]->SetNumber_unk("string0027(1)", score, 0);
                }
                Play_unk(m80[i], 0, 0.0f);
                if (player->mFlags.m30 == 1) {
                    m80[i]->mFrame = 12.0f;
                } else {
                    m80[i]->mFrame = 11.0f;
                }
                sprintf(name, "ranking_list%02d", i + 1);
                rect = GetPaneRect_unk(m50, name);
                (m80[i])->fn_801F4728("pos0030(1)(1)(1)", &rect);
            }
        } else {
            SetPaneText_unk(LayoutOf_unk(m80[i]), "string0006(1)", L"");
            SetPaneText_unk(LayoutOf_unk(m80[i]), "string0028(1)", L"");
            SetPaneText_unk(LayoutOf_unk(m80[i]), "string0029(1)", L"");
            SetPaneText_unk(LayoutOf_unk(m80[i]), "string0027(1)", L"");
        }
    }
}

bool D2AMpMenuResult::fn_804C8204() {
    bool result = false;
    if (m19C == 0 && m1A0 == 0) {
        result = true;
    }
    return result;
}

// inferred: the session manager through a reference: the second read of the global is not a common subexpression of
// the first one (register of `rank`)
static inline MP::Manager2*& SessionRef_unk() {
    return *(MP::Manager2**)&lbl_8087F610;
}
void D2AMpMenuResult::fn_804C822C() {
    char name[0x40] = {0};
    wchar_t text[0x100] = {0};
    MpRect_unk rect;
    PPResult_unk* result = ResultOf_unk(lbl_8087F610);
    PPRanking_unk& list = result->m08;
    for (int i = 0; i < 8; i++) {
        Stop_unk(mA0[i]);
    }
    rect = GetPaneRect_unk(m54, "item_null");
    mC4->fn_801F4728("pos0026(1)", &rect);
    const wchar_t* str = lbl_8087F86C->Get_unk(0x135);
    SetPaneText_unk(LayoutOf_unk(mC4), "string0013(1)", str);
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[(unsigned int)i].mFlags.mActive == 1) {
            atn::net::NetPlayerInfo_unk* slot = &lbl_8087F610->m358[list[(unsigned int)i].mAid];
            PPPlayer_unk* player = &list[(unsigned int)i];
            if (player != 0) {
                int item = result->m6B14[player->mAid];
                if (player->mFlags.m30 == 1) {
                    item = result->m6AF4;
                }
                int rank = lbl_8087F610->fn_804E4B44(player);
                if (lbl_8087F610->mMode == 2 || SessionRef_unk()->fn_804E4C34() == 0) {
                    SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0006(1)", L"");
                } else {
                    mA0[i]->SetNumber_unk("string0006(1)", rank + 1, 0);
                }
                str = lbl_8087F610->fn_804EB480(player) == 0 ? slot->mName : lbl_8087F86C->Get_unk(0x130);
                SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0028(1)(1)", str);
                mA0[i]->SetText_unk("string0029(1)", "");
                if (lbl_8087F610->fn_804EB480(player) == 0 && item > 0) {
                    ItemParamEntry_unk* data = fn_80211480(item);
                    int icon = (Inventory::instance_)->fn_80444BE8(data);
                    if (data != 0) {
                        fn_800DD3FC(text, L"%s\0", data->mName);
                        SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0029(1)", text);
                        if (player->mFlags.m30 == 1) {
                            SetPaneText_unk(LayoutOf_unk(mC4), "string0013(1)", text);
                            mC4->SetParam2_unk("uv0021(1)(1)(1)", (Inventory::instance_)->fn_80444C50(icon));
                            mC4->SetParam2_unk("uv0001(1)(1)", (Inventory::instance_)->fn_80444C50(icon));
                        }
                    }
                }
                Play_unk(mA0[i], 0, 0.0f);
                if (player->mFlags.m30 == 1) {
                    mA0[i]->mFrame = 12.0f;
                } else {
                    mA0[i]->mFrame = 11.0f;
                }
                sprintf(name, "ranking_list%02d", i + 1);
                rect = GetPaneRect_unk(m54, name);
                (mA0[i])->fn_801F4728("pos0030(1)(1)(1)", &rect);
            }
        } else {
            SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0006(1)", L"");
            SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0028(1)(1)", L"");
            SetPaneText_unk(LayoutOf_unk(mA0[i]), "string0029(1)", L"");
        }
    }
}

void D2AMpMenuResult::fn_804C8740() {
    fn_800D2338(sInstance);
}

} // namespace MP
