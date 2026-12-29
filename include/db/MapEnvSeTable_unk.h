#ifndef DB_MAPENVSETABLE_UNK_H
#define DB_MAPENVSETABLE_UNK_H

#include "gmk/SeTable.h"

// inferred: functions of db/MapEnvSeTable_unk that other units call
extern "C" void fn_802144A8();

// inferred: one row of /boot/loading_envse_table.csv (0x14 bytes); inline constructor and empty
// destructor emitted out of line (fn_80214E14, fn_80214E94)
struct LoadingEnvSe_unk {
    LoadingEnvSe_unk() : mSe(0) {}
    ~LoadingEnvSe_unk();

    unsigned int mSe;
    atn::FixedString_unk<0x10> mName;
};

extern "C" LoadingEnvSe_unk* fn_80214ED4(int a, int b, int c, int key);
extern "C" LoadingEnvSe_unk* fn_80214F38(unsigned int se);
extern "C" bool fn_80215018(LoadingEnvSe_unk* entry, char* buf);
extern "C" bool fn_80215084(LoadingEnvSe_unk* entry, char* buf);

#endif
