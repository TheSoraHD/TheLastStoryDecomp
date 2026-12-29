#ifndef DB_ITEMPARAM_UNK_H
#define DB_ITEMPARAM_UNK_H

#include "gmk/SeTable.h"
#include "db/ArmsCond_unk.h"
#include "db/ParseUtil_unk.h"

// inferred: one row of /boot/item_param.csv (0x138 bytes); the last 0x100 rows are free slots for the
// upgraded weapons and equipment
struct ItemParamEntry_unk : public BulletParam_unk {
    int fn_80211940(int);
    bool fn_802124B4(int);
    void fn_80212714();
    int fn_801173A8();
    ItemParamEntry_unk();
    bool fn_80211648() const; // inferred: whether the item can be sold
    int fn_80211734();        // inferred: infinite item (no count or key item 101)
    bool fn_8021175C();       // inferred: the item has no count (key items)

    short mBC;
    short mBE;
    unsigned char mItemKind; // inferred: index in sKinds
    unsigned char mUser;  // inferred: index in sUsers
    signed char mC2; // inferred: rarity (signed: ItemRare_unk and GameUI test it with extsb)
    unsigned char mC3;
    int mC4;
    int mC8; // inferred: price
    atn::FixedString_unk<0x10> mCC;
    atn::FixedString_unk<0x10> mDC;
    ArmsCond_unk mEC[2];
    atn::FixedString_unk<0x8> m114;
    int m11C[4];
    signed char m12C[4];
    int m130;
    int m134;
};

// inferred: accessors of db/ItemParam_unk.cpp
extern "C" int fn_802114D8();                         // inferred: number of entries
extern "C" ItemParamEntry_unk* fn_802114E0(int index); // inferred: entry by index
extern "C" ItemParamEntry_unk* fn_80211480(int code);  // inferred: entry of an item code

extern "C" void fn_80210ACC();
extern "C" int fn_8021150C(int id);
extern "C" const wchar_t* fn_80211770(int id, int slot);
extern "C" void fn_80212790();

#endif
