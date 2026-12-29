#ifndef DB_TREASUREBOXTABLE_UNK_H
#define DB_TREASUREBOXTABLE_UNK_H

// codegen: one item of a treasure box (0xC bytes); inline constructor emitted out of line
// (fn_8021E42C) for __construct_new_array
struct TreasureItem_unk {
    TreasureItem_unk() : mId(0), mNum(0), mRate(0.0f) {}

    int mId;
    int mNum;
    float mRate; // inferred: relative chance
};

// codegen: one treasure box (0xC bytes, "begin" .. "end" block of up to 16 items); inline
// constructor emitted out of line (fn_8021E41C)
struct TreasureBox_unk {
    int fn_8021E5A4(unsigned int);
    TreasureBox_unk() : mId(0), mCount(0) {}

    int mId;
    TreasureItem_unk* mItems;
    unsigned int mCount;
};

extern "C" TreasureBox_unk* fn_8021E444(int id); // inferred: treasure box (item table) of an id

extern "C" void fn_8021E0B0();
extern "C" int fn_8021E48C(int id, unsigned int flags);
extern "C" int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags);

#endif
