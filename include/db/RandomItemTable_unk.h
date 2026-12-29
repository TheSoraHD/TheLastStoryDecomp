#ifndef DB_RANDOMITEMTABLE_UNK_H
#define DB_RANDOMITEMTABLE_UNK_H

#include <string.h>
#include "atn/FixedArray.h"
#include "gmk/SeTable.h"

// inferred: functions of db/RandomItemTable_unk that other units call
extern "C" void fn_8021CF8C();
extern "C" void fn_8021DBEC();

// inferred: one item of a random slot (0x18 bytes); the destructor is not inline (it is the first
// function of the file), the constructor is emitted out of line (fn_8021D574)
struct RandomItem_unk {
    RandomItem_unk() : mItem(0), mRate(10) {}
    ~RandomItem_unk();

    int mItem;
    atn::FixedString_unk<0x10> mName;
    int mRate; // inferred: relative chance
};

// inferred: one slot of up to eight items. Its destructor (0x8021D58C) inlines the one of the
// atn::FixedArray_unk (second null test before __destroy_arr)
struct RandomSlot_unk : public atn::FixedArray_unk<RandomItem_unk, 8> {};

// inferred: a "begin,Random" block of /boot/random_item_table.csv (0x3E0 bytes): id, level range
// and five slots of up to eight items
struct RandomTable_unk {
    RandomTable_unk() : mId(0), mMin(0), mMax(0) {}

    int mId;
    int mMin;
    int mMax;
    RandomSlot_unk mSlots[5];
};

// inferred: a "begin,Wind" block of /boot/random_item_table.csv (0x3DC bytes)
struct WindTable_unk {
    WindTable_unk() : mMin(0), mMax(0) {}

    int mMin;
    int mMax;
    RandomSlot_unk mSlots[5];
};

// inferred: a "begin" block of /boot/marchant_item_table.csv (0x108 bytes, up to 16 items); the
// constructor is emitted out of line (fn_8021DE50)
struct MerchantTable_unk {
    MerchantTable_unk() { memset(this, 0, sizeof(MerchantTable_unk)); }

    int mMin;
    int mMax;
    int mItems[16];
    int mNums[16];
    int m88[16];
    float mRates[16];
};

extern "C" RandomTable_unk* fn_8021D720(int level, int id);
extern "C" bool fn_8021D770(RandomTable_unk* table, int* item, char* name, int index);
extern "C" WindTable_unk* fn_8021D990(int level);
extern "C" bool fn_8021D9D4(WindTable_unk* table, int* item, char* name, int index);
extern "C" MerchantTable_unk* fn_8021DE88(int level);
extern "C" bool fn_8021DECC(MerchantTable_unk* table, int* item, int* num, int* arg);

#endif
