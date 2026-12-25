#include "game/CharaTask.h"
#include "atn/LoadManager.h"
#include "game/GameConfig_unk.h"
#include "atn/Csv.h"
#include "db/PlayerParam_unk.h"
#include "atn/Memory.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" int fn_80219558(int id); // inferred: player index (0-6) of a chara id (db/ReverbPresetParam_unk)
extern "C" int fn_8021AF98(int id); // inferred: skill id of a skill growth entry (db/SkillGrowth_unk)
struct HitInfo_unk;
extern "C" HitInfo_unk* fn_8021AFF4(int id); // inferred: skill data of a skill growth entry

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;

extern "C" GameConfig_unk* lbl_8087F0A8;


// inferred: the constructor is emitted out of line (fn_80219018) for __construct_new_array
inline PlayerParam_unk::PlayerParam_unk() : mPlayer(-1), mLevel(0) {
    memset(mSkills, 0, sizeof(mSkills));
    memset(mSlots, 0, sizeof(mSlots));
}

static const char sFileNameStr[] = "/boot/player_param.csv";
static const char sDemoFileNameStr[] = "/boot/player_param_demo.csv";
// inferred: .rodata arrays + .sdata2 pointers
static const char* const sFileName = sFileNameStr;
static const char* const sDemoFileName = sDemoFileNameStr;

static PlayerParam_unk* sEntries;

// inferred: writes a skill into the entries of a player from its slot (the next one if the slot is
// below the level) to the last. The test and the loop are together in one inline: outside it the
// compiler takes player * 32 out of the loop; the original computes it again (slwi 80218D74, 80218E1C).
// The counter and the entry belong to the caller: with locals of the inline they take r4/r21, not r6/r22
static inline void FillSkill_unk(int player, int& slot, int level, int skill, int index, int& i, PlayerParam_unk*& entry) {
    if (sEntries[slot + player * 32].mLevel < level) {
        slot++;
    }
    for (i = slot; i < 32; i++) {
        entry = &sEntries[i + player * 32];
        entry->mPlayer = player;
        entry->mLevel = level;
        entry->mSkills[skill] = true;
        entry->mSlots[index] = skill;
    }
}

// inferred: rows (level, skill, slot) of a player up to "end"; player is a const& to the result of
// atoi (r28, before data and slot in the original)
static inline void ReadPlayer_unk(atn::Csv& csv, const int& player, int& slot, int& i, PlayerParam_unk*& entry) {
    slot = 0;
    while (csv.fn_8005BBF8() != 0 && slot < 32) {
        const char* field = csv.fn_8005B9CC();
        if (strcmp(field, "end") == 0) {
            break;
        }
        if (*field != '\0') {
            continue;
        }
        int level = atoi(csv.fn_8005B9CC());
        int skill = atoi(csv.fn_8005B9CC());
        int index = atoi(csv.fn_8005B9CC());
        if (skill > 0) {
            FillSkill_unk(player, slot, level, skill, index, i, entry);
        }
    }
}

// inferred: loads /boot/player_param.csv: for each player a "begin,skill,<player>" block of rows
// (level, skill, slot) up to "end"
extern "C" void fn_80218BD4() {
    void* data;
    int slot;
    PlayerParam_unk* entry;
    int i;
    unsigned long size;
    data = lbl_8087F518->fn_8046DC5C(lbl_8087F0A8->m194 != 0 ? sDemoFileName : sFileName, &size, 0x20);
    sEntries = new ((MemoryTag)3, "", "", 0) PlayerParam_unk[7 * 32];
    atn::Csv csv((const char*)data, size);
    while (csv.fn_8005BBF8() != 0) {
        if (strcmp(csv.fn_8005B9CC(), "begin") != 0) {
            continue;
        }
        if (strcmp(csv.fn_8005B9CC(), "skill") != 0) {
            continue;
        }
        ReadPlayer_unk(csv, atoi(csv.fn_8005B9CC()), slot, i, entry);
    }
    lbl_8087F518->fn_8046DD20(data);
}

extern "C" PlayerParam_unk* fn_80219160(int player, int level);

// inferred: skills of a chara at its level
extern "C" PlayerParam_unk* fn_80219074(CharaTask* chara) {
    int player = fn_80219558(chara->m50);
    int level = chara->mStatus.mParamA.m78; // inferred: level
    return fn_80219160(player, level);
}

// inferred: skills of a player at a level (0 if none)
extern "C" PlayerParam_unk* fn_80219160(int player, int level) {
    if (player < 0 || player > 6) {
        return 0;
    }
    PlayerParam_unk* found = 0;
    for (int i = 0; i < 32; i++) {
        PlayerParam_unk* entry = &sEntries[player * 32 + i];
        if (entry->mLevel < 0) {
            continue;
        }
        if (level < entry->mLevel) {
            break;
        }
        found = entry;
    }
    return found;
}

// inferred: the two searches by chara go through one more inline level than fn_8021946C (register order)
static inline PlayerParam_unk* Skills_unk(int player, int level) {
    return fn_80219160(player, level);
}

extern "C" int fn_8021921C(CharaTask* chara, int slot) {
    if (chara == 0) {
        return 0;
    }
    int player = fn_80219558(chara->m50);
    int level = chara->mStatus.mParamA.m78;
    PlayerParam_unk* entry = Skills_unk(player, level);
    if (entry != 0) {
        return fn_8021AF98(entry->mSlots[slot]);
    }
    return 0;
}

extern "C" HitInfo_unk* fn_80219344(CharaTask* chara, int slot) {
    if (chara == 0) {
        return 0;
    }
    int player = fn_80219558(chara->m50);
    int level = chara->mStatus.mParamA.m78;
    PlayerParam_unk* entry = Skills_unk(player, level);
    if (entry != 0) {
        return fn_8021AFF4(entry->mSlots[slot]);
    }
    return 0;
}

extern "C" HitInfo_unk* fn_8021946C(int player, int level, int slot) {
    PlayerParam_unk* entry = fn_80219160(player, level);
    if (entry != 0) {
        return fn_8021AFF4(entry->mSlots[slot]);
    }
    return 0;
}
