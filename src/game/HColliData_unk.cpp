// inferred: collision data loaded from chunk files: ColliObjectData_unk (magic "@HCB", used by
// atn::LoadColliObject) and ColliTreeData_unk (magic "@HOC", used by atn::LoadColliTree). The
// constructors byte swap the chunks when the file has the other byte order and turn the
// self-relative offsets of the tree into pointers. Real file name unknown: the link order puts it
// between game/Gun and game/HomeButtonMenu. All names invented.
#include "game/ChunkFile_unk.h"
#include "std/locale_facets_unk.h"
#include "std/locale_facet_dtor_unk.h"
#include "std/locale_late_unk.h"

typedef unsigned int u32_unk;

static const char sObjectMagic[] = "@HCB";
static const char sTreeMagic[] = "@HOC";

// codegen: byte swap helpers. The original has two forms: the C expression (Swap32_unk: MWCC turns the
// store of the swapped value into stwbrx, and unrolls the loops around it) and the __stwbrx intrinsic (the
// loops stay rolled). Which one each function uses is read from its unrolling and registers.
inline u32_unk Swap32_unk(u32_unk v) {
    return (v << 24) | (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000);
}

inline void SwapU32_unk(void* p) {
    __stwbrx(*(u32_unk*)p, p, 0);
}

inline void SwapF32_unk(void* p) {
    float f = *(float*)p;
    __stwbrx(*(u32_unk*)&f, p, 0);
}

inline void SwapU32x_unk(void* p) {
    *(u32_unk*)p = Swap32_unk(*(u32_unk*)p);
}

inline void SwapF32x_unk(void* p) {
    float f = *(float*)p;
    *(u32_unk*)p = Swap32_unk(*(u32_unk*)&f);
}

// inferred: the swap on its own parameter and the swap in place of a float, in two levels (the pointers of the loops
// advance right behind each stwbrx only in this form: 0x8043F964, 0x804402D0)
inline u32_unk SwapV32_unk(u32_unk v) {
    v = (v << 24) | ((v >> 8) & 0xFF00) | (v >> 24) | ((v << 8) & 0xFF0000);
    return v;
}
inline void PutF32_unk(float* dst, float f) {
    u32_unk& to = *(u32_unk*)dst;
    u32_unk& from = *(u32_unk*)&f;
    to = SwapV32_unk(from);
}
inline void SwapF32p_unk(float& p) {
    PutF32_unk(&p, p);
}

// inferred: swap with the destination and the value apart (the loops read the word through the node and write it through
// its own pointer: 0x804401B4)
inline void PutU32_unk(u32_unk* dst, u32_unk v) {
    v = (v >> 24) | (v << 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000);
    *dst = v;
}

// inferred: chunk 0x205 entry (five vectors and a float)
struct ColliFace_unk {
    float m00[5][3];
    float m3C;
    u32_unk m40; // inferred: not swapped
};

// inferred: entry of chunk 0x207 (layout from the byte swap of fn_8043F908)
struct ColliObjectPart_unk {
    u32_unk m00;
    u32_unk m04;
    u32_unk m08;
    u32_unk m0C;
    float m10[3];
    float m1C[4];
    float m2C[3];
    u32_unk m38[6];
    float m50[3];
    float m5C[3];
};

// inferred: self-relative offset stored in place
inline void* Rel_unk(void* field) {
    return (char*)field + *(int*)field;
}
// inferred: the same with the offset already read
inline void* RelTo_unk(void* field, int offset) {
    return (char*)field + offset;
}

// ---------------------------------------------------------------------------------------------
// Collision object

// inferred: collision object data (chunk 0x208 is the object)
struct ColliObjectData_unk {
    ColliObjectData_unk(void* data);
    ~ColliObjectData_unk();
    void fn_8043F694(); // inferred: byte swaps the chunks
    void fn_8043F908(void* p); // inferred: byte swaps one chunk 0x207 entry

    ChunkFile_unk mFile;
    void* m20; // the collision object
};

ColliObjectData_unk::ColliObjectData_unk(void* data) : mFile(data, *(const u32_unk*)sObjectMagic) {
    m20 = 0;
    if (mFile.IsSwapped()) {
        fn_8043F694();
    }
    ChunkFile_unk::Chunk* c = mFile.FindChunk(0x208, 0);
    if (c != 0) {
        m20 = c->mData;
    }
}

ColliObjectData_unk::~ColliObjectData_unk() {}

// inferred: byte swaps of the chunks of fn_8043F694, one inline for each chunk (names invented)
static inline void SwapFaces_unk(ColliFace_unk* p, u32_unk n) {
    for (u32_unk j = 0; j < n; j++) {
        for (int k = 0; k < 3; k++) {
            SwapF32p_unk(p->m00[0][k]);
            SwapF32p_unk(p->m00[1][k]);
            SwapF32p_unk(p->m00[2][k]);
            SwapF32p_unk(p->m00[3][k]);
            SwapF32p_unk(p->m00[4][k]);
        }
        SwapF32p_unk(p->m3C);
        p++;
    }
}
// inferred: swaps three floats with one temporary
static inline void SwapF32x3_unk(float* q) {
    float f;
    float* p;
    p = &q[0];
    f = *p;
    *(u32_unk*)p = SwapV32_unk(*(u32_unk*)&f);
    p = &q[1];
    f = *p;
    *(u32_unk*)p = SwapV32_unk(*(u32_unk*)&f);
    p = &q[2];
    f = *p;
    *(u32_unk*)p = SwapV32_unk(*(u32_unk*)&f);
}
static inline void SwapSphere_unk(char* p) {
    SwapU32x_unk(p);
    SwapU32x_unk(p + 4);
    SwapF32p_unk(*(float*)(p + 0x18));
    SwapF32x3_unk((float*)(p + 0x0C));
}
// codegen: the swapped word goes through a local of an enum type (the optimizer does not fold its copy): each one takes
// a neighbour from the lis of the division of chunk 0x205, which then goes after the count (r26, 0x8043F6C0; the count
// in r31, 0x8043F6B8); names invented
enum SwappedWord_unk {
    SWAPPED_WORD_MIN_UNK = 0,
    SWAPPED_WORD_MAX_UNK = 0xFFFFFFFF
};
static inline void SwapWord_unk(void* p) {
    SwappedWord_unk word = (SwappedWord_unk)Swap32_unk(*(u32_unk*)p);
    *(u32_unk*)p = word;
}
static inline void SwapObject_unk(char* p) {
    SwapWord_unk(p);
    SwapWord_unk(p + 4);
    SwapWord_unk(p + 8);
}
static inline void SwapWords_unk(char* p, u32_unk n) {
    for (u32_unk j = 0; j < n; j++) {
        SwapU32x_unk(p);
        SwapU32x_unk(p + 0x04);
        SwapU32x_unk(p + 0x08);
        SwapU32x_unk(p + 0x0C);
        SwapU32x_unk(p + 0x10);
        SwapU32x_unk(p + 0x14);
        SwapU32x_unk(p + 0x18);
        SwapU32x_unk(p + 0x1C);
        p += 0x20;
    }
}

void ColliObjectData_unk::fn_8043F694() {
    ChunkFile_unk::Chunk* c = mFile.m10->mChunks;
    u32_unk count = mFile.GetChunkCount();
    for (u32_unk i = 0; i < count; i++, c++) {
        switch (c->mType) {
        case 0x205:
            SwapFaces_unk((ColliFace_unk*)c->mData, c->mSize / sizeof(ColliFace_unk));
            break;
        case 0x206:
            SwapSphere_unk((char*)c->mData);
            break;
        case 0x207:
            fn_8043F908(c->mData);
            break;
        case 0x208:
            SwapObject_unk((char*)c->mData);
            break;
        case 0x209:
            SwapWords_unk((char*)c->mData, c->mSize / 0x20);
            break;
        }
    }
}

// inferred: float swap through a reference (the load and the stwbrx address are separate inductions)
inline void SwapF32r_unk(float& v) {
    float f = v;
    __stwbrx(*(u32_unk*)&f, &v, 0);
}

// inferred: the swap expression in another order (gives the dead slwi + rlwimi rotation of fn_8043F908)
inline void SwapU32y_unk(u32_unk* p) {
    u32_unk v = *p;
    *p = (v >> 24) | (v << 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000);
}

// inferred: swaps four floats with one temporary
inline void SwapF32x4_unk(float* q) {
    float f;
    float* p;
    p = &q[0];
    f = *p;
    __stwbrx(*(u32_unk*)&f, p, 0);
    p = &q[1];
    f = *p;
    __stwbrx(*(u32_unk*)&f, p, 0);
    p = &q[2];
    f = *p;
    __stwbrx(*(u32_unk*)&f, p, 0);
    p = &q[3];
    f = *p;
    __stwbrx(*(u32_unk*)&f, p, 0);
}

// codegen: the first word leaves a dead rotation in the original (SwapU32y_unk order)
// codegen: noinline: the original calls it with bl
__declspec(noinline) void ColliObjectData_unk::fn_8043F908(void* data) { // called with bl by fn_8043F694
    ColliObjectPart_unk* p = (ColliObjectPart_unk*)data;
    SwapU32y_unk(&p->m00);
    SwapU32y_unk(&p->m04);
    SwapU32y_unk(&p->m08);
    for (int k = 0; k < 3; k++) {
        SwapF32p_unk(p->m10[k]);
        SwapF32p_unk(p->m2C[k]);
        SwapF32p_unk(p->m50[k]);
        SwapF32p_unk(p->m5C[k]);
    }
    SwapF32x4_unk(p->m1C);
}

// ---------------------------------------------------------------------------------------------
// Collision tree

// inferred: node of the tree (eight children and a list of polygons)
struct ColliTreeNode_unk {
    u32_unk mCount;      // 0x00: number of entries of m3C
    float m04[3];        // inferred: box
    float m10[3];
    int mChildren[8];    // 0x1C: self-relative offsets, then pointers
    int m3C;             // 0x3C: self-relative offset of the entry list
};

// inferred: entry of chunk 0x203 (0x48 bytes; m00 is a self-relative offset, 1 = none)
struct ColliTreeEntry_unk {
    int m00;
    int m04;
    float m08[3];
    float m14[3];
    float m20[3];
    float m2C[3];
    float m38[3];
    float m44;
};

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
    void fn_80440280(void* p, u32_unk count);   // inferred: byte swaps the 0x48-byte entries of chunk 0x203
    void fn_80440360(ColliTreeNode_unk* node); // inferred: relocates a node and its children
    void fn_8044058C(int* list, u32_unk count); // inferred: relocates a list of offsets

    void SwapRoot_unk(ColliTreeRoot_unk* root) {
        SwapU32x_unk(&root->m00);
        SwapU32x_unk(&root->m04);
        SwapF32x3_unk(&root->m08);
        if (m2C) {
            PutU32_unk((u32_unk*)&root->mTop, root->mTop);
        }
    }
    // inferred: the same with the arguments by reference (the chunk swap passes the size expression)
    void SwapEntriesRef_unk(void* const& data, const u32_unk& count) { SwapEntries_unk(data, count); }
    void SwapEntries_unk(void* data, u32_unk n) {
        char* p = (char*)data;
        u32_unk count = n;
        for (u32_unk j = 0; j < count; j++) {
            SwapU32x_unk(p);
            SwapU32x_unk(p + 8);
            SwapU32x_unk(p + 4);
            p += 0x20;
        }
    }
    void RelocTop_unk(ColliTreeRoot_unk* root) {
        if (root->mTop != 0) {
            root->mTop = (int)RelTo_unk(&root->mTop, root->mTop);
            fn_80440360((ColliTreeNode_unk*)root->mTop);
        }
    }
    void RelocRoot_unk(ColliTreeRoot_unk* root) {
        if (root != 0) {
            if (m30) {
                SwapRoot_unk(root);
            }
            RelocTop_unk(root);
        }
    }
    // inferred: byte swaps the entries of chunk 0x204 (name invented)
    void Swap204_unk(void* data, u32_unk n) {
        char* p = (char*)data;
        u32_unk count = n;
        if (p != 0 && m30) {
            for (u32_unk j = 0; j < count; j++) {
                SwapU32x_unk(p);
                SwapU32x_unk(p + 8);
                SwapU32x_unk(p + 4);
                p += 0x20;
            }
        }
    }
    void SetEntries_unk(char* p, u32_unk n) {
        if (p != 0) {
            if (m30) {
                fn_80440280(p, n);
            }
            for (u32_unk k = 0; k < n; k++) {
                if (*(u32_unk*)p != 1) {
                    *(int*)p = (int)Rel_unk(p);
                }
                p += 0x48;
            }
        }
    }
    // codegen: relocates the tree and its entries (the entries in locals of this inline: their registers), one level
    // under the constructor; names invented
    void Reloc_unk() {
        u32_unk n;
        char* p;
        ChunkFile_unk::Chunk* c;
        if (m20 != 0) {
            ColliTreeRoot_unk* root = m20;
            if (root != 0) {
                if (m30) {
                    SwapRoot_unk(root);
                }
                if (root->mTop != 0) {
                    root->mTop = (int)RelTo_unk(&root->mTop, root->mTop);
                    fn_80440360((ColliTreeNode_unk*)root->mTop);
                }
            }
            c = mFile.FindChunk(0x203, 0);
            if (c != 0) {
                p = (char*)c->mData;
                m24 = p;
                n = c->mSize / 0x48;
                m28 = n;
                if (p != 0) {
                    if (m30) {
                        fn_80440280(p, n);
                    }
                    for (u32_unk k = 0; k < n; k++) {
                        if (*(u32_unk*)p != 1) {
                            *(int*)p = (int)Rel_unk(p);
                        }
                        p += 0x48;
                    }
                }
            }
            c = mFile.FindChunk(0x204, 0);
            if (c != 0) {
                Swap204_unk((char*)c->mData, c->mSize >> 5);
            }
        }
    }
    void Reloc1_unk() { Reloc_unk(); }
    ChunkFile_unk mFile;
    ColliTreeRoot_unk* m20; // the collision tree
    void* m24;              // inferred: chunk 0x203 (0x48-byte entries)
    u32_unk m28;            // inferred: number of entries of m24
    int m2C;                // inferred: the offsets are already in the native byte order
    int m30;                // inferred: the file is byte swapped
};

ColliTreeData_unk::ColliTreeData_unk(void* data) : mFile(data, *(const u32_unk*)sTreeMagic) {
    m20 = 0;
    m24 = 0;
    m28 = 0;
    m2C = ((u32_unk*)mFile.mData)[3] & 4;
    m30 = mFile.IsSwapped();
    if (m2C == 0 && m30 != 0) {
        fn_8043FEE8();
    }
    ChunkFile_unk::Chunk* c = mFile.FindChunk(0x200, 0);
    if (c != 0) {
        m20 = (ColliTreeRoot_unk*)c->mData;
    }
    Reloc1_unk();
}

ColliTreeData_unk::~ColliTreeData_unk() {}

// codegen: called with bl by the constructor (noinline)
__declspec(noinline) void ColliTreeData_unk::fn_8043FEE8() {
    ChunkFile_unk::Chunk* c = mFile.m10->mChunks;
    u32_unk count = mFile.GetChunkCount();
    for (u32_unk i = 0; i < count; i++, c++) {
        switch (c->mType) {
        case 0x201:
            fn_80440184((ColliTreeNode_unk*)c->mData);
            break;
        case 0x200:
            SwapRoot_unk((ColliTreeRoot_unk*)c->mData);
            break;
        case 0x203:
            fn_80440280(c->mData, c->mSize / 0x48);
            break;
        case 0x204:
            SwapEntriesRef_unk(c->mData, c->mSize >> 5);
            break;
        }
    }
}

void ColliTreeData_unk::fn_80440184(ColliTreeNode_unk* node) {
    PutU32_unk(&node->mCount, node->mCount);
    for (int k = 0; k < 3; k++) {
        SwapF32p_unk(node->m04[k]);
        SwapF32p_unk(node->m10[k]);
    }
    if (m2C) {
        for (int k = 0; k < sizeof(node->mChildren) / sizeof(node->mChildren[0]); k++) {
            PutU32_unk((u32_unk*)&node->mChildren[k], node->mChildren[k]);
        }
        PutU32_unk((u32_unk*)&node->m3C, node->m3C);
    }
}

void ColliTreeData_unk::fn_80440280(void* data, u32_unk count) {
    ColliTreeEntry_unk* e = (ColliTreeEntry_unk*)data;
    for (u32_unk i = 0; i < count; i++) {
        SwapU32x_unk(&e->m00);
        SwapU32x_unk(&e->m04);
        for (int k = 0; k < 3; k++) {
            SwapF32p_unk(e->m08[k]);
            SwapF32p_unk(e->m14[k]);
            SwapF32p_unk(e->m20[k]);
            SwapF32p_unk(e->m2C[k]);
            SwapF32p_unk(e->m38[k]);
        }
        SwapF32p_unk(e->m44);
        e++;
    }
}

// inferred: inline (the original expands the recursion once in itself and in the constructor)
inline void ColliTreeData_unk::fn_80440360(ColliTreeNode_unk* node) {
    if (node == 0) {
        return;
    }
    if (m30) {
        fn_80440184(node);
    }
    for (int i = 0; i < 8; i++) {
        if (node->mChildren[i] != 0) {
            node->mChildren[i] = (int)RelTo_unk(&node->mChildren[i], node->mChildren[i]);
            fn_80440360((ColliTreeNode_unk*)node->mChildren[i]);
        }
    }
    if (node->m3C != 0) {
        node->m3C = (int)RelTo_unk(&node->m3C, node->m3C);
        u32_unk n = node->mCount;
        fn_8044058C((int*)node->m3C, n);
    }
}

void ColliTreeData_unk::fn_8044058C(int* list, u32_unk count) {
    if (list != 0) {
        for (u32_unk k = 0; k < count; k++) {
            if (m30) {
                PutU32_unk((u32_unk*)&list[k], list[k]);
            }
            list[k] = (int)Rel_unk(&list[k]);
        }
    }
}

// inferred: the __sinit of the file only sets the guards of the ids of the MSL numeric facets (weak static
// members, std/locale_facets_unk.h; same guards as atn/EffectManager)
namespace std {
template locale::id num_put<char>::id;
template locale::id numpunct<char>::id;
} // namespace std
