#ifndef GAME_GAMELOADBACKGROUND_H
#define GAME_GAMELOADBACKGROUND_H

#include "game/GameSaveLoadBackgroundCommon.h"

class GameLoadBackground : public GameSaveLoadBackgroundCommon {
public:
    GameLoadBackground(atn::Task* parent) : GameSaveLoadBackgroundCommon(parent), m158(0) {}
    virtual ~GameLoadBackground() {}
    virtual void vf10();

    // inferred: factory
    static GameLoadBackground* fn_803B33F8(atn::Task* parent);
    void fn_803B3530(const char* name, void* buffer, int size, int arg3); // inferred: starts loading

    void* m158; // inferred: buffer that receives the file
    int m15C;
};

#endif
