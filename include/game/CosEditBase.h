#ifndef GAME_COSEDITBASE_H
#define GAME_COSEDITBASE_H

namespace atn {
class MindowsFolder;
}
struct WeaponParamEntry_unk;
struct EquipParamEntry_unk;

#include "game/NewCampPartsBase.h"
#include "atn/Camera_unk.h"
#include "game/ResHandle.h"
#include "std/new.h"
#include "game/NewCampPair_unk.h"
#include "game/CostumeEditChara.h"

// inferred: the resource handle of ResHandle.h without its zeroing constructor (the constructor of
// CosEditBase zeroes mAA0 in its body, 0x801CCE50)
struct ResHandleRaw_unk {
    inline ~ResHandleRaw_unk(); // defined in CosEditBase.cpp
    atn::MindowsFolder* mRes;
};

namespace atn {
class D3AnimeInstance;
}
namespace chr {
struct CharaEquip_unk;
}
class CharaTask;
struct OptionParts_unk;
class CostumeEditChara;


// inferred: list of one page of the menu (equipment, color or parts): 13 rows, a base and a scroll bar
struct CosEditList_unk {
    CosEditList_unk() : mBase(0), mScrollBar(0), m3C(-1), m40(-1), mRows(13) {}
    atn::D3AnimeInstance* mItems[13]; // 0x00
    atn::D3Anime* mBase;              // 0x34
    atn::D3AnimeInstance* mScrollBar; // 0x38
    int m3C;                          // inferred: selected row
    int m40;
    int mRows;                        // 0x44
};

// inferred: equipment being loaded (type 0: CharaEquip_unk of a character, type 1: the character)
struct CosEditLoad_unk {
    int mType;
    chr::CharaEquip_unk* mEquip;
    CharaTask* mChara;
};

// codegen: entry of the protector lists of the costume menu (0x18 bytes, CosEditProtector::mB34); names
// invented. The original has a constructor (weak copy 0x801D8C90: mItem 0, mIndex/mOwner -1, mEnabled 0, called by
// fn_801DD26C; with it the swap of std::sort keeps the copy in registers, 0x801DBB14), but its push_back takes
// the POD path of std::vector (std/vector.h dispatches on __builtin_is_pod)
struct CosEditItem_unk {
    // codegen: weak copy 0x801D8C90 (called out of line by CosEditProtector::fn_801DD26C); m04 and m14 are
    // left as they are. With it MSL still copies the entries by assignment (trivial copy)
    CosEditItem_unk() : mItem(0), mIndex(-1), mOwner(-1), mEnabled(0) {}
    // inferred: empty entry (name invented)
    void Clear_unk() {
        mIndex = -1;
        mOwner = -1;
        mEnabled = 0;
    }
    EquipParamEntry_unk* mItem; // 0x00: inferred: protector or equipment entry
    int mId;      // 0x04: inferred: item id (equipments: the slot)
    int mIndex;   // 0x08: inferred: inventory index (equipments: the item id)
    int mOwner;   // 0x0C: inferred: member that has it equipped (-1: none)
    int mEnabled; // 0x10
    int m14;
};

// inferred: entry of the weapon lists (CosEditProtector::mB4C/mB58/mB64), the same fields without a constructor
// (its weak copies of std::sort are other ones, 0x801E26B4-0x801E2D68; the swap copies through the stack),
// given to fn_801CF3C0 (id at 0x04, inventory index at 0x08, negative if none); names invented
struct CosEditWeaponItem_unk {
    WeaponParamEntry_unk* mItem; // 0x00: inferred: weapon entry
    int mId;      // 0x04: inferred: item id
    int mIndex;   // 0x08: inferred: inventory index
    int mOwner;   // 0x0C: inferred: member that has it equipped (-1: none)
    int mEnabled; // 0x10
    int m14;      // inferred: hand of the member that has it equipped
};

// inferred from __vt__11CosEditBase (0x80782608): base of the costume edit menus (equipment
// change); derived by CosEditProtector. Member names invented.
class CosEditBase : public NewCampPartsBase {
public:
    CosEditBase(atn::Task* parent);           // 0x801CCE50
    virtual ~CosEditBase();                   // 0x801CD184
    virtual void vf10();                      // 0x801CD210
    virtual void vf14();                      // 0x801CDD2C
    virtual void vf20();                      // 0x801CD5A4
    virtual void vf2C() {}                    // 0x801CFC54
    virtual void vf34(int state) { m7C = state; } // 0x801CFC4C
    virtual void vf40(atn::MindowsFolder* group);           // 0x801CFACC
    virtual void vf64();                      // 0x801CDD98
    virtual void vf68();                      // 0x801CD644
    virtual void vf6C();                      // 0x801CE144
    virtual void vf70() {}                    // 0x801CFC48
    virtual void vf74(int a, int b);          // 0x801CE634

    void fn_801CD648(); // inferred: rotation and visibility of the characters
    void fn_801CDA00(CosEditList_unk* list); // inferred: places a list
    NewCampPair_unk* fn_801CDD9C(int step); // inferred: member next to the selected one
    void fn_801CDE14(NewCampPair_unk* member, int dir); // inferred: scrolls to `member`
    void fn_801CE148(NewCampPair_unk* member); // inferred: creates the characters around `member`
    int fn_801CE4CC();  // inferred: the main character is loading its equipment
    void fn_801CE518(); // inferred: removes the characters
    void fn_801CE5B0(int b, int c);
    chr::CharaEquip_unk* fn_801CE648(int slot); // inferred: equipment of a slot of the selected member
    OptionParts_unk* fn_801CE7E8(int slot);      // inferred: its option parts
    unsigned int* fn_801CE87C(int slot);         // inferred: its option bits (inventory data)
    void fn_801CEA50(int member, CharaTask* chara, int slot, int a, int b, int c);
    void fn_801CEA98(int member, CharaTask* chara, int slot, int item, int a, int b, int c, int d);
    CostumeEditChara* fn_801CF334(); // inferred: character of the selected member
    // inferred: appends to mLoads (placement copy, as atn::FixedArray_unk::push_back)
    void AddLoad_unk(const CosEditLoad_unk& load) {
        new (&mLoads[mLoadCount]) CosEditLoad_unk(load);
        mLoadCount++;
    }
    int fn_801CF3C0(int member, CharaTask* chara, CosEditWeaponItem_unk* item, int slot, int add, int remove);
    WeaponParamEntry_unk* fn_801CFA5C(int member, int slot);
    EquipParamEntry_unk* fn_801CFAA8(int member, int slot);

    CostumeEditChara* mChara[3];  // 0xD4: inferred: selected, next and previous members
    float mE0;                    // inferred: target rotation
    float mE4;                    // inferred: rotation
    NewCampPartsMotion_unk* mE8;  // inferred: motions 11 and 12 of CosEditProtector (m54)
    NewCampPartsMotion_unk* mEC;
    int mF0;                      // inferred: the characters must be placed again
    int mF4;                      // inferred: scroll direction
    float mF8;
    int mFC;
    int m100;                     // inferred: selected member
    NewCampPair_unk* m104;      // inferred: member being shown
    CosEditList_unk mLists[3];    // 0x108
    int m1E0;                     // inferred: list of the members (parent 0x1224 or 0x1268)
    int m1E4;
    int m1E8;
    int m1EC;
    int m1F0;
    int m1F4;
    int m1F8;
    int m1FC;
    int m200;
    int m204;
    int m208;
    int m20C;                     // inferred: like m210 (-1: none)
    int m210;
    int m214;
    int m218;
    short m21C;
    Camera_unk m220;
    float m414;                   // inferred: aspect ratio
    float m418;                   // inferred: fovy
    int m41C;
    unsigned char m420[0x424 - 0x420];
    float m424;
    unsigned char m428[0x430 - 0x428];
    float m430[12];
    unsigned char m460[0x46C - 0x460];
    atn::Vector3 m46C;
    atn::Vector3 m478;            // inferred: offset of the characters
    unsigned int mLoadCount;      // 0x484: inferred: equipment being loaded
    CosEditLoad_unk mLoads[128];  // 0x488
    int mA88;
    int mA8C;                     // inferred: sound to play when the load ends
    int mA90;
    int mA94;
    int mA98;
    float mA9C;
    ResHandleRaw_unk mAA0;            // 0xAA0: inferred: debug menu group (vf40)
    float mAA4;
    atn::Vector3 mCharaUpperOfs;  // 0xAA8
    atn::Vector3 mCharaLowerOfs;  // 0xAB4
    atn::Vector3 mCharaZoomOfs;   // 0xAC0
};

// inferred: face number and character selected in the menu (names invented)
static inline int SelectedFace_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mFace;
}
static inline CharaTask* SelectedChara_unk(CosEditBase* menu) {
    return menu->fn_801CF334()->mChara;
}

#endif
