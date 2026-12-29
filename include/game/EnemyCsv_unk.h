#ifndef GAME_ENEMYCSV_UNK_H
#define GAME_ENEMYCSV_UNK_H

#include <string.h>

#include "atn/Csv.h"
#include "std/string.h"

// inferred: the "db_name=" of the parameters of an enemy, if it has one: the same steps in 24 units (name invented)
// codegen: assign() and not `=` (one inline level less: the order of the weak functions)
static inline void ReadDbName_unk(atn::Csv& csv, std::string& name) {
    do {
        const char* s = csv.fn_8005B9CC();
        if (s == 0 || strcmp(s, "") == 0) {
            break;
        }
        if (strncmp(s, "db_name=", 8) == 0) {
            name.assign(s + 8);
        }
    } while (csv.fn_8005BBF8());
}

#endif
