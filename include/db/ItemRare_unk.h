#ifndef DB_ITEMRARE_UNK_H
#define DB_ITEMRARE_UNK_H

// inferred: functions of db/ItemRare_unk that other units call
struct ItemParamEntry_unk;

extern "C" void fn_802130BC();
extern "C" bool fn_80213B78(int id, int kind, int sub, int num);
extern "C" bool fn_80213E60(ItemParamEntry_unk* item, int kind, int sub, int num);

#endif
