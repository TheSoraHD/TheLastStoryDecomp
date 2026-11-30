#ifndef CHR_MOTION_UNK_H
#define CHR_MOTION_UNK_H

#include "math/Vec.h"
#include "atn/Model_unk.h"

struct WeaponParamEntry_unk; // db/WeaponParam_unk.h
class Arms;                  // game/Arms.h

namespace chr {

// inferred: the parts of a character are its weapons (game/Arms.h); the old view name is kept as an alias
typedef ::Arms CharaPart_unk;

// inferred: data block pointed to by CharaTask::m5C (defined in game/CharaStatus.h)
struct CharaData_unk;

// The motion controller embedded in characters at +0xB0 is the engine model class (CharaTask
// constructs it with atn::Model::Model, 0x80135588); the old name is kept as an alias.
typedef ::atn::Model Motion_unk;

} // namespace chr

#endif
