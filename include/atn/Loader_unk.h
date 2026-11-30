#ifndef ATN_LOADER_UNK_H
#define ATN_LOADER_UNK_H

#include "atn/ChunkHeader.h"
#include <boost/function.hpp>

// inferred: 4-byte helper built on the stack by the atn::Load* vf0C functions (LoadMotion,
// LoadTexture, LoadScene, LoadModel); names unknown. fn_804714B0 reads the chunks of `data` and
// passes each one to `callback` with `user` (the callback type is in the DOL, see ChunkHeader.h).
typedef boost::function<void(void*, const atn::ChunkHeader*, void*)> LoaderCallback_unk;
struct Loader_unk {
    void fn_804714A4();
    void fn_804714B0(void*, void*, LoaderCallback_unk, void*);
    int m00;
};

#endif
