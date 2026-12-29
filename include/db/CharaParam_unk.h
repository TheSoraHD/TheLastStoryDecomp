#ifndef DB_CHARAPARAM_UNK_H
#define DB_CHARAPARAM_UNK_H

// inferred: functions of db/CharaParam_unk that other units call
namespace chr {
struct CharaData_unk;
}

extern "C" void fn_80209960();
extern "C" chr::CharaData_unk* fn_8020A81C(const char* name);
extern "C" chr::CharaData_unk* fn_8020A888(int member);

#endif
