#ifndef GMK_CAMERADIST_UNK_H
#define GMK_CAMERADIST_UNK_H

#include "atn/RenderManager.h"

// inferred: squared distance of the camera (name invented)
static inline float CameraDistSq_unk(const atn::Vector3& pos) {
    atn::Vector3 d = atn::RenderManager::instance_->mCamera.mPos - pos;
    return d.LengthSq_unk();
}

#endif
