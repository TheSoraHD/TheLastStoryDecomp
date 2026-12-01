#ifndef ATN_POSTFXMANAGER_H
#define ATN_POSTFXMANAGER_H

#include "atn/Task.h"
#include "atn/LinearAllocator.h"
#include "atn/PostFxBloom.h"
#include "atn/PostFxDof.h"
#include "atn/PostFxMotionBlur.h"
#include "atn/PostFxColorMatrix.h"
#include "atn/PostFxGodRay.h"
#include "atn/PostFxDamage.h"
#include "atn/PostFxRain.h"
#include "atn/PostFxGamma.h"

namespace atn {

// inferred: owner of the post effects (0x780 bytes)
// note: private base (the RTTI base list flags it with 0x80000000)
class PostFxManager : Task {
public:
    void fn_804ABF14();
    PostFxManager(Task* parent);
    virtual ~PostFxManager();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    static PostFxManager* fn_800A8FF0(Task* parent);
    void fn_800A9558();
    void* fn_800A96AC(int width, int height, int format);
    void fn_800A9788();
    void fn_800A9794();
    void fn_800A97C4();

    LinearAllocator mAlloc;         // 0x048
    PostFxBloom mBloom;             // 0x058
    PostFxDof mDof;                 // 0x09C
    PostFxMotionBlur mMotionBlur;   // 0x118
    PostFxColorMatrix mColorMatrix; // 0x1C8
    PostFxGodRay mGodRay;           // 0x2C4
    PostFxDamage mDamage;           // 0x33C
    PostFxRain mRain;               // 0x340
    PostFxGamma mGamma;             // 0x428
    int m778;                       // 0x778
    unsigned char m77C[0x780 - 0x77C];
};


} // namespace atn

extern "C" atn::PostFxManager* lbl_8087EF8C; // inferred: the instance (atn/LinearAllocator.cpp)

#endif
