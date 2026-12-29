#ifndef DB_SPTEXT_UNK_H
#define DB_SPTEXT_UNK_H

#include "db/ArmsCond_unk.h"

// inferred: functions of db/SpText_unk that other units call
extern "C" void fn_8021B060();
extern "C" void fn_8021B2F8();
extern "C" void fn_8021C3F4();

// inferred: texts of a special effect of an item: its type (sp_types) and value, and the same with its condition (sp_conds)
extern "C" int fn_8021BE98(wchar_t* buf, const ArmsCond_unk* effect);
extern "C" int fn_8021C6A4(wchar_t* buf, const ArmsCond_unk* effect);

#endif
