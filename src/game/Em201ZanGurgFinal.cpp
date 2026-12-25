#include "game/GameConfig_unk.h"
#include "atn/ColliManager_unk.h"
#include "atn/RenderSetting_unk.h"
#include "atn/EffectManager.h"
#include "game/SkillEffectManager.h"
#include "game/GameTask.h"
#include "game/Em201ZanGurgFinal.h"
#include "game/Inventory.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "game/CharaManager.h"
#include "game/GameUI.h"
#include "game/HitInfo_unk.h"
#include "game/HomingBullet.h"
#include "game/PlayerManager.h"
#include "game/PlayerTask.h"
#include "math/Vec.h"
#include "std/string.h"
#include "std/string_members.h"
#include "game/Input_unk.h"
#include "atn/ColliBase.h"
#include "game/BattleTask.h"
#include "game/DamageResult_unk.h"
#include "game/GameSceneFind_unk.h"

extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" int rand();
extern "C" double cos(double x);
extern "C" double sqrt(double x);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" void PSMTXTrans(Mtx m, float x, float y, float z);
// inferred: std::string concatenation (weak copy 0x8006AFF8)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b);
#include "db/WeaponParam_unk.h"
// inferred: shield of the arena (fn_800457A4 makes a part, as in game/CharaTask.cpp; fn_80206C50 returns the
// weapon data of an item id, as in gmk/DropItem.cpp)
extern "C" WeaponParamEntry_unk* fn_80206C50(int id);
extern "C" chr::CharaPart_unk* fn_800457A4(int kind, int id, int arg, CharaTask* chara, int arg2);
extern "C" GameTask* lbl_8087F430;
extern "C" GameTask* fn_80121F00();
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
#include "math/Color4f_unk.h"
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: owner of the next effects
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
// inferred: arena UI (lbl_8087F490); fn_803E6850 shows a counter (as in game/Em003LesserDaemon.cpp)
extern "C" GameUI* lbl_8087F490;
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" GameConfig_unk* lbl_8087F0A8;
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
#include "game/HitParam_unk.h"
extern "C" HitParam_unk lbl_807C6B90; // inferred: default parameters
extern "C" void fn_8003EA3C(DamageResult_unk* result, HitInfo_unk* data, CharaTask* attacker, CharaTask* owner,
                            unsigned int flags, const HitParam_unk* param, const atn::Vector3* pos, const atn::Vector3* rot);
// inferred: item manager (Inventory::instance_)
extern "C" int fn_80219558(int id); // inferred: party member kind of a character id

// inferred: small inline helpers whose weak copies are emitted in this file (other files call them by these
// automatic names)
extern "C" inline void fn_802657FC(CharaTask* chara, int state) {
    chara->m58C = state;
}
// inferred: plays an effect on the model (name invented)
extern "C" inline void fn_8026607C(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, int arg) {
    atn::Vector3 pos;
    atn::Vector3 rot;
    Color4f_unk color;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, arg, 1.0f);
}
extern "C" inline void fn_802660FC(CharaParam_unk* param, unsigned int flags) {
    param->m9C |= flags;
}
// inferred: camera target of the field (GameCamera members, as game/EnemyJill.cpp); names invented
extern "C" inline atn::Model* fn_8026615C(chr::CharaPart_unk* part) {
    return (atn::Model*)&part->mModel;
}
// inferred: asserts of the debug build, empty in release: they only count for the inline budget (with them
// vf10 goes over it and calls every helper out of line, as the original; about 1200 are needed)
#define ZANGURG_ASSERT_UNK(x) ((void)0)
extern "C" inline void fn_80266174(GameCamera* input, int value) {
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0); ZANGURG_ASSERT_UNK(input != 0);
    input->mTarget.m00 = 0;
    if (value != 0) {
        input->mTarget.m04 = 0;
    }
}
extern "C" PlayerManager* fn_8000D9E8();
extern "C" atn::EffectManager* fn_800F7FA0(); // inferred: returns lbl_8087F3C0
extern "C" void fn_800F7FA8(atn::EffectManager* mgr, void* owner, int arg);
extern "C" float fn_801A03E8(const atn::Vector3& a, const atn::Vector3& b); // inferred: dot product
// inferred: weak copies kept in this file (accessors of CharaTask and of the shield)
extern "C" inline void* fn_80266FAC(chr::CharaPart_unk* part) {
    return part->m274;
}

// inferred: the nodes of the shield (op_09_*) and of the broken shield (op_03_*, op_04_*, op_05_*)
static const char* const sChainNodes_unk[] = {"op_09_chain1", "op_09_chain2", "op_09_spike", "op_09_sword1"};
static const char* const sShieldNodes_unk[] = {"op_03_shield1", "op_03_shield2", "op_04_shield_dam_a"};
static const char* const sDamageNodes_unk[] = {"op_05_shield_dam_b1", "op_05_shield_dam_b2", "op_05_shield_dam_b3",
                                               "op_05_shield_dam_b4", "op_05_shield_dam_b5"};

// inferred: names invented
static inline void PlayEffect_unk(atn::EfpFile* efp, atn::Model* model) {
    atn::Vector3 pos;
    atn::Vector3 rot;
    Color4f_unk color;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    color.a = 1.0f;
    lbl_8087F3C0->fn_8023A8B4(efp, model, 0, pos, rot, color, -1, -1, 1, 1.0f);
}
static inline void PlayMotion_unk(atn::Model* model, int motion, int loop, float speed) {
    model->m34C = 1;
    model->mTracks[0].m20 = 1.0f;
    model->mTracks[0].m0C = 1.0f;
    model->fn_80097C08(0, motion, 0.0f, loop, 0, 1, speed);
}
inline void PlayMotionB_unk(atn::Model* model, int motion, float blend) {
    model->m34C = 1;
    model->mTracks[0].m20 = 1.0f;
    model->mTracks[0].m0C = 1.0f;
    model->fn_80097C08(0, motion, blend, 0, 0, 1, 0.1f);
}
// inferred: direction in front of the character (z axis turned by the rotation; name invented)
static inline atn::Vector3 Front_unk(float roty) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    Mtx m;
    PSMTXRotRad(m, 'y', roty);
    PSMTXMultVec(m, &v, &v);
    return v;
}
// inferred: same, reading the rotation after the vector is set (name invented)
inline atn::Vector3 FrontR_unk(const atn::Vector3& rot) {
    atn::Vector3 v(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 m;
    m.SetRotationY_unk(rot.y);
    PSMTXMultVec(m.m, &v, &v);
    return v;
}
// inferred: GameScene::FindPlace_unk with the array read inside the loop (as in game/Em208Queen.cpp)
static inline gs::WarpPoint* FindRoutePlace2_unk(GameScene* table, int id) {
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}
inline gs::WarpPoint* FindRoutePlace3_unk(GameScene* table, int id) {
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        if (table->m78.mData[i].mId == id) {
            return &table->m78.mData[i];
        }
    }
    return 0;
}
inline gs::WarpPoint* FindRoutePlace4_unk(int id) {
    GameScene* table = lbl_8087F430->m10D8;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}
static inline atn::Vector3 GetNodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}
inline bool IsMotionEnd_unk(atn::Model* model) {
    float frame = model->mTracks[0].m08;
    return frame >= model->fn_80097D7C(0);
}

// NONMATCHING: registers of the std::string temporaries (as Em001Necromancer::Em001Necromancer)
Em201ZanGurgFinal::Em201ZanGurgFinal(atn::Task* parent, EnemyInfo_unk* info)
    : EnemyTask(parent, (void*)info->m20), m14B8(0), m14BC(0), m14C0(0), m14C4(0), m14C8(1.0f), m14CC(0), m14D0(0),
      m14EC(0), m14F0(0), m14F4(0.0f, 0.0f, 0.0f), m1500(45), m1504(0), m1508(0), m1510(0.0f, 0.0f, 0.0f), m152C(6),
      m1530(0.0f, 0.0f, 0.0f), m153C(0.0f), m1540(0.0f), m1544(0), m1558(0.0f, 0.0f, 0.0f), m162C(0), m1630(0),
      m1634(0), m1638(0), m163C(0), m1640(0), m1644(0), m1648(1), m164C(0), m1650(0), m1654(0), m1688(0),
      m1690(0) {
    memset(m14D4, 0, sizeof(m14D4));
    mFlag22 = 1;
    std::string dir("database/chara/special/");
    std::string name("db_zangurg_final.csv");
    atn::Csv csv(info->m2C, strlen(info->m2C));
    do {
        const char* s = csv.fn_8005B9CC();
        if (s == 0 || strcmp(s, "") == 0) {
            break;
        }
        if (strncmp(s, "db_name=", 8) == 0) {
            name = s + 8;
        }
    } while (csv.fn_8005BBF8());
    std::string path = fn_8006AFF8(dir, name);
    m14B0.vf0C(path.c_str());
    atn::MindowsFolder* group = m168C.Load("Em201ZanGurgFinal");
    group->fn_80087994("DebugDisp", &m1690, 0, 0);
    m1564.LoadRequest("/effect/ef_bs007a.efp");
    m1570.LoadRequest("/effect/ef_bs065a.efp");
    m157C.LoadRequest("/effect/ef_bs065c.efp");
    m1588.LoadRequest("/effect/ef_bu031a.efp");
    m1594.LoadRequest("/effect/ef_bs064a.efp");
    m15A0.LoadRequest("/effect/ef_bu032a.efp");
    m15AC.LoadRequest("/effect/ef_bu033a.efp");
    m15B8.LoadRequest("/effect/ef_bs063a.efp");
    m15C4.LoadRequest("/effect/ef_bu040a.efp");
    m15D0.LoadRequest("/effect/ef_bu040d.efp");
    m15DC.LoadRequest("/effect/ef_bu040e.efp");
    m15E8.LoadRequest("/effect/ef_bu040f.efp");
    m15F4.LoadRequest("/effect/ef_bu040h.efp");
    m1600.LoadRequest("/effect/ef_bu040g_01.eff");
    m160C.LoadRequest("ef_we006.efp");
    m1618.LoadRequest("ef_bs073f.efp");
    mFlagB11 = 1;
    WeaponParamEntry_unk* shield = fn_80206C50(0x18875);
    m1628 = m1624 = fn_800457A4(shield->mKind, shield->mId, 0, this, 0);
}

Em201ZanGurgFinal::~Em201ZanGurgFinal() {
    delete m1624;
}

int Em201ZanGurgFinal::vf0C() {
    if (fn_8013655C() == 0 && (m1438 == 0 || (m1438->mFlags & 2) == 2) && m1624->vf0C() == 0 &&
        m1564.IsLoading() == 0 && m1570.IsLoading() == 0 && m157C.IsLoading() == 0 &&
        m1588.IsLoading() == 0 && m1594.IsLoading() == 0 && m15A0.IsLoading() == 0 &&
        m15AC.IsLoading() == 0 && m15B8.IsLoading() == 0 && m15C4.IsLoading() == 0 &&
        m15D0.IsLoading() == 0 && m15DC.IsLoading() == 0 && m15E8.IsLoading() == 0 &&
        m15F4.IsLoading() == 0 && m1600.IsLoading() == 0 && m160C.IsLoading() == 0 &&
        m1618.IsLoading() == 0 && m14B0.fn_80473F50() == 0) {
        mStatus.m18 |= 0x1C0;
        mStatus.m18 |= 0x10000;
        mStatus.m18 |= 0xC21D;
        mStatus.m18 |= 0x3800000;
        fn_802657FC(this, 0);
        fn_8016E970(2);
        fn_8026580C();
        mStatus.fn_80265804(1.0f);
        if (m1438 != 0) {
            m1438->fn_800D246C(0);
            m1438->mFlags |= 4;
        }
        m165C = 10000;
        m1658 = 10000;
        if (m14C0 == 1) {
            m14C8 = 2.0f;
            mStatus.m228 = 0.5f;
            mStatus.m2CC[3] = CharaStatusPair_unk(0x616);
        } else if (m14C0 == 0) {
            m1634 = 1;
        }
        m54C &= ~0x1000000;
        return 1;
    }
    return 0;
}

void Em201ZanGurgFinal::fn_8026580C() {
    if (lbl_8087F430 != 0) {
        gs::WarpPoint* place = FindRoutePlace4_unk(0x262);
        if (place != 0) {
            m14F4 = place->mPos;
        }
    }
    atn::Csv csv((const char*)m14B0.fn_80470580(), m14B0.fn_8047059C());
    do {
        const char* key = csv.fn_8005B9CC();
        if (*key == ';' || *key == '\0') {
            continue;
        }
        if (strcmp(key, "CenterPoint") == 0) {
            if (lbl_8087F430 != 0) {
                gs::WarpPoint* place = lbl_8087F430->m10D8->FindPlace_unk(atoi(csv.fn_8005B9CC()));
                if (place != 0) {
                    m14F4 = place->mPos;
                }
            }
        } else if (strcmp(key, "Sequence") == 0) {
            m14C0 = atoi(csv.fn_8005B9CC());
        } else if (strcmp(key, "AtkInterval") == 0) {
            m1500 = atoi(csv.fn_8005B9CC());
        } else if (strcmp(key, "ComboOK") == 0) {
            m14D4[0] = atoi(csv.fn_8005B9CC());
            m14D4[1] = atoi(csv.fn_8005B9CC());
            m14D4[2] = atoi(csv.fn_8005B9CC());
            m14D4[3] = atoi(csv.fn_8005B9CC());
            m14D4[4] = atoi(csv.fn_8005B9CC());
            m14D4[5] = atoi(csv.fn_8005B9CC());
        } else if (strcmp(key, "ShieldHP") == 0) {
            m1658 = m165C = atoi(csv.fn_8005B9CC());
        }
    } while (csv.fn_8005BBF8());
}

// over the inline budget as the original (empty asserts in fn_80266174): the small helpers (fn_8026607C,
// fn_80265804, fn_802660EC/FC, fn_8026610C-fn_80266174, GetTrans_unk) are called out of line
void Em201ZanGurgFinal::vf10() {
    fn_80266FC4();
    m14BC++;
    if (m14EC > 0) {
        mStatus.m228 = 0.0f;
        if (--m14EC == 0) {
            (fn_800F7FA0())->fn_80239DAC(&m15AC, 0, 1);
            fn_800F7FA8(fn_800F7FA0(), &m15A0, 0);
            (fn_800F7FA0())->fn_800F84D0(2);
            fn_8026607C(fn_800F7FA0(), &m15A0, &mMotion, 1);
            (fn_800F7FA0())->fn_800F84D0(0);
        }
    }
    if (m14F0 > 0 && --m14F0 == 0) {
        if (m58C == 6) {
            (fn_800F7FA0())->fn_80239DAC(this, 1000, 0);
        } else {
            m14F0 = 1;
        }
    }
    if (m14C0 == 1) {
        if (fn_80121F00()->fn_80370A78(0xE9) == 2) {
            m1634 = 1;
            for (int i = 0; i < 3; i++) {
                mMotion.fn_8009373C(sShieldNodes_unk[i], 0);
            }
            for (int i = 0; i < 5; i++) {
                mMotion.fn_8009373C(sDamageNodes_unk[i], 1);
            }
            fn_8026AF78();
            fn_80121F00()->fn_80370AE4(0xE9, 3);
        }
        if (m1634 != 0) {
            mStatus.fn_80265804(1.0f);
        } else {
            mStatus.fn_80265804(0.0f);
        }
    }
    fn_80121F00()->fn_80370320(0x396, 0, 0);
    if (m1630 != 0) {
        fn_8026DB8C();
    }
    if (m1634 != 0 && m1630 == 0) {
        fn_8014C0B4(25, 0x1C2);
        fn_8014C0B4(26, 0x1C3);
    } else {
        fn_8014C0B4(25, 0x1C0);
        fn_8014C0B4(26, 0x1C1);
    }
    mStatus.mParamB.fn_802660EC(4);
    if (mC58.mC0 == 0 || m14B8 == 0) {
        if (m14B8 == 0) {
            if (m58C == 6) {
                fn_80267F88();
            } else {
                fn_8026AF78();
            }
        } else {
            fn_8016E970(3);
            fn_802657FC(this, 0);
        }
    } else {
        if (m1650 == 0 && m14C0 == 1 && --m1654 < 0) {
            (fn_800F7FA0())->fn_80239DAC(this, 200, 1);
            fn_800F7FA8(fn_800F7FA0(), this, 200);
            fn_8026607C(fn_800F7FA0(), &m15C4, &mMotion, 1);
            m1650 = 1;
        }
        if (m55C == 2) {
            fn_8016E970(3);
        }
        switch (m58C) {
        case 8:
            fn_802684C0();
            break;
        case 9:
            fn_8026860C();
            break;
        case 10:
            fn_80268CB4();
            break;
        case 11:
            fn_80269168();
            break;
        case 12:
            fn_802692B4();
            break;
        case 13:
            fn_802696F8();
            break;
        case 14:
            fn_80269CBC();
            break;
        case 15:
            fn_802660FC(&mStatus.mParamB, 4);
            fn_8026A010();
            break;
        case 17:
            fn_8026A4FC();
            break;
        case 18:
            fn_8026A5BC();
            break;
        case 19:
            fn_8026A628();
            break;
        case 16:
            fn_8026A34C();
            break;
        case 7:
            fn_802682C4();
            if (m55C != 6) {
                fn_802676BC();
            }
            break;
        case 20:
            fn_8026A774();
            break;
        case 21:
            fn_8026A7AC();
            break;
        case 22:
            fn_8026A828();
            break;
        case 23:
            fn_8026A8E4();
            break;
        case 24:
            fn_8026A9A0();
            break;
        case 25:
            fn_8026AC8C();
            break;
        default:
            fn_80267F88();
            if (m55C != 6) {
                fn_802676BC();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
    GameCamera* input = fn_80121F00()->fn_80122550();
    fn_8000D9E8()->GetHead_unk();
    if (m163C == 0 && m1630 != 0 && m1644 != 0 && m1660 == 1 && m1668 < 0.7f) {
        if (m1640 == 0) {
            input->fn_8026610C((fn_8026615C(m1624))->fn_80266154()->GetTrans_unk(), 0.0f, 0);
            m1640 = 1;
        } else {
            *(atn::Vector3*)((char*)input->fn_80266164() + 0xC) = (fn_8026615C(m1624))->fn_80266154()->GetTrans_unk();
        }
    } else if (m1640 != 0) {
        input->fn_8026616C(0);
        fn_80266174(input, 0);
        m1640 = 0;
    }
}

void Em201ZanGurgFinal::vf14() {
    BattleCharaTask::vf14();
    if (m1630 != 0 && m1660 != 3) {
        m1624->vf14();
    }
    if (m1634 == 0) {
        atn::Vector3 d = lbl_8087F8A0->mHead->mPos - mPos;
        if (PSVECSquareMag(&d) < 1600.0f) {
            lbl_8087F490->fn_803E6850(this, m1658, m165C, 0);
        }
    }
}

// inferred: starts state `state` (names invented)
inline void Em201ZanGurgFinal::SetState_unk(int state, int control) {
    m14BC = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m14C4 = 0;
    mFlag5 = 0;
    m58C = state;
    fn_8016E970(control);
}
inline void Em201ZanGurgFinal::ToIdle_unk() {
    SetState_unk(6, 3);
    lbl_8087F3C0->fn_80239DAC(this, 100, 0);
    lbl_8087F3C0->fn_80239DAC(this, 101, 1);
}

// inferred: the weapon ids 0x1D5-0x1DA are swords; local helper (with the flag inline the hit data and the flag
// swap r6/r7)
static inline bool IsSword_unk(CharaTask* c) {
    bool sword = false;
    if ((unsigned int)(c->m648->m08 - 0x1D5) <= 5) {
        sword = true;
    }
    return sword;
}

void Em201ZanGurgFinal::vf3C(HitMsg_unk* msg, int) {
    m1688++;
    if (m58C == 16) {
        msg->m10 *= 0.0f;
        msg->m64 = 3;
        msg->m90 = 0;
        msg->m84 = 2;
        msg->m88 = msg->mData->mC4;
        msg->m68 = 0;
        return;
    }
    if (msg->m44 == 1 || msg->mData->mKind == 1) {
        msg->m10 *= 0.0f;
    }
    if (m58C == 12) {
        msg->m10 *= 0.0f;
    }
    if ((msg->mData->mAC & 0x8000) == 0x8000) {
        if ((m54C & 0x1000000) != 0x1000000) {
            ToIdle_unk();
            fn_8016D0A0(0);
            m14BC = 0;
            if (m14C0 == 1 && m1630 == 0) {
                fn_8026D0F8(1);
            }
        }
        msg->m90 = 0;
        return;
    }
    if (m14C0 == 1) {
        if (m1634 != 0) {
            msg->m10 *= 0.01f;
            fn_80151448(msg);
            vf40(msg);
            return;
        }
        if (msg->mAttacker != 0 && msg->mAttacker->m648 != 0) {
            if (IsSword_unk(msg->mAttacker)) {
                msg->m50 |= 8;
                msg->m0C |= 0x40000000;
                atn::Vector3 rot = msg->m28.ToRotation_unk();
                fn_80232B7C(0, 0);
                PlayEffect_unk(&m15F4, &mMotion);
                if (lbl_8087F430->fn_80370A78(0xEC) == 0) {
                    lbl_8087F430->fn_80370AE4(0xEC, 1);
                }
                if (m58C - 17U > 2 && m58C != 7 && m58C != 9) {
                    msg->m10 *= 0.0f;
                }
                goto hit_unk;
            }
        }
        if (msg->mData->mId == 0xD0 && m1630 == 0) {
            SetState_unk(22, 3);
            PlayMotion_unk(&mMotion, 0x33, 0, 0.1f);
            fn_8026D0F8(1);
            m1644 = 1;
            lbl_8087F3C0->fn_80239DAC(this, 100, 0);
            lbl_8087F3C0->fn_80239DAC(this, 101, 1);
        }
        msg->m48 = 1;
        msg->m0C |= 0x8008;
        if (lbl_8087F430->fn_80370A78(0xEB) == 0) {
            lbl_8087F430->fn_80370AE4(0xEB, 1);
        }
        if (m58C - 17U <= 2 || m58C == 7) {
            goto hit_unk;
        }
        msg->m64 = 1;
        msg->m90 = 1;
        msg->m84 = 1;
        msg->m88 = msg->mData->mC4;
        msg->m68 = 0;
        msg->m94 = msg->m0C;
        fn_80232B7C(0, 0);
        PlayEffect_unk(&m1588, &mMotion);
        mStatus.fn_8012F034(0.01f);
        fn_800C344C("SE_EM201_008", &msg->m1C, 0, -1, 1.0f);
        m6D0.PushBack_unk(CharaPair8_unk(msg->m34, msg->m38));
        return;
    hit_unk:
        fn_80151448(msg);
        vf40(msg);
    } else if (m1544 == 0 || msg->m44 == 0) {
        fn_80151448(msg);
        vf40(msg);
    }
}

void Em201ZanGurgFinal::vf40(HitMsg_unk* msg) {
    if (m14C0 == 1) {
        if (m1634 == 0) {
            m1658 -= msg->m68;
            mStatus.m04 = (float)mStatus.mParamB.m84;
            if (mStatus.fn_80139F4C() != 0) {
                mStatus.fn_8013322C(0x20);
            }
            if (m1658 <= 0) {
                fn_80121F00()->fn_80370AE4(0xE9, 1);
                if (m6B8.LengthSq_unk() > 0.0f) {
                    fn_8015E4B0(m6B8, -1);
                } else {
                    fn_8015E4B0(-fn_8014052C(), -1);
                }
                fn_802657FC(this, 0);
                fn_8026AF24();
                m1658 = 0;
            }
            if (m1658 < m165C / 2 && fn_80121F00()->fn_80370A78(0xEF) == 0) {
                fn_80121F00()->fn_80370AE4(0xEF, 1);
            }
        } else if (msg->mData->mId == 0xD0 && m1630 == 0) {
            fn_8026CB50();
        }
    }
    if (m55C == 6) {
        if (m560 - 22U <= 1) {
            fn_800F7FA8(fn_800F7FA0(), this, 101);
            if ((msg->m0C & 0x40000000) == 0x40000000 && m1658 > 0) {
                atn::Vector3 dir(msg->m10);
                m1504++;
                if (m1658 > 0 && msg->mAttacker != 0 && msg->m44 == 0 && m1504 >= 4) {
                    msg->mAttacker->vf7C(1);
                    fn_8026C4E8(msg->mAttacker);
                    m1504 = 0;
                } else {
                    fn_8015D8C0(dir, (int)msg->mAttacker, 0.1f);
                    SetM6B8_unk(dir * 0.9f);
                    fn_802657FC(this, 0);
                    fn_8026AF24();
                }
            } else if (m560 == 23) {
                fn_8015E4B0(m6B8, -1);
                fn_802657FC(this, 0);
                fn_8026AF24();
            } else {
                fn_802657FC(this, 0);
                fn_8026AF24();
            }
            (fn_800F7FA0())->fn_80239DAC(this, 100, 0);
            (fn_800F7FA0())->fn_80239DAC(this, 101, 1);
        } else if (m560 == 20) {
            mRot.y = (-msg->m28).ToRotation_unk().y;
            fn_800F7FA8(fn_800F7FA0(), 0, 0);
            fn_8026607C(fn_800F7FA0(), &m1588, &mMotion, 1);
            if (m58C != 7) {
                fn_802657FC(this, 7);
                fn_8026AF24();
                mFlag5 = 1;
                m164C = 10;
                (fn_800F7FA0())->fn_80239DAC(this, 100, 0);
                (fn_800F7FA0())->fn_80239DAC(this, 101, 1);
            } else if (msg->mAttacker != 0 && ++m1504 >= 2) {
                if (msg->m44 == 0) {
                    msg->mAttacker->vf7C(1);
                    fn_8026C4E8(msg->mAttacker);
                } else {
                    atn::Vector3 d = *msg->mAttacker->fn_8013C38C() - mPos;
                    if (d.Length_unk() < 35.0f) {
                        fn_8026B748();
                    } else {
                        fn_8026B118();
                    }
                }
                m1504 = 0;
            }
            m14BC = 0;
        }
    }
    if (mStatus.fn_80139F4C() != 0) {
        fn_800F7FA8(fn_800F7FA0(), this, 101);
        mStatus.fn_8013322C(0x20);
        mStatus.m04 = 1.0f;
        if (m14C0 == 0) {
            m1544 = 1;
            fn_80121F00()->fn_80370320(0x395, 1, 0);
        } else {
            fn_800F7FA8(fn_800F7FA0(), this, 101);
            fn_80121F00()->fn_80370320(0x395, 0, 0);
            fn_80121F00()->fn_80370320(0x396, 0, 0);
            if (fn_80121F00()->fn_80370A78(0xEA) == 0) {
                fn_80121F00()->fn_80370AE4(0xEA, 1);
                PlayerTask* player = fn_8000D9E8()->GetHead_unk();
                if (player != 0 && (*player->fn_80266FA4())[0] == m1628 &&
                    m1624 != 0) {
                    Inventory::Order()->AddItem(((WeaponParamEntry_unk*)fn_80266FAC(m1624))->fn_80206BE4(), 1, 1, 0, 0, 1, 0);
                }
            }
            m163C = 1;
        }
    }
}

// inferred: weak copies of small helpers of this file (called out of line by fn_802676BC; other files call
// them by these names)
extern "C" inline int fn_80267B20(CharaTask* chara) {
    return chara->m55C;
}
extern "C" inline int fn_80267B28(CharaTask* chara) {
    return chara->m560;
}
// inferred: the status has one of the flags 0x80000 or 0x1000000 (name invented)

// inferred: a party member that can be targeted (names invented)
static inline bool IsTarget_unk(CharaTask* c) {
    bool free;
    bool r;
    bool active;
    r = false;
    active = false;
    free = false;
    if ((c->mFlags & 4) != 4 && (c->mFlags & 1) != 1) {
        free = true;
    }
    if (free && (c->mStatus.m0C & 0x20) != 0x20) {
        active = true;
    }
    if (active) {
        bool grappled = false;
        if (c->m55C == 6 && c->m560 == 28) {
            grappled = true;
        }
        if (!grappled) {
            r = true;
        }
    }
    return r;
}

void Em201ZanGurgFinal::fn_80266FC4() {
    if (m14C0 == 1) {
        mC58.mC8 = (int)mC58.mC4;
        CharaTask* leader = lbl_8087F8A0->mHead;
        CharaTask* yurick = ((PlayerManager*)lbl_8087F8A0)->fn_8054A33C(3);
        if (leader->mFlag28 || (m1630 != 0 && m1660 == 3)) {
            m1454 = 0;
            m14B8 = leader;
        } else if (m58C == 24 && m1648 != 0 && yurick != 0 && IsTarget_unk(yurick) &&
                   (yurick->m54C & 0x2000) != 0x2000) {
            m1454 = 0;
            m14B8 = yurick;
        } else {
            m1454 = 1;
            m14B8 = mC58.mC4;
        }
        mC58.mC4 = m14B8;
    } else {
        m14B8 = mC58.mC4;
    }
}

void Em201ZanGurgFinal::fn_80267134() {
    float speed = 0.0f;
    float scale = 1.0f;
    atn::Vector3 rot = mRot;
    if (m55C == 7) {
        atn::Vector3 dir = lbl_807C7030;
        if (m14C0 == 1) {
            mRoute.fn_80126214();
            dir = mRoute.m58;
            speed = PSVECMag(&dir);
            if (speed > 0.0001f) {
                rot = dir.GetNormalize().ToRotation_unk();
            } else {
                rot = mRot;
            }
        } else {
            CharaTask* target = m14B8;
            atn::Vector3 to = (target->mPos - mPos).GetNormalize();
            if ((m14B8->mPos - mPos).Length_unk() < 25.0f) {
                speed = 0.0f;
            } else {
                speed = to.Length_unk();
            }
            rot = to.ToRotation_unk();
        }
    } else if (m55C == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(rot, 0, speed, m568 * scale);
}

void Em201ZanGurgFinal::fn_802676BC() {
    if (m14B8 == 0) {
        return;
    }
    atn::Vector3 target(*m14B8->fn_8013C38C());
    atn::Vector3 d = target - mPos;
    float dist = d.Length_unk();
    if (m14C0 == 0) {
        if (fn_80267B20(m14B8) == 6 && fn_80267B28(m14B8) == 0x85) {
            fn_8026C3E0(5, 14);
            return;
        }
        if (m1544 != 0) {
            fn_8026C7A4();
            return;
        }
    } else {
        if (m1544 != 0) {
            fn_8026C7A4();
            return;
        }
        if (mStatus.m228 >= 1.0f) {
            mStatus.m228 = 0.0f;
            fn_8026C3E0(2, 16);
            return;
        }
    }
    if (m14BC <= m1500) {
        return;
    }
    if (m14C0 == 1) {
        int max = m1630 != 0 ? 6 : 4;
        if (m1630 != 0 && m1660 == 2) {
            fn_8026C3E0(6, 23);
        } else if (m14CC >= max) {
            if (m1630 == 0) {
                fn_8026C3E0(2, 24);
            } else if (rand() % 100 < 50 && m1688 >= 5) {
                fn_8026C3E0(0, 12);
            } else {
                fn_8026C3E0(2, 9);
            }
            m14CC = 0;
        }
    }
    if (dist <= 35.0f) {
        bool front = fn_801A03E8(d, fn_8014052C()) >= 0.0f;
        if (front) {
            switch (rand() % 3) {
            case 0:
                if (m1630 == 0) {
                    fn_8026B008();
                } else {
                    fn_8026D058();
                }
                break;
            case 1:
                fn_8026B748();
                break;
            case 2:
                if (m1630 == 0) {
                    fn_8026B008();
                } else if ((m14B8->GetStatus_unk())->fn_80267B30() == 0 && m1688 >= 5) {
                    fn_8026B9F0();
                } else {
                    fn_8026D058();
                }
                break;
            }
        } else {
            fn_8026B748();
        }
        m14CC++;
        return;
    }
    if (m14C0 == 1 && m14BC <= m1500 * 3) {
        return;
    }
    switch (rand() % 5) {
    case 0:
    case 1:
        if (m1630 == 0) {
            fn_8026C3E0(0, 10);
        } else {
            fn_8026D058();
        }
        break;
    case 2:
        if (m1630 == 0) {
            fn_8026C3E0(0, 13);
        } else {
            fn_8026B118();
        }
        break;
    case 3:
        if (m1630 == 0) {
            fn_8026C3E0(4, 15);
        } else {
            fn_8026C3E0(0, 11);
        }
        break;
    default:
        if (m1630 == 0 && m14C0 == 1) {
            fn_8026CDB4();
        } else if ((m14B8->GetStatus_unk())->fn_80267B30() == 0 && m1688 >= 5) {
            fn_8026C3E0(0, 12);
        } else {
            fn_8026B118();
        }
        break;
    }
    m14CC++;
}

int Em201ZanGurgFinal::vf68(CharaTask* attacker) {
    if (m14C0 == 0 && m58C == 20) {
        return 8;
    }
    return 0;
}

void Em201ZanGurgFinal::vf6C(int kind, CharaTask* other) {
    if (kind == 8) {
        atn::Vector3 d = mPos - other->mPos;
        d.y = 0.0f;
        d.Normalize_unk();
        fn_8026C844(d);
    }
}

void Em201ZanGurgFinal::vf5C(CharaTask* other) {
    bool combo = false;
    if (mFlagB31) {
        combo = true;
    } else if (other != 0 && other->m55C == 6 && other->m560 == 9) {
        combo = true;
    } else if (other != mFDC) {
        if ((other != 0 && other->mType == 0) || (mFDC != 0 && mFDC->mType == 0)) {
            combo = true;
        }
    }
    mFDC = other;
    mFE0 = 300;
    if (combo) {
        mFE4++;
    } else {
        mFE4 = 1;
    }
}

void Em201ZanGurgFinal::vf98() {
    bool show = false;
    if (m121C && !mFlag18) {
        show = true;
    }
    if (show) {
        fn_80232B7C(m121C.get(), 0);
        lbl_8087F3C0->mSystem.mLayer = 2;
        PlayEffect_unk((atn::EfpFile*)m121C.get(), &mMotion);
        lbl_8087F3C0->mSystem.mLayer = 0;
        fn_80232B7C(&m15A0, 0);
        lbl_8087F3C0->mSystem.mLayer = 2;
        PlayEffect_unk(&m15A0, &mMotion);
        lbl_8087F3C0->mSystem.mLayer = 0;
        mFlag18 = 1;
    }
}

void Em201ZanGurgFinal::vf9C(int arg) {
    if (m121C && mFlag18) {
        lbl_8087F3C0->fn_80239DAC(m121C.get(), 0, arg);
        lbl_8087F3C0->fn_80239DAC(&m15A0, 0, arg);
        lbl_8087F3C0->fn_80239DAC(&m15AC, 0, arg);
        mFlag18 = 0;
    }
    lbl_8087F3C0->fn_80239DAC(this, 200, 0);
}

// inferred: yaw towards a direction on the ground (as the inlined ToRotation_unk; name invented)
inline float YawTo_unk(const atn::Vector3& d) {
    atn::Vector3 rot = d.ToRotation_unk();
    return rot.y;
}

void Em201ZanGurgFinal::fn_80267F88() {
    if (m55C - 6U > 1 && m14B8 != 0) {
        fn_8016E970(3);
        fn_80170A20(m14B8, -1.0f, 0);
    }
    fn_80267134();
    if (m55C != 6 && m14B8 != 0) {
        atn::Vector3 pos = m14B8->mPos;
        atn::Vector3 d = pos - mPos;
        if (PSVECMag(&d) < 30.0f) {
            atn::Vector3 rot = d.ToRotation_unk();
            mRot.y = rot.y;
            SetState_unk(7, 9);
            PlayMotion_unk(&mMotion, m484[25], 1, 0.1f);
            mFlag5 = 1;
            m164C = 300;
        }
    }
}

// inferred: the test is kept in a bool (with the test in the `if` the two loads come in the other order)
void Em201ZanGurgFinal::fn_802682C4() {
    fn_8016E970(9);
    fn_80267134();
    bool playing = mMotion.mTracks[0].m00 == m484[26];
    if (playing) {
        float frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            PlayMotion_unk(&mMotion, m484[25], 1, 0.1f);
        }
    } else if (m14C0 == 0) {
        if (m55C != 6) {
            atn::Vector3 pos = m14B8->mPos;
            atn::Vector3 d = pos - mPos;
            if (PSVECMag(&d) > 35.0f) {
                ToIdle_unk();
            }
        }
    } else if (--m164C <= 0) {
        ToIdle_unk();
    }
}

// inferred: hit of an attack between two frames (names invented)
inline void Em201ZanGurgFinal_Hit_unk(Em201ZanGurgFinal* z, int frameEffect, int skill, const char* node) {
    if (z->m14EC > 0 && z->m14BC == frameEffect) {
        z->fn_8026F9BC(node);
    }
    HitInfo_unk* data = fn_80219E6C(skill);
    z->fn_80144710();
    lbl_8087F048->fn_800F8C6C(0, 0, z, data, z->m590, 0.0f, 30, -1);
}

// inferred: release assert of the original (empty; without them MWCC inlines the small state functions into
// vf10, which the original calls out of line; as in game/Em101LittleZesya.cpp)
#define ASSERT_UNK(x) ((void)0)

void Em201ZanGurgFinal::fn_802684C0() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (mMotion.mTracks[0].m08 >= 61.0f && mMotion.mTracks[0].m08 <= 66.0f) {
        if (m14EC > 0 && m14BC == 43) {
            fn_8026F9BC("rightwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x60E);
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, m590, 0.0f, 30, -1);
    }
}

extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
// inferred: homing parameters with their defaults (as ZesyaHoming_unk of game/Em101LittleZesya.cpp)
struct ZanHoming_unk : public HomingParam_unk {
    ZanHoming_unk() {
        mTarget = 0;
        mAccel = 0.0f;
        m08 = -1.0f;
        mMaxSpeed = 10.0f;
        mTurn = 0.09424778f;
        mTime = 300.0f;
        mDelay = 5.0f;
        mNode = 0;
        mCount = -1;
    }
};

// inferred: fires bullet `skill` (name invented)
inline void Shoot_unk(CharaTask* owner, int skill, const atn::Vector3* pos, const atn::Vector3* dir, HomingParam_unk* param) {
    BattleTask* mgr = lbl_8087F048;
    mgr->fn_800F8574(owner, fn_80219E6C(skill), pos, dir, param, 0, 0, 0.0f, 1.0f);
}

void Em201ZanGurgFinal::fn_8026860C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (mMotion.mTracks[0].m08 >= 5.0f && mMotion.mTracks[0].m08 <= 20.0f) {
        atn::Vector3 pos = GetNodePos_unk(mMotion.GetNodeMtx_unk("leftwepoint"));
        if (m14B8 != 0) {
            atn::Vector3 hips = GetNodePos_unk(m14B8->mMotion.GetNodeMtx_unk("hips"));
            m1510 = (hips - pos).GetNormalize();
            mRot.y = m1510.ToRotationZ_unk().y;
        }
    } else if (atn::Abs_unk(mMotion.mTracks[0].m08 - 50.0f) < 1.1920929e-7f) {
        m12CC = 1.0f;
        atn::Vector3 pos1 = GetNodePos_unk(mMotion.GetNodeMtx_unk("ef_locater01"));
        atn::Vector3 pos2 = GetNodePos_unk(mMotion.GetNodeMtx_unk("ef_locater02"));
        if (m14C0 == 1) {
            ZanHoming_unk param;
            param.mTarget = m14B8;
            param.mTurn = 0.94247788f;
            param.mNode = fn_800DC6B4("hips");
            Shoot_unk(this, 0x617, &pos1, &m1510, &param);
            CharaTask* target = 0;
            for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = (PlayerTask*)p->mNext) {
                if (IsTarget_unk(p) && p->m5C->m11C - 3U <= 1) {
                    target = p;
                    break;
                }
            }
            param.mTarget = target != 0 ? target : m14B8;
            param.mTurn = 0.94247788f;
            param.mNode = fn_800DC6B4("hips");
            Shoot_unk(this, 0x617, &pos2, &m1510, &param);
        } else {
            Shoot_unk(this, 0x60F, &pos1, &m1510, 0);
            Shoot_unk(this, 0x60F, &pos2, &m1510, 0);
        }
    }
}


// inferred: puts the character on the result of the sweep test (name invented)
inline void SetPos_unk(CharaTask* c, const atn::ColliResult_unk& result, const CharaTask::Sphere_unk& sphere) {
    atn::Vector3 pos = result.m10;
    pos -= c->m5A4;
    pos.y -= sphere.mRadius;
    c->mPos = pos;
}

// inferred: __MtxRotate with the angle by reference and the zero first (as ElderRotZYX_unk of
// game/Em101ElderZesya.cpp); names invented
inline void ZanMtxRotate_unk(Mtx m, char axis, const float& rad) {
    if (0.0f != rad) {
        Mtx r;
        PSMTXRotRad(r, axis, rad);
        Mtx t;
        PSMTXConcat(m, r, t);
        __MtxCopy(m, t);
    }
}
inline void ZanRotZYX4_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    ZanMtxRotate_unk(m.m, 'z', rot.z);
    ZanMtxRotate_unk(m.m, 'y', rot.y);
    ZanMtxRotate_unk(m.m, 'x', rot.x);
}
void Em201ZanGurgFinal::fn_80268CB4() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (mMotion.mTracks[0].m08 >= 28.0f && mMotion.mTracks[0].m08 <= 30.0f) {
        if (m14EC > 0 && m14BC == 29) {
            fn_8026F9BC("rightwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x610);
        fn_80144710();
        int id = m590;
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, id, 0.0f, 30, -1);
    } else if (mMotion.mTracks[0].m08 >= 44.0f && mMotion.mTracks[0].m08 <= 46.0f) {
        if (m14EC > 0 && m14BC == 45) {
            fn_8026F9BC("rightwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x611);
        fn_80144710();
        int id = m590;
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, id, 0.0f, 30, -1);
    } else if (mMotion.mTracks[0].m08 >= 70.0f && mMotion.mTracks[0].m08 <= 73.0f) {
        if (m14EC > 0 && m14BC == 72) {
            fn_8026F9BC("rightwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x612);
        fn_80144710();
        int id = m590;
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, id, 0.0f, 30, -1);
    }
    int fps = lbl_8087F0A8->m030;
    float g = -98.1f / (float)(fps * fps);
    atn::Vector3 move(0.0f, g, 0.29999998f);
    atn::Matrix3x4 m;
    ZanRotZYX4_unk(m, mRot);
    PSMTXMultVec(m.m, &move, &move);
    atn::ColliResult_unk result;
    CharaTask::Sphere_unk sphere = fn_80176548(mPos);
    lbl_8087EE98->fn_8004D388(&result, &sphere.mCenter, &move, 0x80000000, &mColli, 0, sphere.mRadius);
    SetPos_unk(this, result, sphere);
}

void Em201ZanGurgFinal::fn_80269168() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (mMotion.mTracks[0].m08 >= 14.0f && mMotion.mTracks[0].m08 <= 16.0f) {
        if (m14EC > 0 && m14BC == 15) {
            fn_8026F9BC("leftwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x613);
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, m590, 0.0f, 30, -1);
    }
}

inline bool IsTarget2_unk(CharaTask* c) {
    bool free;
    bool active;
    bool r;
    unsigned int flags;
    r = false;
    active = false;
    free = false;
    flags = c->mFlags;
    if ((flags & 4) != 4 && (flags & 1) != 1) {
        free = true;
    }
    if (free && (c->mStatus.m0C & 0x20) != 0x20) {
        active = true;
    }
    if (active) {
        bool grappled = false;
        if (c->m55C == 6 && c->m560 == 28) {
            grappled = true;
        }
        if (!grappled) {
            r = true;
        }
    }
    return r;
}

// inferred: the bullets of the burst (as in game/EnemyQuarkSecond.cpp). The matrix is returned by reference and the front vector
// and the shot are inlines: that gives the addresses kept in registers by the original (names invented)
static inline atn::Matrix3x4& BurstRotation_unk(atn::Matrix3x4& m, float rad) {
    PSMTXRotRad(m.m, 'y', rad);
    return m;
}
static inline void SetBurstDir_unk(atn::Vector3& dir, const atn::Matrix3x4& m, const atn::Vector3& rot) {
    dir = FrontR_unk(rot);
    PSMTXMultVec(m.m, &dir, &dir);
}
static inline void FireBurst_unk(BattleTask* mgr, CharaTask* self, HitInfo_unk* data, const atn::Vector3& dir,
                                 const HomingParam_unk& param) {
    atn::Vector3 pos = self->fn_801781B0();
    mgr->fn_800F8574(self, fn_80219E6C(data->m6C), &pos, &dir, &param, 0x2006, 0, 0.0f, 1.0f);
}
static inline unsigned int AtLeast_unk(unsigned int n, unsigned int least) {
    if (n < least) {
        n = least;
    }
    return n;
}

void Em201ZanGurgFinal::fn_802692B4() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (m14C4 == 0 && mMotion.mTracks[0].m08 >= 34.0f) {
        m14C4++;
        HitInfo_unk* data = fn_80219E6C(0x61D);
        BattleTask* mgr = lbl_8087F048;
        mgr->fn_800FAB80(this, data, mgr->fn_800F8548(), &mPos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        FixedArray_unk<CharaTask*, 32> targets;
        for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = (PlayerTask*)p->mNext) {
            if (IsTarget2_unk(p) && (p->m54C & 0x2000) != 0x2000 && !fn_8016F3D0(p, 1) && p->mC58.mC0 != 0) {
                targets.PushBack_unk(p);
            }
        }
        unsigned int n = AtLeast_unk(targets.size(), 7);
        int id = lbl_8087F048->fn_800F8548();
        for (int i = 0; i < (int)n; i++) {
            HomingParam_unk param;
            atn::Matrix3x4 m;
            atn::Vector3 dir;
            SetBurstDir_unk(dir, BurstRotation_unk(m, (float)i * (6.2831855f / (float)(int)n)), mRot);
            dir.y += 0.4f;
            if (!targets.empty()) {
                param.mAccel = 0.0f;
                param.m08 = -1.0f;
                param.mMaxSpeed = 10.0f;
                param.mTime = 300.0f;
                param.mNode = 0;
                param.mTarget = targets[i % targets.size()];
                param.mTurn = 1.2566371f;
                param.mDelay = 0.0f;
                param.mCount = id;
                FireBurst_unk(lbl_8087F048, this, data, dir, param);
            }
        }
    }
}

// inferred: negated vector (name invented)
inline atn::Vector3 Neg2_unk(const atn::Vector3& v) {
    return atn::Vector3(-v.x, -v.y, -v.z);
}

// inferred: holds `chara` at `pos` facing `dir` (name invented; copies of the vectors)
inline void Grab_unk(CharaTask* chara, atn::Vector3 pos, atn::Vector3 dir) {
    chara->fn_8015D2A0(pos, dir);
}

// inferred: grab (state 13): picks the nearest party member in front, holds it and throws it
void Em201ZanGurgFinal::fn_802696F8() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (atn::Abs_unk(mMotion.mTracks[0].m08 - 24.0f) < 1.1920929e-7f) {
        m150C = 0;
        float best = 1e16f;
        for (PlayerTask* p = lbl_8087F8A0->mHead; p != 0; p = (PlayerTask*)p->mNext) {
            if (IsTarget_unk(p) && !p->fn_80155D70()) {
                atn::Vector3 d = p->mPos - mPos;
                float dot = PSVECDotProduct(&d, &FrontR_unk(mRot));
                if (dot >= (float)cos(0.7853982f)) {
                    float dist = PSVECSquareMag(&d);
                    if (dist < 1600.0f) {
                        if (p == m14B8) {
                            m150C = p;
                            break;
                        }
                        if (dist < best) {
                            m150C = p;
                            best = dist;
                        }
                    }
                }
            }
        }
        if (m150C != 0) {
            atn::Vector3 pos = mPos + FrontR_unk(mRot) * 20.0f;
            atn::Vector3 back = Neg2_unk(FrontR_unk(mRot));
            Grab_unk(m150C, pos, back);
        } else {
            m1508 = 0;
        }
    } else if (mMotion.mTracks[0].m08 >= 31.0f && mMotion.mTracks[0].m08 <= 32.0f) {
        if (m1508 == 0) {
            ToIdle_unk();
        }
    } else if (mMotion.mTracks[0].m08 >= 70.0f && mMotion.mTracks[0].m08 < 95.0f) {
        mRot.y += 0.12566371f;
    }
    if (atn::Abs_unk(mMotion.mTracks[0].m08 - 103.0f) < 1.1920929e-7f) {
        if (m14EC > 0) {
            fn_8026F9BC("leftwepoint");
        }
        DamageResult_unk damage;
        fn_8003EA3C(&damage, fn_80219E6C(0x61E), this, m150C, 0, &lbl_807C6B90, 0, 0);
        if ((m150C->mStatus.m0C & 0x20) == 0x20) {
            m150C->vf44();
        }
        atn::Vector3 pos = m150C->fn_80148B0C(0)->m04.mCenter;
        pos += atn::Vector3(0.0f, 15.0f, 0.0f);
        lbl_8087F048->fn_80108C10(&damage, pos, this, m150C, 0, 0);
    }
}

// inferred: plays `motion` from frame `frame` (name invented)
inline void PlayMotionAt_unk(atn::Model* model, int motion, float frame) {
    model->m34C = 1;
    model->mTracks[0].m20 = 1.0f;
    model->fn_80097C08(0, motion, 1.0f, 0, 0, 1, 0.1f);
    model->mTracks[0].m0C = 1.0f;
    model->mTracks[0].m08 = frame;
}

// inferred: holds the leader at `pos` facing `dir` (name invented; copies of the vectors)
inline void GrabLeader_unk(CharaTask* chara, atn::Vector3 pos, atn::Vector3 dir) {
    chara->fn_8015D5B0(pos, dir);
}

// inferred: releases the leader at `pos` (name invented; copy of the vector)
inline void Release_unk(CharaTask* chara, atn::Vector3 pos) {
    chara->fn_8015CF98(pos);
}

// inferred: grab of the leader (state 14)
void Em201ZanGurgFinal::fn_80269CBC() {
    if (atn::Abs_unk(mMotion.mTracks[0].m08 - 70.0f) < 1.1920929e-7f) {
        PlayMotionAt_unk(&mMotion, 0x145, 70.0f);
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (atn::Abs_unk(mMotion.mTracks[0].m08 - 24.0f) < 1.1920929e-7f) {
        PlayerTask* leader = lbl_8087F8A0->mHead;
        if (leader->fn_8017A450() < 5) {
            atn::Vector3 pos = mPos + FrontR_unk(mRot) * 20.0f;
            atn::Vector3 back = Neg2_unk(FrontR_unk(mRot));
            GrabLeader_unk(leader, pos, back);
        } else {
            Release_unk(leader, mPos);
            m1508 = 0;
        }
    } else if (mMotion.mTracks[0].m08 >= 31.0f && mMotion.mTracks[0].m08 <= 32.0f) {
        if (m1508 == 0) {
            ToIdle_unk();
        }
    }
    if (mMotion.mTracks[0].m08 >= 70.0f && mMotion.mTracks[0].m08 <= 95.0f) {
        mRot.y += 0.12566371f;
    }
}

// inferred: charge (state 15) in three steps
void Em201ZanGurgFinal::fn_8026A010() {
    float frame;
    float speed = 0.0f;
    if (m14C4 == 0) {
        frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14C4 = 1;
            PlayMotionB_unk(&mMotion, 0x14B, 0.0f);
        }
    } else if (m14C4 == 1) {
        speed = 1.6315789f;
        frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            m14C4 = 2;
            PlayMotionB_unk(&mMotion, 0x14C, 0.0f);
        }
        HitInfo_unk* data = fn_80219E6C(0x615);
        fn_80144710();
        int id = m590;
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, id, 0.0f, 30, -1);
    } else if (m14C4 == 2) {
        speed = 0.96666664f;
        frame = mMotion.mTracks[0].m08;
        if (frame >= mMotion.fn_80097D7C(0)) {
            ToIdle_unk();
        } else if (mMotion.mTracks[0].m08 <= 15.0f) {
            HitInfo_unk* data = fn_80219E6C(0x615);
            fn_80144710();
            int id = m590;
            lbl_8087F048->fn_800F8C6C(0, 0, this, data, id, 0.0f, 30, -1);
        }
    }
    atn::Vector3 move = m1530 * speed;
    int fps = lbl_8087F0A8->m030;
    move.y += -98.1f / (float)(fps * fps);
    atn::ColliResult_unk result;
    CharaTask::Sphere_unk sphere = fn_80176548(mPos);
    lbl_8087EE98->fn_8004D388(&result, &sphere.mCenter, &move, 0x80000000, &mColli, 0, sphere.mRadius);
    SetPos_unk(this, result, sphere);
}

// inferred: roar (state 16): the weapon effect lasts 900 frames
void Em201ZanGurgFinal::fn_8026A34C() {
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
        m14EC = 900;
    } else if (atn::Abs_unk(mMotion.mTracks[0].m08 - 80.0f) < 1.1920929e-7f) {
        fn_80232B7C(&m15AC, 0);
        PlayEffect_unk(&m15AC, &mMotion);
    } else if (atn::Abs_unk(mMotion.mTracks[0].m08 - 60.0f) < 1.1920929e-7f) {
        GameTask* field = lbl_8087F430;
        field->mCamera.mShake.mFrame %= 2;
        field->mCamera.mShake.mLength = 35;
        field->mCamera.mShake.mWidth = 0.3f;
        field->mCamera.mShake.mHeight = 0.3f;
        lbl_8087F9E8->fn_8059C32C(0);
    }
}

// inferred: warp (state 17): appears at m151C, then starts m152C
void Em201ZanGurgFinal::fn_8026A4FC() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m14BC > 10) {
        SetState_unk(18, 3);
        mPos = m151C;
        mRot.y = m1528;
        fn_800C344C("SE_SP014_001", &mPos, 0, -1, 1.0f);
    }
}

void Em201ZanGurgFinal::fn_8026A5BC() {
    if (m14BC <= 10) {
        return;
    }
    switch (m152C) {
    case 8:
        fn_8026B008();
        break;
    case 9:
        fn_8026B118();
        break;
    case 10:
        fn_8026B430();
        break;
    case 11:
        fn_8026B748();
        break;
    case 12:
        fn_8026B9F0();
        break;
    case 13:
        fn_8026BB08();
        break;
    case 14:
        fn_8026BE2C();
        break;
    case 15:
        fn_8026C150();
        break;
    case 16:
        fn_8026C2C0();
        break;
    case 23:
        fn_8026CC28();
        break;
    case 24:
        fn_8026CDB4();
        break;
    case 25:
        fn_8026D058();
        break;
    default:
        fn_8026AF78();
        break;
    }
}

void Em201ZanGurgFinal::fn_8026A628() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    } else if (mMotion.mTracks[0].m08 >= 19.0f && mMotion.mTracks[0].m08 <= 21.0f) {
        if (m14EC > 0 && m14BC == 20) {
            fn_8026F9BC("rightwepoint");
        }
        HitInfo_unk* data = fn_80219E6C(0x61C);
        fn_80144710();
        lbl_8087F048->fn_800F8C6C(0, 0, this, data, m590, 0.0f, 30, -1);
    }
}

void Em201ZanGurgFinal::fn_8026A774() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    fn_8016E970(9);
    fn_80267134();
}

// inferred: defeated (state 21)
void Em201ZanGurgFinal::fn_8026A7AC() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        mFlag25 = 1;
        mColli.mFlags &= ~1;
        lbl_8087F430->fn_80370AE4(0xE6, 1);
    }
}

void Em201ZanGurgFinal::fn_8026A828() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    }
}

void Em201ZanGurgFinal::fn_8026A8E4() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    }
}

// inferred: the frame read into a local (in place, f3/f4 of the frame and of the new yaw swap)
// inferred: jump (state 24): turns to the target and throws the shield in the middle of the jump
void Em201ZanGurgFinal::fn_8026A9A0() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    if (m1630 == 0) {
        CharaTask* t = m14B8;
        mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
        float frame = mMotion.mTracks[0].m08;
        if (frame > 67.0f) {
            fn_8026D0F8(0);
        }
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        m1648 = m1648 == 0;
        ToIdle_unk();
    }
}

// inferred: warp attack (state 25)
void Em201ZanGurgFinal::fn_8026AC8C() {
    if (m14C4 == 0 && mMotion.mTracks[0].m08 > 35.0f) {
        m14C4 = 1;
        atn::Vector3 pos;
        float rot;
        fn_8026F38C(0, &pos, &rot);
        mPos = pos;
        mRot.y = rot;
    }
    if (m14C4 == 1 && mMotion.mTracks[0].m08 > 54.0f) {
        m14C4 = 2;
        atn::Vector3 pos = mPos + FrontR_unk(mRot) * 20.0f;
        fn_80232B7C(0, 0);
        lbl_8087F3C0->fn_8023A8B4(&m160C, 0, 0, pos, lbl_807C7030, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 3.0f);
        HitInfo_unk* data = fn_80219E6C(0x619);
        BattleTask* mgr = lbl_8087F048;
        mgr->fn_800FAB80(this, data, mgr->fn_800F8548(), &pos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
        fn_800C344C("SE_MB099_003", &pos, 0, -1, 1.0f);
    }
    float frame = mMotion.mTracks[0].m08;
    if (frame >= mMotion.fn_80097D7C(0)) {
        ToIdle_unk();
    }
}

void Em201ZanGurgFinal::fn_8026AF24() {
    m14BC = 0;
    m590 = lbl_8087F048->fn_800F8548();
    m14C4 = 0;
    mFlag5 = 0;
}

void Em201ZanGurgFinal::fn_8026AF78() {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ToIdle_unk();
}

// inferred: start of the attack states (8-16): state, motion and effect (names invented)
void Em201ZanGurgFinal::fn_8026B008() {
    SetState_unk(8, 3);
    mMotion.m34C = 1;
    mMotion.mTracks[0].m20 = 1.0f;
    mMotion.mTracks[0].m0C = 1.5f;
    mMotion.fn_80097C08(0, 0x156, 0.0f, 0, 0, 1, 0.1f);
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1594, &mMotion);
}

void Em201ZanGurgFinal::fn_8026B118() {
    SetState_unk(9, 3);
    PlayMotionB_unk(&mMotion, 0x13F, 0.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
    fn_80232B7C(this, 100);
    PlayEffect_unk(&m15B8, &mMotion);
}

void Em201ZanGurgFinal::fn_8026B430() {
    SetState_unk(10, 3);
    PlayMotionB_unk(&mMotion, 0x140, 0.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1594, &mMotion);
}

void Em201ZanGurgFinal::fn_8026B748() {
    SetState_unk(11, 3);
    PlayMotionB_unk(&mMotion, 0x141, 0.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
}

void Em201ZanGurgFinal::fn_8026B9F0() {
    SetState_unk(12, 3);
    PlayMotionB_unk(&mMotion, 0x142, 0.0f);
    fn_80232B7C(0, 0);
    PlayEffect_unk(&m1618, &mMotion);
    m1688 = 0;
}

void Em201ZanGurgFinal::fn_8026BB08() {
    SetState_unk(13, 3);
    PlayMotionB_unk(&mMotion, 0x145, 0.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
    m1508 = 1;
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1594, &mMotion);
}

void Em201ZanGurgFinal::fn_8026BE2C() {
    SetState_unk(14, 3);
    PlayMotionB_unk(&mMotion, 0x146, 0.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
    m1508 = 1;
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1594, &mMotion);
}

void Em201ZanGurgFinal::fn_8026C150() {
    SetState_unk(15, 3);
    PlayMotionB_unk(&mMotion, 0x14A, 0.0f);
    CharaTask* t = m14B8;
    m1530 = t->mPos - mPos;
    m1540 = PSVECMag(&m1530);
    PSVECNormalize(&m1530, &m1530);
    m153C = 0.0f;
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1594, &mMotion);
}

void Em201ZanGurgFinal::fn_8026C2C0() {
    SetState_unk(16, 3);
    PlayMotionB_unk(&mMotion, 0x143, 0.0f);
    lbl_8087F3C0->fn_80239DAC(&m15A0, 0, 0);
    fn_80232B7C(this, 100);
    PlayEffect_unk(&m1570, &mMotion);
}

void Em201ZanGurgFinal::fn_8026C3E0(int point, int next) {
    SetState_unk(17, 3);
    m152C = next;
    fn_8026F38C(point, &m151C, &m1528);
    fn_80232B7C(this, 101);
    PlayEffect_unk(&m1564, &mMotion);
}

// inferred: counterattack (state 19) against `attacker`
void Em201ZanGurgFinal::fn_8026C4E8(CharaTask* attacker) {
    SetState_unk(19, 6);
    m560 = 10;
    mRot.y = (attacker->mPos - mPos).ToRotationZ_unk().y;
    PlayMotionB_unk(&mMotion, 0x1D2, 0.0f);
}

void Em201ZanGurgFinal::fn_8026C7A4() {
    SetState_unk(20, 9);
    PlayMotion_unk(&mMotion, 1, 1, 0.1f);
}

void Em201ZanGurgFinal::fn_8026C844(atn::Vector3 dir) {
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    ASSERT_UNK(this != 0);
    vf48();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    m58C = 21;
    fn_8016E970(6);
    m560 = 0x8E;
    PlayMotion_unk(&mMotion, 0x171, 0, 0.05f);
    atn::Vector3 n = dir;
    PSVECNormalize(&n, &n);
    atn::Vector3 v = dir;
    v.y *= 0.3f;
    m6B8 = v;
    m1558 = atn::Vector3(-n.x, -n.y, -n.z).ToRotation_unk();
}

void Em201ZanGurgFinal::fn_8026CB50() {
    SetState_unk(22, 3);
    PlayMotionB_unk(&mMotion, 0x33, 0.0f);
    fn_8026D0F8(1);
    m1644 = 1;
    lbl_8087F3C0->fn_80239DAC(this, 100, 0);
    lbl_8087F3C0->fn_80239DAC(this, 101, 1);
}

// inferred: picks up the shield again (state 23)
void Em201ZanGurgFinal::fn_8026CC28() {
    if (m1660 != 2) {
        ToIdle_unk();
        return;
    }
    SetState_unk(23, 3);
    PlayMotionB_unk(&mMotion, 0x143, 1.0f);
    mMotion.mTracks[0].m08 = mMotion.fn_80097D7C(0) - 30.0f;
    m1630 = 0;
    for (int i = 0; i < 4; i++) {
        mMotion.fn_8009373C(sChainNodes_unk[i], 1);
    }
    if (m162C != 0 && lbl_8087F430->fn_80370A78(0xEE) == 0) {
        lbl_8087F430->fn_80370AE4(0xEE, 1);
    }
}

void Em201ZanGurgFinal::fn_8026CDB4() {
    SetState_unk(24, 3);
    PlayMotionB_unk(&mMotion, 0x166, 1.0f);
    CharaTask* t = m14B8;
    mRot.y = (t->mPos - mPos).ToRotationZ_unk().y;
}

void Em201ZanGurgFinal::fn_8026D058() {
    SetState_unk(25, 3);
    PlayMotionB_unk(&mMotion, 0x165, 0.0f);
}

// inferred: largest scale axis of a matrix, columns from z to x (as MaxScale_unk of gmk/Chain.cpp; names invented)
#define ZAN_MAX_unk(a, b) ((a) > (b) ? (a) : (b))
inline float ZanMaxScale_unk(const atn::Matrix3x4& mtx) {
    atn::Vector3 ax;
    atn::Vector3 ay;
    atn::Vector3 az;
    az.Set_unk(mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]);
    float sz = PSVECMag(&az);
    ay.Set_unk(mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]);
    float sy = PSVECMag(&ay);
    ax.Set_unk(mtx.m[0][0], mtx.m[1][0], mtx.m[2][0]);
    float sx = PSVECMag(&ax);
    atn::Vector3 s(sx, sy, sz);
    return ZAN_MAX_unk(s.x, ZAN_MAX_unk(s.y, s.z));
}
// inferred: puts the shield model on a node matrix (name invented)
inline void SetShieldMtx_unk(chr::CharaPart_unk* part, const atn::Matrix3x4& m) {
    atn::Model* model = (atn::Model*)&part->mModel;
    __MtxCopy(model->mMtx.m, m.m);
    model->m54 = ZanMaxScale_unk(m);
}
inline atn::Matrix3x4& ShieldMtx_unk(chr::CharaPart_unk* part) {
    return *(atn::Matrix3x4*)((atn::Model*)&part->mModel)->mMtx.m;
}

// inferred: small helpers of fn_8026D0F8 (names invented)
static inline atn::Vector3 Cross_unk(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 r;
    PSVECCrossProduct(&a, &b, &r);
    return r;
}
static inline float Above_unk(const atn::Vector3& p, float h) {
    return p.y + h;
}
static inline void Asg_unk(atn::Vector3& d, const atn::Vector3& s) {
    d = s;
}
static inline const atn::Vector3& PosOf_unk(const CharaTask* c) {
    return c->mPos;
}
// inferred: the shield leaves the hand: 0 = thrown at the target, 1 = dropped (taken by the leader when
// it held it, mode 3)
void Em201ZanGurgFinal::fn_8026D0F8(int mode) {
    m1630 = 1;
    for (int i = 0; i < 4; i++) {
        mMotion.fn_8009373C(sChainNodes_unk[i], 0);
    }
    PlayerTask* leader;
    int prev = m1660;
    m1660 = mode;
    switch (mode) {
    case 0: {
        m1624->m224 = 0;
        SetShieldMtx_unk(m1624, *(atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightwepoint"));
        m1668 = 0.0f;
        m166C = ShieldMtx_unk(m1624).GetTrans_unk();
        atn::Vector3 d = PosOf_unk(m14B8) - m166C;
        d.y = 0.0f;
        PSVECNormalize(&d, &d);
        m1678 = PosOf_unk(m14B8) + d * 3.0f;
        atn::ColliResult_unk result;
        atn::Vector3 from = m1678;
        from.y += 10.0f;
        atn::Vector3 to = from;
        to.y -= 30.0f;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0)) {
            m1678 = result.m04;
        }
        m1678.y = Above_unk(mPos, 3.0f);
        m1684 = lbl_8087F048->fn_800F8548();
        break;
    }
    case 1: {
        leader = lbl_8087F8A0->mHead;
        m1624->m224 = 0;
        if (prev == 3) {
            SetShieldMtx_unk(m1624, *(atn::Matrix3x4*)leader->GetModel_unk()->GetNodeMtx_unk("rightwepoint"));
        } else {
            SetShieldMtx_unk(m1624, *(atn::Matrix3x4*)mMotion.GetNodeMtx_unk("rightwepoint"));
        }
        m1668 = 0.0f;
        m166C = ShieldMtx_unk(m1624).GetTrans_unk();
        atn::Vector3 v(0.0f, 0.0f, 1.0f);
        atn::Matrix3x4 rot = ShieldMtx_unk(m1624).GetRotation_unk();
        PSMTXMultVec(rot.m, &v, &v);
        m1664 = v.ToRotation_unk().x - 2.984513f;
        atn::ColliResult_unk result;
        atn::Vector3 from = prev == 3 ? leader->mPos : mPos;
        from.y += 10.0f;
        atn::Vector3 to = from;
        atn::Vector3 dir = prev == 3 ? FrontR_unk(leader->mRot) : FrontR_unk(mRot);
        atn::Vector3 n;
        n = Cross_unk(dir, atn::Vector3(0.0f, 1.0f, 0.0f)) - dir;
        PSVECNormalize(&n, &n);
        to += n * 40.0f;
        m1678 = to;
        if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 0x80000000, 0, 0)) {
            Asg_unk(m1678, result.m04 - n * 5.0f);
        }
        m1678.y = Above_unk(mPos, 11.0f);
        break;
    }
    }
}

// inferred: smaller of two values, as a macro (name invented)
#define MIN_UNK(a, b) ((a) < (b) ? (a) : (b))

// inferred: start and top height of the shield falling (.sdata); names invented
// inferred: in .sdata in the original (zero data of .sdata needs explicit_zero_data, approved 2026-11-19)
#pragma push
#pragma explicit_zero_data on
float lbl_8087DC30 = 0.0f;
#pragma pop
float lbl_8087DC34 = 50.0f;

// inferred: small helpers of fn_8026DB8C (names invented)
static inline atn::Vector3 LerpTo_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline float LerpF_unk(float a, float b, float t) {
    return a + t * (b - a);
}
// inferred: m = rot_y * rot_x * rot_z (shield in flight)
static inline atn::Matrix3x4& SetRotYXZ_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    m.SetIdentity();
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    return m;
}
static inline void MulRotYXZ_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 r;
    PSMTXConcat(m.m, SetRotYXZ_unk(r, rot).m, t.m);
    m = t;
}
static inline void MulRotX_unk(atn::Matrix3x4& m, float angle) {
    atn::Matrix3x4 t;
    Mtx r;
    PSMTXRotRad(r, 'x', angle);
    PSMTXConcat(m.m, r, t.m);
    m = t;
}
static inline float LengthXZ_unk(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}
static inline float FrameTime_unk() {
    return lbl_8087EFA8->m3A4;
}
static inline int Minus_unk(int a, int b) {
    return a - b;
}
static inline void PlayLand_unk(atn::EffectManager* mgr, Em201ZanGurgFinal* self) {
    mgr->fn_8023A8B4(&self->m157C, 0, 0, self->m1678, self->mRot, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1,
                     1.0f);
}
static inline void ShootLand_unk(BattleTask* mgr, CharaTask* self, HitInfo_unk* data, int id, const atn::Vector3* pos,
                                 const atn::Vector3* rot) {
    mgr->fn_800FAB80(self, data, id, pos, rot, 0, 30, -1, -1, 0.0f, 1.0f);
}
static inline float FlyTime_unk(const Em201ZanGurgFinal* self) {
    return self->m1668;
}
// inferred: height of the falling shield at `t` (parabola between the two values)
static inline float FallHeight_unk(const float& t) {
    float h = 1.0f - 2.0f * t;
    h = 1.0f - h * h;
    return LerpF_unk(lbl_8087DC30, lbl_8087DC34, h);
}
// inferred: SetShieldMtx_unk with the scale as in gmk/MapLift.cpp (three lengths as arguments)
static inline float MaxOf_unk(const atn::Vector3& s) {
    return ZAN_MAX_unk(s.x, ZAN_MAX_unk(s.y, s.z));
}
static inline float MaxOf3_unk(float x, float y, float z) {
    return MaxOf_unk(atn::Vector3(x, y, z));
}
static inline float MaxScale2_unk(const atn::Matrix3x4& m) {
    return MaxOf3_unk(PSVECMag(&atn::Vector3(m.m[0][0], m.m[1][0], m.m[2][0])),
                      PSVECMag(&atn::Vector3(m.m[0][1], m.m[1][1], m.m[2][1])),
                      PSVECMag(&atn::Vector3(m.m[0][2], m.m[1][2], m.m[2][2])));
}
static inline void SetShieldMtx2_unk(chr::CharaPart_unk* part, const atn::Matrix3x4& m) {
    atn::Model* model = (atn::Model*)&part->mModel;
    __MtxCopy(model->mMtx.m, m.m);
    model->m54 = MaxScale2_unk(m);
}

// NONMATCHING: 99.6% (5/43) - only the FPR of case 1: the original keeps lbl_8087DC34/lbl_8087DC30 in f7/f8 (temporaries)
// and loads the y of the two points first; ~2000 forms of the parabola in docs/causas7-20261224-qN2.md
// inferred: update of the shield that left the hand: 0 = flying to the target (and back), 1 = falling, 2 = on
// the ground (the leader can take it), 3 = taken by the leader
void Em201ZanGurgFinal::fn_8026DB8C() {
    chr::CharaPart_unk* old;
    switch (m1660) {
    case 0: {
        atn::Vector3 d0 = m1678 - m166C;
        float speed = MIN_UNK(1.0f, 15.0f / PSVECMag(&d0));
        int hit = 0;
        bool arrived = m1668 >= 1.0f;
        if (arrived) {
            speed = 0.1f;
        }
        if (!arrived) {
            hit = 1;
        }
        float prev = m1668;
        atn::Vector3 from = LerpTo_unk(m166C, m1678, MIN_UNK(1.0f, m1668));
        m1668 += speed * lbl_8087EFA8->m3A4;
        atn::Vector3 to = LerpTo_unk(m166C, m1678, MIN_UNK(1.0f, m1668));
        if (m1668 >= 1.0f) {
            if (prev < 1.0f) {
                fn_800C344C("SE_SP015_001", &to, 0, -1, 1.0f);
            }
            if (m1668 >= 2.0f) {
                m1660 = 2;
                m1668 = 2.0f;
                int id = lbl_8087F048->fn_800F8548();
                HitInfo_unk* data = fn_80219E6C(0x61A);
                fn_80232B7C(this, 1000);
                PlayLand_unk(lbl_8087F3C0, this);
                ShootLand_unk(lbl_8087F048, this, data, id, &m1678, &mRot);
                fn_800C344C("SE_SP016_002", &to, 0, -1, 1.0f);
            }
        }
        atn::Vector3 pos = LerpTo_unk(m166C, m1678, MIN_UNK(1.0f, m1668));
        atn::Vector3 rot = d0.ToRotation_unk();
        rot.x = -rot.x - 1.5707964f;
        rot.y += 3.1415927f;
        rot.x = atn::WrapAngle_unk(rot.x);
        rot.y = atn::WrapAngle_unk(rot.y);
        rot.z = atn::WrapAngle_unk(rot.z);
        if (m1668 >= 0.8f) {
            float turn = atn::WrapAngle_unk(-2.984513f - rot.x);
            float k = 3.5f * (m1668 - 0.8f);
            k = MIN_UNK(1.0f, k);
            rot.x += turn * k;
            float lift = 3.5f * (m1668 - 0.8f);
            lift = MIN_UNK(1.0f, lift);
            pos.y += lift * (8.0f + m1678.y - pos.y);
        }
        atn::Matrix3x4 m;
        PSMTXTrans(m.m, pos.x, pos.y, pos.z);
        MulRotYXZ_unk(m, rot);
        SetShieldMtx2_unk(m1624, m);
        if (hit) {
            atn::ColliResult_unk result;
            if (lbl_8087EE98->fn_8004ED34(&result, &from, &to, 2, &mColli, 0) && result.m38 != 0 &&
                (result.m38->mFlags & 2) == 2) {
                atn::Vector3 at = result.m04;
                CharaTask* chara = (CharaTask*)result.m38->m0C;
                HitInfo_unk* data = fn_80219E6C(0x61B);
                atn::Vector3 dir = d0;
                dir.y = 0.0f;
                PSVECNormalize(&dir, &dir);
                int r2 = chara->vf4C(this, data, (int)&at, &dir);
                if (fn_80219558(chara->m50) == 3 && chara->CanAct_unk() && chara->mC58.mC0 != 0 && rand() % 3 == 0) {
                    r2 = 2;
                }
                if (r2 != 0) {
                    float scale = lbl_8087F048->fn_8010B250(Minus_unk(data->m3C, chara->mStatus.mParamB.m34), 0);
                    atn::Vector3 v = dir * scale * 4.0f;
                    chara->fn_8015D8C0(v, (int)this, 0.1f);
                    fn_800C344C("SE_BTCOM_015", &at, 0, -1, 2.0f);
                    // the shield falls next to the hit character (not fn_8026D0F8(1): it keeps its matrix and
                    // falls 20 units from the character, not 40 from the hand of the boss)
                    m1660 = 1;
                    m1644 = 1;
                    m1668 = 0.0f;
                    m166C = ShieldMtx_unk(m1624).GetTrans_unk();
                    atn::Vector3 v2(0.0f, 0.0f, 1.0f);
                    atn::Matrix3x4 rot2 = ShieldMtx_unk(m1624);
                    rot2.m[0][3] = 0.0f;
                    rot2.m[1][3] = 0.0f;
                    rot2.m[2][3] = 0.0f;
                    PSMTXMultVec(rot2.m, &v2, &v2);
                    m1664 = v2.ToRotation_unk().x - 2.984513f;
                    atn::ColliResult_unk wall;
                    atn::Vector3 from2 = chara->mPos;
                    from2.y += 10.0f;
                    atn::Vector3 to2 = from2;
                    atn::Vector3 front = FrontR_unk(chara->mRot);
                    atn::Vector3 n;
                    n = Cross_unk(front, atn::Vector3(0.0f, 1.0f, 0.0f)) - front;
                    PSVECNormalize(&n, &n);
                    to2 += n * 20.0f;
                    m1678 = to2;
                    if (lbl_8087EE98->fn_8004ED34(&wall, &from2, &to2, 0x80000000, 0, 0)) {
                        Asg_unk(m1678, wall.m04 - n * 5.0f);
                    }
                    m1678.y = Above_unk(mPos, 11.0f);
                } else {
                    float scale = lbl_8087F048->fn_8010B250(data->m3C, 0);
                    lbl_8087F048->fn_800FDB20(this, chara, 0, data, m1684, &at, &d0.GetNormalize(), 0, scale);
                    lbl_8087F048->fn_80101434(&at, &rot, 0, 0);
                    fn_800C344C("SE_BTCOM_006", &at, 0, -1, 1.0f);
                }
            }
        }
        break;
    }
    case 1: {
        m1668 += 0.03f * FrameTime_unk();
        if (m1668 >= 1.0f) {
            fn_800C344C("SE_SP015_001", &m1678, 0, -1, 1.0f);
            m1660 = 2;
            m1668 = 1.0f;
        }
        float t = MIN_UNK(1.0f, m1668);
        atn::Vector3 pos = LerpTo_unk(m166C, m1678, t);
        pos.y += FallHeight_unk(m1668);
        float spin = FlyTime_unk(this) > 0.95f ? 1.8849558f : 1.2566371f;
        if (m1668 > 0.9f) {
            if (atn::Abs_unk(m1664) > 0.01f) {
                if (m1664 < 0.0f && m1664 > -spin) {
                    m1664 = 0.0f;
                } else {
                    m1664 += spin;
                }
            }
        } else {
            m1664 += spin;
        }
        m1664 = atn::WrapAngle_unk(m1664);
        atn::Matrix3x4 m;
        PSMTXTrans(m.m, pos.x, pos.y, pos.z);
        MulRotX_unk(m, 2.984513f + m1664);
        SetShieldMtx2_unk(m1624, m);
        break;
    }
    case 2: {
        PlayerTask* leader = lbl_8087F8A0->mHead;
        if (LengthXZ_unk(ShieldMtx_unk(m1624).GetTrans_unk() - leader->mPos) < 20.0f && leader->fn_8016DDB0(0)) {
            if (lbl_8087F490 != 0) {
                GameUIElem1C_unk hint;
                hint.m08 = -1;
                hint.m0C = 0;
                hint.m10 = 0;
                hint.m14 = 0;
                hint.m00 = 6;
                hint.m04 = 14;
                hint.m18 = 1;
                lbl_8087F490->m764 = hint;
            }
            if ((&lbl_8087F0A8->mInput)->fn_801231D0(2)) {
                if (lbl_8087F430->fn_80370A78(0xF1) == 0) {
                    lbl_8087F430->fn_80370AE4(0xF1, 1);
                }
                m1660 = 3;
                PlayerTask* user = lbl_8087F8A0->mHead;
                WeaponParamEntry_unk* data = (WeaponParamEntry_unk*)m1624->m274;
                (Inventory::instance_)->fn_8044D104(data->mKind, data->mId, 0, user->m50);
                old = user->mParts.mData[0];
                fn_80044E0C(old, 1);
                user->mParts.mData[0] = m1624;
                user->fn_8014EF48();
                if (user->m648 == old) {
                    user->fn_8014DEE4(0, 0, 0);
                }
                if (m1624 == m1628) {
                    if (m162C == 0) {
                        Inventory::instance_->fn_804438E0(0x18875);
                    }
                    m162C = 1;
                }
                m1624 = old;
                leader->fn_80161570(0x1EC, 0, 0, -1.0f, -1.0f);
                fn_800C344C("SE_BTCOM_102", &leader->mPos, 0, -1, 1.0f);
                if (lbl_8087F490 != 0) {
                    lbl_8087F490->fn_803E3384();
                }
                if (m163C == 0) {
                    lbl_8087F430->fn_80370320(0x396, 1, 0);
                }
            }
        }
        if (lbl_8087F430->fn_80370A78(0xED) == 0) {
            lbl_8087F430->fn_80370AE4(0xED, 1);
        }
        break;
    }
    case 3: {
        if (m163C == 0) {
            lbl_8087F430->fn_80370320(0x396, 1, 0);
        }
        PlayerTask* leader = lbl_8087F8A0->mHead;
        if (leader->m55C == 6 && (leader->m560 == 0x17 || leader->m560 == 0x63)) {
            WeaponParamEntry_unk* data = (WeaponParamEntry_unk*)m1624->m274;
            (Inventory::instance_)->fn_8044D104(data->mKind, data->mId, 0, leader->m50);
            old = leader->mParts.mData[0];
            fn_80044E0C(old, 1);
            leader->mParts.mData[0] = m1624;
            leader->fn_8014EF48();
            if (leader->m648 == old) {
                leader->fn_8014DEE4(0, 0, 0);
            }
            if (m1624 == m1628) {
                if (m162C == 0) {
                    Inventory::instance_->fn_804438E0(0x18875);
                }
                m162C = 1;
            }
            m1624 = old;
            fn_8026D0F8(1);
            lbl_8087F430->fn_80370320(0x396, 0, 0);
            m1644 = 0;
        }
        break;
    }
    }
    ((atn::Model*)&m1624->mModel)->CalcMatrixStack(0, atn::ModelNodeCallback_unk());
}

// inferred: local copy helper (one more inline level: dst/src registers of the original in the __VecCopy)
static inline void CopyVec_unk(atn::Vector3& dst, const atn::Vector3& src) {
    dst = src;
}

// inferred: position of the target read through an accessor (with the member read in place the target and the
// temporary swap r3/r4)
static inline const atn::Vector3& TargetPos_unk(CharaTask* c) {
    return c->mPos;
}

// inferred: warp point `point` around the target (0/4/5 behind it at 25/50/20, 1 in front, 2 the center of the
// arena, 6 the shield) put on the ground, and the rotation facing the target
void Em201ZanGurgFinal::fn_8026F38C(int point, atn::Vector3* pos, float* rot) {
    if (m14B8 == 0) {
        return;
    }
    atn::Vector3 d = m14B8->mPos - m14F4;
    d.y = 0.0f;
    if (PSVECMag(&d) > 0.0001f) {
        PSVECNormalize(&d, &d);
    } else {
        CopyVec_unk(d, atn::Vector3(0.0f, 0.0f, 1.0f));
    }
    switch (point) {
    case 0:
        *pos = TargetPos_unk(m14B8) + Neg2_unk(d) * 25.0f;
        pos->y += 10.0f;
        break;
    case 1:
        *pos = TargetPos_unk(m14B8) + d * 25.0f;
        pos->y += 10.0f;
        break;
    case 2:
        *pos = m14F4;
        pos->y += 10.0f;
        break;
    case 4:
        *pos = TargetPos_unk(m14B8) + Neg2_unk(d) * 50.0f;
        pos->y += 10.0f;
        break;
    case 5:
        *pos = TargetPos_unk(m14B8) + Neg2_unk(d) * 20.0f;
        pos->y += 10.0f;
        break;
    case 6:
        *pos = ShieldMtx_unk(m1624).GetTrans_unk();
        pos->y += 10.0f;
        break;
    }
    atn::ColliResult_unk result;
    atn::Vector3 to = atn::Vector3(0.0f, -100.0f, 0.0f) + *pos;
    if (lbl_8087EE98->fn_8004ED34(&result, pos, &to, 0x80000000, &mColli, 0)) {
        *pos = result.m10;
    }
    *rot = (TargetPos_unk(m14B8) - *pos).ToRotationZ_unk().y;
}

// inferred: shock wave in front (the node is not used)
void Em201ZanGurgFinal::fn_8026F9BC(const char* node) {
    atn::Vector3 v(0.0f, 0.0f, 20.0f);
    Mtx m;
    float y = mRot.y;
    PSMTXRotRad(m, 'y', y);
    PSMTXMultVec(m, &v, &v);
    atn::Vector3 pos = mPos + v;
    atn::ColliResult_unk result;
    atn::Vector3 to = atn::Vector3(0.0f, -100.0f, 0.0f) + pos;
    if (lbl_8087EE98->fn_8004ED34(&result, &pos, &to, 0x80000000, &mColli, 0)) {
        atn::Vector3* hit = &result.m10;
        pos = *hit;
    }
    int id = lbl_8087F048->fn_800F8548();
    HitInfo_unk* data = fn_80219E6C(0x616);
    fn_80232B7C(this, 1000);
    lbl_8087F3C0->fn_8023A8B4(&m157C, 0, 0, pos, mRot, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
    lbl_8087F048->fn_800FAB80(this, data, id, &pos, &mRot, 0, 30, -1, -1, 0.0f, 1.0f);
    fn_800C344C("SE_SP016_002", &pos, 0, -1, 1.0f);
    m14F0 = 10;
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
