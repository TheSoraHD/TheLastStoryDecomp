#ifndef ATN_GXDECL_H
#define ATN_GXDECL_H

// Minimal declarations of the GX functions used by the game code (the SDK headers are not
// on the game include path). Enums are passed as int.
// scale of a TEV stage
enum GXTevScale { GX_CS_SCALE_1, GX_CS_SCALE_2, GX_CS_SCALE_4, GX_CS_DIVIDE_2 };

struct GXColor {
    unsigned char r, g, b, a;
};
struct GXColorS10 {
    short r, g, b, a;
};
struct GXTexObj {
    unsigned int dummy[8];
};
struct GXTexRegion {
    unsigned int dummy[4];
};
struct GXLightObj {
    unsigned int dummy[16];
};

extern "C" {
void GXInitTexCacheRegion(GXTexRegion* region, unsigned char is32bMipmap, unsigned int tmemEven, int sizeEven,
                          unsigned int tmemOdd, int sizeOdd);
void GXInitTexObjLOD(GXTexObj* obj, int minFilt, int magFilt, float minLod, float maxLod, float lodBias,
                     unsigned char biasClamp, unsigned char doEdgeLod, int maxAniso);
unsigned short GXGetTexObjWidth(const GXTexObj* obj);
unsigned short GXGetTexObjHeight(const GXTexObj* obj);
void GXSetCopyClear(GXColor color, unsigned int z);
void GXSetZMode(unsigned char compareEnable, int func, unsigned char updateEnable);
void GXSetTexCopySrc(unsigned short left, unsigned short top, unsigned short width, unsigned short height);
void GXSetTexCopyDst(unsigned short width, unsigned short height, int fmt, unsigned char mipmap);
void GXCopyTex(void* dest, unsigned char clear);
void GXPixModeSync();
void GXInitTexObj(GXTexObj* obj, void* image, unsigned short width, unsigned short height, int format, int wrapS,
                  int wrapT, unsigned char mipmap);
void GXSetNumTexGens(unsigned char n);
void GXSetNumChans(unsigned char n);
void GXSetNumTevStages(unsigned char n);
void GXSetNumIndStages(unsigned char n);
void GXSetTevOp(int stage, int mode);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTexCoordGen2(int dst, int func, int src, unsigned int mtx, unsigned char normalize, unsigned int postMtx);
void GXSetTevDirect(int stage);
void GXSetChanCtrl(int chan, unsigned char enable, int ambSrc, int matSrc, unsigned int lightMask, int diffFn,
                   int attnFn);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXInitLightAttn(GXLightObj* lt, float a0, float a1, float a2, float k0, float k1, float k2);
void GXInitLightSpot(GXLightObj* lt, float cutoff, int spotFunc);
void GXInitLightDistAttn(GXLightObj* lt, float refDistance, float refBrightness, int distFunc);
void GXInitLightPos(GXLightObj* lt, float x, float y, float z);
void GXInitLightDir(GXLightObj* lt, float nx, float ny, float nz);
void GXInitLightColor(GXLightObj* lt, GXColor color);
void GXInvalidateTexAll();
void GXSetTevKColor(int id, GXColor color);
void GXSetTevKColorSel(int stage, int sel);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetTevSwapMode(int stage, int rasSel, int texSel);
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha);
void GXLoadTexMtxImm(const float mtx[][4], unsigned int id, int type);
void GXBegin(int type, int fmt, unsigned short count);
void GXClearVtxDesc();
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int fmt, int attr, int count, int type, unsigned char frac);
void GXLoadPosMtxImm(const float mtx[][4], unsigned int id);
void GXLoadNrmMtxImm(const float mtx[][4], unsigned int id);
void GXSetCurrentMtx(unsigned int id);
void GXSetProjection(const float mtx[4][4], int type);
void GXSetViewport(float left, float top, float width, float height, float nearZ, float farZ);
void GXSetScissor(unsigned int left, unsigned int top, unsigned int width, unsigned int height);
void GXDrawDone();
void GXFlush();
void* GXSetBreakPtCallback(void (*callback)());
void GXSetLineWidth(unsigned char width, int texOffsets);
void GXSetPointSize(unsigned char size, int texOffsets);
void GXEnableTexOffsets(int coord, unsigned char line, unsigned char point);
void GXSetPixelFmt(int pixFmt, int zFmt);
void GXSetColorUpdate(unsigned char enable);
void GXSetAlphaUpdate(unsigned char enable);
void GXSetAlphaCompare(int comp0, unsigned char ref0, int op, int comp1, unsigned char ref1);
void GXSetDispCopyGamma(int gamma);
void GXSetChanAmbColor(int chan, GXColor color);
void GXSetChanMatColor(int chan, GXColor color);
void GXLoadLightObjImm(const GXLightObj* lt, int light);
void GXLoadTexObj(const GXTexObj* obj, int map);
int GXGetTexObjFmt(const GXTexObj* obj);
unsigned int GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format, unsigned char mipmap,
                                unsigned char maxLod);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetTevKAlphaSel(int stage, int sel);
void GXSetIndTexMtx(int id, const float offset[2][3], signed char scaleExp);
void GXSetIndTexCoordScale(int stage, int scaleS, int scaleT);
void GXSetIndTexOrder(int stage, int coord, int map);
void GXSetTevIndirect(int stage, int indStage, int format, int biasSel, int matrixSel, int wrapS, int wrapT,
                      unsigned char addPrev, unsigned char utcLod, int alphaSel);
void GXSetTevIndWarp(int stage, int indStage, unsigned char signedOffset, unsigned char replaceMode, int matrixSel);
}

#endif
