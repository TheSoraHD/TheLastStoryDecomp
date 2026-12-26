#include "game/CosEditProtector.h"
#include "game/GameTask.h"
#include "game/CostumeEditChara.h"
#include "game/CharaTask.h"
#include "game/CharaStatus.h"
#include "game/Inventory.h"
#include "game/MenuCommonTask.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/SoundRef.h"
#include "atn/SoundManager.h"
#include "db/EquipParam_unk.h"
#include "db/OptionParts_unk.h"
#include "macros.h"
#include "chr/CharaEquip_unk.h"
#include "atn/TextTable_unk.h"

// Second file of CosEditProtector (game/CosEditProtector.cpp has the rest): the palette and part
// pages of the costume menu.

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" unsigned int fn_800DC6B4(const char* s);               // inferred: string hash
extern "C" void* lbl_8087EF70;                                     // inferred: pad
extern "C" int fn_800A555C(void* pad, int port, int button);      // inferred: button triggered
extern "C" int fn_800A55AC(void* pad, int port, int button);      // inferred: button repeated
extern "C" atn::SoundRef fn_80117228(int id);                      // inferred: plays a system sound effect
extern "C" int fn_80117214(int index);                             // inferred: palette slot of a colour index
extern "C" const wchar_t* fn_80116FC0(int a, int id);              // inferred: system text
extern "C" const wchar_t lbl_808813D0;                          // inferred: empty text
extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int a, int b); // inferred: moves a list cursor
class GameTask;
extern "C" GameTask* lbl_8087F430; // inferred: field
extern "C" int fn_80219558(int id); // inferred: party member of a character id

// Layout of the palettes: atn::D2A_TaskInstanceBase<32, 8> (atn/D2A_TaskInstanceC.h). The
// rectangle is passed by reference (the same local twice without a copy) and the UV by value.
typedef atn::D2A_TaskInstanceBase<32, 8> CosEditLayout_unk;

// inferred: texture rectangle (u0, v0, u1, v1), passed by value (as MenuUV_unk in game/MenuCommonTask.cpp)
typedef atn::Vector4_unk CosEditUV_unk; // inferred: texture rectangle

// inferred: setters taking the rectangle by value (as SetUV_unk in game/MenuCommonTask.cpp); the name
// comes first (the copy and the task are evaluated before it)
inline void SetUV_unk(const char* name, atn::D2A_TaskInstanceBase<32, 8>* inst, const CosEditUV_unk& uv) {
    inst->SetValues2_unk(name, uv);
}
inline void SetUV_unk(const char* name, atn::D2A_Task* task, const CosEditUV_unk& uv) {
    task->SetParam2_unk(name, uv);
}

// inferred: the rectangle is passed by reference (a returned rectangle binds to it); name invented
inline void SetPos_unk(const char* name, D2A_TaskInstance32_unk* inst, const atn::D2A_DrawRect& r) {
    inst->SetValues1_unk(name, (atn::D2A_DrawRect&)r);
}

// inferred: rectangle of a pane by name (as in include/MP/D2AMpMenu_unk.h)
inline atn::D2A_DrawRect GetRect_unk(atn::D2A_Task* task, const char* name) {
    return task->fn_801F4E8C(fn_800DC6B4(name));
}


#include "db/CharaIdTable_unk.h"
extern "C" CharaIdEntry_unk* fn_802091E8(int id); // inferred: character entry (its face icon)


// inferred: not used by this file (only its __sinit is left)
static atn::Vector3 sHidePos(0.0f, -600.0f, 0.0f);

// inferred: number of dye items of a kind
static inline int GetDyeCount_unk(int kind) {
    Inventory* inv = Inventory::instance_;
    return inv->fn_804444E8(inv->fn_80444A50(kind));
}

// inferred: shows the equipment of the four slots with a colour, a palette id or a costume set
// (inlined in fn_801D5AB0 and fn_801D6188)
inline void CosEditProtector::SetEquip_unk(int member, CharaTask* chara, int color, short id, int set, int saved) {
    for (int i = 0; i < 4; i++) {
        m210 = color;
        m21C = id;
        m214 = set;
        m218 = saved;
        m20C = -1;
        fn_801CEA50(member, chara, i, 1, Inventory::instance_->GetPlayerStatusInfo(member)->fn_801347C8(i), 0x10);
    }
}

void CosEditProtector::fn_801D54C0() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        CostumeEditChara* sel = fn_801CF334();
        Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[sel->mFace];
        switch (m1BA0) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
                return;
            }
            m1BB8 = m1BA0;
            vf34(8);
            break;
        case 8:
            vf34(9);
            break;
        case 9:
            if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
                return;
            }
            if (!((GameTask*)lbl_8087F430)->fn_80370174(0x147)) {
                ((GameTask*)lbl_8087F430)->fn_80370320(0x147, 1, 0);
            }
            if (GetDyeCount_unk(0) > 0 || GetDyeCount_unk(1) > 0) {
                vf34(0xE);
            } else {
                fn_80117228(0xB);
                return;
            }
            break;
        case 10:
            if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
                return;
            }
            fn_801D6AB0();
            if (mPartLists[0].mSize == 0) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x106);
                fn_80117228(0xB);
                return;
            }
            vf34(10);
            break;
        case 11:
            if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
                return;
            }
            vf34(6);
            break;
        case 12:
            if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
                return;
            }
            vf34(7);
            break;
        }
        fn_80117228(0xA);
        fn_80117228(1);
    } else if (fn_800A555C(pad, 0, 5)) {
        if (m1E0 == 0) {
            fn_80117228(2);
            fn_80117228(0xA);
            vf34(0);
        } else {
            fn_80117228(2);
            vf34(1);
            if (lbl_8087EFE8) {
                lbl_8087EFE8->fn_800CFBA0(1, 0, 0x20, 30);
                lbl_8087EFE8->fn_800CFBA0(2, 0, 0x20, 15);
            }
        }
    } else {
        int cursor = m80;
        fn_80510FB8(1, 3);
        if (cursor != m80) {
            m1BA0 = m80;
        }
    }
}

void CosEditProtector::fn_801D59A8() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        fn_80117228(1);
        vf34(8);
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        fn_80117228(0xA);
        vf34(4);
    } else {
        int cursor = m80;
        fn_80510E94(1, 3);
        if (cursor != m80) {
            m1BB8 = m80;
        }
    }
}

void CosEditProtector::fn_801D5AB0() {
    if (m1B90) {
        m1B90 = 0;
        if (MenuCommonTask::sInstance->m68 == 0) {
            int member = fn_801CF334()->mFace;
            CharaTask* chara = fn_801CF334()->mChara;
            int set;
            if (m1BB0 == 1) {
                set = mSets[m1BA8].mId;
            } else {
                set = m1BA4;
            }
            SetEquip_unk(member, chara, -1, -1, set, m1BB0 == 1);
            m1B94 = 1;
            fn_80117228(0xF);
        } else {
            fn_80117228(2);
        }
    } else if (m1B94) {
        MenuCommonTask::sInstance->fn_804A4294(lbl_8087F1E4->Get_unk(0x377));
        m1B94 = 0;
    } else {
        void* pad = lbl_8087EF70;
        if (fn_800A555C(pad, 0, 4)) {
            CostumeEditChara* sel = fn_801CF334();
            if ((fn_8020ED84(0, Inventory::instance_->mEquip[sel->mFace].mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
            } else if (m1BB0 == 1) {
                if (m1BA8 < mSetCount) {
                    MenuCommonTask::sInstance->fn_804A62C8(4, 1);
                    m1B90 = 1;
                    fn_80117228(1);
                } else {
                    fn_80117228(0xB);
                }
            } else if (Inventory::instance_->mEquipSetA[m1BA4].mIds[0] < 0) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x107);
                fn_80117228(0xB);
            } else {
                MenuCommonTask::sInstance->fn_804A62C8(4, 1);
                m1B90 = 1;
                fn_80117228(1);
            }
        } else if (fn_800A555C(pad, 0, 5)) {
            fn_80117228(2);
            fn_80117228(0xA);
            vf34(4);
        } else if (fn_800A555C(pad, 0, 0xC)) {
            m1BB0 = 0;
            fn_80117228(0x12);
            m80 = m1BA4;
            fn_801D6F84();
            m1BA4 = m80;
            fn_801D3DF4();
        } else if (fn_800A555C(pad, 0, 0xD)) {
            m1BB0 = 1;
            fn_80117228(0x12);
            m80 = m1BA8;
            fn_801D6F84();
            m1BA8 = m80;
            fn_801D3DF4();
        } else {
            int cursor = m80;
            int top = m88;
            fn_80510FB8(1, 3);
            if (cursor != m80) {
                if (m1BB0 == 1) {
                    m1BA8 = m80;
                } else {
                    m1BA4 = m80;
                }
            }
            if (top != m88) {
                fn_801D6F84();
            }
        }
    }
}

void CosEditProtector::fn_801D5F04() {
    if (m1B90) {
        m1B90 = 0;
        if (MenuCommonTask::sInstance->m68 == 0) {
            int member = fn_80219558(fn_801CF334()->mChara->m50);
            // inferred: the protector ids are copied as ints (the original copies word by word)
            int* src = (int*)&Inventory::instance_->mEquipShown[member];
            int* dst = (int*)&Inventory::instance_->mEquipSetA[m1BAC];
            for (int i = 0; i < 8; i++) {
                dst[i] = src[i];
            }
            MenuCommonTask::sInstance->fn_804A4294(lbl_8087F1E4->Get_unk(0x231));
            fn_801D6F84();
            fn_80117228(0xC);
        } else {
            fn_80117228(2);
        }
    } else {
        void* pad = lbl_8087EF70;
        if (fn_800A555C(pad, 0, 4)) {
            CostumeEditChara* sel = fn_801CF334();
            if ((fn_8020ED84(0, Inventory::instance_->mEquip[sel->mFace].mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->ShowWarning_unk(0x105);
                fn_80117228(0xB);
            } else {
                MenuCommonTask::sInstance->fn_804A62C8(3, 1);
                m1B90 = 1;
                fn_80117228(1);
            }
        } else if (fn_800A555C(pad, 0, 5)) {
            fn_80117228(2);
            fn_80117228(0xA);
            vf34(4);
        } else {
            int cursor = m80;
            int top = m88;
            fn_80510FB8(1, 3);
            if (cursor != m80) {
                m1BAC = m80;
            }
            if (top != m88) {
                fn_801D6F84();
            }
        }
    }
}

// inferred: face (member id) and character of the selected member (as game/CosEditItemList_unk.cpp); names invented
static inline int SelectedFace_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mFace;
}
static inline CharaTask* SelectedChara_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mChara;
}

// inferred: palette of a cell through an inline (a temporary: r27, the first of 0x801D6188)
static inline int CellId_unk(const CosEditCell_unk* cell) {
    int id = cell->mId;
    return id;
}
// inferred: member and character in structs of one field: the original of 0x801D6188 gives them r25 and r24, behind the
// palette (r27) and the loop (r26) and ahead of the pad (r23); with plain locals the pad takes r26. About 1000 forms tried
struct MemberId_unk {
    int v;
};
struct CharaPtr_unk {
    CharaTask* p;
};

void CosEditProtector::fn_801D6188() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        CosEditCell_unk* cell = GetCell_unk();
        if (cell) {
            if (cell->mEnabled) {
                MemberId_unk member = {fn_801CF334()->mFace};
                CharaPtr_unk chara = {fn_801CF334()->mChara};
                int id = CellId_unk(cell);
                int slot = fn_80117214(m1BB8);
                int* ids = (int*)&Inventory::instance_->mEquipShown[member.v];
                if (slot < 0 || id != ids[slot]) {
                    SetEquip_unk(member.v, chara.p, slot, id, -1, 0);
                }
                fn_80117228(0xF);
            } else {
                fn_80117228(0xB);
            }
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        vf34(4);
        fn_80117228(2);
    } else {
        fn_801D7DE8(&m1F8, &m1FC, 8, 8, 0x40);
    }
}

void CosEditProtector::fn_801D6390() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        CosEditCell_unk* cell = GetCell_unk();
        if (cell) {
            if (cell->mEnabled) {
                int member = SelectedFace_unk(this);
                CharaTask* chara = fn_801CF334()->mChara;
                if (cell->mId == 0x1F) {
                    if (chara) {
                        chara->mStatus.m231 = 0;
                    }
                    Inventory::instance_->GetPlayerStatusInfo(member)->m231 = 0;
                } else {
                    unsigned char mark = cell->mId + 1;
                    if (chara) {
                        chara->mStatus.m231 = mark;
                    }
                    Inventory::instance_->GetPlayerStatusInfo(member)->m231 = mark;
                }
                fn_80117228(0x10);
            } else {
                fn_80117228(0xB);
            }
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        vf34(4);
        fn_80117228(2);
    } else {
        fn_801D7DE8(&m200, &m204, 8, 4, 0x20);
    }
}

// inferred: toggles the option parts of an option (inlined in fn_801D6560)
// inferred: equipment `slot` of the shown character (name invented)
static inline chr::CharaEquip_unk* EquipOf_unk(CosEditProtector* menu, int slot) {
    chr::CharaEquip_unk* equip = menu->fn_801CF334()->mChara->m680[slot];
    return equip;
}
// inferred: sets the option parts of `mask`, or clears them if all are set (name invented)
static inline void ToggleBits_unk(unsigned int* bits, unsigned int mask) {
    if ((mask & *bits) == mask) {
        *bits &= ~mask;
    } else {
        *bits |= mask;
    }
}

void CosEditProtector::fn_801D6560() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        if (mPartLists[0].mSize) {
            CosEditPart_unk& part = mPartLists[0].mData[m80];
            int slot = part.mSlot;
            int index = part.mIndex;
            OptionParts_unk* parts = fn_801CE7E8(slot);
            unsigned int* bits = fn_801CE87C(slot);
            chr::CharaEquip_unk* equip = EquipOf_unk(this, slot);
            OptionLevelList_unk* list = fn_8020DB18(equip->m414->mA8, slot);
            if (bits && list) {
                OptionLevel_unk* level = &list->mLevels[index];
                for (unsigned int i = 0; i < 3; i++) {
                    if (level->mHashes[i]) {
                        int bit = parts->fn_8020D608(level->mHashes[i]);
                        if (bit >= 0) {
                            ToggleBits_unk(bits, 1 << bit);
                            equip->fn_805657CC(equip->m008, bits);
                        }
                    }
                }
            }
            fn_80117228(0xF);
            fn_801D6C1C(m1BB4);
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        fn_80117228(0xA);
        vf34(4);
    } else {
        int cursor = m80;
        fn_804A4494(&m80, &m88, m84, m8C, 1, 3);
        if (cursor != m80) {
            m1BB4 = m80;
            fn_801D6C1C(m1BB4);
        }
    }
}

void CosEditProtector::fn_801D6754() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        int member = SelectedFace_unk(this);
        CharaTask* chara = SelectedChara_unk(this);
        int ok = 0;
        switch (m1BC0) {
        case 0:
            if (GetDyeCount_unk(0) > 0) {
                ok = 1;
            }
            break;
        case 1:
            if (GetDyeCount_unk(1) > 0) {
                ok = 1;
            }
            break;
        case 2:
            if (GetDyeCount_unk(0) > 0 && GetDyeCount_unk(1) > 0) {
                ok = 1;
            }
            break;
        case 3:
            ok = 1;
            break;
        }
        if (ok) {
            fn_80117228(0xF);
            fn_801D694C(member, chara, m1BC0);
        } else {
            fn_80117228(0xB);
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        vf34(4);
    } else {
        int cursor = m80;
        fn_80510D64(1, 3);
        if (cursor != m80) {
            m1BC0 = m80;
        }
    }
}

void CosEditProtector::fn_801D694C(int member, CharaTask* chara, int mode) {
    int a = 0;
    int b = 0;
    if (mode == 0) {
        a = 1;
        b = 0;
    } else if (mode == 1) {
        a = 0;
        b = 1;
    } else if (mode == 2) {
        a = 1;
        b = 1;
    } else if (mode == 3) {
        a = 0;
        b = 0;
    }
    CharaStatus* status = Inventory::instance_->GetPlayerStatusInfo(member);
    if (a != status->fn_801347C8(0)) {
        fn_801CEA50(member, chara, 0, 0, a, 0x10);
        fn_801CEA50(member, chara, 2, 0, a, 0x10);
    }
    if (b != status->fn_801347C8(1)) {
        fn_801CEA50(member, chara, 1, 0, b, 0x10);
        fn_801CEA50(member, chara, 3, 0, b, 0x10);
    }
}

int CosEditProtector::fn_801D6A88() {
    if ((m7C >= 4 && m7C <= 10) || m7C == 0xE) {
        return 1;
    }
    return 0;
}

// inferred: values in structs of one field: the original of 0x801D6AB0 loads the zero of the two counts first (li r8, 0 at
// 0x801D6AC4, stored at 0x801D6AF8) and gives r31, r30 and r29 to the slot, the list data and the level in that order; with
// plain locals the data loses to the level and the zero takes r0. About 170 forms tried
struct ListCount_unk {
    unsigned int n;
};
struct SlotIter_unk {
    int* p;
};
struct PartData_unk {
    CosEditPart_unk* p;
};
void CosEditProtector::fn_801D6AB0() {
    ListCount_unk count = {0};
    int slots[4] = {0, 2, 3, 1};
    SlotIter_unk it = {slots};
    PartData_unk data = {mPartLists[0].mData};
    mPartLists[0].mSize = count.n;
    mPartLists[1].mSize = count.n;
    for (int i = 0; i < 4; i++, it.p++) {
        int slot = *it.p;
        chr::CharaEquip_unk* equip = fn_801CE648(slot);
        if (equip->m00C == 0) {
            OptionParts_unk* parts = fn_801CE7E8(slot);
            OptionLevelList_unk* list = fn_8020DB18(equip->m414->mA8, slot);
            for (unsigned int j = 0; j < list->mCount; j++) {
                OptionLevel_unk* level = &list->mLevels[j];
                if (level->mFree) {
                    int found = 0;
                    for (unsigned int k = 0; k < 3; k++) {
                        if (level->mHashes[k] && parts->mParts[parts->fn_8020D608(level->mHashes[k])].mLevel) {
                            found = 1;
                        }
                    }
                    if (found) {
                        CosEditPart_unk part;
                        part.mSlot = slot;
                        part.mIndex = j;
                        if (mPartLists[0].size() < 128) {
                            new (&data.p[mPartLists[0].mSize]) CosEditPart_unk(part);
                            mPartLists[0].mSize++;
                        }
                    }
                }
            }
        }
    }
}

// inferred: accessors of fn_801D6C1C (names invented): face of the shown character, a list of parts and the levels of
// the option parts of a piece
static inline int ShownFace_unk(CosEditProtector* menu) {
    return menu->fn_801CF334()->mFace;
}
typedef atn::FixedArray_unk<CosEditPart_unk, 128> CosEditPartList_unk;
static inline CosEditPartList_unk* PartList_unk(CosEditProtector* menu) {
    CosEditPartList_unk* list = &menu->mPartLists[0];
    return list;
}
static inline OptionLevelList_unk* LevelsOf_unk(chr::CharaEquip_unk* equip, int slot) {
    OptionLevelList_unk* levels = fn_8020DB18(equip->m414->mA8, slot);
    return levels;
}

void CosEditProtector::fn_801D6C1C(int cursor) {
    CosEditPartList_unk* list = PartList_unk(this);
    int n = 0; // inferred: list shown (only the first one is used; kept in a register in the original)
    m84 = list->size();
    m8C = 13;
    if (m80 >= m84) {
        cursor = MAX(0, m84 - 1);
        m80 = cursor;
    }
    if (m84 <= m8C) {
        m88 = 0;
    }
    if (m84 >= m8C && m84 - 1 <= m8C + m88 - 1) {
        m88 = m84 - m8C;
    }
    if (mLists[2].mBase) {
        atn::D2A_Task* task = mLists[2].mBase->GetTask();
        if (cursor >= 0 && cursor < m84) {
            int slot = list->mData[cursor].mSlot;
            if (slot == 0 || slot == 2) {
                fn_801D4E74(ShownFace_unk(this), task, 2);
            } else {
                fn_801D4E74(ShownFace_unk(this), task, 3);
            }
        } else {
            fn_801D4E74(ShownFace_unk(this), task, -1);
        }
    }
    int member = fn_801CF334()->mFace;
    for (int i = 0; i < m8C; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* item;
        OptionParts_unk* parts;
        int set;
        unsigned int k;
        int slot;
        item = mLists[2].mItems[i]->GetTask();
        int index = m88 + i;
        if (index >= 0 && index < (int)mPartLists[n].mSize) {
            CosEditPart_unk& part = mPartLists[n].mData[index];
            slot = part.mSlot;
            chr::CharaEquip_unk* equip = fn_801CE648(slot);
            unsigned int* bits = fn_801CE87C(slot);
            parts = fn_801CE7E8(slot);
            OptionLevelList_unk* levels = LevelsOf_unk(equip, slot);
            int idx = part.mIndex;
            item->SetText_unk("item01", levels->mLevels[idx].mName.mStr);
            set = 1;
            if (bits) {
                OptionLevel_unk* level = levels->mLevels;
                level += idx;
                for (k = 0; k < 3; k++) {
                    if (level->mHashes[k]) {
                        unsigned int mask = 1 << parts->fn_8020D608(level->mHashes[k]);
                        if ((mask & *bits) != mask) {
                            set = 0;
                        }
                    }
                }
            }
            if (set) {
                item->mFrame = 1.0f;
                item->SetValue0_unk("check", 1.0f);
            } else {
                item->mFrame = 3.0f;
                item->SetValue0_unk("check", 0.0f);
            }
            if (slot == 2) {
                slot = 0;
            } else if (slot == 3) {
                slot = 1;
            }
            int icon = (Inventory::instance_)->fn_80444B64(((EquipParamEntry_unk*)fn_801CFAA8(member, slot))->fn_8020EF80());
            CosEditUV_unk uv;
            uv = (Inventory::instance_)->fn_80444C50(icon);
            SetUV_unk("iconUv01", item, uv);
        } else {
            item->mFrame = 0.0f;
        }
    }
}

void CosEditProtector::fn_801D6F84() {
    if (m1BB0 == 0) {
        m84 = 10;
        m8C = 10;
        m80 = MAX(0, MIN(m80, m84 - 1));
    } else {
        m84 = mSetCount;
        m8C = mSetCount;
        m80 = MAX(0, MIN(m80, m84 - 1));
    }
    fn_801CF334();
    for (int i = 0; i < 10; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* item = mLists[1].mItems[i]->GetTask();
        if (i < m84) {
            wchar_t text[64];
            fn_800DD3FC(text, L"%02d", i + 1);
            item->SetText_unk("setName", text);
            item->mFrame = 1.0f;
        } else {
            item->mFrame = 0.0f;
        }
    }
}

void CosEditProtector::fn_801D70EC(atn::D3Anime* base) {
    if (!base || !base->GetTask()) {
        return;
    }
    atn::D2A_Task* task = (atn::D2A_Task*)base->GetTask();
    atn::D2A_DrawRect pos;
    task->ApplyFrame();
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            CosEditCell_unk& cell = mColorCells[y][x];
            cell.mEnabled = 0;
            Palette_unk* palette = fn_8020BCEC(cell.mId);
            if (cell.mIcon && cell.mFrame) {
                char name[0x40];
                sprintf(name, "slt_palette%d%d", x, y);
                pos = task->fn_801F4E8C(fn_800DC6B4(name));
                cell.mIcon->GetTask()->SetValues1_unk("base_pos", pos);
                cell.mFrame->GetTask()->SetValues1_unk("base_pos", pos);
                if (palette) {
                    cell.mIcon->GetTask()->SetColor_unk("paletteColor", 255.0f * (0.25f * palette->mColor.r), 255.0f * (0.25f * palette->mColor.g), 255.0f * (0.25f * palette->mColor.b));
                    int item = (Inventory::instance_)->fn_80444828(cell.mId);
                    if ((Inventory::instance_)->fn_804444E8(item) > 0 || item == 0) {
                        cell.mEnabled = 1;
                    }
                } else {
                    cell.mEnabled = 1;
                }
                cell.mIcon->GetTask()->SetValue0_unk("unlock", cell.mEnabled);
                cell.mFrame->GetTask()->SetValue0_unk("unlock", cell.mEnabled);
            }
        }
    }
}

void CosEditProtector::fn_801D7354(atn::D3Anime* base) {
    if (!base || !base->GetTask()) {
        return;
    }
    atn::D2A_Task* task = (atn::D2A_Task*)base->GetTask();
    atn::D2A_DrawRect pos;
    task->ApplyFrame();
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 4; x++) {
            CosEditCell_unk& cell = mPartCells[y][x];
            cell.mEnabled = 0;
            Palette_unk* part = fn_8020BD14(cell.mId);
            if (cell.mIcon && cell.mFrame) {
                char name[0x40];
                sprintf(name, "slt_palette%d%d", x, y);
                pos = task->fn_801F4E8C(fn_800DC6B4(name));
                cell.mIcon->GetTask()->SetValues1_unk("base_pos", pos);
                cell.mFrame->GetTask()->SetValues1_unk("base_pos", pos);
                if (part) {
                    if ((Inventory::instance_)->fn_804444E8((Inventory::instance_)->fn_8044493C(cell.mId)) > 0 ||
                        cell.mId == 0x1F) {
                        cell.mEnabled = 1;
                    }
                } else {
                    cell.mEnabled = 1;
                }
                cell.mIcon->GetTask()->SetValue0_unk("unlock", cell.mEnabled);
                cell.mFrame->GetTask()->SetValue0_unk("unlock", cell.mEnabled);
            }
        }
    }
}

void CosEditProtector::fn_801D7560(int member, CharaStatus* status, NewCampPartsEntry_unk* entry, atn::D3Anime* base) {
    if (!entry || !base || !base->GetTask()) {
        return;
    }
    fn_801D7AC0((int*)&Inventory::instance_->mEquipShown[member], mPalettes, entry, base, -1);
    mPalettes[8]->mVisible = 0;
    char name[0x40];
    sprintf(name, "palette%02d", 8);
    atn::D2A_Task* task = (atn::D2A_Task*)base->GetTask();
    int mark = status->m231 - 1;
    atn::D3AnimeInstance* inst = mark >= 0 ? mColorMarks[mark] : 0;
    if (inst && inst->GetTask()) {
        inst->mVisible = 1;
        fn_805112A8(entry, inst, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
        SetPos_unk("base_pos", inst->GetTask(), task->fn_801F4E8C(fn_800DC6B4(name)));
    }
    if (m1378->GetTask()) {
        m1378->mVisible = 1;
        fn_805112A8(entry, m1378, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
        SetPos_unk("base_pos", m1378->GetTask(), task->fn_801F4E8C(fn_800DC6B4(name)));
        if (mark > 0) {
            m1378->GetTask()->SetValue0_unk("unlock", 1.0f);
        } else {
            m1378->GetTask()->SetValue0_unk("unlock", 0.0f);
        }
    }
}

void CosEditProtector::fn_801D77A0(int* ids, atn::D3AnimeInstance** items, NewCampPartsEntry_unk* entry,
                                   atn::D3AnimeInstance* base, int item) {
    fn_801D77A4(ids, items, entry, base, item);
}

void CosEditProtector::fn_801D77A4(int* ids, atn::D3AnimeInstance** items, NewCampPartsEntry_unk* entry,
                                   atn::D3AnimeInstance* base, int item) {
    if (!items) {
        return;
    }
    CosEditUV_unk uv(1.0f, 1.0f, 1.0f, 1.0f);
    if (item >= 0) {
        CharaIdEntry_unk* info = fn_802091E8(item);
        int icon = info ? info->mIcon : 0;
        if (icon > 0) {
            int index = icon - 1;
            int x = index % 4;
            int y = index / 4;
            uv = CosEditUV_unk(0.25f * x, 0.5f * y, 0.25f * (x + 1), 0.5f * (y + 1));
        }
    }
    base->GetTask()->SetValues2_unk("uv0001", uv);
    base->GetTask()->SetValues2_unk("mask_uv0001", uv);
    for (int i = 0; i < 8; i++) {
        atn::D3AnimeInstance* mark = items[i];
        mark->mVisible = 1;
        fn_805112A8(entry, mark, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
        char name[0x40];
        sprintf(name, "palette%02d", i);
        atn::D2A_DrawRect rect = base->GetTask()->GetRect_unk(name);
        mark->GetTask()->SetValues1_unk("base_pos", rect);
        Palette_unk* palette = fn_8020BCEC(ids[fn_80117214(i)]);
        if (palette) {
            mark->GetTask()->SetValue0_unk("unlock", 1.0f);
            mark->GetTask()->SetColor_unk("paletteColor", 255.0f * (0.25f * palette->mColor.r), 255.0f * (0.25f * palette->mColor.g), 255.0f * (0.25f * palette->mColor.b));
        } else {
            mark->GetTask()->SetValue0_unk("unlock", 0.0f);
        }
    }
    items[8]->mVisible = 0;
}

void CosEditProtector::fn_801D7AC0(int* ids, atn::D3AnimeInstance** items, NewCampPartsEntry_unk* entry,
                                   atn::D3Anime* base, int item) {
    if (!items) {
        return;
    }
    CosEditUV_unk uv(1.0f, 1.0f, 1.0f, 1.0f);
    if (item >= 0) {
        CharaIdEntry_unk* info = fn_802091E8(item);
        int icon = info ? info->mIcon : 0;
        if (icon > 0) {
            int index = icon - 1;
            int x = index % 4;
            int y = index / 4;
            uv = CosEditUV_unk(0.25f * x, 0.5f * y, 0.25f * (x + 1), 0.5f * (y + 1));
        }
    }
    ((atn::D2A_Task*)base->GetTask())->SetParam2_unk("uv0001", uv);
    ((atn::D2A_Task*)base->GetTask())->SetParam2_unk("mask_uv0001", uv);
    for (int i = 0; i < 8; i++) {
        atn::D3AnimeInstance* mark = items[i];
        mark->mVisible = 1;
        fn_805112A8(entry, mark, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
        char name[0x40];
        sprintf(name, "palette%02d", i);
        atn::D2A_DrawRect rect = GetRect_unk((atn::D2A_Task*)base->GetTask(), name);
        mark->GetTask()->SetValues1_unk("base_pos", rect);
        Palette_unk* palette = fn_8020BCEC(ids[fn_80117214(i)]);
        if (palette) {
            mark->GetTask()->SetValue0_unk("unlock", 1.0f);
            mark->GetTask()->SetColor_unk("paletteColor", 255.0f * (0.25f * palette->mColor.r), 255.0f * (0.25f * palette->mColor.g), 255.0f * (0.25f * palette->mColor.b));
        } else {
            mark->GetTask()->SetValue0_unk("unlock", 0.0f);
        }
    }
    items[8]->mVisible = 0;
}

void CosEditProtector::fn_801D7DE8(int* x, int* y, int cols, int rows, int count) {
    void* pad = lbl_8087EF70;
    if (fn_800A55AC(pad, 0, 0x1A) || fn_800A55AC(pad, 0, 0)) {
        if (--*y < 0) {
            *y = rows - 1;
        }
        if (count <= *x + *y * cols) {
            *y = *y - 1;
        }
        fn_80117228(3);
    } else if (fn_800A55AC(pad, 0, 0x19) || fn_800A55AC(pad, 0, 1)) {
        (*y)++;
        if (count <= *x + *y * cols) {
            (*y)++;
        }
        if (*y >= rows) {
            *y = 0;
        }
        fn_80117228(3);
    } else if (fn_800A55AC(pad, 0, 0x18) || fn_800A55AC(pad, 0, 3)) {
        if (++*x >= cols) {
            *x = 0;
        }
        if (count <= *x + *y * cols) {
            *x = 0;
        }
        fn_80117228(3);
    } else if (fn_800A55AC(pad, 0, 0x17) || fn_800A55AC(pad, 0, 2)) {
        if (--*x < 0) {
            *x = cols - 1;
            if (count <= *x + *y * cols) {
                *x = count % cols - 1;
            }
        }
        fn_80117228(3);
    }
}

CosEditCell_unk* CosEditProtector::fn_801D8040() {
    return &mColorCells[m1F8][m1FC];
}

CosEditCell_unk* CosEditProtector::fn_801D8060() {
    return &mPartCells[m200][m204];
}
