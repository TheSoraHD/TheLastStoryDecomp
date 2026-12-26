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

#endif
