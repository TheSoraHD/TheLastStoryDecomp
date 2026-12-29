#ifndef DB_PLAYERPARAM_UNK_H
#define DB_PLAYERPARAM_UNK_H

// codegen: skills of a player from a level on (0x88 bytes, 32 per player, 7 players; db/PlayerParam_unk.cpp,
// "/boot/player_param.csv"); fn_80219160 returns the entry of a player at a level. The constructor is inline
// in db/PlayerParam_unk.cpp (emitted out of line at 0x80219018 for __construct_new_array); declared here
// without a body, since an inline body takes @N labels in every unit that includes the header.
struct PlayerParam_unk {
    PlayerParam_unk();

    signed char mPlayer;
    signed char mLevel;
    bool mSkills[0x80];    // inferred: skill growth ids learnt (0 for every status bit the level gives)
    signed char mSlots[6]; // inferred: skill growth id of each slot
};

extern "C" void fn_80218BD4();

struct PlayerParam_unk;
extern "C" HitInfo_unk* fn_80219344(CharaTask* chara, int slot); // inferred: skill of a kind of a party member
extern "C" int fn_8021921C(CharaTask* chara, int slot); // inferred: magic of the slot
extern "C" PlayerParam_unk* fn_80219074(CharaTask* chara); // inferred: skill parameters of a player
class CharaTask;
struct HitInfo_unk;

extern "C" PlayerParam_unk* fn_80219074(CharaTask* chara);
extern "C" PlayerParam_unk* fn_80219160(int player, int level);
extern "C" int fn_8021921C(CharaTask* chara, int slot);
extern "C" HitInfo_unk* fn_80219344(CharaTask* chara, int slot);
extern "C" HitInfo_unk* fn_8021946C(int player, int level, int slot);

#endif
