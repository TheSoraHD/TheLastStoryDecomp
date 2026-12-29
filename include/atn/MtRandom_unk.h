#ifndef ATN_MTRANDOM_UNK_H
#define ATN_MTRANDOM_UNK_H

#include "std/tr1_random.h"

// inferred: random generator of MP::CryptMP (atn/MtRandom_unk.cpp)
typedef std::tr1::variate_generator<std::tr1::mt19937, std::tr1::uniform_real<double> > Random_unk;

// inferred: range of the values, a copy in each unit (two doubles in .data; the zero one needs explicit_zero_data)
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

extern "C" RandomGen_unk* fn_800A2664(); // inferred: the generator, created on first use with the tick as seed

#endif
