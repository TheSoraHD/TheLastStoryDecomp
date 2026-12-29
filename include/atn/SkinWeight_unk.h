#ifndef ATN_SKINWEIGHT_UNK_H
#define ATN_SKINWEIGHT_UNK_H

// inferred: skinning weights of a vertex block with two joints (0x14 bytes); names invented
struct SkinWeight2_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
};

// inferred: skinning weights of a vertex block with three joints (0x1C bytes); names invented
struct SkinWeight3_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
    int mIndex2;
    float mWeight2;
};

// inferred: skinning weights of a vertex block with four joints (0x24 bytes); names invented
struct SkinWeight4_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
    int mIndex2;
    float mWeight2;
    int mIndex3;
    float mWeight3;
};

// inferred: skin matrices of the weights (atn/ModelSkin_unk.cpp)
extern "C" void fn_8009A0F8(atn::Matrix3x4* out, const atn::Matrix3x4* mats, const SkinWeight2_unk* w, int n);
extern "C" void fn_8009A2C0(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n);
extern "C" void fn_8009A490(Mtx* out, const Mtx* a, const Mtx* b, int n, const Mtx root);
extern "C" void fn_8009A504(Mtx* out, const Mtx* a, const Mtx* mats, const int* index, int n, const Mtx root);

#endif
