#ifndef DB_PLAYERPRIORITY_UNK_H
#define DB_PLAYERPRIORITY_UNK_H

// inferred: functions of db/PlayerPriority_unk that other units call
extern "C" void fn_802189EC();

// inferred: one priority of a player: kind 1-5 = ATK/DEF/MATK/MDEF/AGI, 6 = a number in mValue
struct PlayerPriorityItem_unk {
    int mKind;
    int mValue;
};

// inferred: one row of /boot/player_*_priority.csv (0xF4 bytes, 7 rows per table)
struct PlayerPriority_unk {
    int mId;
    PlayerPriorityItem_unk mItems[30];
};

extern "C" PlayerPriority_unk* fn_80218BB4(int index);
extern "C" PlayerPriority_unk* fn_80218BC4(int index);

#endif
