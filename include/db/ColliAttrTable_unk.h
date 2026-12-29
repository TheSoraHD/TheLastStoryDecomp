#ifndef DB_COLLIATTRTABLE_UNK_H
#define DB_COLLIATTRTABLE_UNK_H

// inferred: one row of /boot/colli_attr_table.csv (0x80 bytes, indexed by the attribute id)
struct ColliAttrEntry_unk {
    char mSe[3][0x20]; // inferred: names for the ATR_*_SE kinds
    char mEff[0x20];   // inferred: name for ATR_EFF
};

extern "C" ColliAttrEntry_unk* fn_8020B1E0(int);  // inferred: row of an attribute id
extern "C" int fn_8020B208(const char*);          // inferred: column of a SE kind name
extern "C" int fn_8020B27C(const char*);          // inferred: index of an effect kind name

extern "C" void fn_8020AFF4();

#endif
