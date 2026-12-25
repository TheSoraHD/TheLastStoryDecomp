#ifndef ATN_COLORU32_UNK_H
#define ATN_COLORU32_UNK_H

#include "atn/Color.h"

// inferred: colour of a 0xAARRGGBB value (constructor: the callers use the `this` it returns). Weak copy 0x800F8014
// (game/BattleTask.cpp); game/LastCocoonEgg.cpp emits another one behind vf0C, dropped by the linker (its int to
// float constant is the first one of the .rodata of that file)
inline atn::Color::Color(unsigned int rgba) {
    r = 0.003921569f * (float)((rgba >> 16) & 0xFF);
    g = 0.003921569f * (float)((rgba >> 8) & 0xFF);
    b = 0.003921569f * (float)(rgba & 0xFF);
    a = 0.003921569f * (float)(rgba >> 24);
}

#endif
