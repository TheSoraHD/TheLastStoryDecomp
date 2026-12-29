#ifndef DB_SPTEXT_UNK_H
#define DB_SPTEXT_UNK_H

// inferred: functions of db/SpText_unk that other units call
extern "C" void fn_8021B060();
extern "C" void fn_8021B2F8();
extern "C" void fn_8021C3F4();

// inferred: special effect of an item: type (sp_types), value, condition (sp_conds) and its value
struct SpEffect_unk {
    int mType;
    int mValue;
    int mCond;
    int mCondValue;
    int m10; // inferred: percentage
};

extern "C" int fn_8021BE98(wchar_t* buf, SpEffect_unk* effect);
extern "C" int fn_8021C6A4(wchar_t* buf, SpEffect_unk* effect);

#endif
