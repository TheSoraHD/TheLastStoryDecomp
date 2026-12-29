#ifndef GAME_CASTSKILL_UNK_H
#define GAME_CASTSKILL_UNK_H

#include "math/Vec.h"
#include <boost/function.hpp>

class CharaTask;
struct HitInfo_unk;
struct SkillEffect;
class SkillEffectManager;

extern "C" SkillEffectManager* lbl_8087F9E8;

// inferred: casts `skill` (game/SkillEffectManager.cpp); returns the effect (null if none is free or the skill is
// of kind 7).
// codegen: apart from game/SkillEffectManager.h: in the units that only cast, the complete SkillEffect changes the
// order of the weak destructors of boost::function (game/DamageCalc_unk)
extern "C" SkillEffect* fn_8059B66C(SkillEffectManager* mgr, HitInfo_unk* skill, CharaTask* user, CharaTask* target,
                                    const atn::Vector3* pos, const atn::Vector3* rot,
                                    boost::function<void(SkillEffect*)> callback, float rate);

#endif
