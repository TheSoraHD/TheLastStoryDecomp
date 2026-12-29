#ifndef ATN_FONT_UNK_H
#define ATN_FONT_UNK_H

#include "std/string.h"
#include "atn/LH_Binary.h"
#include "atn/Texture_unk.h"
#include "math/Vec.h"

namespace atn {

// inferred: one glyph of a font table ("gly" file, 0xE bytes): character code and three
// signed widths in 1/32767 units (left bearing, width, right bearing?)
struct FontGlyph_unk {
    unsigned short mCode; // 0x00
    short m02; // u
    short m04; // v
    short m06; // width in the texture
    short m08;
    short m0A;
    short m0C;
};

// inferred: header of a "gly" file (glyphs follow at 0xA)
struct FontGlyphHeader_unk {
    unsigned short mCount; // 0x00
    unsigned short m02;
    short m04;
    short m06;
    short m08;
};

// inferred: glyph table of one font texture (0x1C bytes; constructor 0x8006CA14, destructor
// 0x8006CA20)
class FontInfo_unk {
public:
    FontInfo_unk() { mGlyphs = 0; }
    ~FontInfo_unk() {
        if (mGlyphs != 0) {
            delete[] mGlyphs;
        }
    }

    unsigned short mFirst;  // 0x00: code of the first glyph
    unsigned short mLast;   // 0x02: code of the last glyph
    float m04;
    float m08;
    float m0C;
    unsigned short mCount;  // 0x10
    float m14;
    FontGlyph_unk* mGlyphs; // 0x18
};

// inferred: result of the glyph search fn_8006D680
struct FontGlyphRef_unk {
    int mSize;  // 0x00: index of the size (third index of the tables)
    int mGlyph; // 0x04
    int mStyle; // 0x08
    int mFont;  // 0x0C
};

// inferred: vertex of the text drawing fn_8006D7B0 (0x20 bytes, 4 per character)
// inferred: texture coordinates and corner of a text vertex (copied with two paired singles in
// fn_8006D7B0, like Quaternion_unk); name invented
struct FontUV_unk {
    FontUV_unk() {}
    FontUV_unk(float u_, float v_, float s_, float t_) : u(u_), v(v_), s(s_), t(t_) {}
    FontUV_unk(const FontUV_unk& o) {
        __Vec4Copy(&u, &o.u);
    }
    FontUV_unk& operator=(const FontUV_unk& o) {
        __Vec4Copy(&u, &o.u);
        return *this;
    }
    float u, v; // 0x00
    float s, t; // 0x08: the corner (0/1, 0/1)
};

struct FontVertex_unk {
    Vector3 mPos;          // 0x00
    unsigned int mColor;   // 0x0C
    FontUV_unk mUV;        // 0x10
};

// inferred: entry of "cp932_unicode.tbl"
struct FontCodePair_unk {
    unsigned short mSjis;
    unsigned short mUnicode;
};

// inferred: font manager (0x34AA4 bytes), single instance lbl_8087EEC8 created by fn_8006C7FC.
// The real class name is unknown.
class Font_unk {
public:
    Font_unk(); // 0x8006C8F8
    ~Font_unk(); // inferred: inline, defined in atn/Font_unk.cpp behind the constructor (order of the weak copies)
    int fn_8006F2F0(wchar_t*, const char*, unsigned int);
    int fn_8006F548(std::basic_string<wchar_t>& dst, const char* src); // inferred: SJIS to std::wstring
    int fn_8006F420(char*, const wchar_t*, unsigned int);
    int fn_8006F5E8(std::string&, const wchar_t*);
    int fn_8006CABC(const std::string&);
    void fn_8006D0C8(int);
    int fn_8006D3F8();
    int fn_8006D54C(int, int, int, const FontGlyphHeader_unk*, int);
    int fn_8006D680(unsigned int, float, int, FontGlyphRef_unk*);
    void fn_8006D7B0(void*, float, float, float, float, const wchar_t*, int, unsigned int, int, float, unsigned int, float, float);
    int fn_8006F684(const void*, unsigned int);

    Texture_unk mTextures[7][2][4];  // 0x0000: [font][style][size]
    FontInfo_unk mInfos[7][2][4];    // 0x0A80
    LH_Binary mBinaries[7][2][4];    // 0x10A0
    FontVertex_unk mVertices[0x40][4]; // 0x1260: quads waiting to be drawn
    unsigned short m3260[0x80][0x100];   // 0x3260: SJIS -> unicode ([lead byte - 0x80][trail byte])
    unsigned short m13260[0x100][0x100]; // 0x13260: unicode -> SJIS ([high byte][low byte])
    LH_Binary mTable;                // 0x33260: "cp932_unicode.tbl"
    float m33268[3][4];              // 0x33268
    int m33298;                      // 0x33298: codegen: request to reload the fonts of font 1
    int m3329C;                      // 0x3329C: codegen: reload in progress
    int m332A0;
    unsigned char m332A4[0x1800];
};

} // namespace atn

extern "C" atn::Font_unk* lbl_8087EEC8;
// inferred: width of a text
extern "C" float fn_8006EF48(atn::Font_unk* font, float size, const wchar_t* text, int proportional, int kind, float spacing);

// inferred: width of one character
extern "C" float fn_8006F17C(atn::Font_unk* font, unsigned int c, int proportional, float size, int kind);
extern "C" void fn_8006C7FC(); // inferred: creates the font manager
extern "C" void fn_8006C858(); // inferred: destroys the font manager

#endif
