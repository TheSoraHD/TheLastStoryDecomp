#include "atn/GraphicsDevice.h"
#include "atn/Texture_unk.h"
#include "std/vector.h"
#include "atn/RenderManager.h"
#include "atn/IRender.h"
#include "atn/TextureComposite.h"
#include "atn/PostFxManager.h"

// inferred: GX/OS functions not in atn/GXDecl.h (enums as int)
extern "C" {
int GXGetTexObjFmt(const GXTexObj* obj);
unsigned int GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format, unsigned char mipmap,
                                unsigned char maxLod);
void GXInvalidateTexAll();
void GXFlush();
void GXSetTevKColor(int id, GXColor color);
void GXSetTevKColorSel(int stage, int sel);
void GXSetTevKAlphaSel(int stage, int sel);
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha);
void GXSetTevSwapMode(int stage, int rasSel, int texSel);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void DCInvalidateRange(void* addr, unsigned int size);
void DCFlushRange(void* addr, unsigned int size);
}

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
extern "C" void fn_800C0FBC(void* image, int format, int width, int height); // inferred: untiles an image
extern "C" void fn_8006945C(const unsigned char* src, int width, int height, unsigned char* dst); // inferred: DXT1
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void GXDrawDone();


// inferred: reverses the four 2-bit indices of a byte (name invented)
inline unsigned char SwapIdx_unk(const unsigned char& b) {
    return ((b << 6) & 0xC0) | ((b << 2) & 0x30) | ((b >> 2) & 0xC) | ((b >> 6) & 3);
}
// inferred: one block of 4x4 pixels: two 565 colours and 16 indices of 2 bits (name invented)
struct Dxt1Block_unk {
    unsigned char mColors[4];
    unsigned char mIndices[4];
};
// inferred: one DXT1 block to the GX CMPR order: colours byte-swapped, indices reversed (name
// invented)
inline void CmprBlock_unk(unsigned char* dst, int d, const unsigned char* src, int s) {
    dst[d + 1] = src[s + 0];
    dst[d + 0] = src[s + 1];
    dst[d + 3] = src[s + 2];
    dst[d + 2] = src[s + 3];
    dst[d + 4] = SwapIdx_unk(src[s + 4]);
    dst[d + 5] = SwapIdx_unk(src[s + 5]);
    dst[d + 6] = SwapIdx_unk(src[s + 6]);
    dst[d + 7] = SwapIdx_unk(src[s + 7]);
}

// inferred: converts a DXT1 image (rows of 4x4 blocks) to GX CMPR (2x2 blocks per tile when the
// image is wider than two blocks)
extern "C" void fn_800D6BE0(unsigned char* dst, const unsigned char* src, int width, int height) {
    int bw = width / 4;
    int bh = height / 4;
    if (bw <= 2) {
        for (int y = 0; y < bh; y++) {
            int i = y * bw;
            for (int x = 0; x < bw; x++) {
                CmprBlock_unk(dst, i * 8, src, i * 8);
                i++;
            }
        }
    } else {
        int half = bw / 2;
        // inferred: block counter in a struct of one field: the original gives it r7, before the terms of the
        // destination (r8 and r9, 0x800D6CF8); a plain local goes in r29 or r30
        struct {
            int i;
        } block;
        for (int y = 0; y < bh; y++) {
            block.i = (unsigned int)y * bw;
            for (int x = 0; x < bw; x++) {
                int dx = y % 2 * 2;
                dx += x / 2 * 4 % bw;
                dx += x % 2;
                int dy = y / 2 * 2 + x / half % 2;
                CmprBlock_unk(dst, (dx + dy * bw) * 8, src, block.i * sizeof(Dxt1Block_unk));
                block.i++;
            }
        }
    }
}

// inferred: converts an ARGB8 image to GX CMPR in `dst` through two temporary buffers of the post effects
// allocator (RGBA8 copy, then DXT1). `src` is not const: the four bytes are read before the first store (0x800D6F78)
extern "C" void fn_800D6E48(unsigned char* src, unsigned char* dst, int width, int height) {
    unsigned long rgbaSize = GXGetTexBufferSize(width, height, 6, 0, 0);
    unsigned long dxtSize = GXGetTexBufferSize(width, height, 0xE, 0, 0);
    lbl_8087EF8C->mAlloc.mUsed = 0;
    unsigned char* rgba = (unsigned char*)lbl_8087EF8C->mAlloc.vf0C(rgbaSize, 0x20, 6, "UnswizzledTemp");
    DCInvalidateRange(rgba, rgbaSize);
    unsigned char* dxt = (unsigned char*)lbl_8087EF8C->mAlloc.vf0C(dxtSize, 0x20, 6, "DxtTemp");
    DCInvalidateRange(dxt, dxtSize);
    GXInvalidateTexAll();
    for (int i = 0; i < width * height; i++) {
        unsigned char* s = &src[i * 4];
        unsigned char* d = &rgba[i * 4];
        unsigned char a = s[0];
        unsigned char r = s[1];
        unsigned char g = s[2];
        unsigned char bl = s[3];
        d[0] = r;
        d[1] = g;
        d[2] = bl;
        d[3] = a;
    }
    fn_8006945C(rgba, width, height, dxt);
    memset(rgba, 0, rgbaSize);
    fn_800D6BE0(dst, dxt, width, height);
    memset(dxt, 0, dxtSize);
    lbl_8087EF8C->mAlloc.mUsed = 0;
    DCFlushRange(dst, dxtSize);
}

namespace atn {

TextureComposite::TextureComposite() : m04(1), m0C(0), m10(0) {}

TextureComposite::~TextureComposite() {}

void TextureComposite::Request_unk(Texture_unk* texture, int format) {
    m08 = format;
    m0C = texture;
    m04 = 0;
    atn::RenderManager::instance_->AddRender(this, 1, 0.0f);
}

// inferred: not inline; every use is auto-inlined and the out-of-line copy is removed by the linker,
// but its 255.0f stays first in .sdata2 (before the 0.25f of MaskIntensitySingle::vf0C)
GXColor CompositeColor_unk::ToGX() const {
    GXColor c;
    c.r = (unsigned char)(255.0f * r);
    c.g = (unsigned char)(255.0f * g);
    c.b = (unsigned char)(255.0f * b);
    c.a = (unsigned char)(255.0f * a);
    return c;
}

// inferred: number of mipmap levels of a texture (inline, name invented)
// inferred: the original reads the image through another view of the texture (the two loads of
// 0x28 are not merged); the view is a guess
struct TextureView_unk {
    unsigned char m00[0x28];
    unsigned char* mImage;
    unsigned char m2C[3];
    signed char mMips;
};
inline int GetMipCount_unk(Texture_unk* tex) {
    TextureView_unk* view = (TextureView_unk*)tex;
    if (view->mImage != 0) {
        return view->mMips;
    }
    return tex->m20.fn_80478198();
}

// inferred: image of a texture (the accessor keeps its load apart from the one of GetMipCount_unk)
static inline unsigned char* Image_unk(const Texture_unk* tex) {
    return (unsigned char*)tex->mImage;
}
void TextureComposite::vf10(RenderManager* camera) {
    lbl_8087EEE0->fn_80071E04();
    int format;
    Texture_unk* tex = m0C;
    unsigned char* image = Image_unk(tex);
    int mips = GetMipCount_unk(tex);
    int w = GXGetTexObjWidth(&m0C->mObj);
    int h = GXGetTexObjHeight(&m0C->mObj);
    format = m08;
    unsigned char* dst = image;
    if (format == -1) {
        format = 6;
    }
    int texFormat = GXGetTexObjFmt(&m0C->mObj);
    int direct = GXGetTexObjFmt(&m0C->mObj) == format;
    if (format == 0x20 && GXGetTexObjFmt(&m0C->mObj) == 0) {
        direct = 1;
    } else if (format == 0x28 && GXGetTexObjFmt(&m0C->mObj) == 1) {
        direct = 1;
    }
    unsigned char* buffer = (unsigned char*)camera->m79C;
    unsigned int bufferSize =
        GXGetTexBufferSize(lbl_8087EEE0->mWidth, lbl_8087EEE0->mHeight, 0x13, 0, 0);
    memset(buffer, 0, bufferSize);
    DCInvalidateRange(buffer, bufferSize);
    unsigned char* levels[16];
    for (int i = 0; i < mips; i++) {
        if (!direct) {
            texFormat = 6;
            int size = GXGetTexBufferSize(w, h, 6, 0, 0);
            levels[i] = buffer;
            buffer += (size + 0x1F) / 0x20 * 0x20;
            dst = levels[i];
            DCInvalidateRange(dst, size);
        }
        for (unsigned int j = 0; j < mCommands.size(); j++) {
            GXInvalidateTexAll();
            GXPixModeSync();
            if (i == 0) {
                lbl_8087EEE0->fn_80075F58(0, 0, w, h);
            } else {
                lbl_8087EEE0->fn_80075F58(0, 0, w * 2, h * 2);
            }
            mCommands[j]->vf0C();
        }
        if (i == 0) {
            GXSetTexCopySrc(0, 0, w, h);
            GXSetTexCopyDst(w, h, format, 0);
        } else {
            GXSetTexCopySrc(0, 0, (unsigned short)w * 2, (unsigned short)h * 2);
            GXSetTexCopyDst(w, h, format, 1);
        }
        GXCopyTex(dst, 1);
        GXInvalidateTexAll();
        GXPixModeSync();
        GXFlush();
        GXDrawDone();
        dst += GXGetTexBufferSize(w, h, texFormat, 0, 0);
        w >>= 1;
        h >>= 1;
    }
    if (!direct) {
        unsigned char* level;
        int lw = GXGetTexObjWidth(&m0C->mObj);
        int lh = GXGetTexObjHeight(&m0C->mObj);
        unsigned int alphaOffset = 0;
        for (int i = 0; i < mips; i++) {
            level = levels[i];
            GXGetTexBufferSize(lw, lh, texFormat, 0, 0);
            unsigned int size = GXGetTexBufferSize(lw, lh, GXGetTexObjFmt(&m0C->mObj), 0, 0);
            fn_800C0FBC(level, 6, lw, lh);
            if (m10 != 0) {
                int aw = GXGetTexObjWidth(&m10->mObj) >> i;
                int ah = GXGetTexObjHeight(&m10->mObj) >> i;
                unsigned int alphaSize = GXGetTexBufferSize(aw, ah, GXGetTexObjFmt(&m10->mObj), 0, 0);
                unsigned char* alpha = (unsigned char*)m10->mImage;
                alpha += alphaOffset;
                alphaOffset += alphaSize;
                fn_800C0FBC(alpha, GXGetTexObjFmt(&m10->mObj), aw, ah);
                for (int y = 0; y < lh; y++) {
                    unsigned char* out = level + y * (lw * 4);
                    for (int x = 0; x < lw; x++) {
                        int v = (alpha + y * (aw / 2))[x / 2];
                        if ((x & 1) == 0) {
                            v >>= 4;
                        }
                        v &= 0xF;
                        out[x * 4] = v | (v << 4);
                    }
                }
            }
            fn_800D6E48(level, image, lw, lh);
            lw >>= 1;
            lh >>= 1;
            image += size;
        }
    }
    memset(camera->m79C, 0, bufferSize);
    DCFlushRange(camera->m79C, bufferSize);
    lbl_8087EEE0->fn_80075DEC();
    for (unsigned int j = 0; j < mCommands.size(); j++) {
        delete mCommands[j];
    }
    mCommands.clear();
    m04 = 1;
}

void TextureCompositeMaskIntensitySingle::vf0C() {
    GXSetNumTexGens(3);
    GXSetNumChans(0);
    GXSetNumTevStages(5);
    GXSetNumIndStages(0);
    lbl_8087EEE0->fn_800763FC(m08, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    lbl_8087EEE0->fn_800763FC(m04, 1);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    lbl_8087EEE0->fn_800763FC(m0C, 2);
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevKColor(0, (m10 * 0.25f).ToGX());
    GXSetTevKColor(1, m20.ToGX());
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 0);
    GXSetTevSwapModeTable(2, 1, 1, 1, 1);
    GXSetTevSwapModeTable(3, 2, 2, 2, 2);

    GXSetTevSwapMode(0, 1, 1);
    GXSetTevKColorSel(0, 0x11);
    GXSetTevColorIn(0, 0xF, 0xE, 8, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetTevKAlphaSel(0, 0x11);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 6, 4, 7);

    GXSetTevSwapMode(1, 2, 2);
    GXSetTevKColorSel(1, 0x15);
    GXSetTevColorIn(1, 0xF, 0xE, 8, 0);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevOrder(1, 0, 0, 0xFF);
    GXSetTevDirect(1);
    GXSetTevKAlphaSel(1, 0x15);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 7, 6, 4, 0);

    GXSetTevSwapMode(2, 3, 3);
    GXSetTevKColorSel(2, 0x19);
    GXSetTevColorIn(2, 0xF, 0xE, 8, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevOrder(2, 0, 0, 0xFF);
    GXSetTevDirect(2);
    GXSetTevKAlphaSel(2, 0x19);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 7, 6, 4, 0);

    GXSetTevSwapMode(3, 0, 0);
    GXSetTevColorIn(3, 0xF, 8, 0, 0xF);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevOrder(3, 2, 2, 0xFF);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 0);
    GXSetTevDirect(3);

    GXSetTevSwapMode(4, 0, 0);
    GXSetTevKColorSel(4, 0xC);
    GXSetTevColorIn(4, 0xF, 0xE, 0, 0xF);
    GXSetTevColorOp(4, 0, 0, 2, 1, 0);
    GXSetTevOrder(4, 0xFF, 0xFF, 0xFF);
    GXSetTevAlphaOp(4, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(4, 7, 7, 7, 0);
    GXSetTevDirect(4);

    GXSetZMode(0, 3, 0);
    GXSetBlendMode(1, 4, 5, 3);
    atn::RenderManager::instance_->fn_800BFB70();
}

void TextureCompositeCopy::vf0C() {
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 1, 2, 3);
    GXSetTevSwapModeTable(2, 0, 1, 2, 3);
    GXSetTevSwapModeTable(3, 0, 1, 2, 3);
    lbl_8087EEE0->fn_800763FC(m04, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevKColor(0, m08.ToGX());
    GXSetTevKColorSel(0, 0xC);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(0, 4, 5, 3);
    atn::RenderManager::instance_->fn_800BFB70();
}

void TextureCompositeCopyAlpha::vf0C() {
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevSwapModeTable(0, 3, 3, 3, 3);
    lbl_8087EEE0->fn_800763FC(m04, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevKColor(0, m08.ToGX());
    GXSetTevKColorSel(0, 0xC);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevDirect(0);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(0, 4, 5, 3);
    atn::RenderManager::instance_->fn_800BFB70();
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
}

} // namespace atn
