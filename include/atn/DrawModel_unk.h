#ifndef ATN_DRAWMODEL_UNK_H
#define ATN_DRAWMODEL_UNK_H

#include "atn/Material_unk.h"
#include "atn/ModelVtx_unk.h"

// inferred: mesh of a model (DrawArray_unk: atn/ModelVtx_unk.h)
struct DrawList_unk {
    unsigned char m00[0x10];
    unsigned int m10;
    void* m14;
};
struct DrawSubMesh_unk {
    unsigned char m00[0x10];
    int m10[10]; // inferred: matrix of each slot (-1 ends)
    unsigned char m38_pad[0x38 - 0x38];
    DrawList_unk* m38;
};
struct DrawMesh_unk {
    unsigned char m00[4];
    unsigned int m04;
    unsigned char m08[0x14 - 0x08];
    int m14; // inferred: matrix (-1: skinned)
    unsigned char m18[0x20 - 0x18];
    int m20;
    unsigned char m24[0x4C - 0x24];
    int m4C;
    DrawSubMesh_unk** m50;
    DrawArray_unk* m54;
};

// inferred: part of a node: material and mesh (12 bytes)
struct DrawPart_unk {
    int m00; // inferred: material
    int m04; // inferred: mesh
    int m08;
};
struct DrawNode_unk {
    unsigned char m00[0x10];
    const char* m10; // inferred: name
    unsigned char m14[0x18 - 0x14];
    int m18; // inferred: index
    unsigned char m1C[0x70 - 0x1C];
    int m70;
    DrawPart_unk* m74;
};
struct DrawModel_unk {
    unsigned char m00[0x40];
    DrawMesh_unk** m40;
    unsigned char m44[0x48 - 0x44];
    DrawNode_unk** m48;
    unsigned char m4C[0x50 - 0x4C];
    void* m50[1];
};

struct DrawRemap_unk {
    int mCount;
    int* mData;
};
struct DrawMaterials_unk {
    int mCount;
    Material_unk** mData;
};

#endif
