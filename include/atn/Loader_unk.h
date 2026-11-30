#ifndef ATN_LOADER_UNK_H
#define ATN_LOADER_UNK_H

#include "atn/ChunkHeader.h"
#include <boost/function.hpp>

// inferred: 4-byte helper built on the stack by the atn::Load* vf0C functions (LoadMotion,
// LoadTexture, LoadScene, LoadModel); names unknown. fn_804714B0 reads the chunks of `data` and
// passes each one to `callback` with `user` (the callback type is in the DOL, see ChunkHeader.h).
typedef boost::function<void(void*, const atn::ChunkHeader*, void*)> LoaderCallback_unk;
// inferred: the chunks of an LH binary file (views of the file format in atn/LH_Binary.cpp)
struct BinChunk_unk;
struct BinAnmNode_unk;
struct BinScene_unk;
struct BinLocs_unk;
struct BinOcct_unk;
struct BinModel_unk;
struct BinMtrx_unk;
struct BinMesh_unk;
struct BinData_unk;
struct BinMaterial_unk;
struct Loader_unk {
    void fn_804707D4(const BinChunk_unk*, BinAnmNode_unk*);
    void fn_804708AC(const BinChunk_unk*, BinScene_unk*);
    void fn_80470A54(const BinChunk_unk*, BinLocs_unk*);
    void fn_80470C20(const BinChunk_unk*, BinOcct_unk*);
    void fn_80470CC0(const BinChunk_unk*, BinModel_unk*);
    void fn_80470FA4(const BinChunk_unk*, BinMtrx_unk*);
    void fn_80471078(const BinChunk_unk*, BinMesh_unk*);
    void fn_804711B0(const BinChunk_unk*, BinData_unk*);
    void fn_8047123C(const BinChunk_unk*, BinMaterial_unk*);
    void* fn_804716B8(const BinChunk_unk*, void*);
    void fn_804714A4();
    void fn_804714B0(void*, void*, LoaderCallback_unk, void*);
    int m00;
};

#endif
