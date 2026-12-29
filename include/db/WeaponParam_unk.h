#ifndef DB_WEAPONPARAM_UNK_H
#define DB_WEAPONPARAM_UNK_H

#include "atn/Memory.h"
#include "gmk/SeTable.h"
#include "db/ArmsCond_unk.h"
#include "db/StatusParam_unk.h"
#include "db/WeaponEffect_unk.h"

extern "C" void* memset(void* dst, int c, unsigned long n);

// inferred: one row of /boot/weapon_param.csv (0x130 bytes)
struct WeaponParamEntry_unk : public StatusParam_unk {
    int fn_80206BE4();
    bool fn_80206D18(int, int);
    void fn_80212840(const WeaponParamEntry_unk*, int);
    WeaponParamEntry_unk()
        : mKind(3), mId(0), mFlags(0), mC0(0), mEC(0), mF0(0), m114(0),
          m118(0), m11C(0), m120(0), m124(0), m128(0), m12C(0) {
        m20 = 1;
        memset(mAC, 0, sizeof(mAC));
        mName = 0;
        mText = 0;
    }
    ~WeaponParamEntry_unk();

    int mKind; // inferred: 0 "ws", 1 "wg", 2 other prefix
    int m7C;
    int mId;   // inferred: number after the prefix
    const wchar_t* mName;
    const wchar_t* mText;
    atn::FixedString_unk<0x20> mModel;
    int mAC[3];
    int mType;  // inferred: index in sTypes
    int mFlags; // inferred: characters that can use it (bit per member, 0x8000.. for guests)
    int mC0;
    ArmsCond_unk mC4[2];
    int mEC;
    int mF0;
    atn::FixedString_unk<0x10> mF4;
    atn::FixedString_unk<0x10> m104;
    int m114;
    int m118; // inferred: index in sRanks
    int m11C; // inferred: kind of the linked weapon
    int m120; // inferred: id of the linked weapon
    int m124;
    int m128;
    int m12C;
};

// inferred: accessors of db/WeaponParam_unk.cpp
extern "C" WeaponParamEntry_unk* fn_80206B14(int kind, int id); // inferred: entry of a kind and id
extern "C" int fn_80206B68();                                   // inferred: number of entries
extern "C" WeaponParamEntry_unk* fn_80206B70(int index);         // inferred: entry by index
extern "C" bool fn_80206B9C(int code);                           // inferred: whether an item code is a weapon
extern "C" WeaponParamEntry_unk* fn_80206C50(int code);          // inferred: entry of an item code

extern "C" void fn_80204E54();
extern "C" void fn_80206F44();

#endif
