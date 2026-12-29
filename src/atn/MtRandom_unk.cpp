// atn/MtRandom_unk.cpp (file name invented): the random generator of MP::CryptMP (0x800A2664). A file of its own:
// string pool at 0x80732798, behind the one of atn/MotionBank_unk (0x80732768), and the __sinit of <iostream>.
#include "atn/Memory.h"
#include "std/ios_init.h"
#include "atn/MtRandom_unk.h"

extern "C" unsigned long OSGetTick();

static RandomGen_unk* sRandom_unk;

extern "C" RandomGen_unk* fn_800A2664() {
    if (sRandom_unk == 0) {
        sRandom_unk = new ((MemoryTag)1, "", "", 0) RandomGen_unk(OSGetTick());
    }
    return sRandom_unk;
}
