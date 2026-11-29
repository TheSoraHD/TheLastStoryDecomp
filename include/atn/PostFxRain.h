#ifndef ATN_POSTFXRAIN_H
#define ATN_POSTFXRAIN_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"
#include "atn/Texture_unk.h"
#include "atn/ColorMatrixParam_unk.h"
#include "atn/Memory.h"

// inferred: rain drop on the lens (0x1C bytes)
struct PostFxRainDrop_unk {
    PostFxRainDrop_unk();
    float mX, mY, mW, mH; // 0x00
    float mAlpha;         // 0x10
    float mTime;          // 0x14
    int mState;           // 0x18: 0 free, 1 growing, 2 sliding
};

// inferred: array of rain drops (see atn/LinearAllocator.cpp)
struct PostFxRainDrops_unk {
    PostFxRainDrops_unk() : mCount(0), mData(0) {}
    // inferred: inline in the destructor of atn::PostFxRain (atn/LinearAllocator.cpp)
    ~PostFxRainDrops_unk() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mCount = 0;
    }
    // inferred: its "" literals are the weak @STRING@ pool of .sdata 0x8087D870/0x8087D874; the
    // "!= 0" test is folded in the constructor but the store of the else branch stays
    void Alloc_unk(unsigned int n) {
        if (mData != 0) {
            delete[] mData;
        }
        mCount = n;
        if (mCount != 0) {
            mData = new ((MemoryTag)0, "", "", 0) PostFxRainDrop_unk[mCount];
        } else {
            mData = 0;
        }
    }
    PostFxRainDrop_unk& operator[](unsigned int i) { return mData[i]; }
    unsigned int mCount;
    PostFxRainDrop_unk* mData;
};

namespace atn {

class PostFxRain : public IPostFx {
public:
    PostFxRain();
    virtual ~PostFxRain() {}
    virtual void vf10(RenderManager* view);
    int fn_800B0A48(); // inferred: drops or heat waves active
    void fn_800B0A70();
    void fn_800B0CD4();
    void fn_800B1554();
    void fn_800B1598();

    int m04;              // 0x04: inferred: drops active
    int m08;
    float m0C;            // 0x0C: inferred: drop rate (smoothed)
    float m10;            // 0x10: inferred: drop size (smoothed)
    RainParam_unk* m14; // 0x14
    int m18;              // 0x18: inferred: heat waves active
    int m1C;
    float m20;            // 0x20: inferred: heat wave alpha (smoothed)
    float m24;
    float m28;
    float m2C;
    float m30;
    float m34;
    float m38;
    float m3C;
    float m40;
    float m44;
    float m48;
    float m4C;
    float m50;
    HazeParam_unk* m54; // 0x54
    float m58;            // 0x58: inferred: heat wave scroll
    float m5C;
    GXTexObj m60;         // 0x60: inferred: drops (indirect texture)
    PostFxRainDrops_unk m80;
    Texture_unk m88;      // 0x88: "drop_warp.texture"
    Texture_unk mB8;      // 0xB8: "heat_waves01.texture"
};

} // namespace atn

#endif
