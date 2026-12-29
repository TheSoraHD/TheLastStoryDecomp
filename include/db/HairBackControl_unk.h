#ifndef DB_HAIRBACKCONTROL_UNK_H
#define DB_HAIRBACKCONTROL_UNK_H

// Functions of src/db/HairBackControl_unk.cpp

struct Unk_80218260;
extern "C" int fn_802180A8(const char* name); // inferred: motion id from its name
extern "C" bool* fn_802185F4(); // inferred: motions in use
extern "C" unsigned char* fn_80218260(Unk_80218260* p); // inferred: callback
extern "C" int fn_802185FC(const char* name);
extern "C" void fn_80218268(int map, int a, int b);
extern "C" const char* fn_8021823C(int id); // inferred: motion name from its id
extern "C" const char* fn_80218218(int id); // inferred: motion name

#endif
