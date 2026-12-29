#ifndef GAME_BATTLECHARATASK_H
#define GAME_BATTLECHARATASK_H

#include "game/CharaTask.h"
namespace gs {
struct WarpPoint;
}

// inferred from __vt__15BattleCharaTask (0x80779B68)
class GameTask;
class BattleCharaTask : public CharaTask {
public:
    void fn_80339F74(int value) { m1454 = value; } // inferred: weak copy 0x80339F74
    unsigned int fn_802A409C() { return mFlagC25; } // inferred: weak copy 0x802A409C
    inline const atn::Vector3* fn_800F7FBC();
    inline float fn_800F7FF8();

    BattleCharaTask(atn::Task* parent, int type, void* data); // 0x800E2AF8
    virtual ~BattleCharaTask();                               // 0x800E2D4C
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf2C(const char* params, GameScene* scene); // inferred: calls CharaTask::vf2C
    virtual void vf40(HitMsg_unk* hit);
    virtual void vf44();
    virtual int vfA4(atn::Vector3* pos, atn::Vector3* rot); // inferred: point m1464 (0x800EE494)
    virtual int vfE4(); // inferred: returns 1/0 (EnemySeaLizerd 0x80355954 returns 1 or tail-calls it)
    virtual void vfE8(HitMsg_unk* msg); // inferred: a hit was received (Em002Skelton reads the message)
    virtual void vfEC();
    virtual void vfF0();

    void fn_800E2FE0(); // inferred: update (the body of vf10)
    // codegen: weak copies 0x800F7FB4 and 0x801511C4 (names invented); member by member through a reference to
    // the record (with the implicit operator= of PlayerState_unk the inlined copies of GameTask fn_8036CC90 and
    // em005 vf40 change registers; written on m1470 directly, the copy of m0C in em005 vf40 swaps r5/r6)
    int GetM146C_unk() { return m146C; }
    void SetState_unk(const PlayerState_unk& state) {
        PlayerState_unk& dst = m1470;
        dst.m00 = state.m00;
        dst.m02 = state.m02;
        dst.m04 = state.m04;
        dst.m08 = state.m08;
        dst.m0C = state.m0C;
        dst.m18 = state.m18;
    }
    void fn_800E589C(); // 0x800E589C: inferred: update with a weapon
    // inferred: state 0 of fn_800E9ED8 (defined inline in game/BattleCharaTask.cpp; names invented)
    void UpdateFree_unk();
    void UpdateIdle_unk();
    void fn_800E9ED8(); // 0x800E9ED8: inferred: update with a weapon (types 1-3)
    // inferred: weak copy 0x800EC1F4 (name invented)
    void SetFlagC26_unk(int value) { mFlagC26 = value; }
    void fn_800E610C(); // inferred: moves (or swaps places) in the input direction; the party follows in mode 2
    void fn_800E62AC(GameTask* field, int a, int b); // inferred: input of the player in the field
    int fn_800E70EC(int a, int b, int c);
    int fn_800E7214(CharaTask** out, int keep);
    int fn_800E73EC(GameTask* field, int b, int c); // inferred: input of the player (lock-on, auto attack) // inferred: target of the player's attack (keep: prefer m1440) // inferred: auto attack of the player (button attack correction)
    void fn_800E8FB8(); // inferred: shoots the selected arrow of the crossbow
    void fn_800E9110(); // inferred: casts the magic m145C of mStatus.m2CC in front (or at the aimed point)
    void fn_800E932C(atn::Vector3* from, atn::Vector3* to, int arg); // inferred: aimed shot
    void fn_800E7650(GameTask* field, int, int); // inferred: input of the player in the battle mode (lock-on, crossbow)
    void fn_800E7BB0(); // inferred: starts the overdrive/special skill of the character
    void fn_800E7F04();
    void fn_800E8688(int a, int b, CharaTask* target, const atn::Vector3* pos, int c, int d); // inferred: starts an attack
    void fn_800EAECC(); // inferred: called by vfF0 when mFlag16 is clear
    void fn_800E3F5C(); // inferred: cursor target under the camera ray
    void fn_800E426C(); // inferred: called on the player from GameTask
    void fn_800E4278(class GameTask*); // inferred: input of the leader (GameTask::fn_8036CC90)
    void fn_800EB49C(); // inferred: calls vf44 (knocked back / death)
    void fn_800EB270(int id); // inferred: starts the skill `id` (200: the normal attack)
    void fn_800EB4AC(); // inferred: aims the weapon (shoots when the step of the mode is 2)
    void fn_800EB7A0(); // inferred: death effect
    void fn_800EBA5C(); // inferred: full reset (revive)
    void fn_800EBD00(int mode, int prev); // inferred: switches the motion set (1: town)
    int fn_800EBE84();  // inferred: applies the motion sets once loaded (1 while loading)
    int fn_800EE180(); // inferred: the character can start an action against its target
    void fn_800EE360(); // inferred: death reward (item of the battle result or message 3 to the gimmick m1438)
    void fn_800EE5AC(class Arms* arms);
    int fn_800EE640(CharaTask* chara); // inferred: chara is a valid target for this character
    int fn_800EE794(struct SkillEffect* effect); // inferred: goes to a healing magic
 // inferred: starts the effect of a weapon when its condition holds
    int fn_800EEFDC();  // inferred: nonzero if the character can be targeted here

    // inferred: members cleared by the constructor (0x800E2AF8); names keep the offsets
    int m1424;
    CharaTask* m1428; // inferred: character of the combined attack (fn_800E7F04)
    int m142C;
    int m1430;
    int m1434; // inferred: frame counter (Em209BigGolem counts the death sequence down from 30)
    atn::Task* m1438; // inferred: task created by the EnemyTask constructor (fn_803EC16C)
    int m143C;
    int m1440;
    atn::Vector3 m1444; // inferred: point of the next attack (fn_800E589C)
    int m1450;
    int m1454;
    float m1458;
    float GetM1458_unk() const { return m1458; } // inferred: weak copy 0x803D717C (game/GameUI.cpp)
    int m145C;
    int m1460;
    gs::WarpPoint* m1464; // inferred: "magicPointId" place (vf2C)
    int m1468;
    int m146C;
    PlayerState_unk m1470; // inferred: pending state (fn_800E2FE0 runs it)
    atn::Vector3 m148C; // inferred: copied from mColli.mCapsule.mStart
    float m1498;        // inferred: copied from mColli.mCapsule.mRadius
    float m149C;
    int m14A0;
    int m14A4;
    // inferred: flags; the C bits (names invented) keep them apart from the B bits of CharaTask
    union {
        unsigned int m14A8; // inferred: flags
        struct {
            unsigned int mFlagC31 : 1;
            unsigned int mFlagC30 : 1;
            unsigned int mFlagC29 : 1;
            unsigned int mFlagC28 : 1;
            unsigned int mFlagC27 : 1;
            unsigned int mFlagC26 : 1; // inferred: set by the constructor and by the weak setter 0x800EC1F4
            unsigned int mFlagC25 : 1;
            unsigned int mFlagC24 : 1; // inferred: set by vf0C for type 2 without m146C
            unsigned int mFlagC23_0 : 24;
        };
    };
};

#endif
