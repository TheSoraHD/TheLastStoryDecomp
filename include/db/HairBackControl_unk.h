#ifndef DB_HAIRBACKCONTROL_UNK_H
#define DB_HAIRBACKCONTROL_UNK_H

// inferred: functions of db/HairBackControl_unk that other units call
extern "C" void fn_80217E18();
extern "C" const char* fn_80218218(int id);
extern "C" const char* fn_8021823C(int id);
extern "C" void fn_80218268(int map, int a, int b);
struct Unk_80218260;
extern "C" unsigned char* fn_80218260(Unk_80218260* p); // inferred: callback
extern "C" bool* fn_802185F4();
extern "C" int fn_802185FC(const char* name);
extern "C" int fn_802180A8(const char* name); // inferred: motion id from its name

#endif
