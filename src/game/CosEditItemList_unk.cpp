#include "game/CosEditProtector.h"
#include "atn/D2A_Data.h"
#include "game/GameTask.h"
#include "game/NewCampTask.h"
#include "game/CostumeEditChara.h"
#include "game/CharaTask.h"
#include "game/CharaStatus.h"
#include "game/Inventory.h"
#include "game/MenuCommonTask.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/SoundRef.h"
#include "atn/SoundManager.h"
#include "db/EquipParam_unk.h"
#include "game/MslSort_unk.h"
#include "game/InventoryEquip_unk.h"
#include "game/NewCampPairs_unk.h"
#include "macros.h"
#include "atn/D2A_TaskInstanceC.h"
#include "db/ItemParam_unk.h"
#include "db/WeaponParam_unk.h"

// Third file of CosEditProtector (inferred file name, game/CosEditProtector.cpp and
// game/CosEditPalette_unk.cpp have the rest): the equipment lists of the costume menu (states 0, 2,
// 3, 11-13), their item lists and the std::sort copies of the lists.

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s);          // inferred: string hash
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;                                // inferred: pad
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
extern "C" atn::SoundRef fn_80117228(int id);                 // inferred: plays a system sound effect
extern "C" const wchar_t* fn_80116FC0(int a, int id);         // inferred: system text
extern "C" GameTask* lbl_8087F430;                            // inferred: field
// inferred: not used by this file (only its __sinit is left; as game/CosEditPalette_unk.cpp)
static atn::Vector3 sHidePos(0.0f, -600.0f, 0.0f);


// inferred: face (member id) of the selected member; name invented
static inline int SelectedFace_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mFace;
}
// codegen: equipment of a member; name invented
// (not static: the original emits the copies of GetEquip_unk and Order at the start of the file, 0x801D80A0; the
// linker drops this one)
Inventory::Equip_unk* EquipOf_unk(int member) {
    return Inventory::Order()->GetEquip_unk(member);
}

// inferred: the common menu task (read before the arguments of the call); name invented
static inline MenuCommonTask* Menu_unk() {
    return MenuCommonTask::sInstance;
}
// inferred: character of the selected member; name invented
static inline CharaTask* SelectedChara_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mChara;
}
// inferred: state 0, the top page: four slots (two protectors, two equipments) and the costume
// page; A opens the list of the slot, B closes the menu
void CosEditProtector::fn_801D80BC() {
    switch (m1B98) {
    case 0:
    case 1: {
        int slot = m1B98 == 0 ? 0 : 1;
        WeaponParamEntry_unk* item = fn_801CFA5C(fn_801CF334()->mFace, slot);
        mSelect->fn_801E7D78(item, 1);
        ItemParamEntry_unk* data = fn_80211480(item->fn_80206BE4());
        if (data != 0) {
            MenuCommonTask::sInstance->fn_804A3C24(data->mText, 0);
        }
        break;
    }
    case 2:
    case 3: {
        int slot = m1B98 == 2 ? 0 : 1;
        EquipParamEntry_unk* entry = fn_801CFAA8(fn_801CF334()->mFace, slot);
        mSelect->fn_801E7EA8(entry, 1);
        ItemParamEntry_unk* data = fn_80211480(entry->fn_8020EF80());
        if (data != 0) {
            MenuCommonTask::sInstance->fn_804A3C24(data->mText, 0);
        }
        break;
    }
    default:
        mSelect->fn_801E7EA8(0, 1);
        break;
    }
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        if (m1B98 == 4) {
            if (lbl_8087F430->fn_80370174(0xC6) == 0) {
                lbl_8087F430->fn_80370320(0xC6, 1, 0);
            }
            fn_80117228(1);
            vf34(11);
        } else if (m1B98 == 0 || m1B98 == 1) {
            int slot = m1B98 == 0 ? 0 : 1;
            int member = SelectedFace_unk(this);
            WeaponParamEntry_unk* item = fn_801CFA5C(member, slot);
            fn_801E07A4(member, slot);
            if (mB4C.mSize != 0) {
                if (item == 0) {
                    fn_80117228(0xB);
                    if (lbl_8087F430 != 0) {
                        lbl_8087F430->fn_803750E4(0x159);
                    }
                } else {
                    fn_80117228(1);
                    fn_80117228(0xA);
                    m1E4 = slot;
                    vf34(3);
                }
            } else if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x395) &&
                       lbl_8087F430->fn_80370174(0x396)) {
                fn_80117228(0xB);
                Menu_unk()->fn_804A4294(fn_80116FC0(1, 0x111));
            } else {
                fn_80117228(0xB);
                if (lbl_8087F430 != 0) {
                    lbl_8087F430->fn_803750E4(0x159);
                }
            }
        } else {
            CostumeEditChara* sel = fn_801CF334();
            Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[sel->mFace];
            if (m1B98 == 3 && (fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                fn_80117228(0xB);
            } else {
                m1E4 = m1B98 != 2;
                fn_80117228(1);
                fn_80117228(0xA);
                vf34(2);
            }
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        vf34(1);
        if (lbl_8087EFE8) {
            lbl_8087EFE8->fn_800CFBA0(1, 0, 0x20, 30);
            lbl_8087EFE8->fn_800CFBA0(2, 0, 0x20, 15);
        }
    } else {
        int cursor = m80;
        fn_80510D64(1, 3);
        if (cursor != m80) {
            m1B98 = m80;
        }
    }
}

extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int a, int b); // inferred: moves a list cursor
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...);                  // inferred: wide sprintf
extern "C" const wchar_t lbl_808813D0;
#include "atn/TextTable_unk.h"
#include "db/CharaIdTable_unk.h" // fn_8020924C: character data (its name and face icon)
#include "std/vector_podbuf_unk.h"

// inferred: storage of a list of weapon items (no calls left, no code): the strings "Memory allocation failure" go in
// .data in the reverse order of the instantiation of __allocate (items 0x80782860, weapon items 0x8078287C)
static inline CosEditWeaponItem_unk* NewWeaponItems_unk(unsigned int n) {
    return std::vector<CosEditWeaponItem_unk>::__allocate(n);
}

STD_VECTOR_PODBUF_PUSH_UNK(CosEditItem_unk)
extern "C" int fn_80219558(int id);            // inferred: party member of a character id

// inferred: puts the cursor of the list `list` on the entry of `item`, keeping its row on the page (the protector
// list has its own function, CosEditProtector::fn_801E7098); name invented
static inline void KeepCursor_unk(std::vector<CosEditItem_unk>* lists, CosEditItem_unk* item, int list, int* cursor,
                                  int* top) {
    int row = *cursor - *top;
    for (int i = 0; i < (int)lists[list].size(); i++) {
        CosEditItem_unk* e = &lists[list][i];
        if (e->mOwner == item->mOwner && e->mIndex == item->mIndex) {
            *cursor = i;
            *top = MAX(i - row, 0);
            if (lists[list].size() < 10) {
                *top = 0;
            }
            break;
        }
    }
}

// inferred: entry of a list; name invented
static inline CosEditItem_unk* ItemAt_unk(std::vector<CosEditItem_unk>& list, int i) { return &list.mData[i]; }
// inferred: state 2, the list of the equipments of the slot m1E4: A equips the item (taking it
// from the member who has it), B goes back, the two shoulder buttons sort the list
void CosEditProtector::fn_801D8560() {
    if (mB34[m1E4].mSize != 0 && m80 < (int)mB34[m1E4].mSize) {
        CosEditItem_unk* e = ItemAt_unk(mB34[m1E4], m80);
        if (e != 0) {
            mSelect->fn_801E7EA8(e->mItem, 1);
            ItemParamEntry_unk* data = fn_80211480(e->mItem->fn_8020EF80());
            if (data != 0) {
                MenuCommonTask::sInstance->fn_804A3C24(data->mText, 0);
            }
        }
    }
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        if (mB34[m1E4].mSize != 0 && m80 < (int)mB34[m1E4].mSize) {
            CharaTask* chara = SelectedChara_unk(this);
            int member = SelectedFace_unk(this);
            CosEditItem_unk* e = 0;
            if (mB34[m1E4].mSize != 0) {
                e = ItemAt_unk(mB34[m1E4], m80);
            }
            if (e == 0) {
                fn_80117228(0xB);
                return;
            }
            Inventory::Equip_unk* equip = EquipOf_unk(member);
            if (m1E4 == 1 && (fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
                MenuCommonTask::sInstance->fn_804A4294(lbl_8087F1E4->Get_unk(0x375));
                fn_80117228(0xB);
                return;
            }
            int ok;
            if (e->mOwner >= 0) {
                EquipParamEntry_unk* cur = fn_801CFAA8(member, m1E4);
                if (e->mEnabled == 0) {
                    fn_80117228(0xB);
                    CharaIdEntry_unk* info = fn_8020924C(e->mOwner);
                    const wchar_t* format = lbl_8087F1E4->Get_unk(0x225);
                    wchar_t text[0x100];
                    fn_800DD3FC(text, format, info->mName,
                                fn_80211480(cur->fn_8020EF80())->mName);
                    MenuCommonTask::sInstance->fn_804A4300(text);
                    return;
                }
                int other = fn_80219558(e->mOwner);
                Inventory::Equip_unk* own = EquipOf_unk(member);
                CharaTask* otherChara = (CharaTask*)((NewCampTask*)m48)->fn_80530384(other).m04;
                CosEditItem_unk back;
                back.Clear_unk();
                back.mItem = cur;
                back.mId = m1E4;
                back.mIndex = own->mProtectors[m1E4].mId;
                back.mOwner = -1;
                back.mEnabled = 1;
                if (((EquipParamEntry_unk*)cur)->fn_8020EF4C()) {
                    fn_801DC42C(other, otherChara, &back, 0, 0);
                    ok = fn_801DC42C(member, chara, e, 0, 0);
                } else {
                    ok = fn_801DC42C(member, chara, e, 0, 0);
                    fn_801DC42C(other, otherChara, &back, 0, 0);
                }
            } else {
                if (e->mEnabled == 0) {
                    fn_80117228(0xB);
                    MenuCommonTask::sInstance->fn_804A4294(lbl_8087F1E4->Get_unk(0x227));
                    return;
                }
                ok = fn_801DC42C(member, chara, e, 1, 1);
            }
            if (ok) {
                fn_801DD26C(member);
                fn_801E6EF0(fn_801CF334()->mFace, m1E4, &m80, &m88, 0);
                fn_801E6714();
            }
            fn_80117228(0xD);
        } else {
            fn_80117228(0xB);
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        fn_80117228(0xA);
        vf34(0);
    } else if (fn_800A555C(pad, 0, 13) && mB34[m1E4].size() != 0) {
        fn_80117228(0x12);
        mB7C = 1;
        CosEditItem_unk sel;
        if (mB34[m1E4].size() != 0) {
            sel = mB34[m1E4][m80];
        }
        fn_801DD26C(fn_801CF334()->mFace);
        KeepCursor_unk(mB34, &sel, m1E4, &m80, &m88);
        fn_801E6714();
    } else if (fn_800A555C(pad, 0, 12) && mB34[m1E4].size() != 0) {
        fn_80117228(0x12);
        mB7C = 0;
        CosEditItem_unk sel;
        if (mB34[m1E4].size() != 0) {
            sel = mB34[m1E4][m80];
        }
        fn_801DD26C(fn_801CF334()->mFace);
        KeepCursor_unk(mB34, &sel, m1E4, &m80, &m88);
        fn_801E6714();
    } else {
        int cursor = m80;
        fn_804A4494(&m80, &m88, m84, m8C, 1, 3);
        if (cursor != m80) {
            fn_801E6714();
        }
    }
}

// inferred: state 3, the list of the protectors of the slot m1E4 (as fn_801D8560)
void CosEditProtector::fn_801D8CC4() {
    if (mB4C.size() != 0 && m80 < (int)mB4C.size()) {
        CosEditWeaponItem_unk* e = &mB4C[m80];
        WeaponParamEntry_unk* item = fn_80206C50(e->mId);
        mSelect->fn_801E7D78(item, e->mIndex < 0);
        ItemParamEntry_unk* data = fn_80211480(item->fn_80206BE4());
        if (data != 0) {
            MenuCommonTask::sInstance->fn_804A3C24(data->mText, 0);
        }
    }
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        if (fn_801D5420(fn_801CF334()->mFace, m1E4) == 0) {
            fn_80117228(0xB);
            Menu_unk()->fn_804A4294(fn_80116FC0(1, 0x111));
            return;
        }
        if (mB4C.size() != 0 && m80 < (int)mB4C.size()) {
            CharaTask* chara = SelectedChara_unk(this);
            int member = SelectedFace_unk(this);
            CosEditWeaponItem_unk* e = &mB4C[m80];
            int ok;
            if (e->mOwner >= 0) {
                WeaponParamEntry_unk* cur = fn_801CFA5C(member, m1E4);
                if (e->mEnabled == 0) {
                    fn_80117228(0xB);
                    if (fn_801D5420(fn_80219558(e->mOwner), e->m14) == 0) {
                        MenuCommonTask::sInstance->fn_804A4294(lbl_8087F1E4->Get_unk(0x223));
                        return;
                    }
                    CharaIdEntry_unk* info = fn_8020924C(e->mOwner);
                    const wchar_t* format = lbl_8087F1E4->Get_unk(0x225);
                    wchar_t text[0x100];
                    fn_800DD3FC(text, format, info->mName,
                                (fn_80211480(cur->fn_80206BE4()))->mName);
                    MenuCommonTask::sInstance->fn_804A4300(text);
                    return;
                }
                int other = fn_80219558(e->mOwner);
                CharaTask* otherChara = (CharaTask*)((NewCampTask*)m48)->fn_80530384(other).m04;
                CosEditWeaponItem_unk back;
                back.mItem = cur;
                back.mId = cur->fn_80206BE4();
                back.mIndex = -1;
                back.mOwner = -1;
                back.mEnabled = 1;
                back.m14 = e->m14;
                fn_801CF3C0(other, otherChara, &back, e->m14, 0, 0);
                ok = fn_801CF3C0(member, chara, e, m1E4, 0, 0);
            } else {
                ok = fn_801CF3C0(member, chara, e, m1E4, 1, 1);
            }
            if (ok) {
                fn_801E07A4(member, m1E4);
                fn_801E6FC8(member, m1E4, &m80, &m88, 0);
                fn_801E6B10();
            }
            fn_80117228(0xD);
        } else {
            fn_80117228(0xB);
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        fn_80117228(0xA);
        vf34(0);
    } else if (fn_800A555C(pad, 0, 13) && mB4C.size() != 0) {
        fn_80117228(0x12);
        mB80 = 1;
        CosEditWeaponItem_unk sel;
        if (mB4C.size() != 0) {
            sel = mB4C[m80];
        }
        fn_801E07A4(fn_801CF334()->mFace, m1E4);
        fn_801E7098(&sel, m1E4, &m80, &m88);
        fn_801E6B10();
    } else if (fn_800A555C(pad, 0, 12) && mB4C.size() != 0) {
        fn_80117228(0x12);
        mB80 = 0;
        CosEditWeaponItem_unk sel;
        if (mB4C.size() != 0) {
            sel = mB4C[m80];
        }
        fn_801E07A4(fn_801CF334()->mFace, m1E4);
        fn_801E7098(&sel, m1E4, &m80, &m88);
        fn_801E6B10();
    } else {
        int cursor = m80;
        fn_804A4494(&m80, &m88, m84, m8C, 1, 3);
        if (cursor != m80) {
            fn_801E6B10();
        }
    }
}

// inferred: state 11, the best equipment page: A applies it (state 12) or takes everything off
// (state 13), B goes back
void CosEditProtector::fn_801D924C() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 4)) {
        switch (m1BBC) {
        case 1:
            fn_80117228(0x12);
            vf34(12);
            break;
        case 0:
            fn_80117228(0x12);
            vf34(13);
            break;
        }
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        vf34(0);
    } else {
        int cursor = m80;
        fn_80510D64(1, 3);
        if (cursor != m80) {
            m1BBC = m80;
        }
    }
}

// inferred: state 12, takes every protector and equipment off the member
void CosEditProtector::fn_801D9388() {
    int member = fn_801CF334()->mFace;
    CharaTask* chara = fn_801CF334()->mChara;
    fn_801DD26C(member);
    if (fn_801D5420(member, 0)) {
        fn_801DCF60(member, chara, 0, 1);
    }
    if (member == 3) {
        fn_801DCF60(member, chara, 1, 1);
    }
    fn_801DC42C(member, chara, fn_801DCE88(member, 0, 1), 1, 1);
    Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[member];
    if (!(fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
        fn_801DC42C(member, chara, fn_801DCE88(member, 1, 1), 1, 1);
    }
    vf34(0);
}

extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);

typedef MslIter_unk<CosEditItem_unk> CosEditItemIter_unk;
// codegen: release asserts (empty). The original is over the inlining budget (R3) in the sorts with the two
// predicates in the anonymous namespace below and in fn_801E07A4 (their iterator operators, vector accessors,
// selection sort and predicate are called out of line): the predicates and the begin()/end() of the weapon
// lists are larger than their code; names invented
#define COSEDIT_ASSERT_UNK(x) ((void)0)
#define COSEDIT_ASSERT10_UNK(x)                                                                              \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x);                                                                                   \
    COSEDIT_ASSERT_UNK(x)

inline CosEditItemIter_unk CosEditBegin_unk(std::vector<CosEditItem_unk>& list);
inline CosEditItemIter_unk CosEditEnd_unk(std::vector<CosEditItem_unk>& list);
// inferred: the same for the weapon lists (weak copies 0x801E66F8 and 0x801E6700)
typedef MslIter_unk<CosEditWeaponItem_unk> CosEditWeaponIter_unk;
inline CosEditWeaponIter_unk CosEditBegin_unk(std::vector<CosEditWeaponItem_unk>& list);
inline CosEditWeaponIter_unk CosEditEnd_unk(std::vector<CosEditWeaponItem_unk>& list);
// codegen: predicates of the std::sort of the lists: by kind (out of line, below), for the members who wear
// armour (physical defence first) and for the others (magic defence first); the members' own pieces first,
// then by value and name
extern "C" wchar_t* wcschr(const wchar_t* s, wchar_t c);
extern "C" unsigned long wcslen(const wchar_t* s);

namespace {
// inferred: in an anonymous namespace (its L"%s" goes to the @wstringBase0 pool of the file, as ShopBase)
struct CosEditEquipLess_unk {
    bool operator()(const CosEditItem_unk& a, const CosEditItem_unk& b) const {
        COSEDIT_ASSERT_UNK(&a != 0);
        COSEDIT_ASSERT_UNK(&b != 0);
        COSEDIT_ASSERT_UNK(a.mItem != 0);
        COSEDIT_ASSERT_UNK(b.mItem != 0);
        if (a.mIndex == b.mIndex) {
            COSEDIT_ASSERT_UNK(a.mOwner >= -1);
            COSEDIT_ASSERT_UNK(b.mOwner >= -1);
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_8020EF80());
        COSEDIT_ASSERT_UNK(na != 0);
        COSEDIT_ASSERT_UNK(na->mName != 0);
        ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_8020EF80());
        COSEDIT_ASSERT_UNK(nb != 0);
        COSEDIT_ASSERT_UNK(nb->mName != 0);
        wchar_t sa[64];
        COSEDIT_ASSERT_UNK(wcslen(na->mName) < 64);
        fn_800DD3FC(sa, L"%s\0", na->mName);
        wchar_t* plus = wcschr(sa, L'+');
        if (plus != 0) {
            COSEDIT_ASSERT_UNK(plus > sa);
            *plus = 0;
        }
        wchar_t sb[64];
        COSEDIT_ASSERT_UNK(wcslen(nb->mName) < 64);
        fn_800DD3FC(sb, L"%s\0", nb->mName);
        plus = wcschr(sb, L'+');
        if (plus != 0) {
            COSEDIT_ASSERT_UNK(plus > sb);
            *plus = 0;
        }
        if (wcscmp(sa, sb) == 0) {
            int la = wcslen(na->mName);
            int lb = wcslen(nb->mName);
            COSEDIT_ASSERT_UNK(la > 0);
            COSEDIT_ASSERT_UNK(lb > 0);
            if (la != lb) {
                COSEDIT_ASSERT_UNK(la < 64);
                COSEDIT_ASSERT_UNK(lb < 64);
                return la < lb;
            }
        }
        COSEDIT_ASSERT_UNK(na != nb);
        COSEDIT_ASSERT_UNK(&a != &b);
        return wcscmp(na->mName, nb->mName) < 0;
    }
};
} // namespace
// codegen: absolute value that reuses its parameter (the registers of the four predicates below depend on it;
// name invented)
inline float FAbs_unk(float x) {
    x = (float)__fabs(x);
    return x;
}
struct CosEditArmourLess_unk {
    bool operator()(const CosEditItem_unk& a, const CosEditItem_unk& b) const {
        if (a.mIndex == b.mIndex) {
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        if (FAbs_unk(((EquipParamEntry_unk*)a.mItem)->m08 - ((EquipParamEntry_unk*)b.mItem)->m08) < 1.1920929e-7f) {
            ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_8020EF80());
            ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_8020EF80());
            return wcscmp(na->mName, nb->mName) < 0;
        }
        return ((EquipParamEntry_unk*)a.mItem)->m08 > ((EquipParamEntry_unk*)b.mItem)->m08;
    }
};
struct CosEditRobeLess_unk {
    bool operator()(const CosEditItem_unk& a, const CosEditItem_unk& b) const {
        if (a.mIndex == b.mIndex) {
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        if (FAbs_unk(((EquipParamEntry_unk*)a.mItem)->m0C - ((EquipParamEntry_unk*)b.mItem)->m0C) < 1.1920929e-7f) {
            ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_8020EF80());
            ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_8020EF80());
            return wcscmp(na->mName, nb->mName) < 0;
        }
        return ((EquipParamEntry_unk*)a.mItem)->m0C > ((EquipParamEntry_unk*)b.mItem)->m0C;
    }
};

// inferred: inserts at the front of a member list (name invented)
inline void PushFront_unk(atn::FixedArray_unk<NewCampPair_unk*, 8>& list, NewCampPair_unk* pair) {
    NewCampPair_unk** pos = list.begin();
    unsigned int index = pos - list.mData;
    for (unsigned int i = list.mSize; i > index; i--) {
        list.mData[i] = list.mData[i - 1];
    }
    list.mData[index] = pair;
    list.mSize++;
}

static inline int MemberOf_unk(NewCampPair_unk* p) { return p->mId; }
static inline CharaTask* CharaOf_unk(NewCampPair_unk* p) { return p->m04; }
// codegen: empties a list of items; the sizes of the four lists are read into separate registers and the
// stores come later (0x801D9910), so each step has its own local. Name invented
static inline void ClearItems_unk(std::vector<CosEditItem_unk>& list) {
    unsigned int& size = list.mSize;
    const unsigned int old = size;
    unsigned int n = size;
    unsigned int rest = old - n;
    size = rest;
}

// inferred: state 13, takes everything off the whole party one member at a time: first every weapon and
// protector goes back to the inventory and the members are queued (the selected one first); then, while
// some member has no free armour of its kind, the members get the free robes (m1C90, kinds 1/3/5) or
// armours (m1C9C) of the inventory, and the others get the preferred free pieces
void CosEditProtector::fn_801D94D0() {
    if (m1BC8 < 0) {
        m1C0C.clear();
        m1C30.clear();
        m1C54.clear();
        int count = ((NewCampTask*)m48)->GetPairCount_unk();
        for (int i = 0; i < count; i++) {
            NewCampPair_unk* pair = &((NewCampTask*)m48)->m1224[(unsigned int)i];
            Inventory::Equip_unk* equip = EquipOf_unk(pair->mId);
            for (int slot = 0; slot < 2; slot++) {
                if (slot == 1 && pair->mId != 3) {
                    continue;
                }
                if (fn_801D5420(pair->mId, slot)) {
                    int id = (fn_801CFA5C(pair->mId, slot))->fn_80206BE4();
                    if (id > 0) {
                        Inventory::Order()->AddItem(id, 1, 1, 0, 0, 0, 0);
                        equip->mWeapons[slot].mId = -1;
                    }
                }
            }
            for (int slot = 0; slot < 2; slot++) {
                int id = (fn_801CFAA8(pair->mId, slot))->fn_8020EF80();
                if (id > 0) {
                    Inventory::Order()->AddItem(id, 1, 1, 0, 0, 0, 0);
                    equip->mProtectors[slot].mId = -1;
                    if (slot == 0) {
                        equip->mProtectors[2].mId = -1;
                    } else if (slot == 1) {
                        equip->mProtectors[3].mId = -1;
                    }
                }
            }
        }
        m1BC8 = fn_801CF334()->mFace;
        for (int i = 0; i < count; i++) {
            NewCampPair_unk* pair = &((NewCampTask*)m48)->GetPair_unk((unsigned int)i);
            if (pair != 0) {
                if (pair->mId == m1BC8) {
                    PushFront_unk(m1C0C, pair);
                } else {
                    m1C0C.push_back(pair);
                }
            }
        }
        return;
    }
    if (m1C0C.size() == 0) {
        for (int i = 0; i < m1C30.size(); i++) {
            NewCampPair_unk* pair = m1C30[i];
            int member = pair->mId;
            CharaTask* chara = pair->m04;
            if (fn_801D5420(member, 0)) {
                fn_801DCF60(member, chara, 0, 0);
            }
            if (member == 3) {
                fn_801DCF60(member, chara, 1, 0);
            }
            if (pair->mId == m1BC8) {
                PushFront_unk(m1C54, pair);
            } else {
                m1C54.push_back(pair);
            }
        }
        m1C54.clear();
        m1C30.clear();
        vf34(0);
        return;
    }
    if (m1BCC == 0) {
        m1C78.clear();
        ClearItems_unk(m1C84);
        ClearItems_unk(m1C90);
        ClearItems_unk(m1C9C);
        for (int k = 0; k < fn_802114D8(); k++) {
            ItemParamEntry_unk* param = fn_802114E0(k);
            if (param == 0 || !fn_8020EF04(param->mId)) {
                continue;
            }
            EquipParamEntry_unk* entry = fn_8020EFEC(param->mId);
            if (entry == 0) {
                continue;
            }
            int num = (Inventory::Order())->fn_804444E8(param->mId);
            if (num <= 0) {
                continue;
            }
            std::vector<CosEditItem_unk>* list = 0;
            if (entry->mKind == 0) {
                if (entry->fn_8020EF4C()) {
                    if (entry->mA8 == 8) {
                        list = &m1C9C;
                    } else {
                        list = &m1C90;
                    }
                } else {
                    list = &m1C78;
                }
            } else if (entry->mKind == 1) {
                list = &m1C84;
            }
            if (list == 0) {
                continue;
            }
            for (int j = 0; j < num; j++) {
                CosEditItem_unk item;
                item.mItem = entry;
                item.mId = entry->mKind;
                item.mIndex = entry->mId;
                item.mOwner = -1;
                item.mEnabled = 1;
                item.m14 = param->mId;
                list->push_back(item);
            }
        }
        if (m1C78.size() >= m1C0C.size() && m1C84.size() >= m1C0C.size()) {
            m1BCC = 1;
        } else {
            int armours = 0;
            int robes = 0;
            for (int i = m1C0C.size() - 1; i >= 0; i--) {
                int id = m1C0C[(unsigned int)i]->mId;
                if (id == 1 || id == 3 || id == 5) {
                    robes++;
                } else {
                    armours++;
                }
            }
            NewCampPair_unk* found = 0;
            int pick = -1;
            int selected = -1;
            for (int i = 0; i < m1C0C.size(); i++) {
                if (m1BC8 == m1C0C[i]->mId) {
                    selected = i;
                    break;
                }
            }
            CosEditItem_unk* best = 0;
            if (m1C90.size() != 0) {
                MslSort_unk(CosEditBegin_unk(m1C90), CosEditEnd_unk(m1C90), CosEditArmourLess_unk());
                best = m1C90.begin();
                for (int i = m1C0C.size() - 1; i >= 0; i--) {
                    int id = m1C0C[(unsigned int)i]->mId;
                    if (id == 1 || id == 3 || id == 5) {
                        if (m1BC8 != id || robes < 2) {
                            pick = i;
                            break;
                        }
                    }
                }
                if (pick >= 0 && selected >= 0 && pick != selected &&
                    (m1BC8 == 1 || m1BC8 == 3 || m1BC8 == 5)) {
                    fn_801DD26C(m1BC8);
                    CosEditItem_unk* cur = fn_801DCE88(m1BC8, 0, 0);
                    if (cur != 0 && cur->mIndex == best->mIndex) {
                        pick = selected;
                    }
                }
                if (pick >= 0 && pick < (int)m1C0C.size()) {
                    found = m1C0C[(unsigned int)pick];
                    m1C0C.erase(m1C0C.begin() + (unsigned int)pick);
                }
            }
            if (found == 0 && m1C9C.size() != 0) {
                MslSort_unk(CosEditBegin_unk(m1C9C), CosEditEnd_unk(m1C9C), CosEditArmourLess_unk());
                best = m1C9C.begin();
                for (int i = m1C0C.size() - 1; i >= 0; i--) {
                    int id = m1C0C[(unsigned int)i]->mId;
                    if (id == 0 || id == 2 || id == 4 || id == 6) {
                        if (m1BC8 != id || armours < 2) {
                            pick = i;
                            break;
                        }
                    }
                }
                if (pick >= 0 && selected >= 0 && pick != selected &&
                    (m1BC8 == 0 || m1BC8 == 2 || m1BC8 == 4 || m1BC8 == 6)) {
                    fn_801DD26C(m1BC8);
                    CosEditItem_unk* cur = fn_801DCE88(m1BC8, 0, 0);
                    if (cur != 0 && cur->mIndex == best->mIndex) {
                        pick = selected;
                    }
                }
                if (pick >= 0 && pick < (int)m1C0C.size()) {
                    found = m1C0C[(unsigned int)pick];
                    m1C0C.erase(m1C0C.begin() + (unsigned int)pick);
                }
            }
            if (found != 0) {
                int member = found->mId;
                if (member == m1BC8) {
                    CharaTask* chara = CharaOf_unk(found);
                    if (fn_801D5420(member, 0)) {
                        fn_801DCF60(member, chara, 0, 0);
                    }
                    if (member == 3) {
                        fn_801DCF60(member, chara, 1, 0);
                    }
                    m1C54.push_back(found);
                } else {
                    m1C30.push_back(found);
                }
                fn_801DC42C(found->mId, (CharaTask*)found->m04, best, 0, 1);
            }
            return;
        }
    }
    NewCampPair_unk* pair = m1C0C[0];
    fn_801DD26C(pair->mId);
    int member = MemberOf_unk(pair);
    CharaTask* chara = CharaOf_unk(pair);
    if (fn_801D5420(member, 0)) {
        fn_801DCF60(member, chara, 0, 0);
    }
    if (member == 3) {
        fn_801DCF60(member, chara, 1, 0);
    }
    fn_801DC42C(member, chara, fn_801DCE88(member, 0, 0), 0, 1);
    if (!(fn_8020ED84(0, Inventory::Order()->mEquip[member].mProtectors[0].mId))->fn_8020EF4C()) {
        fn_801DC42C(member, chara, fn_801DCE88(member, 1, 0), 0, 1);
    }
    m1C54.push_back(pair);
    m1C0C.erase(m1C0C.begin());
}
// inferred: begin() and end() of the lists as iterators (weak copies 0x801DC410 and 0x801DC418)
inline CosEditItemIter_unk CosEditBegin_unk(std::vector<CosEditItem_unk>& list) {
    return CosEditItemIter_unk(list.begin());
}
inline CosEditItemIter_unk CosEditEnd_unk(std::vector<CosEditItem_unk>& list) {
    return CosEditItemIter_unk(list.end());
}

extern "C" int fn_80219544(int member); // inferred: character id of a party member


// codegen: equips the equipment entry on the member (a: puts the old one back in the inventory, b:
// takes the new one out); a full-body piece also fills the second slot, and taking one off puts the
// preferred free piece in it. 0 when nothing changes
// (fn_801DC8C8 is not auto-inlined in the original: one empty assert in it puts it over the threshold)
int CosEditProtector::fn_801DC42C(int member, CharaTask* chara, CosEditItem_unk* e, int a, int b) {
    if (e != 0 && e->mIndex >= 0) {
        Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[member];
        int slot = 0;
        int kind = ((EquipParamEntry_unk*)e->mItem)->mKind;
        if (kind == 1 || kind == 3) {
            slot = 1;
        }
        if (m1E8 == 2 && e->mIndex == equip->mProtectors[slot].mId) {
            return 0;
        }
        int wasFull = slot == 0 && (fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C();
        int isFull = slot == 0 && (fn_8020ED84(0, e->mIndex))->fn_8020EF4C();
        fn_801DC8C8(member, slot, e->mIndex);
        if (slot == 0) {
            fn_801DC8C8(member, 2, e->mIndex);
        } else if (slot == 1) {
            fn_801DC8C8(member, 3, e->mIndex);
        }
        if (isFull) {
            fn_801DC8C8(member, 1, e->mIndex);
            fn_801DC8C8(member, 3, e->mIndex);
        }
        if (a) {
            EquipParamEntry_unk* cur = fn_801CFAA8(member, slot);
            Inventory::Order()->AddItem(cur->fn_8020EF80(), 1, 1, 0, 0, 0, 0);
        }
        if (!wasFull && isFull) {
            EquipParamEntry_unk* cur = fn_801CFAA8(member, 1);
            Inventory::Order()->AddItem(cur->fn_8020EF80(), 1, 1, 0, 0, 0, 0);
        }
        int base = member * 4;
        Inventory::instance_->fn_8044D0DC(slot, e->mIndex, slot + base, member);
        if (slot == 0) {
            Inventory::instance_->fn_8044D0DC(2, e->mIndex, base + 2, member);
        } else if (slot == 1) {
            Inventory::instance_->fn_8044D0DC(3, e->mIndex, base + 3, member);
        }
        if (isFull) {
            Inventory::instance_->fn_8044D0DC(1, e->mIndex, base + 1, member);
            Inventory::instance_->fn_8044D0DC(3, e->mIndex, base + 3, member);
        }
        if (b) {
            EquipParamEntry_unk* cur = fn_8020ED84(slot, e->mIndex);
            Inventory::Order()->fn_8044441C(cur->fn_8020EF80(), 1);
        }
        CharaStatus* status = Inventory::instance_->GetPlayerStatusInfo(member);
        fn_801CEA98(member, chara, slot, e->mIndex, -1, 0, isFull ? 0 : status->fn_801347C8(slot), 0xE);
        if (slot == 0) {
            fn_801CEA98(member, chara, 2, e->mIndex, -1, 0, isFull ? 0 : status->fn_801347C8(2), 0xE);
        } else if (slot == 1) {
            fn_801CEA98(member, chara, 3, e->mIndex, -1, 0, isFull ? 0 : status->fn_801347C8(3), 0xE);
        }
        if (isFull) {
            fn_801CEA98(member, chara, 1, e->mIndex, -1, 0, 0, 0xE);
            fn_801CEA98(member, chara, 3, e->mIndex, -1, 0, isFull ? 0 : status->fn_801347C8(3), 0xE);
        }
        if (wasFull && !isFull) {
            fn_801DD26C(member);
            fn_801DC42C(member, chara, fn_801DCE88(member, 1, 0), 0, 1);
        }
        return 1;
    }
    return 0;
}


// codegen: forgets the record of the equipment of the slot when the new item `id` is of another
// kind (or the slot was empty)
// codegen: noinline: the original calls it with bl
__declspec(noinline) void CosEditProtector::fn_801DC8C8(int member, int slot, int id) {
    EquipParamEntry_unk* cur = fn_8020ED84(slot, Inventory::instance_->mEquip[member].mProtectors[slot].mId);
    EquipParamEntry_unk* next = fn_8020ED84(slot, id);
    int index = slot + member * 4;
    if (cur == 0) {
        int* record = (int*)(Inventory::instance_)->fn_8044D034(index);
        if (record != 0) {
            *record = -1;
        }
    } else if (cur != 0 && next != 0 && cur->mA8 != next->mA8) { // inferred: EquipParamEntry_unk::mA8, the kind
        int* record = (int*)(Inventory::instance_)->fn_8044D034(index);
        if (record != 0) {
            *record = -1;
        }
    }
}

// inferred: equipment priorities of a member (fn_80218BB4/fn_80218BC4) and the data they compare
// (weapon or protector parameters); names invented
struct CosEditStat_unk {
    int mKind;
    int mValue;
};
struct CosEditPriority_unk {
    int m00;
    CosEditStat_unk mList[30];
};
// inferred: the preferred of two weapons: the first criterion of the member priorities that differs decides (kinds 1-4:
// a stat, 6: the strength of an element); a when the priorities end
void* CosEditProtector::fn_801DC9A4(void* priorities, void* a, void* b) {
    if (priorities == 0) {
        return a;
    }
    if (a != 0 && b == 0) {
        return a;
    }
    if (a == 0 && b != 0) {
        return b;
    }
    EquipParamEntry_unk* ga = (EquipParamEntry_unk*)a;
    EquipParamEntry_unk* gb = (EquipParamEntry_unk*)b;
    CosEditPriority_unk* p = (CosEditPriority_unk*)priorities;
    for (int i = 0; i < 30; i++) {
        CosEditStat_unk* c = &p->mList[i];
        if (c->mKind == 0) {
            break;
        }
        switch (c->mKind) {
        case 1:
            if (ga->m00 > gb->m00) {
                return a;
            }
            if (ga->m00 < gb->m00) {
                return b;
            }
            break;
        case 2:
            if (ga->m08 > gb->m08) {
                return a;
            }
            if (ga->m08 < gb->m08) {
                return b;
            }
            break;
        case 3:
            if (ga->m04 > gb->m04) {
                return a;
            }
            if (ga->m04 < gb->m04) {
                return b;
            }
            break;
        case 4:
            if (ga->m0C > gb->m0C) {
                return a;
            }
            if (ga->m0C < gb->m0C) {
                return b;
            }
            break;
        case 6: {
            int kind = c->mValue;
            ArmsCond_unk* ea = 0;
            if (ga->mE4[0].mId == kind && ga->mE4[0].mValue > 0) {
                ea = &ga->mE4[0];
            }
            if (ga->mE4[1].mId == kind && ga->mE4[1].mValue > 0) {
                ea = &ga->mE4[1];
            }
            ArmsCond_unk* eb = 0;
            if (gb->mE4[0].mId == kind && gb->mE4[0].mValue > 0) {
                eb = &gb->mE4[0];
            }
            if (gb->mE4[1].mId == kind && gb->mE4[1].mValue > 0) {
                eb = &gb->mE4[1];
            }
            if (ea != 0 && eb != 0) {
                if (ea->mValue > eb->mValue) {
                    return a;
                }
                if (ea->mValue < eb->mValue) {
                    return b;
                }
            } else if (ea != 0 && eb == 0) {
                return a;
            } else if (ea == 0 && eb != 0) {
                return b;
            }
            break;
        }
        }
    }
    return a;
}

// inferred: the preferred of two protectors (as fn_801DC9A4): the first criterion of the member priorities that differs decides (kinds 1-4:
// a stat, 6: the strength of an element); a when the priorities end
void* CosEditProtector::fn_801DCBA8(void* priorities, void* a, void* b) {
    if (priorities == 0) {
        return a;
    }
    if (a != 0 && b == 0) {
        return a;
    }
    if (a == 0 && b != 0) {
        return b;
    }
    WeaponParamEntry_unk* ga = (WeaponParamEntry_unk*)a;
    WeaponParamEntry_unk* gb = (WeaponParamEntry_unk*)b;
    CosEditPriority_unk* p = (CosEditPriority_unk*)priorities;
    for (int i = 0; i < 30; i++) {
        CosEditStat_unk* c = &p->mList[i];
        if (c->mKind == 0) {
            break;
        }
        switch (c->mKind) {
        case 1:
            if (ga->m00 > gb->m00) {
                return a;
            }
            if (ga->m00 < gb->m00) {
                return b;
            }
            break;
        case 2:
            if (ga->m08 > gb->m08) {
                return a;
            }
            if (ga->m08 < gb->m08) {
                return b;
            }
            break;
        case 3:
            if (ga->m04 > gb->m04) {
                return a;
            }
            if (ga->m04 < gb->m04) {
                return b;
            }
            break;
        case 4:
            if (ga->m0C > gb->m0C) {
                return a;
            }
            if (ga->m0C < gb->m0C) {
                return b;
            }
            break;
        case 6: {
            int kind = c->mValue;
            ArmsCond_unk* ea = 0;
            if (ga->mC4[0].mId == kind && ga->mC4[0].mValue > 0) {
                ea = &ga->mC4[0];
            }
            if (ga->mC4[1].mId == kind && ga->mC4[1].mValue > 0) {
                ea = &ga->mC4[1];
            }
            ArmsCond_unk* eb = 0;
            if (gb->mC4[0].mId == kind && gb->mC4[0].mValue > 0) {
                eb = &gb->mC4[0];
            }
            if (gb->mC4[1].mId == kind && gb->mC4[1].mValue > 0) {
                eb = &gb->mC4[1];
            }
            if (ea != 0 && eb != 0) {
                if (ea->mValue > eb->mValue) {
                    return a;
                }
                if (ea->mValue < eb->mValue) {
                    return b;
                }
            } else if (ea != 0 && eb == 0) {
                return a;
            } else if (ea == 0 && eb != 0) {
                return b;
            }
            break;
        }
        }
    }
    return a;
}

extern "C" void* fn_80218BC4(int member); // inferred: protector priorities of a member

// inferred: free entry of the protector list that the priorities of the member prefer for the slot
// (a: from the protector it wears)
CosEditWeaponItem_unk* CosEditProtector::fn_801DCDAC(int member, int slot, int a) {
    void* priorities = fn_80218BC4(member);
    WeaponParamEntry_unk* best = fn_801CFA5C(member, slot);
    CosEditWeaponItem_unk* result = 0;
    if (a == 0) {
        best = 0;
    }
    fn_801E07A4(member, slot);
    unsigned int count = mB4C.size();
    for (unsigned int i = 0; i < count; i++) {
        CosEditWeaponItem_unk* e = &mB4C[i];
        if (e->mOwner < 0) {
            WeaponParamEntry_unk* prot = fn_80206C50(e->mId);
            if (fn_801DCBA8(priorities, best, prot) == prot) {
                best = prot;
                result = e;
            }
        }
    }
    return result;
}

extern "C" void* fn_80218BB4(int member); // inferred: equipment priorities of a member

// inferred: free entry of the equipment list `slot` that the priorities of the member prefer (a: from
// the item it wears)
CosEditItem_unk* CosEditProtector::fn_801DCE88(int member, int slot, int a) {
    EquipParamEntry_unk* item; // codegen: declared at the top (register numbering of the original)
    void* priorities = fn_80218BB4(member);
    CosEditItem_unk* result = 0;
    EquipParamEntry_unk* best = fn_801CFAA8(member, slot);
    if (a == 0) {
        best = 0;
    }
    std::vector<CosEditItem_unk>& list = mB34[slot];
    unsigned int count = list.size();
    for (unsigned int i = 0; i < count; i++) {
        CosEditItem_unk* e = &list[i];
        if (e->mOwner < 0 && e->mEnabled != 0) {
            item = e->mItem;
            if (fn_801DC9A4(priorities, best, item) == item) {
                best = item;
                result = e;
            }
        }
    }
    return result;
}


// inferred: takes the weapon of the hand `slot` off the member; when the hand stays empty, takes one
// that another member of the party can give
void CosEditProtector::fn_801DCF60(int member, CharaTask* chara, int slot, int a) {
    CosEditWeaponItem_unk* e = fn_801DCDAC(member, slot, a);
    if (e != 0) {
        fn_801CF3C0(member, chara, e, slot, a, 1);
    }
    Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[member];
    if (equip->mWeapons[slot].mId < 0 && m1C54.size() != 0) {
        for (int i = m1C54.size() - 1; i >= 0; i--) {
            NewCampPair_unk* other = m1C54[(unsigned int)i];
            for (int j = 0; j < 2; j++) {
                if (j == 1 && other->mId != 3) {
                    continue;
                }
                WeaponParamEntry_unk* weapon = fn_801CFA5C(other->mId, j);
                if (weapon->fn_80206D18(member, slot)) {
                    CosEditWeaponItem_unk* give = fn_801DCDAC(other->mId, j, 0);
                    if (give == 0) {
                        give = fn_801DD12C(other, j);
                    }
                    if (give != 0 && weapon->fn_80206D18(member, slot)) {
                        CosEditWeaponItem_unk back;
                        back.mItem = weapon;
                        back.mId = weapon->fn_80206BE4();
                        back.mIndex = -1;
                        back.mOwner = -1;
                        back.mEnabled = 1;
                        back.m14 = -1;
                        fn_801CF3C0(member, chara, &back, slot, 0, 0);
                        fn_801CF3C0(other->mId, (CharaTask*)other->m04, give, j, 0, 1);
                        return;
                    }
                }
            }
        }
    }
}

// inferred: takes from another member of the party (latest first) a weapon that `member` can hold
// in the hand `slot`; the entry given back is mB64
CosEditWeaponItem_unk* CosEditProtector::fn_801DD12C(NewCampPair_unk* member, int slot) {
    for (int i = m1C54.size() - 1; i >= 0; i--) {
        NewCampPair_unk* other = m1C54[(unsigned int)i];
        if (member == other) {
            continue;
        }
        for (int j = 0; j < 2; j++) {
            if (j == 1 && other->mId != 3) {
                continue;
            }
            WeaponParamEntry_unk* weapon = fn_801CFA5C(other->mId, j);
            if (weapon->fn_80206D18(member->mId, slot)) {
                CosEditWeaponItem_unk* give = fn_801DCDAC(other->mId, j, 0);
                if (give != 0) {
                    mB64.mItem = weapon;
                    mB64.mId = weapon->fn_80206BE4();
                    mB64.mIndex = -1;
                    mB64.mOwner = -1;
                    mB64.mEnabled = 1;
                    mB64.m14 = -1;
                    fn_801CF3C0(member->mId, (CharaTask*)member->m04, &mB64, slot, 0, 0);
                    fn_801CF3C0(other->mId, (CharaTask*)other->m04, give, j, 0, 1);
                    return &mB64;
                }
            }
        }
    }
    return 0;
}

// codegen: builds the lists of the two protector slots for the member: the pieces worn by the party
// (enabled when both can swap them), then the free pieces of the inventory that the member can wear
// (one entry per item, after the worn copies of the same piece); finally sorts them
// (over the inlining budget as the original: Inventory::Order, Inventory::GetEquip_unk, the pair accessors of
// NewCampTask and the CosEditItem_unk constructor 0x801D8C90 are called out of line)
void CosEditProtector::fn_801DD26C(int member) {
    std::vector<CosEditItem_unk> worn[2];
    for (int i = 0; i < 2; i++) {
        mB34[i].clear();
    }
    Inventory::Equip_unk* equip = Inventory::Order()->GetEquip_unk(member);
    if (Inventory::Order() != 0) {
        for (int slot = 0; slot < 2; slot++) {
            EquipParamEntry_unk* cur = fn_801CFAA8(member, slot);
            for (int j = 0; j < (int)((NewCampTask*)m48)->GetPairCount_unk(); j++) {
                NewCampPair_unk* pair = &((NewCampTask*)m48)->GetPair_unk(j);
                Inventory::Equip_unk* other = Inventory::Order()->GetEquip_unk(pair->mId);
                int chara = fn_80219544(pair->mId);
                EquipParamEntry_unk* entry = fn_8020ED84(slot, other->mProtectors[slot].mId);
                CosEditItem_unk item;
                item.mId = slot;
                item.mIndex = other->mProtectors[slot].mId;
                item.mOwner = chara;
                item.mItem = entry;
                item.mEnabled = 0;
                if (entry->fn_8020F0AC(member) && ((EquipParamEntry_unk*)cur)->fn_8020F0AC(pair->mId)) {
                    item.mEnabled = 1;
                }
                worn[slot].push_back(item);
            }
            for (int k = 0; k < fn_802114D8(); k++) {
                if (Inventory::Order() == 0) {
                    continue;
                }
                ItemParamEntry_unk* param = fn_802114E0(k);
                if (param == 0 || !fn_8020EF04(param->mId)) {
                    continue;
                }
                EquipParamEntry_unk* entry = fn_8020EFEC(param->mId);
                if (entry == 0 || entry->mKind != slot) {
                    continue;
                }
                if (entry->mKind == 1 && entry->fn_8020EF4C()) {
                    continue;
                }
                if (!entry->fn_8020F0AC(member)) {
                    continue;
                }
                bool found = false;
                for (unsigned int j = 0; j < mB34[slot].size(); j++) {
                    if (param->mId == mB34[slot][j].m14) {
                        found = true;
                        break;
                    }
                }
                if (found) {
                    continue;
                }
                for (unsigned int j = 0; j < worn[slot].size(); j++) {
                    if (entry->mId == worn[slot][j].mIndex) {
                        mB34[slot].push_back(worn[slot][j]);
                    }
                }
                int count = (Inventory::Order())->fn_804444E8(param->mId);
                for (int j = 0; j < count; j++) {
                    CosEditItem_unk item;
                    item.mId = slot;
                    item.mIndex = entry->mId;
                    item.mOwner = -1;
                    item.mItem = entry;
                    item.mEnabled = 1;
                    item.m14 = param->mId;
                    mB34[slot].push_back(item);
                }
            }
        }
        if ((fn_8020ED84(0, equip->mProtectors[0].mId))->fn_8020EF4C()) {
            bool found = false;
            for (unsigned int j = 0; j < mB34[1].size(); j++) {
                if (mB34[1][j].mOwner < 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                for (unsigned int j = 0; j < mB34[0].size(); j++) {
                    if (mB34[0][j].mOwner < 0 && !(fn_8020ED84(0, mB34[0][j].mIndex))->fn_8020EF4C()) {
                        mB34[0][j].mEnabled = 0;
                    }
                }
            }
        }
        switch (mB7C) {
        case 1:
            MslSort_unk(CosEditBegin_unk(mB34[0]), CosEditEnd_unk(mB34[0]), CosEditEquipLess_unk());
            MslSort_unk(CosEditBegin_unk(mB34[1]), CosEditEnd_unk(mB34[1]), CosEditEquipLess_unk());
            break;
        case 0:
            if (member == 0 || member == 2 || member == 3 || member == 6) {
                MslSort_unk(CosEditBegin_unk(mB34[0]), CosEditEnd_unk(mB34[0]), CosEditArmourLess_unk());
                MslSort_unk(CosEditBegin_unk(mB34[1]), CosEditEnd_unk(mB34[1]), CosEditArmourLess_unk());
            } else if (member == 1 || member == 4 || member == 5) {
                MslSort_unk(CosEditBegin_unk(mB34[0]), CosEditEnd_unk(mB34[0]), CosEditRobeLess_unk());
                MslSort_unk(CosEditBegin_unk(mB34[1]), CosEditEnd_unk(mB34[1]), CosEditRobeLess_unk());
            }
            break;
        }
    }
}

extern "C" wchar_t* wcschr(const wchar_t* s, wchar_t c);
extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
extern "C" unsigned long wcslen(const wchar_t* s);

// inferred: order of the equipment list (std::sort predicate): items worn first (by member), then
// by name without the "+n" suffix, the shorter name first; names invented
// inferred: weapon data (only the attack values are read)
struct CosEditWeaponStat_unk {
    float mAttack; // 0x00
    float mMagic;  // 0x04
};
// inferred: predicates of the std::sort of the weapon list: by kind, for the members who
// wear armour (attack first) and for the others (magic first); the members' own weapons first
namespace {
// inferred: order of the weapon list: same item, worn first (by member, then by slot), then by name as
// CosEditEquipLess_unk (in the anonymous namespace too)
struct CosEditArmorLess_unk {
    bool operator()(const CosEditWeaponItem_unk& a, const CosEditWeaponItem_unk& b) const {
        COSEDIT_ASSERT_UNK(&a != 0);
        COSEDIT_ASSERT_UNK(&b != 0);
        COSEDIT_ASSERT_UNK(a.mItem != 0);
        COSEDIT_ASSERT_UNK(b.mItem != 0);
        if (a.mId == b.mId) {
            COSEDIT_ASSERT_UNK(a.mOwner >= -1);
            COSEDIT_ASSERT_UNK(b.mOwner >= -1);
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                if (a.mOwner == b.mOwner) {
                    return a.m14 < b.m14;
                }
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_80206BE4());
        COSEDIT_ASSERT_UNK(na != 0);
        COSEDIT_ASSERT_UNK(na->mName != 0);
        ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_80206BE4());
        COSEDIT_ASSERT_UNK(nb != 0);
        COSEDIT_ASSERT_UNK(nb->mName != 0);
        wchar_t sa[64];
        COSEDIT_ASSERT_UNK(wcslen(na->mName) < 64);
        fn_800DD3FC(sa, L"%s\0", na->mName);
        wchar_t* plus = wcschr(sa, L'+');
        if (plus != 0) {
            COSEDIT_ASSERT_UNK(plus > sa);
            *plus = 0;
        }
        wchar_t sb[64];
        COSEDIT_ASSERT_UNK(wcslen(nb->mName) < 64);
        fn_800DD3FC(sb, L"%s\0", nb->mName);
        plus = wcschr(sb, L'+');
        if (plus != 0) {
            COSEDIT_ASSERT_UNK(plus > sb);
            *plus = 0;
        }
        if (wcscmp(sa, sb) == 0) {
            int la = wcslen(na->mName);
            int lb = wcslen(nb->mName);
            COSEDIT_ASSERT_UNK(la > 0);
            COSEDIT_ASSERT_UNK(lb > 0);
            if (la != lb) {
                COSEDIT_ASSERT_UNK(la < 64);
                COSEDIT_ASSERT_UNK(lb < 64);
                return la < lb;
            }
        }
        COSEDIT_ASSERT_UNK(na != nb);
        COSEDIT_ASSERT_UNK(&a != &b);
        return wcscmp(na->mName, nb->mName) < 0;
    }
};
} // namespace
struct CosEditWeaponArmourLess_unk {
    bool operator()(const CosEditWeaponItem_unk& a, const CosEditWeaponItem_unk& b) const {
        if (a.mId == b.mId) {
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                if (a.mOwner == b.mOwner) {
                    return a.m14 < b.m14;
                }
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        if (FAbs_unk(((CosEditWeaponStat_unk*)a.mItem)->mAttack - ((CosEditWeaponStat_unk*)b.mItem)->mAttack) < 1.1920929e-7f) {
            ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_80206BE4());
            ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_80206BE4());
            return wcscmp(na->mName, nb->mName) < 0;
        }
        return ((CosEditWeaponStat_unk*)a.mItem)->mAttack > ((CosEditWeaponStat_unk*)b.mItem)->mAttack;
    }
};
struct CosEditWeaponRobeLess_unk {
    bool operator()(const CosEditWeaponItem_unk& a, const CosEditWeaponItem_unk& b) const {
        if (a.mId == b.mId) {
            if (a.mOwner >= 0 && b.mOwner >= 0) {
                if (a.mOwner == b.mOwner) {
                    return a.m14 < b.m14;
                }
                return a.mOwner < b.mOwner;
            }
            if (a.mOwner >= 0) {
                return true;
            }
            return false;
        }
        if (FAbs_unk(((CosEditWeaponStat_unk*)a.mItem)->mMagic - ((CosEditWeaponStat_unk*)b.mItem)->mMagic) < 1.1920929e-7f) {
            ItemParamEntry_unk* na = fn_80211480(a.mItem->fn_80206BE4());
            ItemParamEntry_unk* nb = fn_80211480(b.mItem->fn_80206BE4());
            return wcscmp(na->mName, nb->mName) < 0;
        }
        return ((CosEditWeaponStat_unk*)a.mItem)->mMagic > ((CosEditWeaponStat_unk*)b.mItem)->mMagic;
    }
};

// codegen: builds the weapon list of the hand for the member: the weapons worn by the party (mB58, enabled
// when both can swap them), then the free weapons of the inventory that the member can hold (one entry per
// item, after the worn copies of the same weapon); finally sorts it
// (over the inlining budget as the original: asserts of the weapon begin()/end(); the unused
// Inventory::GetEquip_unk call stays; one entry for both loops, as the single stack slot of the original)
void CosEditProtector::fn_801E07A4(int member, int slot) {
    mB4C.clear();
    mB58.clear();
    WeaponParamEntry_unk* cur = fn_801CFA5C(member, slot);
    CosEditWeaponItem_unk item;
    for (int j = 0; j < (int)((NewCampTask*)m48)->GetPairCount_unk(); j++) {
        NewCampPair_unk* pair = &((NewCampTask*)m48)->GetPair_unk(j);
        Inventory::Order()->GetEquip_unk(pair->mId);
        for (int k = 0; k < 4; k++) {
            WeaponParamEntry_unk* weapon = fn_801CFA5C(pair->mId, k);
            int id = weapon->fn_80206BE4();
            item.mItem = weapon;
            item.mId = id;
            item.mIndex = -1;
            item.m14 = k;
            item.mOwner = fn_80219544(pair->mId);
            item.mEnabled = 0;
            if (weapon->fn_80206D18(member, slot) && cur->fn_80206D18(pair->mId, k)) {
                item.mEnabled = 1;
                item.m14 = k;
            }
            mB58.push_back(item);
        }
    }
    for (int k = 0; k < fn_802114D8(); k++) {
        if (Inventory::Order() == 0) {
            continue;
        }
        ItemParamEntry_unk* param = fn_802114E0(k);
        if (param == 0 || !fn_80206B9C(param->mId)) {
            continue;
        }
        WeaponParamEntry_unk* weapon = fn_80206C50(param->mId);
        if (weapon == 0 || !weapon->fn_80206D18(member, slot)) {
            continue;
        }
        bool found = false;
        for (unsigned int j = 0; j < mB4C.size(); j++) {
            if (param->mId == mB4C[j].mId) {
                found = true;
                break;
            }
        }
        if (found) {
            continue;
        }
        for (unsigned int j = 0; j < mB58.size(); j++) {
            if (param->mId == mB58[j].mId) {
                mB4C.push_back(mB58[j]);
            }
        }
        int count = (Inventory::Order())->fn_8044453C(k);
        for (int j = 0; j < count; j++) {
            item.mItem = weapon;
            item.mId = param->mId;
            item.mIndex = -1;
            item.mOwner = -1;
            item.mEnabled = 1;
            item.m14 = -1;
            mB4C.push_back(item);
        }
    }
    switch (mB80) {
    case 1:
        MslSort_unk(CosEditBegin_unk(mB4C), CosEditEnd_unk(mB4C), CosEditArmorLess_unk());
        break;
    case 0:
        if (member == 0 || member == 2 || member == 3 || member == 6) {
            MslSort_unk(CosEditBegin_unk(mB4C), CosEditEnd_unk(mB4C), CosEditWeaponArmourLess_unk());
        } else if (member == 1 || member == 4 || member == 5) {
            MslSort_unk(CosEditBegin_unk(mB4C), CosEditEnd_unk(mB4C), CosEditWeaponRobeLess_unk());
        }
        break;
    }
}
inline CosEditWeaponIter_unk CosEditBegin_unk(std::vector<CosEditWeaponItem_unk>& list) {
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    return CosEditWeaponIter_unk(list.begin());
}
inline CosEditWeaponIter_unk CosEditEnd_unk(std::vector<CosEditWeaponItem_unk>& list) {
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    COSEDIT_ASSERT10_UNK(list.size() <= list.capacity());
    return CosEditWeaponIter_unk(list.end());
}


// Layout of the list: atn::D2A_TaskInstanceBase<32, 8> (as in game/CosEditPalette_unk.cpp)
typedef atn::D2A_TaskInstanceBase<32, 8> CosEditListLayout_unk;
// inferred: texture rectangle (u0, v0, u1, v1), passed by value (as in game/CosEditPalette_unk.cpp)
typedef atn::Vector4_unk CosEditListUV_unk; // inferred: texture rectangle
// inferred: sets a rectangle of the layout (the name comes first, as SetUV_unk of CosEditPalette_unk)
inline void SetListUV_unk(const char* name, CosEditListLayout_unk* inst, const CosEditListUV_unk& uv) {
    inst->SetValues2_unk(name, uv);
}

// inferred: texture rectangle of a face icon (4 by 2 faces; name invented)
static inline void SetFaceUV_unk(CosEditListUV_unk& face, int icon) {
    if (icon > 0) {
        int k = icon - 1;
        face = CosEditListUV_unk(0.25f * (k % 4), 0.5f * (k / 4), 0.25f * (k % 4 + 1), 0.5f * (k / 4 + 1));
    }
}

// inferred: draws the page of the equipment list m1E4 (names, icons, face of the member who wears
// it and the state of each row)
void CosEditProtector::fn_801E6714() {
    m84 = mB34[m1E4].size();
    m8C = 10;
    if (m80 >= m84) {
        int last = m84 - 1;
        m80 = last < 0 ? 0 : last;
    }
    if (m84 >= m8C && m84 - 1 <= m8C + m88 - 1) {
        m88 = m84 - m8C;
    }
    Inventory::Equip_unk* equip = EquipOf_unk(SelectedFace_unk(this));
    if (mLists[0].mBase != 0) {
        fn_801D4E74(fn_801CF334()->mFace, mLists[0].mBase->GetTask(), m1B98);
    }
    for (int i = 0; i < m8C; i++) {
        CosEditListLayout_unk* task = (CosEditListLayout_unk*)mLists[0].mItems[i]->GetTask();
        int index = m88 + i;
        if (index >= 0 && index < (int)mB34[m1E4].size()) {
            CosEditItem_unk* e = &mB34[m1E4][index];
            int sub = 0;
            int kind = ((EquipParamEntry_unk*)e->mItem)->mKind;
            if (kind == 1 || kind == 3) {
                sub = 1;
            }
            int id = e->mItem->fn_8020EF80();
            ItemParamEntry_unk* data = fn_80211480(id);
            int texture = (Inventory::instance_)->fn_80444B64(id);
            CosEditListUV_unk face(1.0f, 1.0f, 1.0f, 1.0f);
            CosEditListUV_unk uv = (Inventory::instance_)->fn_80444C50(texture);
            if (data != 0) {
                task->SetText_unk("item01", data->mName);
            } else if (e->mItem != 0) {
                task->SetText_unk("item01", ((EquipParamEntry_unk*)e->mItem)->mName);
            }
            SetListUV_unk("iconUv01", task, uv);
            if (e->mOwner >= 0) {
                CharaIdEntry_unk* info = fn_8020924C(e->mOwner);
                int icon;
                if (info != 0) {
                    icon = info->mIcon;
                } else {
                    icon = 0;
                }
                SetFaceUV_unk(face, icon);
            }
            SetListUV_unk("uv0001", task, face);
            SetListUV_unk("mask_uv0001", task, face);
            if (e->mIndex == equip->mProtectors[sub].mId && equip->mProtectors[sub].m04 < 0) {
                task->mFrame = 2.0f;
            } else if (e->mEnabled == 0) {
                task->mFrame = 3.0f;
            } else {
                task->mFrame = 1.0f;
            }
        } else {
            task->mFrame = 0.0f;
        }
    }
}


// inferred: draws the page of the protector list (as fn_801E6714)
void CosEditProtector::fn_801E6B10() {
    m84 = mB4C.size();
    m8C = 10;
    if (m80 >= m84) {
        int last = m84 - 1;
        m80 = last < 0 ? 0 : last;
    }
    if (m84 >= m8C && m84 - 1 <= m8C + m88 - 1) {
        m88 = m84 - m8C;
    }
    if (mLists[0].mBase != 0) {
        fn_801D4E74(fn_801CF334()->mFace, mLists[0].mBase->GetTask(), m1B98);
    }
    int member = SelectedFace_unk(this);
    for (int i = 0; i < m8C; i++) {
        CosEditListLayout_unk* task = (CosEditListLayout_unk*)mLists[0].mItems[i]->GetTask();
        int index = m88 + i;
        if (index >= 0 && index < (int)mB4C.size()) {
            CosEditWeaponItem_unk* e = &mB4C[index];
            ItemParamEntry_unk* data = fn_80211480(e->mId);
            WeaponParamEntry_unk* prot = fn_80206C50(e->mId);
            if (data != 0 && prot != 0) {
                int icon;
                if (e->mIndex < 0) {
                    icon = (Inventory::instance_)->fn_80444BE8(data);
                    task->SetText_unk("item01", data->mName);
                } else {
                    icon = (Inventory::instance_)->fn_80444C48();
                    task->SetText_unk("item01", lbl_8087F1E4->GetPair_unk(prot->mType + 0xEB));
                }
                CosEditListUV_unk uv = (Inventory::instance_)->fn_80444C50(icon);
                SetListUV_unk("iconUv01", task, uv);
                CosEditListUV_unk face(1.0f, 1.0f, 1.0f, 1.0f);
                if (e->mOwner >= 0) {
                    CharaIdEntry_unk* info = fn_8020924C(e->mOwner);
                    int faceIcon;
                    if (info != 0) {
                        faceIcon = info->mIcon;
                    } else {
                        faceIcon = 0;
                    }
                    SetFaceUV_unk(face, faceIcon);
                    if (e->mOwner == member) {
                        task->mFrame = 2.0f;
                    }
                    if (e->mEnabled != 0) {
                        task->mFrame = 1.0f;
                    } else {
                        task->mFrame = 3.0f;
                    }
                } else {
                    task->mFrame = 1.0f;
                }
                SetListUV_unk("uv0001", task, face);
                SetListUV_unk("mask_uv0001", task, face);
            }
        } else {
            task->mFrame = 0.0f;
        }
    }
}

// inferred: puts the cursor of the equipment list `list` on the entry that the member wears (a: at
// the top of the page)
void CosEditProtector::fn_801E6EF0(int member, int list, int* cursor, int* top, int a) {
    int chara = fn_80219544(member);
    std::vector<CosEditItem_unk>& items = mB34[list];
    for (int i = 0; i < (int)items.size(); i++) {
        CosEditItem_unk& e = items[i];
        if (e.mOwner == chara) {
            *cursor = i;
            if (a) {
                *top = i;
            } else {
                if (*top > i) {
                    *top = i;
                }
                if (*top < *cursor - 9) {
                    *top = *cursor - 9;
                }
            }
            if (mB34[list].size() < 10) {
                *top = 0;
            }
            break;
        }
    }
}

// inferred: puts the cursor of the protector list on the protector of the slot `slot` that the member
// wears (as fn_801E6EF0)
void CosEditProtector::fn_801E6FC8(int member, int slot, int* cursor, int* top, int a) {
    int chara = fn_80219544(member);
    for (int i = 0; i < (int)mB4C.size(); i++) {
        CosEditWeaponItem_unk& e = mB4C[i];
        if (e.mOwner == chara && e.m14 == slot) {
            *cursor = i;
            if (a) {
                *top = i;
            } else {
                if (*top > i) {
                    *top = i;
                }
                if (*top < *cursor - 9) {
                    *top = *cursor - 9;
                }
            }
            if (mB4C.size() < 10) {
                *top = 0;
            }
        }
    }
}

// inferred: puts the cursor of the protector list on the entry of `item` (same item, same owner and
// slot, or both free), keeping its row on the page
void CosEditProtector::fn_801E7098(CosEditWeaponItem_unk* item, int list, int* cursor, int* top) {
    int row = *cursor - *top;
    for (int i = 0; i < (int)mB4C.size(); i++) {
        CosEditWeaponItem_unk* e = &mB4C[i];
        if (e->mId == item->mId &&
            ((e->mOwner < 0 && item->mOwner < 0) || (e->mOwner == item->mOwner && e->m14 == item->m14))) {
            *cursor = i;
            *top = MAX(i - row, 0);
            if (mB4C.size() < 10) {
                *top = 0;
            }
            return;
        }
    }
}


// inferred: d2anime task seen through its layout (as in game/CosEditProtector.cpp)

extern "C" const CosEditListUV_unk lbl_807C7040; // inferred: empty texture rectangle
// inferred: layout of a task; name invented
inline atn::D2A_Layout_unk& Layout_unk(atn::D2A_Task* task) {
    return task->mData.m10;
}
// inferred: sets a text of the layout (the layout address is taken before the hash)
inline void SetListText_unk(atn::D2A_Task* task, const char* name, const wchar_t* text) {
    atn::D2A_Layout_unk& layout = Layout_unk(task);
    layout.fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: shows the weapons and the protectors that the member wears (names and icons)
void CosEditProtector::fn_801E714C(int member, atn::D2A_Task* task) {
    int icon;
    if (task == 0) {
        return;
    }
    Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[member];
    CosEditListUV_unk uv(0.0f, 0.0f, 0.0f, 0.0f);
    WeaponParamEntry_unk* item = fn_801CFA5C(member, 0);
    ItemParamEntry_unk* data = fn_80211480(item->fn_80206BE4());
    if (item != 0 && data != 0) {
        icon = (Inventory::instance_)->fn_80444BE8(data);
        SetListText_unk(task, "main", data->mName);
        uv = (Inventory::instance_)->fn_80444C50(icon);
        task->SetParam2_unk("mainIconUv", uv);
    } else {
        SetListText_unk(task, "main", L"\x2015\x2015\x2015\x2015");
        uv = lbl_807C7040;
        task->SetParam2_unk("mainIconUv", uv);
    }
    WeaponParamEntry_unk* sub = fn_801CFA5C(member, 1);
    ItemParamEntry_unk* subData = fn_80211480(sub->fn_80206BE4());
    if (sub != 0 && subData != 0) {
        icon = (Inventory::instance_)->fn_80444BE8(subData);
        SetListText_unk(task, "sub", subData->mName);
        uv = (Inventory::instance_)->fn_80444C50(icon);
        task->SetParam2_unk("subIconUv", uv);
    } else {
        SetListText_unk(task, "sub", L"\x2015\x2015\x2015\x2015");
        uv = lbl_807C7040;
        task->SetParam2_unk("subIconUv", uv);
    }
    EquipParamEntry_unk* entry = fn_8020ED84(0, equip->mProtectors[0].mId);
    int id = entry->fn_8020EF80();
    ItemParamEntry_unk* upper = fn_80211480(id);
    if (entry != 0 && upper != 0) {
        SetListText_unk(task, "protector01", upper->mName);
        uv = (Inventory::instance_)->fn_80444C50((Inventory::instance_)->fn_80444B64(id));
        task->SetParam2_unk("upIconUv", uv);
    } else {
        SetListText_unk(task, "protector01", L"\x2015\x2015\x2015\x2015");
        uv = lbl_807C7040;
        task->SetParam2_unk("upIconUv", uv);
    }
    EquipParamEntry_unk* low = fn_8020ED84(1, equip->mProtectors[1].mId);
    if (low->fn_8020EF4C()) {
        low = fn_8020ED84(0, equip->mProtectors[0].mId);
    }
    int lowerId = low->fn_8020EF80();
    ItemParamEntry_unk* lower = fn_80211480(lowerId);
    if (low != 0 && lower != 0) {
        SetListText_unk(task, "protector02", lower->mName);
        uv = (Inventory::instance_)->fn_80444C50((Inventory::instance_)->fn_80444B64(lowerId));
        task->SetParam2_unk("lowIconUv", uv);
    } else {
        SetListText_unk(task, "protector02", L"\x2015\x2015\x2015\x2015");
        uv = lbl_807C7040;
        task->SetParam2_unk("lowIconUv", uv);
    }
}

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" int fn_8021C6A4(wchar_t* out, const CosEditStat_unk* skill); // inferred: name of a skill

// inferred: stats of a member with an equipment changed (as in game/NewCampPartsBase.cpp)
CharaParam_unk fn_80134800(CharaStatus* status, int id, int kindA, int indexA, int itemA, int kindB, int indexB,
                           int itemB);
extern "C" const char* fn_80117200(int stat); // inferred: prefix of a stat name ("atk_", ...)
// inferred: stat colours of game/MenuCommon_unk.cpp (up, down, same)
struct CosEditListColor_unk {
    float r, g, b, a;
};
extern "C" CosEditListColor_unk lbl_807C7898;
extern "C" CosEditListColor_unk lbl_807C78A8;
extern "C" CosEditListColor_unk lbl_807C78B8;
// inferred: layout parameters of a d2anime task by name (as in game/GameUI.cpp)
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, float value) {
    mData.m10.fn_801FECE0(fn_800DC6B4(name), value);
}
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, int index, float value) {
    mData.m10.fn_801FED24(fn_800DC6B4(name), index, value);
}
// inferred: differences between the stats with the selected item and the current ones (the agility does not
// change with the equipment)
inline void StatDiff_unk(int* diff, int* values, const CharaParam_unk& cur, const CharaParam_unk& next) {
    diff[0] = (int)next.m00 - (int)cur.m00;
    diff[1] = (int)next.m08 - (int)cur.m08;
    diff[2] = 0;
    diff[3] = (int)next.m0C - (int)cur.m0C;
    diff[4] = (int)next.m04 - (int)cur.m04;
    for (int i = 0; i < 5; i++) {
        values[i] += diff[i];
    }
}

// inferred: first stat of the list (the prefix of fn_80117200(0)) as a whole number; name invented
static inline int FirstStat_unk(const CharaParam_unk& param) {
    return (int)param.m00;
}

// inferred: shows the stats of the member with the selected equipment (values, up/down arrows and colours)
void CosEditProtector::fn_801E75F8(int member, CharaStatus* status, atn::D3Anime* base, NewCampPartsEntry_unk* entry) {
    if (entry == 0 || entry->mAnime == 0 || entry->mAnime->GetTask() == 0) {
        return;
    }
    atn::D2A_Task* task = (atn::D2A_Task*)entry->mAnime->GetTask();
    Inventory::Equip_unk* equip = EquipOf_unk(member);
    CharaParam_unk cur = fn_80134800(status, member, 0, 0, 0, 0, 0, 0);
    int values[5];
    int diff[5];
    values[0] = FirstStat_unk(cur);
    values[1] = (int)cur.m08;
    values[4] = (int)cur.m04;
    values[3] = (int)cur.m0C;
    values[2] = cur.m94;
    memset(diff, 0, sizeof(diff));
    if (m7C == 2) {
        CosEditItem_unk* sel = 0;
        if (mB34[m1E4].size() != 0) {
            sel = &mB34[m1E4][m80];
        }
        if (sel != 0) {
            int indexB = 0;
            int kindB = 0;
            int itemB = 0;
            if (m1E4 == 0) {
                if (((EquipParamEntry_unk*)sel->mItem)->fn_8020EF4C()) {
                    itemB = sel->mIndex;
                    kindB = 2;
                    indexB = 1;
                } else if ((fn_8020ED84(m1E4, equip->mProtectors[m1E4].mId))->fn_8020EF4C()) {
                    CosEditItem_unk* other = fn_801DCE88(member, 1, 0);
                    if (other != 0) {
                        itemB = other->mIndex;
                        kindB = 2;
                        indexB = 1;
                    }
                }
            }
            CharaParam_unk next = fn_80134800(status, member, 2, m1E4, sel->mIndex, kindB, indexB, itemB);
            StatDiff_unk(diff, values, cur, next);
        }
    } else if (m7C == 3) {
        WeaponParamEntry_unk* prot = 0;
        if (mB4C.size() != 0 && m80 < (int)mB4C.size()) {
            prot = fn_80206C50(mB4C[m80].mId);
        }
        if (prot != 0) {
            CharaParam_unk next = fn_80134800(status, member, 1, m1E4, prot->mId, 0, 0, 0);
            StatDiff_unk(diff, values, cur, next);
        }
    }
    for (int i = 0; i < 5; i++) {
        char name[0x40];
        char disp[0x40];
        char sub[0x40];
        sprintf(name, "%sparam", fn_80117200(i));
        task->SetNumber_unk(name, values[i], 0);
        sprintf(disp, "%supdw_disp", fn_80117200(i));
        sprintf(name, "%scol", fn_80117200(i));
        sprintf(sub, "%scolSub", fn_80117200(i));
        if (diff[i] > 0) {
            task->SetLayoutValue_unk(disp, 1.0f);
            task->SetColor_unk(name, lbl_807C7898.r, lbl_807C7898.g, lbl_807C7898.b);
            task->SetColor_unk(sub, lbl_807C7898.r, lbl_807C7898.g, lbl_807C7898.b);
        } else if (diff[i] == 0) {
            task->SetLayoutValue_unk(disp, 0.0f);
            task->SetColor_unk(name, lbl_807C78B8.r, lbl_807C78B8.g, lbl_807C78B8.b);
            task->SetColor_unk(sub, lbl_807C78B8.r, lbl_807C78B8.g, lbl_807C78B8.b);
        } else {
            task->SetLayoutValue_unk(disp, 1.0f);
            task->SetColor_unk(name, lbl_807C78A8.r, lbl_807C78A8.g, lbl_807C78A8.b);
            task->SetColor_unk(sub, lbl_807C78A8.r, lbl_807C78A8.g, lbl_807C78A8.b);
        }
    }
    for (int i = 0; i < 5; i++) {
        if (mStatusUp[i]->GetTask() == 0 || mStatusDown[i]->GetTask() == 0) {
            continue;
        }
        mStatusUp[i]->mVisible = 0;
        mStatusDown[i]->mVisible = 0;
        char pos[0x40];
        sprintf(pos, "%supdw_pos", fn_80117200(i));
        atn::D2A_DrawRect rect = task->fn_801F4E8C(fn_800DC6B4(pos));
        atn::D3Anime* arrow = 0;
        if (diff[i] > 0) {
            arrow = mStatusUp[i];
        } else if (diff[i] < 0) {
            arrow = mStatusDown[i];
        }
        if (arrow != 0 && (unsigned int)(m7C - 2) <= 1) {
            fn_80511258(entry, arrow, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
            arrow->mVisible = 1;
            float x = rect.x;
            ((atn::D2A_Task*)arrow->GetTask())->SetLayoutValue_unk("basePos", 0, x);
            float y = rect.y;
            ((atn::D2A_Task*)arrow->GetTask())->SetLayoutValue_unk("basePos", 1, y);
        }
    }
}

// inferred: skill entry of an item (0x14 bytes)
struct CosEditSkill_unk {
    CosEditStat_unk mStat;
    unsigned char m08[0xC];
};

// inferred: writes the names of the two skills of the protector (dashes without one, question marks
// while it is not known)
void atn::D3Anime::fn_801E7D78(void* item, int known) {
    if (this == 0 || this->GetTask() == 0) {
        return;
    }
    wchar_t names[2][64];
    memset(names[0], 0, sizeof(names[0]));
    memset(names[1], 0, sizeof(names[1]));
    CosEditSkill_unk* skills = (CosEditSkill_unk*)&((WeaponParamEntry_unk*)item)->mC4[0];
    for (int i = 0; i < 2; i++) {
        if (item == 0) {
            wcscpy(names[i], L"-----");
        } else if (known == 0) {
            wcscpy(names[i], L"?????");
        } else if (&skills[i] == 0 || !fn_8021C6A4(names[i], &skills[i].mStat)) {
            wcscpy(names[i], L"-----");
        }
        char name[0x40];
        sprintf(name, "skill_name%02d", i);
        atn::D2A_Task* task = this->GetTask();
        task->mData.m10.fn_801FEE08(fn_800DC6B4(name), names[i]);
    }
}

// inferred: same for the two skills of an equipment
void atn::D3Anime::fn_801E7EA8(void* entry, int known) {
    if (this == 0 || this->GetTask() == 0) {
        return;
    }
    wchar_t names[2][64];
    memset(names[0], 0, sizeof(names[0]));
    memset(names[1], 0, sizeof(names[1]));
    CosEditSkill_unk* skills = (CosEditSkill_unk*)&((EquipParamEntry_unk*)entry)->mE4[0];
    for (int i = 0; i < 2; i++) {
        if (entry == 0) {
            wcscpy(names[i], L"-----");
        } else if (known == 0) {
            wcscpy(names[i], L"?????");
        } else if (&skills[i] == 0 || !fn_8021C6A4(names[i], &skills[i].mStat)) {
            wcscpy(names[i], L"-----");
        }
        char name[0x40];
        sprintf(name, "skill_name%02d", i);
        atn::D2A_Task* task = this->GetTask();
        task->mData.m10.fn_801FEE08(fn_800DC6B4(name), names[i]);
    }
}
