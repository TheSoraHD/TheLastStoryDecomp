#ifndef GAME_GAMESOUNDCONTROL_H
#define GAME_GAMESOUNDCONTROL_H

#include "atn/Task.h"
#include "game/ResHandle.h"
#include "atn/FixedArray.h"

// inferred: saved position of a stream (fn_803CE074/fn_803CE0B4); names invented
struct SoundPos_unk {
    unsigned int mId;
    int mPos;
};

// inferred from __vt__16GameSoundControl (0x8078BDD0): singleton task that picks the BGM and the
// volume of the sound groups (created by GameTask)
class GameSoundControl : public atn::Task {
public:
    void fn_803CE070(); // inferred: empty (GameTask calls it when it leaves the field)
    GameSoundControl(atn::Task* parent)
        : atn::Task(parent), m4C(0), m50(0), m54(0), m58(0), m5C(0.5f), m60(15) {}
    virtual ~GameSoundControl();
    virtual void vf10();

    static GameSoundControl* fn_803CD9A8(atn::Task* parent); // inferred: creates the singleton
    // inferred: play a BGM according to the battle state (called from the field code)
    void fn_803CDAE4(); // inferred: called on sInstance (GameTask::fn_80374710)
    void fn_803CDB64(); // inferred: called on sInstance (GameTask::fn_803748E0)
    void fn_803CDB68(); // inferred: called on sInstance (GameTask fn_80374964)
    void fn_803CDC48(); // inferred: called on sInstance (GameTask fn_80374964)
    static void fn_803CDF84();
    int fn_803CE074(unsigned int);      // inferred: saved position of a stream (-1 when missing)
    int fn_803CE0B4(unsigned int, int); // inferred: stores the position of a stream

    ResHandle m48;
    int m4C;
    int m50;
    int m54;
    int m58;
    float m5C;
    int m60;
    atn::FixedArray_unk<SoundPos_unk, 4> m64; // inferred: saved stream positions

    static GameSoundControl* sInstance; // 0x8087F480
};

extern "C" int fn_803CE160(int area, int room, int sub); // inferred: the map uses the town BGM groups
extern "C" int fn_803CE148();
extern "C" int fn_803CE278(int area, int room, int sub);
extern "C" int fn_803CE154();

#endif
