#ifndef DB_EQUIPPARAM_UNK_H
#define DB_EQUIPPARAM_UNK_H

#include "atn/Memory.h"
#include "gmk/SeTable.h"
#include "db/ArmsCond_unk.h"
#include "db/StatusParam_unk.h"

extern "C" void* memset(void* dst, int c, unsigned long n);

// inferred: one row of /boot/equip_param.csv (0x10C bytes)
struct EquipParamEntry_unk : public StatusParam_unk {
    bool fn_8020EF4C();
    int fn_8020EF80();
    bool fn_8020F0AC(int);
    void fn_80212C34(const EquipParamEntry_unk*, int);
    EquipParamEntry_unk()
        : mKind(5), mId(0), mBC(0), mE0(0) {
        memset(mAC, 0, sizeof(mAC));
        mName = 0;
        mText = 0;
    }
    ~EquipParamEntry_unk() {}

    int mKind; // inferred: index of the id prefix (sKinds)
    int mId;   // inferred: number after the prefix
    const wchar_t* mName;
    const wchar_t* mText;
    atn::FixedString_unk<0x20> mModel; // inferred: "pc..." model names
    int mA8;   // inferred: from the 10th letter of a "pc" model name
    int mAC[4];
    int mBC;
    atn::FixedString_unk<0x10> mC0;
    atn::FixedString_unk<0x10> mD0;
    int mE0;
    ArmsCond_unk mE4[2];
};

// inferred: accessors of db/EquipParam_unk.cpp
extern "C" EquipParamEntry_unk* fn_8020ED84(int kind, int id); // inferred: entry of a kind and id
extern "C" int fn_8020EE58();                                  // inferred: number of entries
extern "C" EquipParamEntry_unk* fn_8020EE60(int index);         // inferred: entry by index
extern "C" int fn_8020EF04(int code);                          // inferred: whether an item code is equipment
extern "C" EquipParamEntry_unk* fn_8020EFEC(int code);          // inferred: entry of an item code

extern "C" void fn_8020DF88();
extern "C" int fn_8020EE8C(const char* name);
extern "C" int fn_8020F064(const char* letter);

#endif
