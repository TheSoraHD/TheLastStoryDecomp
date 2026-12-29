#ifndef SDK_GXVERT_H
#define SDK_GXVERT_H

// Write gather pipe of the GX FIFO and the vertex writers of the SDK that the game uses (inline there too:
// libs/RVL_SDK/include/revolution/gx/GXVert.h)
union PPCWGPipe {
    unsigned char u8;
    unsigned short u16;
    unsigned int u32;
    short s16;
    float f32;
};

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition2f32(float x, float y) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
}
static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
static inline void GXPosition3s16(short x, short y, short z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}
static inline void GXNormal3f32(float x, float y, float z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
static inline void GXColor1u32(unsigned int c) {
    GXWGFifo.u32 = c;
}
static inline void GXColor4u8(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(float s, float t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}
static inline void GXTexCoord2s16(short s, short t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

#endif
