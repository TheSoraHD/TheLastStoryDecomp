// atn/MtRandom_unk.cpp (file name invented): the random generator of MP::CryptMP (0x800A2664). A file of its own:
// string pool at 0x80732798, behind the one of atn/MotionBank_unk (0x80732768), and the __sinit of <iostream>.
#include "atn/Memory.h"
#include "std/ios_init.h"
#include "std/tr1_random.h"

// inferred: random generator of MP::CryptMP (called from MP/CryptMP vf1C), created on first use with the tick
// as seed
typedef std::tr1::variate_generator<std::tr1::mt19937, std::tr1::uniform_real<double> > Random_unk;
extern "C" unsigned long OSGetTick();
// inferred: range of the values (two doubles in .data; the zero one needs explicit_zero_data)
#pragma push
#pragma explicit_zero_data on
static double sRandMin_unk = 0.0;
#pragma pop
static double sRandMax_unk = 1.0;

// inferred: owner of the generator: its constructor takes only the seed (the original builds the engine
// temporary before the distribution one)
class RandomGen_unk {
public:
    RandomGen_unk(unsigned long seed)
        : mGen(std::tr1::mt19937(seed), std::tr1::uniform_real<double>(sRandMin_unk, sRandMax_unk)) {}
    double Get_unk() { return mGen(); }

    Random_unk mGen;
};

static RandomGen_unk* sRandom_unk;

extern "C" RandomGen_unk* fn_800A2664() {
    if (sRandom_unk == 0) {
        sRandom_unk = new ((MemoryTag)1, "", "", 0) RandomGen_unk(OSGetTick());
    }
    return sRandom_unk;
}
