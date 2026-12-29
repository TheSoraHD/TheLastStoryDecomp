#include "db/MapIdTable_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "db/MemberList_unk.h"
#include "game/SelectMember.h"
#include "game/Inventory.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "macros.h"
#include "game/MenuCommonTask.h"
#include "game/MenuHelpers_unk.h"
#include "game/GameTask.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/D2A_TaskApi_unk.h"
#include "db/MapLink_unk.h"
#include "atn/TextTable_unk.h"
#include "atn/Util_unk.h"
#include "atn/Pad_unk.h"
#include "db/ReverbPresetParam_unk.h"
#include "sdk/msl.h"


#include "game/PlayerManager.h"
#include "game/PlayerTask.h"
#include "db/CharaIdTable_unk.h"
CharaParam_unk fn_80134800(CharaStatus* status, int id, int kindA, int indexA, int itemA, int kindB, int indexB,
                           int itemB);

#include "game/CampSaveLoad.h"

SelectMember* SelectMember::fn_8057162C(atn::Task* parent, int type, unsigned char save) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) SelectMember(parent, type, save);
    }
    return 0;
}

// codegen: creates one anim of the list from its path (the path is an argument, so it gets its register
// before the offset of the loop, 0x805716B0)
static inline D2A_TaskInstance32_unk* NewItem_unk(SelectMember* self, const char* path) {
    return (D2A_TaskInstance32_unk*)D2A_TaskInstance32_unk::Create(self, path);
}

SelectMember::SelectMember(atn::Task* parent, int type, unsigned char save)
    : atn::Task(parent), mCursor(0), mDecided(0), mSave(save), mType(type), mCursor2(0), mC8(0) {
    (mBaseAnim = fn_801F3FF8(this, "/data/d2anime/member_select_base.d2a", 0))->fn_800D246C(1);
    for (int i = 0; i < 7; i++) {
        (mListAnim[i] = NewItem_unk(this, "/data/d2anime/member_select_list.d2a"))->fn_800D246C(1);
    }
    (mInfoAnim = fn_801F3FF8(this, "/data/d2anime/member_select_info.d2a", 0))->fn_800D246C(1);
    mMax = 0;
    mState = 0;
}

SelectMember::~SelectMember() {}

int SelectMember::vf0C() {
    if (fn_800D3FA4() != 0) {
        mBaseAnim->fn_800D246C(0);
        mBaseAnim->mRepeat = 0;
        mBaseAnim->mFlags |= 4;
        mBaseAnim->mData.m10.fn_801FEF40(0);
        for (int i = 0; i < 7; i++) {
            mListAnim[i]->fn_800D246C(0);
            mListAnim[i]->mLoop = 0;
            mListAnim[i]->mFlags |= 4;
        }
        mInfoAnim->fn_800D246C(0);
        mInfoAnim->mRepeat = 0;
        mInfoAnim->mFlags |= 4;
        fn_80571C64(0);
        fn_80117228(30);
        return 1;
    }
    return 0;
}

void SelectMember::vf10() {
    switch (mState) {
    case 0:
        fn_80572290();
        fn_80571C64(2);
        break;
    case 2:
        fn_80571DB8();
        break;
    case 3:
        fn_80571FD8();
        break;
    case 4:
        fn_80572194();
        break;
    case 5:
        if (MenuSaveTask::sInstance != 0 && MenuSaveTask::sInstance->m13C == 7) {
            fn_800D2338(MenuSaveTask::sInstance);
            fn_80571C64(1);
        }
        break;
    }
}

void SelectMember::vf14() {
    mBaseAnim->mFlags |= 4;
    for (int i = 0; i < 7; i++) {
        mListAnim[i]->mFlags |= 4;
    }
    mInfoAnim->mFlags |= 4;
    switch (mState) {
    case 0:
        fn_80572450();
        break;
    case 2: {
        fn_80572450();
        char name[64];
        if (mCursor >= (int)mMembers.mSize) {
            sprintf(name, "end_cursor");
        } else {
            sprintf(name, "cursur_point%d", mCursor);
        }
        atn::D2A_DrawRect pos = GetPaneRect_unk(mBaseAnim, name);
        (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &pos, 0);
        break;
    }
    case 3: {
        fn_80572450();
        mInfoAnim->mFlags &= ~4;
        char name[64];
        sprintf(name, "cursor_point%d", mCursor2 + 1);
        atn::D2A_DrawRect pos = GetPaneRect_unk(mInfoAnim, name);
        (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &pos, 0);
        break;
    }
    case 4: {
        fn_80572450();
        mInfoAnim->mFlags &= ~4;
        char name[64];
        sprintf(name, "cursor_point%d", mCursor2 + 1);
        atn::D2A_DrawRect pos = GetPaneRect_unk(mInfoAnim, name);
        (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &pos, 0);
        break;
    }
    }
}

void SelectMember::fn_80571C64(int state) {
    mPrevState = mState;
    mState = state;
    switch (state) {
    case 3:
        mCursor2 = 0;
        if (mType == 0x13A) {
            SetPaneText_unk(LayoutOf_unk(mInfoAnim), "check_msg", fn_80116FC0(0, 0x8954D8));
        } else {
            SetPaneText_unk(LayoutOf_unk(mInfoAnim), "check_msg", lbl_8087F1E4->Get_unk(881));
        }
        break;
    case 4:
        mCursor2 = 0;
        SetPaneText_unk(LayoutOf_unk(mInfoAnim), "check_msg", lbl_8087F1E4->Get_unk(883));
        break;
    case 5:
        MenuSaveTask::fn_8011770C(this);
        if (MenuSaveTask::sInstance != 0) {
            MenuSaveTask::sInstance->m4B0 = 1;
        }
        break;
    }
}

void SelectMember::fn_80571DB8() {
    Pad_unk* pad = lbl_8087EF70;
    fn_804A436C(&mCursor, mMembers.mSize + 1, mMembers.mSize + 1, 1, 3);
    if (fn_800A555C(pad, 0, 5) != 0) {
        fn_80571C64(1);
        fn_80117228(2);
        return;
    }
    if (fn_800A555C(pad, 0, 4) == 0) {
        return;
    }
    int n = CountSelected_unk();
    if (mCursor >= (int)mMembers.mSize) {
        if (mMax <= n || (int)mMembers.mSize <= n) {
            fn_80571C64(3);
            fn_80117228(1);
            mInfoAnim->mSpeed = 1.0f;
        } else {
            fn_80117228(11);
        }
        return;
    }
    Member_unk& member = mMembers.mData[mCursor];
    if (member.mFixed != 0) {
        fn_80117228(11);
    } else if (member.mSelected == 0) {
        if (mMax <= n || (int)mMembers.mSize <= n) {
            fn_80117228(11);
        } else {
            member.mSelected = 1;
            fn_80117228(1);
            if (mMax <= n + 1 || (int)mMembers.mSize <= n + 1) {
                mCursor = mMembers.mSize;
                mCursor2 = mMembers.mSize;
            }
        }
    } else {
        member.mSelected = 0;
        fn_80117228(1);
    }
}

void SelectMember::fn_80571FD8() {
    Pad_unk* pad = lbl_8087EF70;
    fn_804A436C(&mCursor2, 2, 2, 1, 3);
    if (fn_800A555C(pad, 0, 5) != 0) {
        fn_80571C64(2);
        fn_80117228(2);
        mBaseAnim->mSpeed = 1.0f;
        return;
    }
    if (fn_800A555C(pad, 0, 4) == 0) {
        return;
    }
    if (mCursor2 == 0) {
        int front = 0;
        int back = 6;
        for (unsigned int i = 0; i < 7; i++) {
            bool selected = false;
            for (unsigned int j = 0; j < mMembers.mSize; j++) {
                if (mMembers.mData[j].mId == i && mMembers.mData[j].mSelected != 0) {
                    selected = true;
                    break;
                }
            }
            if (selected) {
                Inventory::instance_->mOrder[front] = i;
                front++;
            } else {
                Inventory::instance_->mOrder[back] = i;
                back--;
            }
        }
        mDecided = 1;
        if (mSave != 0) {
            fn_80571C64(4);
        } else {
            fn_80571C64(1);
        }
        fn_80117228(1);
    } else {
        fn_80571C64(2);
        fn_80117228(2);
        mBaseAnim->mSpeed = 1.0f;
    }
}

void SelectMember::fn_80572194() {
    Pad_unk* pad = lbl_8087EF70;
    fn_804A436C(&mCursor2, 2, 2, 1, 3);
    if (fn_800A555C(pad, 0, 5) != 0) {
        fn_80571C64(1);
        fn_80117228(2);
        return;
    }
    if (fn_800A555C(pad, 0, 4) == 0) {
        return;
    }
    if (mCursor2 == 0) {
        fn_80571C64(5);
        fn_80117228(1);
    } else {
        fn_80571C64(1);
        fn_80117228(2);
    }
}

void SelectMember::fn_80572290() {
    mMembers.mSize = 0;
    mMax = 1;
    int progress = 0;
    int value = 0;
    if (lbl_8087F430 != 0) {
        progress = lbl_8087F430->m10D0;
        value = lbl_8087F430->fn_80370174(99);
    }
    MemberList_unk* avail = fn_80217D9C(progress);
    if (avail != 0) {
        mMembers.PushBack_unk(Member_unk(0, 1, 1));
        for (int i = 1; i < 7; i++) {
            if (avail->mMembers[i] != 0) {
                mMembers.PushBack_unk(Member_unk(i, 0, 0));
            }
        }
    }
    MapLinkJump_unk* link = fn_80216544(mType, progress, value);
    if (link != 0) {
        MapId_unk* rule = fn_8021771C(link->mType, link->mMap, link->mPoint);
        if (rule != 0) {
            mMax = rule->m54;
        }
    }
}

// The count of the selected members is written out here (with CountSelected_unk the count gets r25 instead
// of r22).
void SelectMember::fn_80572450() {
    mBaseAnim->mFlags &= ~4;
    int n = 0;
    for (unsigned int k = 0; k < mMembers.mSize; k++) {
        if (mMembers.mData[k].mSelected != 0) {
            n++;
        }
    }
    mBaseAnim->SetNumber_unk("memberNum(1)", n, 0);
    mBaseAnim->SetNumber_unk("memberMax(1)", mMax, 0);
    if (n >= mMax) {
        mBaseAnim->SetColor_unk("memberNumCol", 20.0f, 100.0f, 200.0f);
        mBaseAnim->mFrame = 10.0f;
    } else {
        mBaseAnim->SetColor_unk("memberNumCol", 255.0f, 255.0f, 255.0f);
        mBaseAnim->mFrame = 9.0f;
    }
    atn::D2A_DrawRect pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.w = 0.0f;
    pos.h = 0.0f;
    pos.z = 0.0f;
    for (int i = 0; i < 7; i++) {
        if (i >= (int)mMembers.mSize) {
            continue;
        }
        char name[64];
        sprintf(name, "member%02d", i);
        pos = GetPaneRect_unk(mBaseAnim, name);
        mListAnim[i]->SetValues1_unk("base_pos", pos);
        Member_unk* member = &mMembers.mData[(unsigned int)i];
        CharaIdEntry_unk* info = fn_8020924C(fn_80219544(member->mId));
        mListAnim[i]->mFlags &= ~4;
        mListAnim[i]->SetText_unk("name(1)", info->mShortName);
        PlayerTask* chara = lbl_8087F8A0->fn_8054A33C(member->mId);
        CharaStatus* status = chara != 0 ? &chara->mStatus : Inventory::instance_->GetPlayerStatusInfo(member->mId);
        CharaParam_unk param = fn_80134800(status, member->mId, 0, 0, 0, 0, 0, 0);
        mListAnim[i]->SetNumber_unk("nowLv", param.m78, 0);
        float rate = (float)status->m1A8.mExp / MAX(1.0f, (float)(status->m1A8.mExp + status->fn_8012B028()));
        if (param.m78 >= 99) {
            rate = 0.0f;
        }
        mListAnim[i]->SetValue0_unk("expRate", rate);
        if (member->mSelected != 0) {
            mListAnim[i]->mSpeed = 2.0f;
        } else {
            mListAnim[i]->mSpeed = -2.0f;
        }
    }
}
