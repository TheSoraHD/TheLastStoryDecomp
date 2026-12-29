#ifndef ATN_BGM_H
#define ATN_BGM_H

#include "atn/SoundRef.h"

namespace atn {

// The vtable (0x80777570) has only the destructor; its fourth word is padding (game/EnvSeManager.cpp
// constructs an array of Bgm, so the class is not abstract).
class Bgm {
public:
    Bgm();
    virtual ~Bgm();

    // inferred: names keep the address (called by GameBgm)
    int fn_8004AE84(const char* name, int start);           // inferred: starts the BGM `name`
    int fn_8004AFAC(const char* name, const Vector3* pos, int start); // inferred: same, at a position
    int fn_8004B0E4();                                      // inferred: nonzero while preparing
    int fn_8004B158(float volume, int fade);                // inferred: plays (fades in)
    void fn_8004B1EC(int fade);                             // inferred: stops (fades out)

    int m04;
    SoundRef mSound; // 0x08
    int m0C;
    unsigned int m10; // inferred: flags (bit 0: the stream position is kept, game/GameBgm.cpp)
};

} // namespace atn

// inferred: calendar time (OSCalendarTime of the SDK, 0x28 bytes)
struct SaveTime_unk {
    int m00[10];
};
extern "C" void fn_8004B20C(SaveTime_unk* time); // inferred: current time

#endif
