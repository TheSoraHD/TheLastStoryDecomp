#ifndef SDK_GXSTRUCT_H
#define SDK_GXSTRUCT_H

// GXRenderModeObj of the RVL SDK (revolution/gx/GXStruct.h), for the game include path
struct GXRenderModeObj {
    int viTVmode;                         // 0x00
    unsigned short fbWidth;               // 0x04
    unsigned short efbHeight;             // 0x06
    unsigned short xfbHeight;             // 0x08
    unsigned short viXOrigin;             // 0x0A
    unsigned short viYOrigin;             // 0x0C
    unsigned short viWidth;               // 0x0E
    unsigned short viHeight;              // 0x10
    int xFBmode;                          // 0x14
    unsigned char field_rendering;        // 0x18
    unsigned char aa;                     // 0x19
    unsigned char sample_pattern[12][2];  // 0x1A
    unsigned char vfilter[7];             // 0x32
};

#endif
