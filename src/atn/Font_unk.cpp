#include "atn/Font_unk.h"
#include "atn/Texture_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/LoadManager.h"
#include "atn/Memory.h"
#include "game/GimmickCommon.h"
// string_members.h: this file has the weak copy of the wchar_t range replace (its error messages
// are in the string pool); NONMATCHING 86% like the char one (see std/string.h)
#include "std/string_members.h"
#include "atn/DebugMessages_unk.h"

// inferred: font manager (file name unknown). Loads the font textures and their glyph tables
// ("gly" files) and the SJIS/unicode conversion table, measures and draws text.

extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" int fn_8006BA30();                                        // inferred: nonzero outside Japan
extern "C" int fn_8006AA20(const char* path);                        // inferred: the file exists
extern "C" void fn_8006AD24(std::string& path, const std::string& ext); // inferred: adds an extension

using namespace atn;

atn::Font_unk* lbl_8087EEC8;
const char* lbl_8087D730 = "cp932_unicode.tbl";


// inferred: texture name of a font
extern "C" void fn_8006C6A0(char* buf, int font, int style, int size, int town) {
    if (font == 1) {
        if (fn_8006BA30() == 0) {
            if (style == 0) {
                sprintf(buf, "font_%02d_%02d%s_jp.texture", font + 1, size + 1, town ? "_town" : "");
            } else {
                sprintf(buf, "font_%02d_%02d_s_jp.texture", font + 1, size + 1);
            }
        } else {
            if (style == 0) {
                sprintf(buf, "font_%02d_%02d%s_en.texture", font + 1, size + 1, town ? "_town" : "");
            } else {
                sprintf(buf, "font_%02d_%02d_s_en.texture", font + 1, size + 1);
            }
        }
    } else {
        if (style == 0) {
            sprintf(buf, "font_%02d_%02d%s.texture", font + 1, size + 1, town ? "_town" : "");
        } else {
            sprintf(buf, "font_%02d_%02d_s.texture", font + 1, size + 1);
        }
    }
}

// inferred: creates the font manager
extern "C" void fn_8006C7FC() {
    if (lbl_8087EEC8 == 0) {
        lbl_8087EEC8 = new ((MemoryTag)6, "", "", 0) Font_unk;
    }
}

// inferred: destroys the font manager
extern "C" void fn_8006C858() {
    if (lbl_8087EEC8 != 0) {
        delete lbl_8087EEC8;
        lbl_8087EEC8 = 0;
    }
}

namespace atn {

Font_unk::Font_unk() {
    m33298 = 0;
    m3329C = 0;
    m332A0 = 0;
    m33268[0][1] = m33268[0][2] = m33268[0][3] = m33268[1][0] = m33268[1][2] = m33268[1][3] = m33268[2][0] =
        m33268[2][1] = m33268[2][3] = 0.0f;
    m33268[0][0] = m33268[1][1] = m33268[2][2] = 1.0f;
    // asserts of the release build: without them the constructor is inlined into fn_8006C7FC
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    memset(m3260, 0, sizeof(m3260));
    memset(m13260, 0, sizeof(m13260));
}

inline Font_unk::~Font_unk() {}

} // namespace atn

// inferred: loads the conversion table of `dir` (inlined in fn_8006CABC); name invented
static inline void LoadTable_unk(Font_unk* self, const std::string& dir) {
    std::string tbl = dir + "/";
    tbl += lbl_8087D730;
    LH_Binary bin;
    bin.fn_80473FCC(tbl.c_str());
    self->fn_8006F684(bin.fn_80470580(), bin.fn_8047059C());
}

// inferred: loads the font textures and glyph tables of `dir` and the conversion table
int Font_unk::fn_8006CABC(const std::string& dir) {
    std::string path;
    for (int style = 0; style < 2; style++) {
        for (int font = 0; font < 7; font++) {
            for (int size = 0; size < 4; size++) {
                char name[64];
                fn_8006C6A0(name, font, style, size, 0);
                path = dir + "/" + name;
                if (lbl_8087F518 != 0 && lbl_8087F518->fn_8046D184() == 0) {
                    path = "data/texture/";
                    path += name;
                }
                if (!fn_8006AA20(path.c_str())) {
                    break; // the sizes after a missing one are not loaded
                }
                this->mTextures[font][style][size].fn_800D594C(path.c_str());
                if (lbl_8087F518 != 0 && lbl_8087F518->fn_8046D184() == 0) {
                    path = dir + "/" + name;
                }
                fn_8006AD24(path, std::string("gly"));
                LH_Binary bin;
                bin.fn_80473FCC(path.c_str());
                fn_8006D54C(font, style, size, (const FontGlyphHeader_unk*)bin.fn_80470580(), bin.fn_8047059C());
            }
        }
    }
    LoadTable_unk(this, dir);
    return 1;
}

// inferred: starts reloading the textures and glyph tables of font 1 (sizes 1-3)
void Font_unk::fn_8006D0C8(int town) {
    if (this->m33298 == 0) {
        return;
    }
    this->m3329C = 1;
    this->m33298 = 0;
    std::string path;
    for (int style = 0; style < 2; style++) {
        for (int size = 1; size < 4; size++) {
            char name[64];
            this->mTextures[1][style][size].fn_800D58A4();
            if (this->mInfos[1][style][size].mGlyphs != 0) {
                delete[] this->mInfos[1][style][size].mGlyphs;
            }
            this->mInfos[1][style][size].mGlyphs = 0;
            fn_8006C6A0(name, 1, style, size, 0);
            path = "data/texture/";
            path += name;
            if (!fn_8006AA20(path.c_str())) {
                break;
            }
            this->mTextures[1][style][size].fn_800D5908(path.c_str());
            path = "font/";
            path += name;
            fn_8006AD24(path, std::string("gly"));
            this->mBinaries[1][style][size].vf0C(path.c_str());
        }
    }
}

// inferred: finishes the reload started by fn_8006D0C8; returns 1 while loading
int Font_unk::fn_8006D3F8() {
    if (this->m3329C == 0) {
        return 0;
    }
    for (int style = 0; style < 2; style++) {
        for (int size = 1; size < 4; size++) {
            if (this->mTextures[1][style][size].fn_800D59B8()) {
                return 1;
            }
            if (this->mBinaries[1][style][size].fn_80473F50()) {
                return 1;
            }
        }
    }
    for (int style = 0; style < 2; style++) {
        for (int size = 1; size < 4; size++) {
            if (this->mInfos[1][style][size].mGlyphs == 0 && this->mBinaries[1][style][size].fn_80470580() != 0) {
                fn_8006D54C(1, style, size, (const FontGlyphHeader_unk*)this->mBinaries[1][style][size].fn_80470580(),
                            this->mBinaries[1][style][size].fn_8047059C());
                this->mBinaries[1][style][size].fn_80473F88();
            }
        }
    }
    this->m3329C = 0;
    return 0;
}

// inferred: reads a glyph table
int Font_unk::fn_8006D54C(int font, int style, int size, const FontGlyphHeader_unk* h, int dataSize) {
    FontInfo_unk& info = this->mInfos[font][style][size];
    info.mCount = h->mCount;
    info.m04 = h->m02;
    info.m08 = h->m04 / 32767.0f;
    info.m0C = h->m06 / 32767.0f;
    info.m14 = h->m08 / 32767.0f;
    int count = info.mCount;
    FontGlyph_unk* glyphs = new ((MemoryTag)6, "", "", 0) FontGlyph_unk[count];
    info.mGlyphs = glyphs;
    const void* src = h + 1;
    int bytes = info.mCount * sizeof(FontGlyph_unk);
    memcpy(info.mGlyphs, src, bytes);
    info.mFirst = info.mGlyphs[0].mCode;
    int last = info.mCount - 1;
    info.mLast = info.mGlyphs[last].mCode;
    return 1;
}

// inferred: finds the glyph of `code`
int Font_unk::fn_8006D680(unsigned int code, float size, int font, FontGlyphRef_unk* ref) {
    int found = 0;
    int style = 0;
    if (size <= 15.001f) {
        style = 1;
    }
    ref->mFont = font;
    for (; style >= 0; style--) {
        for (unsigned int i = 0; i < 4; i++) {
            if (i >= 1) {
                ref->mFont = 1;
            }
            FontInfo_unk& info = this->mInfos[ref->mFont][style][i];
            FontGlyph_unk* glyphs = info.mGlyphs;
            if (glyphs == 0) {
                break;
            }
            if (code <= info.mLast && info.mCount != 0) {
                int lo = 0;
                int hi = info.mCount;
                while (lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    unsigned int c = glyphs[mid].mCode;
                    if (code == c) {
                        ref->mSize = i;
                        found = 1;
                        ref->mGlyph = mid;
                        ref->mStyle = style;
                        break;
                    }
                    if (c < code) {
                        lo = mid + 1;
                    }
                    if (c >= code) {
                        hi = mid - 1;
                    }
                }
                if (found) {
                    break;
                }
            }
        }
        if (found) {
            break;
        }
    }
    return found;
}

// inferred: extra spacing of a glyph, always 0.0f; the original keeps the multiply by it (hoisted
// out of the loop in fn_8006EF48), so the 0.0f is not a literal of the expression
static inline float Kerning_unk() {
    float k = 0.0f;
    return k;
}

// inferred: text drawing with GX (0x1798 bytes)

union FontWGPipe_unk {
    float f;
    unsigned int u;
};
#define FONT_GX_FIFO (*(volatile FontWGPipe_unk*)0xCC008000)

// inferred: the GX vertex writes of the SDK (as in atn/DrawHelper.cpp): the arguments are read
// right to left
static inline void GXPosition2f32(float x, float y) {
    FONT_GX_FIFO.f = x;
    FONT_GX_FIFO.f = y;
}
static inline void GXPosition3f32(float x, float y, float z) {
    FONT_GX_FIFO.f = x;
    FONT_GX_FIFO.f = y;
    FONT_GX_FIFO.f = z;
}
static inline void GXColor1u32(unsigned int c) {
    FONT_GX_FIFO.u = c;
}
static inline void GXTexCoord2f32(float s, float t) {
    FONT_GX_FIFO.f = s;
    FONT_GX_FIFO.f = t;
}

namespace atn {
struct GraphicsDevice_unk;
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device
extern "C" void GXBegin(int type, int fmt, unsigned short n);
extern "C" double floor(double x);

// inferred: writes a vertex to the FIFO (names invented)
static inline void SendVertex3_unk(const FontVertex_unk& v) {
    GXPosition3f32(v.mPos.x, v.mPos.y, v.mPos.z);
    GXColor1u32((v.mColor << 8) | (v.mColor >> 24));
    GXTexCoord2f32(v.mUV.u, v.mUV.v);
}
static inline void SendVertex2_unk(const FontVertex_unk& v) {
    GXPosition2f32(v.mPos.x, v.mPos.y);
    GXColor1u32((v.mColor << 8) | (v.mColor >> 24));
    GXTexCoord2f32(v.mUV.u, v.mUV.v);
}

// inferred: draws the pending quads (written out at every use in the original: no calls)
#define FONT_FLUSH(tex)                                                                                       \
    if ((flags & 4) == 4) {                                                                                   \
        lbl_8087EEE0->fn_800763C0(0, tex);                                                                    \
        GXBegin(0x80, 0, count * 4);                                                                          \
        for (int fi = 0; fi < count; fi++) {                                                                  \
            for (int fj = 0; fj < 4; fj++) {                                                                  \
                SendVertex3_unk(this->mVertices[fi][fj]);                                                     \
            }                                                                                                 \
        }                                                                                                     \
    } else {                                                                                                  \
        lbl_8087EEE0->fn_800763C0(0, tex);                                                                    \
        GXBegin(0x80, 0, count * 4);                                                                          \
        for (int fi = 0; fi < count; fi++) {                                                                  \
            for (int fj = 0; fj < 4; fj++) {                                                                  \
                SendVertex2_unk(this->mVertices[fi][fj]);                                                     \
            }                                                                                                 \
        }                                                                                                     \
    }

// inferred: glyph metric (fraction of the size in 1/32767); the original keeps the value in a named local (names invented)
static inline float GlyphFrac_unk(short v) {
    float f = v / 32767.0f;
    return f;
}

// inferred: position of a corner in the text matrix
static inline Vector3 TextPos_unk(const Mtx m, const Vector3& v) {
    Vector3 p = v;
    PSMTXMultVec(m, &p, &p);
    return p;
}

// inferred: adds the quad of a character (the four corners first, then the vertices)
#define FONT_QUAD(l, t, r, b, col)                                                                            \
    {                                                                                                         \
        pos[0] = TextPos_unk(this->m33268, Vector3(l, t, 0.0f));                                              \
        pos[1] = TextPos_unk(this->m33268, Vector3(r, t, 0.0f));                                              \
        pos[2] = TextPos_unk(this->m33268, Vector3(r, b, 0.0f));                                              \
        pos[3] = TextPos_unk(this->m33268, Vector3(l, b, 0.0f));                                              \
        FontVertex_unk& qv0 = this->mVertices[count][0];                                                       \
        FontVertex_unk& qv1 = this->mVertices[count][1];                                                       \
        FontVertex_unk& qv2 = this->mVertices[count][2];                                                       \
        FontVertex_unk& qv3 = this->mVertices[count][3];                                                       \
        qv0.mPos = pos[0];                                                                                  \
        qv0.mColor = col;                                                                                   \
        qv0.mUV = FontUV_unk(u0, v0, 0.0f, 0.0f);                                                           \
        qv1.mPos = pos[1];                                                                                  \
        qv1.mColor = col;                                                                                   \
        qv1.mUV = FontUV_unk(u1, v0, 1.0f, 0.0f);                                                           \
        qv2.mPos = pos[2];                                                                                  \
        qv2.mColor = col;                                                                                   \
        qv2.mUV = FontUV_unk(u1, v1, 1.0f, 1.0f);                                                           \
        qv3.mPos = pos[3];                                                                                  \
        qv3.mColor = col;                                                                                   \
        qv3.mUV = FontUV_unk(u0, v1, 0.0f, 1.0f);                                                           \
        count++;                                                                                              \
    }

// inferred: the second argument is the view (unused; atn/DrawHelper passes it), the text is r5;
// `color` is the color of the text and `shadowColor` the one of the shadow/outline quads (flags 2, 8, 0x10)
void Font_unk::fn_8006D7B0(void* view, float x, float y, float size, float height, const wchar_t* text, int color, unsigned int flags, int font, float spacing, unsigned int shadowColor, float ox, float oy) {
    unsigned int len = wcslen(text);
    int count = 0;
    Texture_unk* curTex = 0;
    Vector3 pos[4];
    bool shadow = (flags & 2) == 2 || (flags & 8) == 8 || (flags & 0x10) == 0x10;
    int passes = shadow ? 2 : 1;
    for (int pass = 0; pass < passes; pass++) {
        float w = 0.0f;
        for (unsigned int i = 0; i < len; i++) {
            unsigned short c = text[i];
            FontGlyphRef_unk ref;
            if (fn_8006D680(c, size, font, &ref)) {
                if ((curTex != &this->mTextures[ref.mFont][ref.mStyle][ref.mSize] && count > 0) || count >= 0x40) {
                    FONT_FLUSH(curTex)
                    count = 0;
                }
                FontInfo_unk& info = this->mInfos[ref.mFont][ref.mStyle][ref.mSize];
                FontGlyph_unk& g = info.mGlyphs[ref.mGlyph];
                float gw2;
                float u1;
                float v1;
                float left;
                float top;
                float right;
                float bottom;
                curTex = &this->mTextures[ref.mFont][ref.mStyle][ref.mSize];
                float a = GlyphFrac_unk(g.m08);
                float gw = GlyphFrac_unk(g.m0A);
                float b = GlyphFrac_unk(g.m0C);
                // inferred: never read; the int to float slots alternate (r1+0x2E8, r1+0x2F0) and two conversions in a row use r1+0x2E8
                // (0x8006DC48, 0x8006DC70): there was one more between them
                float unused = GlyphFrac_unk(g.m0A);
                float u0 = GlyphFrac_unk(g.m02);
                float v0 = GlyphFrac_unk(g.m04);
                float uw = GlyphFrac_unk(g.m06);
                float a2 = 2.0f * a;
                gw2 = 2.0f * gw;
                float b2 = 2.0f * b;
                u1 = u0 + uw;
                v1 = v0 + info.m0C;
                // inferred: after the 2.0f products (.sdata2 has 2.0f before 0.1f)
                float base = floor(info.m14 * height + 0.1f);
                float off;
                if ((flags & 1) == 1) {
                    w += a2 * size;
                    off = 0.0f;
                } else if (c < 0xFF) {
                    off = 0.5f * (0.5f * ((1.0f - gw2) * size));
                } else {
                    off = 0.5f * ((1.0f - gw2) * size);
                }
                unsigned int repeat = 0;
                if (c == 0x2015) {
                    for (unsigned int k = i + 1; k < len; k++) {
                        if (text[k] != c) {
                            break;
                        }
                        gw2 += gw2;
                        repeat++;
                    }
                }
                w -= size * Kerning_unk();
                top = y + base;
                bottom = top + height;
                float pw = off + w;
                left = pw + x;
                right = gw2 * size + left;
                if ((flags & 2) == 2 && pass == 0) {
                    FONT_QUAD(left + ox, top + oy, right + ox, bottom + oy, shadowColor)
                } else if ((flags & 8) == 8 && pass == 0) {
                    for (int k = 0; k < 4; k++) {
                        if (count >= 0x40) {
                            FONT_FLUSH(curTex)
                            count = 0;
                        }
                        float dx = k == 0 ? -ox : (k == 1 ? ox : 0.0f);
                        float dy = k == 2 ? -oy : (k == 3 ? oy : 0.0f);
                        FONT_QUAD(left + dx, top + dy, right + dx, bottom + dy, shadowColor)
                    }
                } else if ((flags & 0x10) == 0x10 && pass == 0) {
                    for (int k = 0; k < 8; k++) {
                        if (count >= 0x40) {
                            FONT_FLUSH(curTex)
                            count = 0;
                        }
                        float dx = k < 3 ? -ox : (k >= 5 ? ox : 0.0f);
                        float dy = (k == 0 || k == 3 || k == 5) ? -oy : ((k == 2 || k == 4 || k == 7) ? oy : 0.0f);
                        FONT_QUAD(left + dx, top + dy, right + dx, bottom + dy, shadowColor)
                    }
                } else {
                    FONT_QUAD(left, top, right, bottom, color)
                }
                if ((flags & 1) == 1) {
                    w += gw2 * size;
                    w += b2 * size;
                } else if (c < 0xFF) {
                    w += 0.5f * size;
                } else {
                    w += size;
                }
                w -= size * Kerning_unk();
                i += repeat;
            } else {
                w += size;
            }
            w += spacing;
        }
    }
    if (curTex != 0 && count > 0) {
        FONT_FLUSH(curTex)
    }
}

// inferred: width of a wide string
extern "C" float fn_8006EF48(Font_unk* self, float size, const wchar_t* text, int proportional, int font, float spacing) {
    float w = 0.0f;
    unsigned int len = wcslen(text);
    if (proportional) {
        for (unsigned int i = 0; i < len; i++) {
            unsigned int c = *text;
            FontGlyphRef_unk ref;
            if (self->fn_8006D680(c, size, font, &ref)) {
                FontGlyph_unk& g = self->mInfos[ref.mFont][ref.mStyle][ref.mSize].mGlyphs[ref.mGlyph];
                float a = 2.0f * (g.m08 / 32767.0f);
                w += size * a;
                float gw = 2.0f * (g.m0A / 32767.0f);
                float bb = 2.0f * (g.m0C / 32767.0f);
                w += size * gw;
                w += size * bb;
            } else if (c <= 0xFF) {
                w += 0.5f * size;
            } else {
                w += size;
            }
            w -= 2.0f * (size * Kerning_unk());
            w += spacing;
            text++;
        }
    } else {
        for (unsigned int i = 0; i < len; i++) {
            if (*text <= 0xFF) {
                w += 0.5f * size;
            } else {
                w += size;
            }
            w += spacing;
            text++;
        }
    }
    return w;
}
// inferred: quotient through an inline with the operands as parameters (gives the registers of the
// first advance of fn_8006F17C; name invented)
static inline float Quot_unk(float a, float b) {
    float r = a / b;
    return r;
}

// inferred: width of one character
extern "C" float fn_8006F17C(Font_unk* self, unsigned int c, int proportional, int font, float size) {
    float w = 0.0f;
    if (proportional) {
        FontGlyphRef_unk ref;
        if (self->fn_8006D680(c, size, font, &ref)) {
            FontGlyph_unk& g = self->mInfos[ref.mFont][ref.mStyle][ref.mSize].mGlyphs[ref.mGlyph];
            float k = 0.0f;
            w += size * (2.0f * Quot_unk(g.m08, 32767.0f));
            w += size * (2.0f * (g.m0A / 32767.0f));
            w += size * (2.0f * (g.m0C / 32767.0f));
            w -= 2.0f * (size * k);
        } else if (c <= 0xFF) {
            w += 0.5f * size;
        } else {
            w += size;
        }
    } else if (c <= 0xFF) {
        w = 0.5f * size;
    } else {
        w = size;
    }
    return w;
}


// inferred: SJIS to wide string; returns the number of characters written with the terminator
int Font_unk::fn_8006F2F0(wchar_t* dst, const char* src, unsigned int size) {
    if (dst == 0 || src == 0) {
        return 0;
    }
    unsigned int n = 0;
    unsigned int len = strlen(src);
    for (unsigned int i = 0; i < len; i++) {
        wchar_t c;
        const char* s = &src[i];
        if ((unsigned char)src[i] >= 0x80) {
            c = (unsigned char)s[1];
            c |= (unsigned char)s[0] << 8;
            wchar_t hi = ((c >> 8) & 0xFF) - 0x80;
            unsigned char lo = c;
            i++;
            dst[n++] = this->m3260[hi][lo];
        } else {
            dst[n++] = s[0];
        }
        if (n >= size - 1) {
            if (i < len - 1) {
                char buf[256];
                sprintf(buf, "[ConvertUnicode] dest wstring over %s\n", src);
                lbl_8087EEB8->fn_800697D8(buf);
            }
            break;
        }
    }
    dst[n] = 0;
    return n + 1;
}

// inferred: wide string to SJIS; returns the number of bytes written with the terminator
int Font_unk::fn_8006F420(char* dst, const wchar_t* src, unsigned int size) {
    if (src == 0 || dst == 0) {
        return 0;
    }
    unsigned int n = 0;
    unsigned int len = wcslen(src);
    for (unsigned int i = 0; i < len; i++) {
        wchar_t c = *src;
        if (c <= 0x7F) {
            dst[n++] = c;
        } else {
            if (n >= size - 2) {
                break;
            }
            unsigned char hi = c >> 8;
            unsigned char lo = c;
            dst[n++] = (this->m13260[hi][lo] >> 8) & 0xFF;
            dst[n++] = this->m13260[hi][lo] & 0xFF;
        }
        if (n >= size - 1) {
            if (i < len - 1) {
                char buf[256];
                dst[n] = 0;
                sprintf(buf, "[ConvertSjis] dest string over %s\n", dst);
                lbl_8087EEB8->fn_800697D8(buf);
            }
            break;
        }
        src++;
    }
    dst[n] = 0;
    return n + 1;
}

// inferred: SJIS to std::wstring
int Font_unk::fn_8006F548(std::basic_string<wchar_t>& dst, const char* src) {
    wchar_t buf[256];
    int n = fn_8006F2F0(buf, src, 256);
    dst = buf;
    return n;
}

// inferred: wide string to std::string
int Font_unk::fn_8006F5E8(std::string& dst, const wchar_t* src) {
    char buf[256];
    int n = fn_8006F420(buf, src, 256);
    dst = buf;
    return n;
}

// inferred: reads "cp932_unicode.tbl" (pairs of SJIS and unicode codes, ended by 0xFFFF)
// inferred: the two tables are filled in a loop of two passes: MWCC unrolls it and leaves the dead tests and stores of the
// original after the first store (sthx; b; blt; sth; b; sthx; b, 0x8006F6F0-0x8006F708)
int Font_unk::fn_8006F684(const void* data, unsigned int dataSize) {
    unsigned int uni;
    int hi;
    unsigned short ulo;
    if (data == 0) {
        return 0;
    }
    const unsigned char* d = (const unsigned char*)data;
    for (int i = 0; i < dataSize; i += 4) {
        unsigned short sjis = *(const unsigned short*)&d[i];
        if (sjis == 0xFFFF) {
            break;
        }
        uni = *(const unsigned short*)&d[i + 2];
        hi = (sjis >> 8) & 0xFF;
        unsigned short uhi = (uni >> 8) & 0xFF;
        ulo = uni & 0xFF;
        for (int k = 0; k < 2; k++) {
            if (k == 0) {
                this->m13260[uhi][ulo] = sjis;
            } else if (hi >= 0x80) {
                this->m3260[(unsigned short)(hi - 0x80)][sjis & 0xFF] = uni;
            }
        }
    }
    return 1;
}
