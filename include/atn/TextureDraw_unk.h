#ifndef ATN_TEXTUREDRAW_UNK_H
#define ATN_TEXTUREDRAW_UNK_H

#include "atn/Sphere.h"
#include "math/Vec.h"

// inferred: texture matrices (atn/TextureDraw_unk.cpp)
// inferred: scale (sx, sy), rotation by (c, s) around the center and offset (tx, ty)
extern "C" void fn_800D5C84(float m[3][4], float sx, float sy, float c, float s, float tx, float ty);
// inferred: C_MTXLightOrtho
extern "C" void fn_800D5E18(float m[3][4], float t, float b, float l, float r, float scaleS, float scaleT, float transS,
                            float transT);
// inferred: projection matrix of a pass (the modes are in the definition)
extern "C" void fn_800D5F68(Mtx out, int mode, int camera, int unused, const atn::Sphere* bounds);

#endif
