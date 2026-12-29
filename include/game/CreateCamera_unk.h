#ifndef GAME_CREATECAMERA_UNK_H
#define GAME_CREATECAMERA_UNK_H

// inferred: camera of a model with one in its file (file name invented)
#include "atn/ModelCamera_unk.h"
#include "atn/Model_unk.h"

// inferred: same inline as game/CharaTask.cpp (its literals are @STRING@ objects in .sdata)
inline void CreateCamera_unk(atn::Model* model) {
    model->m208.reset(new ((MemoryTag)6, "", "", 0) ModelCamera_unk());
}

#endif
