#ifndef SDK_CX_H
#define SDK_CX_H

// CX (decompression) structures of the RVL SDK used by the game (layouts as in
// libs/RVL_SDK/include/revolution/cx/CXStreamingUncompression.h)
struct CXUncompContextLZ {
    unsigned char* destp;    // 0x00
    long destCount;          // 0x04
    long forceDestCount;     // 0x08
    long length;             // 0x0C
    unsigned char lengthFlg; // 0x10
    unsigned char flags;     // 0x11
    unsigned char flagIndex; // 0x12
    unsigned char headerSize; // 0x13
    unsigned char exFormat;  // 0x14
};

extern "C" void CXUncompressAny(const void*, void*);
extern "C" void CXInitUncompContextLZ(CXUncompContextLZ*, void*);
extern "C" long CXReadUncompLZ(CXUncompContextLZ*, const void*, unsigned long);

#endif
