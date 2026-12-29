#ifndef DB_INITSETTING_UNK_H
#define DB_INITSETTING_UNK_H

// inferred: item and count of the "Item" section
struct InitItem_unk {
    InitItem_unk() : mId(0), mCount(0) {}
    int mId;
    int mCount;
};

// inferred: equipment of the "Protector"/"Weapon" sections: kind (index of the two-letter
// prefix), id (number after the prefix) and level
struct InitEquip_unk {
    InitEquip_unk() : mKind(-1), mId(-1), mLevel(0) {}
    int mKind;
    int mId;
    int mLevel;
};

// inferred: drop rates (a member object: it is initialised between the item and equipment arrays)
struct InitDrop_unk {
    InitDrop_unk() {
        mRare[0] = 5.0f;
        mRare[1] = 5.0f;
        mRare[2] = 5.0f;
        for (int i = 0; i < 10; i++) {
            mRate[i] = 10;
        }
    }
    int mRate[10];  // inferred: "DropItem" section, indexed by the first column
    float mRare[3]; // inferred: "DropItemRare" section
};

// inferred: initial settings of a new game, read from /boot/init_setting.csv (0x434 bytes)
struct InitSetting_unk {
    InitItem_unk mItems[32];
    InitDrop_unk mDrop;
    InitEquip_unk mProtectors[32];
    InitEquip_unk mWeapons[32];
};

extern "C" InitSetting_unk* fn_80210AC4(); // inferred: the settings (db/InitSetting_unk.cpp)

extern "C" void fn_80210244();

#endif
