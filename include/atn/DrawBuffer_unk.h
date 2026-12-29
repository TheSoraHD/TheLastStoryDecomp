#ifndef ATN_DRAWBUFFER_UNK_H
#define ATN_DRAWBUFFER_UNK_H

#include "atn/Memory.h"

namespace atn {

// inferred: buffer of the draw commands (DrawHelper) and of the draw queue (RenderManager). Both units of the
// original read the same two "" (0x8087D728 and 0x8087D72C, weak, in the .sdata of atn/DrawHelper): the literals
// of one inline. Name invented.
inline unsigned char* NewDrawBuffer_unk(int size) {
    return new ((MemoryTag)6, "", "", 0) unsigned char[size];
}

} // namespace atn

#endif
