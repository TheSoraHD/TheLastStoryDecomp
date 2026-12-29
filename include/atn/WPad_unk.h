#ifndef ATN_WPAD_UNK_H
#define ATN_WPAD_UNK_H

// Wii Remote manager of the engine (lbl_8087F018, src/atn/WPad_unk.cpp). All names invented.
// It reads the KPAD samples of the four remotes every frame and keeps per-button state words
// (bit i = button i of the game: 0-15 remote/classic buttons, 16-19 classic triggers and extras,
// 20-23 directions of the sticks) and analog values. atn/Pad_unk.cpp is the game-side interface.
#include "math/Vec.h"

// inferred: KPADStatus of this SDK version (0xF0 bytes)
struct KPADStatus_unk {
    unsigned int mHold;      // 0x00
    unsigned int mTrig;      // 0x04
    unsigned int mRelease;   // 0x08
    float mAcc[3];           // 0x0C
    float m18;
    float m1C;
    float mPos[2];           // 0x20: pointer position (-1..1)
    unsigned char m28[0x5C - 0x28];
    unsigned char mDevType;  // 0x5C: 1 = nunchuk, 2 = classic controller
    signed char mErr;        // 0x5D
    signed char mDpdValid;   // 0x5E
    unsigned char m5F;
    union {
        struct {
            float mStick[2]; // 0x60
            float mAcc[3];   // 0x68
        } mFs;
        struct {
            unsigned int mHold; // 0x60
            unsigned int mTrig;
            unsigned int mRelease;
            float mLStick[2];   // 0x6C
            float mRStick[2];   // 0x74
        } mCl;
    } mEx;
    unsigned char m7C[0xF0 - 0x7C];
};

struct WPad_unk {    void fn_800DDD18();
    void fn_800DEB04(int, int, int, int);
    int fn_800DEEDC(int, int);
    int fn_800DEF04(int, int);
    int fn_800DEF2C(int, int);
    int fn_800DEF54(int, int);
    float fn_800DEF7C(int, int);
    float fn_800DEF94(int, int);
    int fn_800DEFAC(int, int, float);
    void fn_800DF0F0(int);
    atn::Vector2_unk fn_800DF154(int);
    void fn_800DF16C(int);
    int fn_800DF1D0();

    WPad_unk();
    // inferred: first Wii Remote (game/SystemErrorMessage_unk.cpp); names invented
    int GetExt_unk() { return mStatus[0][0].mDevType; }
    bool IsNoPad_unk() const { return mConnected[0] == 0; }

    // inferred: button state helpers (inlined everywhere in the original)
    void Press_unk(int port, int button) {
        unsigned int mask = 1 << button;
        if ((mHold[port] & mask) != mask) {
            mTrig[port] |= mask;
            mRepeat[port] |= mask;
            mCount[port][button] = 0;
        }
        if (mCount[port][button] > mRepeatDelay && mCount[port][button] % mRepeatInterval == 0) {
            mRepeat[port] |= mask;
        }
        mCount[port][button]++;
        mHold[port] |= mask;
    }
    void Release_unk(int port, int button) {
        unsigned int mask = 1 << button;
        if ((mHold[port] & mask) == mask) {
            mRelease[port] |= mask;
        }
        mCount[port][button] = -1;
        mHold[port] &= ~mask;
    }

    KPADStatus_unk mStatus[4][16];  // 0x0000
    unsigned int mFlags[4];         // 0x3C00: inferred: bit 0 classic controller, bit 1 nunchuk? (masks: the
                                    // original addresses them with the base of the other per-port words)
    int mRepeatDelay;               // 0x3C10
    int mRepeatInterval;            // 0x3C14
    unsigned int mHold[4];          // 0x3C18
    unsigned int mTrig[4];          // 0x3C28
    unsigned int mRelease[4];       // 0x3C38
    unsigned int mRepeat[4];        // 0x3C48
    int mCount[4][25];              // 0x3C58: frames held, -1 when released
    float mAnalog[4][11];           // 0x3DE8: sticks (0-3), acceleration (4-6), nunchuk acceleration (7-9)
    float mPrevAnalog[4][11];       // 0x3E98
    float mAnalogButton[4][20];     // 0x3F48
    atn::Vector2_unk mPointer[4];   // 0x4088
    int mPointerEnabled;            // 0x40A8
    int mRumble[4];                 // 0x40AC: frames left
    int m40BC;
    int mConnected[4];              // 0x40C0
    int m40D0[4];
    int m40E0[4];
    int mSensitivity;               // 0x40F0
    int m40F4;
};

extern "C" WPad_unk* lbl_8087F018; // inferred: input manager
extern "C" WPad_unk* lbl_8087F018;
extern "C" void fn_800DDA70(); // inferred: creates the manager

#endif
