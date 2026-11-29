#ifndef SDK_OSFONT_H
#define SDK_OSFONT_H

// OS font of the RVL SDK (layout as in libs/RVL_SDK/include/revolution/os/OSFont.h)
struct OSFontHeader {
    unsigned short type;          // 0x0
    unsigned short firstChar;     // 0x2
    unsigned short lastChar;      // 0x4
    unsigned short invalidChar;   // 0x6
    unsigned short ascent;        // 0x8
    unsigned short descent;       // 0xA
    unsigned short width;         // 0xC
    unsigned short leading;       // 0xE
    unsigned short cellWidth;     // 0x10
    unsigned short cellHeight;    // 0x12
    unsigned long sheetSize;      // 0x14
    unsigned short sheetFormat;   // 0x18
    unsigned short sheetNumCol;   // 0x1A
    unsigned short sheetNumRow;   // 0x1C
    unsigned short sheetWidth;    // 0x1E
    unsigned short sheetHeight;   // 0x20
    unsigned short widthTableOfs; // 0x22
    unsigned long sheetImageOfs;  // 0x24
    unsigned long sheetFullSize;  // 0x28
    unsigned char c0;             // 0x2C
    unsigned char c1;             // 0x2D
    unsigned char c2;             // 0x2E
    unsigned char c3;             // 0x2F
};

#endif
