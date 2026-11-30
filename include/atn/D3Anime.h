#ifndef ATN_D3ANIME_H
#define ATN_D3ANIME_H

#include "atn/Task.h"
#include "math/Vec.h"
#include "atn/D2A_Task.h"

namespace atn {



// inferred: d2anime layout drawn as a 3D billboard (names of the members invented)
class D3Anime : public Task {
public:
    void fn_801E7D78(void*, int);
    void fn_801E7EA8(void*, int);

    D3Anime(Task* parent, const char* name, int load); // 0x80201EFC
    static D3Anime* Create(Task* parent, const char* name, int load); // 0x80201E78
    virtual ~D3Anime();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    int Load(int arg);       // 0x802020B4
    D2A_Task* GetTask() const; // 0x80202118
    void Draw();             // 0x80202460

    int UpdateLoad_unk() {
        int busy;
        if (mState == 1 && mTask != 0) {
            if (mTask->IsFlag_unk(2)) {
                mTask->fn_800D246C(0);
                mTask->FreezeTask();
                mState = 2;
                busy = 0;
            } else {
                busy = 1;
            }
        } else {
            busy = 0;
        }
        return busy;
    }

    D2A_Task* mTask; // 0x48
    char mName[0x40];    // 0x4C
    Matrix3x4 mMtx;      // 0x8C
    Vector3 mPos;        // 0xBC
    Matrix3x4 mRot;      // 0xC8
    Vector3 mScale;      // 0xF8
    int mState : 8;      // 0x104
    int mVisible : 1;
    int mFlag9 : 1;      // inferred: centered
    int mFlag10 : 1;
    int mEnabled : 1;
};

} // namespace atn

#endif
