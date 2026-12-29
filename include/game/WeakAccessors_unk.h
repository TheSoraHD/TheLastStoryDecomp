#ifndef GAME_WEAKACCESSORS_UNK_H
#define GAME_WEAKACCESSORS_UNK_H

#include "math/Vec.h"

class CharaTask;
class EnemyManager;
class EnemyTask;
class GameTask;
class PlayerManager;
class PopupTask;
class GameConfig_unk;
namespace Event {
class Manager;
}
namespace atn {
class EffectManager;
class EfpFile;
class Model;
class RenderConfig;
}

// Weak copies of small inlines that some units call out of line; the units that hold a copy define it.

extern "C" PlayerManager* fn_8000D9E8();       // inferred: lbl_8087F8A0
extern "C" atn::EffectManager* fn_800F7FA0();  // inferred: lbl_8087F3C0
extern "C" GameConfig_unk* fn_800F52F8();      // inferred: lbl_8087F0A8
extern "C" Event::Manager* fn_8000DB1C();       // inferred: lbl_8087F540
extern "C" PopupTask* fn_8036635C();           // inferred: lbl_8087F8A8
extern "C" GameTask* fn_80121F00();            // inferred: lbl_8087F430
extern "C" EnemyManager* fn_801A03E0();        // inferred: enemy manager
extern "C" atn::RenderConfig* fn_802F0990();   // inferred: lbl_8087EFA8

extern "C" EnemyTask* fn_801A03EC(EnemyTask* enemy);  // inferred: next enemy
extern "C" CharaTask* fn_802A4094(CharaTask* chara);  // inferred: next character
extern "C" CharaTask* fn_802A36B0(PlayerManager* mgr); // inferred: first player
extern "C" int fn_80267B28(CharaTask* chara);         // inferred: CharaTask::m560
extern "C" void fn_802657FC(CharaTask* chara, int state); // inferred: sets CharaTask::m58C

extern "C" float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b); // inferred: dot product
extern "C" float fn_800F8524(const float& a, const float& b, float t);      // inferred: lerp of two floats

// inferred: destroys the effects of `owner` (fn_80232B7C); plays an effect on a model
extern "C" void fn_800F7FA8(atn::EffectManager* mgr, void* owner, int arg);
extern "C" void fn_8026607C(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, int arg);

#endif
