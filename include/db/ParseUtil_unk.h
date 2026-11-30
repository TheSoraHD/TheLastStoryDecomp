#ifndef DB_PARSEUTIL_UNK_H
#define DB_PARSEUTIL_UNK_H

#include "atn/Csv.h"
#include "db/BulletParam_unk.h"

// inferred: reads the parameters of a row (0x80219F84); version is the "Version" of the file,
// buf/texts are the text buffers and *a/*b their used sizes (only used by fn_8021A5F8)
extern "C" void fn_80219F84(BulletParam_unk* param, atn::Csv* csv, int version, char* buf, wchar_t* texts, int* a,
                            int* b);
// inferred: reads the two texts of a row of the UTF-16 text file (0x8021A5F8)
extern "C" void fn_8021A5F8(BulletParam_unk* param, atn::CsvU* csv, int version, char* buf, wchar_t* texts, int* a,
                            int* b);

#endif
