#ifndef ATN_LH_TEXTURE_H
#define ATN_LH_TEXTURE_H

#include "atn/GXDecl.h"
#include "atn/LoadHandle.h"

// inferred: a loaded .texture file (LH binary file with a single 'text' chunk), seen from the start of
// the file: the file header, the header of the chunk, then the fields of the chunk; mName/mImage are
// offsets of the file turned into pointers by fn_804714B0
struct TexHeader_unk {
    unsigned char m00[0x20];
    int mFormat;       // 0x20: GXTexFmt
    int mWidth;        // 0x24
    int mHeight;       // 0x28
    int m2C;           // 0x2C: inferred: number of levels (1: no mipmaps), fn_80478198
    const char* mName; // 0x30: inferred: name (always empty)
    void* mImage;      // 0x34
};

namespace atn {

// inferred from __vt__Q23atn10LH_Texture (0x8078FFB0); no destructor declared (weak copy
// 0x800D57B0)
class LH_Texture : public LoadHandle {
public:
    virtual void vf0C(const char* path); // 0x804781B8

    void fn_80478158(GXTexObj* obj, int wrapS, int wrapT); // inferred: initialises a GX texture
    int fn_80478198();                                     // inferred: field 0x2C of the header
};

} // namespace atn

#endif
