#ifndef GAME_GAMETASKTABLES_UNK_H
#define GAME_GAMETASKTABLES_UNK_H

// inferred: tables of GameTask in a file of their own (game/GameTaskTables_unk.cpp, only .rodata): they come ahead of
// the strings and conversions of game/GameTask.cpp, but GameTask addresses each one by its symbol. Names invented.

// inferred: global flag that marks a dungeon as cleared (lbl_8074DA2C)
struct DungeonFlag_unk {
    int mDungeon;
    int mFlag;
    int mValue;
};

// inferred: global flag holding the level of some dungeons (lbl_8074DB88)
struct DungeonLevel_unk {
    int mDungeon;
    int mFlag;
};

extern const char* const sFieldSounds_unk[]; // inferred: sound names of the field (0x8074DA10; replay icons use 5 and 6)
extern const DungeonFlag_unk sDungeonFlags_unk[];
extern const int sDungeonIds_unk[]; // inferred: dungeons with a clear condition
extern const int sDungeonExcluded_unk[];
extern const DungeonLevel_unk sDungeonLevels_unk[];

#endif
