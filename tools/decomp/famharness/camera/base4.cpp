#include "game/GameTask.h"
#include "math/Vec.h"
extern "C" GameTask* lbl_8087F430;
//PRE
struct T2 {
    void f();
    unsigned char pad[0x528];
    atn::Vector3 mPos;
    unsigned char pad2[0x14D8 - 0x534];
    int m14D8;
};
void T2::f() {
    GameTask* field = lbl_8087F430;
    atn::Vector3 pos = mPos;
    pos.y += 15.0f;
    if (m14D8 == 0) {
//BODY
        atn::Vector3 look = mPos;
        look.y += 25.0f;
        field->mCamera.fn_8026610C(look, 0.0f, 0);
        m14D8 = 1;
    } else {
        field->mCamera.m834 = (CharaTask*)this;
        field->mCamera.mTarget.mPos = pos;
    }
}

//POST
