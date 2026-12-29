#ifndef GAME_HCOLLIDATA_UNK_H
#define GAME_HCOLLIDATA_UNK_H

// inferred: collision data loaded from chunk files (game/HColliData_unk.cpp); used by atn::LoadColliObject and
// atn::LoadColliTree. All names invented.
#include "game/ChunkFile_unk.h"

// inferred: collision object data (chunk 0x208 is the object)
struct ColliObjectData_unk {
    ColliObjectData_unk(void* data);
    ~ColliObjectData_unk();
    void fn_8043F694(); // inferred: byte swaps the chunks
    void fn_8043F908(void* p); // inferred: byte swaps one chunk 0x207 entry

    ChunkFile_unk mFile;
    void* m20; // the collision object
    unsigned char m24[0x10]; // inferred: not used; the size (0x34, as the tree) comes from the stack of LoadColliObject::vf0C
};

struct ColliTreeNode_unk;

// inferred: header of the tree (chunk 0x200)
struct ColliTreeRoot_unk {
    int m00;
    int m04;
    float m08;
    float m0C;
    float m10;
    int mTop; // 0x14: self-relative offset of the top node
};

struct ColliTreeData_unk {
    ColliTreeData_unk(void* data);
    ~ColliTreeData_unk();
    void fn_8043FEE8(); // inferred: byte swaps the chunks
    void fn_80440184(ColliTreeNode_unk* node); // inferred: byte swaps a node
    void fn_80440280(void* p, unsigned int count); // inferred: byte swaps the 0x48-byte entries of chunk 0x203
    void fn_80440360(ColliTreeNode_unk* node); // inferred: relocates a node and its children
    void fn_8044058C(int* list, unsigned int count); // inferred: relocates a list of offsets

    void SwapRoot_unk(ColliTreeRoot_unk* root);
    void SwapEntriesRef_unk(void* const& data, const unsigned int& count);
    void SwapEntries_unk(void* data, unsigned int n);
    void RelocTop_unk(ColliTreeRoot_unk* root);
    void RelocRoot_unk(ColliTreeRoot_unk* root);
    void Swap204_unk(void* data, unsigned int n);
    void SetEntries_unk(char* p, unsigned int n);
    void Reloc_unk();
    void Reloc1_unk();

    ChunkFile_unk mFile;
    ColliTreeRoot_unk* m20; // the collision tree
    void* m24;              // inferred: chunk 0x203 (0x48-byte entries)
    unsigned int m28;       // inferred: number of entries of m24
    int m2C;                // inferred: the offsets are already in the native byte order
    int m30;                // inferred: the file is byte swapped
};

#endif
