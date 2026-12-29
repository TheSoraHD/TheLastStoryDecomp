#ifndef MP_MPMESSAGE_UNK_H
#define MP_MPMESSAGE_UNK_H

#include "atn/Array_unk.h"
#include "atn/ptr_string_base.h"

// inferred: the two words of bit fields are copied as a pair (their own struct)
struct MpMessageBits_unk {
    unsigned int mLists : 24;   // 0x04: inferred: lists of the lobby where the message appears
    unsigned int m04 : 8;       // inferred: group of the message (answers of category 20)
    unsigned int mCategory : 8; // 0x08: inferred: character of the message (19 = generic, 20+ = cannot be chosen)
    unsigned int m08 : 24;
};
// inferred: one message of the multiplayer message table (0x1C bytes; constructor 0x805072C4, which clears the whole object
// after constructing the string member). Read by fn_80506D94 (MP/MpRewardTable_unk).
struct MpMessage_unk {
    MpMessage_unk();
    ~MpMessage_unk() {}         // inferred: weak copy 0x804D1478
    unsigned int mVoice;        // inferred: sound id played when it is selected (0 = none)
    MpMessageBits_unk mBits;    // 0x04
    short m0C;                  // inferred: id of the name (MP/Text.cpp); frames of the balloon - 10 (fn_804F50DC)
    int m10;                    // inferred: character id of the speaker (0 = none)
    atn::ptr_string_base<wchar_t, 0> mText; // 0x14
};
// inferred: categories of the message table (0xC bytes each)
typedef atn::SimpleVector<MpMessage_unk> MpMessageCategory_unk;
// codegen: message table of the session (lbl_8087F610 + 0x2A50); names invented. fn_804C54FC is
// inline: MP/D2AMpMenuSetMessage expands it (and its recursive call) in place and
// MP/D2AMpMenuMessageList emits the out-of-line copy after its first user
struct MpMessageTable_unk {
    MpMessageTable_unk() : mFC(0) {}
    ~MpMessageTable_unk() {
        if (mFC != 0) {
            delete[] mFC;
        }
        mFC = 0;
    }
    // inferred: message `index` of `category` (21 = every category in a row)
    MpMessage_unk* fn_804C54FC(int category, int index) {
        if (category < 0 || 21 < category) {
            return 0;
        }
        if (category < 21) {
            if (index < 0 || (int)mCategories[category].mSize <= index) {
                return 0;
            }
            return &mCategories[category].mData[index];
        }
        if (index < 0) {
            return 0;
        }
        int i;
        for (i = 0; i < 20 && mCategories[i].mSize <= (unsigned int)index; i++) {
            index -= mCategories[i].mSize;
        }
        if (i < 20) {
            return fn_804C54FC(i, index);
        }
        return 0;
    }
    // inferred: number of messages of `category` (21 = every category)
    int GetCount_unk(int category) {
        if (category < 0 || 21 < category) {
            return 0;
        }
        if (category < 21) {
            return mCategories[category].mSize;
        }
        int count = 0;
        for (int i = 0; i < 20; i++) {
            count += mCategories[i].mSize;
        }
        return count;
    }
    MpMessageCategory_unk mCategories[21];
    wchar_t* mFC; // inferred: text buffer
};

// inferred: reads the table from its text file (MP/MpRewardTable_unk.cpp)
extern "C" void fn_80506D94(MpMessageTable_unk* table, const wchar_t* data, unsigned long size);

#endif
