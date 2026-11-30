#ifndef GAME_CRABDAMAGE_UNK_H
#define GAME_CRABDAMAGE_UNK_H



struct CrabDamage_unk {
    CrabDamage_unk() : m00(0), m04(0), m08(0), m0C(0), m10(0), m14(-1) {
        mFlags31_28 = 0;
        m18 = -1;
    }
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
    int m18;
    unsigned int mFlags31_28 : 4;
    unsigned int mFlags27_0 : 28;
};

#endif
