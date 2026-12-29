#ifndef DB_ARROWSET_UNK_H
#define DB_ARROWSET_UNK_H

#include "atn/Array_unk.h"

// inferred: one row of /boot/arrow_set.csv (0xC bytes): an id and the list of numbers that
// follow it (constructor fn_802077F8 and destructor fn_80207808 are the implicit ones)
struct ArrowSetEntry_unk {
    int mId;
    atn::SimpleArray<int> mValues;
};

extern "C" ArrowSetEntry_unk* fn_8020787C(int); // inferred: row of an id (the arrows of a set)

extern "C" void fn_80207310();

#endif
