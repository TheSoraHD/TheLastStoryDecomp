#ifndef GAME_MATCOLOR_UNK_H
#define GAME_MATCOLOR_UNK_H

#include "atn/Material_unk.h"

// codegen: colour of a material as four floats, built from the GXColor by value (ColorF_unk of atn/ColorF_unk.h takes
// it by reference, and the units that use this one copy the colour first); name invented
struct MatColor_unk {
    MatColor_unk() {}
    MatColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    MatColor_unk(GXColor c) : r(c.r / 255.0f), g(c.g / 255.0f), b(c.b / 255.0f), a(c.a / 255.0f) {}
    MatColor_unk operator-(const MatColor_unk& o) const { return MatColor_unk(r - o.r, g - o.g, b - o.b, a - o.a); }
    MatColor_unk operator+(const MatColor_unk& o) const { return MatColor_unk(r + o.r, g + o.g, b + o.b, a + o.a); }
    MatColor_unk operator*(float s) const { return MatColor_unk(r * s, g * s, b * s, a * s); }
    GXColor ToGX() const {
        GXColor c;
        c.r = (unsigned char)(255.0f * r);
        c.g = (unsigned char)(255.0f * g);
        c.b = (unsigned char)(255.0f * b);
        c.a = (unsigned char)(255.0f * a);
        return c;
    }
    float r, g, b, a;
};

#endif
