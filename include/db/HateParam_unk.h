#ifndef DB_HATEPARAM_UNK_H
#define DB_HATEPARAM_UNK_H

// codegen: one row of /boot/hate_param.csv (0x6C bytes; the empty constructor is out of line,
// fn_8021021C, called through __construct_new_array)
struct HateParamEntry_unk {
    HateParamEntry_unk();

    int m00;
    int m04;
    int m08;
    int m0C;
    float m10;
    float m14;
    int m18;
    int m1C;
    int m20;
    float m24;
    int m28;
    int m2C;
    float m30;
    float m34;
    float m38;
    float m3C;
    int m40;
    int m44;
    int m48;
    int m4C;
    int m50;
    float m54;
    float m58;
    int m5C;
    float m60;
    float m64;
    float m68;
};

extern "C" HateParamEntry_unk* fn_80210220(int); // inferred: row of an index (src/db/HateParam_unk.cpp)

extern "C" void fn_8020FDEC();

#endif
