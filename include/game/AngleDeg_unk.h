#ifndef GAME_ANGLEDEG_UNK_H
#define GAME_ANGLEDEG_UNK_H

#include <math.h>

// Weak copies 0x802A7910 and 0x802A7964 (Em204Mulue): degrees between -180 and 180, and radians to degrees. The units
// include it where the original has them: the order of the weak functions and of their constants.
extern "C" inline float fn_802A7910(float deg) {
    float d = fmod(deg, 360.0);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d < -180.0f) {
        d += 360.0f;
    }
    return d;
}
extern "C" inline float fn_802A7964(float rad) {
    return 57.295776f * rad;
}

#endif
