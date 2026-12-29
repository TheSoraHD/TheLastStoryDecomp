#ifndef ATN_COLOR_H
#define ATN_COLOR_H

namespace atn {

// inferred: [0,1] float channel to 0..255 (conditional expression in a local: the if/return form swaps the
// registers of ToU32 0x800F8348; without the local D2A_Window::vf18 inlines ToU32)
inline unsigned int ColorToU8_unk(float f) {
    unsigned int u = f >= 1.0f ? 255 : (f <= 0.0f ? 0 : (unsigned int)(f * 255.0f + 0.5f));
    return u;
}

// RGBA color of the engine (0.0-1.0). Real name from the RSO (SetColor__Q23atn5LightFRCQ23atn5Color,
// SetClearColor__Q23atn12RenderConfigFRCQ23atn5Color). Default constructor 0x80041B8C (weak),
// constructor 0x800D8814, operator= 0x80042108, ToU32 0x800F8348.
struct Color {
    Color() {}
    Color(float r_, float g_, float b_, float a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
    // inferred: 0xAARRGGBB value (0x800F8014, defined in game/BattleTask.cpp; the callers use the `this` it
    // returns in r3)
    explicit Color(unsigned int);
    // inferred: weak copy 0x800D8BB4
    Color(const Color& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    void Set_unk(float r_, float g_, float b_, float a_) { // inferred: weak copy of another file
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
    unsigned int ToU32() const {
        unsigned int ur = ColorToU8_unk(r);
        unsigned int ug = ColorToU8_unk(g);
        unsigned int ub = ColorToU8_unk(b);
        unsigned int ua = ColorToU8_unk(a);
        return (ua << 24) | (ur << 16) | (ug << 8) | ub;
    }
    // inferred: members, while operator* is free (weak copy 0x8047CF48 of Event/Manager): only so do the
    // blends of MapTask::fn_804A0F80 give the registers of the original
    Color operator-(const Color& o) const { return Color(r - o.r, g - o.g, b - o.b, a - o.a); }
    Color operator+(const Color& o) const { return Color(r + o.r, g + o.g, b + o.b, a + o.a); }
    float r, g, b, a;
};

// inferred: older names of atn::Color in this project
typedef Color D2A_DrawColor;
typedef Color Color4f_unk;

} // namespace atn

#endif
