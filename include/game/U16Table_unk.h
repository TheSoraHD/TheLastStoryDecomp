#ifndef GAME_U16TABLE_UNK_H
#define GAME_U16TABLE_UNK_H

namespace atn {
class Csv;
}

// inferred: one run of the table: `mValue` repeated `mCount` times
struct U16Run_unk {
    unsigned short mCount;
    unsigned short mValue;
};

// inferred: run-length encoded array of u16 (8 bytes; route links between points, read by ChaserNpc,
// CrowdSimulation, Augur, MeetingSpot... and built by GameScene; functions in game/U16Table_unk.cpp)
struct U16Table_unk {
    U16Table_unk(); // 0x803C94BC (game/GameScene.cpp)
    ~U16Table_unk() { fn_803CD918(); }

    void fn_803CCF64(const unsigned short*, unsigned int); // inferred: builds the table from values
    void fn_803CCF68(const unsigned short*, unsigned int);
    void fn_803CD598(atn::Csv*, unsigned int);             // inferred: builds it from "value,count" pairs
    void fn_803CD918();                                    // inferred: frees the runs
    unsigned short fn_803CD958(unsigned int) const;        // inferred: value at an index

    unsigned short mCount; // inferred: number of values
    unsigned short mRuns;  // inferred: number of runs
    U16Run_unk* mData;
};

#endif
