#ifndef DB_CHARAIDTABLE_UNK_H
#define DB_CHARAIDTABLE_UNK_H

// inferred: one row of /boot/chara_id_table_xx.u16 (0x30 bytes); the texts point into the two
// buffers sWideTexts and sTexts of db/CharaIdTable_unk.cpp
struct CharaIdEntry_unk {
    int mId;
    const wchar_t* mName;      // inferred
    const wchar_t* mShortName; // inferred: the name again when fn_8006BA30 is set (shown by the menus)
    const char* m0C;
    const char* m10;
    const char* m14; // inferred: name of the character parameters (fn_8020A81C)
    const char* m18;
    const char* m1C;
    const char* m20;
    int m24;
    const char* m28;
    int mIcon; // 0x2C: inferred: face icon (1-based, 4 per row)
};

extern "C" CharaIdEntry_unk* fn_8020924C(int id); // inferred: entry of a character id

extern "C" int fn_80208748(const char* id);
extern "C" int fn_802089C4(const wchar_t** out, const wchar_t* src, wchar_t* buf, int pos);
extern "C" int fn_80208A3C(const char** out, const wchar_t* src, char* buf, int pos);
extern "C" int fn_80208B70(const char** out, const char* src, char* buf, int pos);
extern "C" void fn_80208BE0();
extern "C" int fn_80209120(const char* id);
extern "C" int fn_80209184(const wchar_t* id);
extern "C" CharaIdEntry_unk* fn_802091E8(int member);
extern "C" CharaIdEntry_unk* fn_80209294(int index);
extern "C" int fn_802092C0(char* dst, const char* name);
extern "C" unsigned int fn_802092F8();

namespace chr {
struct CharaData_unk;
}
// inferred: parameters of the character `name` (db/CharaParam_unk.cpp)
extern "C" chr::CharaData_unk* fn_8020A81C(const char* name);

#endif
