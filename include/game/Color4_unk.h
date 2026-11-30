#ifndef GAME_COLOR4_UNK_H
#define GAME_COLOR4_UNK_H



// inferred: four floats passed to the material edit (as in game/CharaTask.cpp); name invented
struct Color4_unk {
    Color4_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r;
    float g;
    float b;
    float a;
};

#endif
