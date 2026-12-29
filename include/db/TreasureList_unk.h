#ifndef DB_TREASURELIST_UNK_H
#define DB_TREASURELIST_UNK_H

// inferred: one row of /boot/treasure_list.csv (0x10 bytes, no constructor): the data of a chest
// (gmk::TreasureBox::Data_unk); names invented
struct TreasureListEntry_unk {
    int mId;
    int mType;  // 0x04: inferred: kind of chest (gimmick id 21000 + mType)
    int mTable; // 0x08: inferred: item table id
    int mFlag;  // 0x0C: inferred: field flag (opened)
};

extern "C" TreasureListEntry_unk* fn_8021ECD0(int); // inferred: chest data of an id

extern "C" void fn_8021EB04();

#endif
