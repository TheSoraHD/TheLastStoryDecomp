#ifndef DB_BATTLEEFFSETABLE_UNK_H
#define DB_BATTLEEFFSETABLE_UNK_H

// Table of atn/CsvBase_char_124_13_34.cpp (used by game/BattleEfp_unk)
// inferred: one row of /boot/battle_eff_se_table.csv (0x12C bytes, no constructor); names invented
struct BattleEfpData_unk {
    int mId;
    char mEfp1[0x20];  // 0x04
    char mEfp2[0x20];  // 0x24
    char mRes[0x20];   // 0x44
    char mEfp3[0x20];  // 0x64
    char m84[0x20];
    char mA4[0x20];
    char mC4[0x20];
    char mXsca1[0x20]; // 0xE4: camera animation (without path)
    char mXsca2[0x20]; // 0x104
    int m124;          // inferred: always loaded (mode 1)
    unsigned char mLevels[4]; // 0x128: levels where the row is used (0: any)
};

extern "C" int fn_80207C00();                                 // inferred: number of rows
extern "C" BattleEfpData_unk* fn_80207C08(int);                // inferred: row of an index (0 out of range)
extern "C" int fn_80207C34(BattleEfpData_unk*, int);           // inferred: row used at a level

#endif
