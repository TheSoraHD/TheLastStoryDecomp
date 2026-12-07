#ifndef GAME_GAMECAMERASETMODE_UNK_H
#define GAME_GAMECAMERASETMODE_UNK_H

#include "game/GameCamera.h"

// inferred: starts a camera mode with its parameters and the default speed 0.05 (GameCamera::m46C); unlike
// fn_8037E89C it does not keep mode 4. Inlined by the bosses that take the field camera (EnemyTrista, EnemyJill,
// EnemyQuarkFirst, EnemyQuarkStand, Em101ElderZesya, Em101LittleZesyaSecond, Em206EggMonster)
inline void GameCameraModeParam_unk::SetMode_unk(int mode, const GameCameraParam_unk& param) {
    if (mMode != mode) {
        mMode = mode;
        mParam = param;
        mStep = 0.05f;
        mWeight = 1.0f;
    }
}

#endif
