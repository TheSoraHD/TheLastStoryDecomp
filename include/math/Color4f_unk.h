#ifndef MATH_COLOR4F_UNK_H
#define MATH_COLOR4F_UNK_H

// inferred: color as four floats (the effect colours of the game code; no copy constructor, unlike atn::Color);
// name invented. One definition for the units that used to declare it locally.
struct Color4f_unk {
    Color4f_unk() {}
    Color4f_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r, g, b, a;
};

#endif
