#ifndef GAME_CAMERACONFIG_UNK_H
#define GAME_CAMERACONFIG_UNK_H

#include "game/SetConfig.h"

inline int CameraConfig_unk::IsInvertX_unk() { return ((unsigned int)m10 & 4) == 4; }
inline float CameraConfig_unk::GetRotScale_unk() { return 0.3f * (mCameraRotSpeed - 1.0f) + 1.0f; }
inline int CameraConfig_unk::IsInvertY_unk() { return ((unsigned int)m10 & 8) == 8; }

// inferred: weak copies 0x801156C4 and 0x801156D8
inline SetConfig* GetSetConfig_unk() {
    return SetConfig::sInstance;
}
inline CameraConfig_unk* GetCameraConfig_unk(SetConfig* config) {
    return &config->mCamera;
}

#endif
