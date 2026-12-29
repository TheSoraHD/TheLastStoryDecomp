#ifndef DB_MAPENVSETABLE_UNK_H
#define DB_MAPENVSETABLE_UNK_H

// Functions of src/db/MapEnvSeTable_unk.cpp

struct LoadingEnvSe_unk;
extern "C" void fn_802144A8(); // inferred: loads the sound tables
extern "C" LoadingEnvSe_unk* fn_80214ED4(int a, int b, int c, int key);
extern "C" LoadingEnvSe_unk* fn_80214F38(unsigned int se);
extern "C" bool fn_80215018(LoadingEnvSe_unk* entry, char* buf);
extern "C" bool fn_80215084(LoadingEnvSe_unk* entry, char* buf);

#endif
