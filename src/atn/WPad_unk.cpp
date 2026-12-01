// atn/WPad_unk.cpp: Wii Remote manager of the engine (lbl_8087F018; file name invented). Reads the
// KPAD samples of the four remotes and turns them into per-button states for atn/Pad_unk.cpp.
#include "atn/GraphicsDevice.h"
#include "atn/WPad_unk.h"
#include "atn/MemoryManager.h"
#include "atn/Memory.h"

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" double sqrt(double x);
extern "C" double fabs(double x);

// inferred: RVL SDK (KPAD/WPAD) functions, names unknown
extern "C" void WPADRegisterAllocator(void* (*alloc)(unsigned int), int (*free)(void*));
extern "C" void KPADInit();                                                 // inferred: KPADInit
extern "C" void KPADSetConnectCallback(int chan, void (*cb)(int, int));                   // inferred: KPADSetConnectCallback
extern "C" void KPADDisableDPD(int chan);                                         // inferred: KPADDisableDPD
extern "C" void KPADEnableDPD(int chan);                                         // inferred: KPADEnableDPD
extern "C" void KPADEnableAimingMode(int chan);
extern "C" int KPADRead(int chan, KPADStatus_unk* samples, int count);     // inferred: KPADRead
extern "C" void WPADSetAutoSleepTime(unsigned char minute);
extern "C" void WPADResetAutoSleepTimeCount(int chan);
extern "C" void WPADDisconnect(int chan);
extern "C" int WPADGetInfo(int chan, void* info);
extern "C" void WPADControlMotor(int chan, unsigned int command);

// inferred: engine heap

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

extern "C" {

WPad_unk* lbl_8087F018;

// inferred: connection callback
void fn_800DDA34(int chan, int reason) {
    WPad_unk* wpad = lbl_8087F018;
    if (wpad == 0) {
        return;
    }
    if (reason == 0) {
        wpad->mConnected[chan] = 1;
    } else {
        wpad->mConnected[chan] = 0;
    }
}

// inferred: creates the manager
void fn_800DDA70() {
    if (lbl_8087F018 == 0) {
        lbl_8087F018 = new ((MemoryTag)1, "", "", 0) WPad_unk;
    }
}

// inferred: allocator of the WPAD library
void* fn_800DDAC4(unsigned int size) {
    return atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)1, "", "", 0, 0);
}

int fn_800DDB14(void* ptr) {
    atn::MemoryManager::Instance()->Free(ptr);
    return 1;
}

} // extern "C"

// inferred: aiming mode on for every channel (name invented)
static inline void EnableAimingAll_unk() {
    for (int i = 0; i < 4; i++) {
        KPADEnableAimingMode(i);
    }
}

WPad_unk::WPad_unk() {
    mRepeatDelay = 15;
    mRepeatInterval = 5;
    mPointerEnabled = 0;
    m40BC = 0;
    mSensitivity = 5;
    WPADRegisterAllocator(fn_800DDAC4, fn_800DDB14);
    KPADInit();
    for (int j = 0; j < 4; j++) {
        KPADSetConnectCallback(j, fn_800DDA34);
        KPADDisableDPD(j);
    }
    WPADSetAutoSleepTime(mSensitivity);
    memset(mFlags, 0, sizeof(mFlags));
    memset(mHold, 0, sizeof(mHold));
    memset(mTrig, 0, sizeof(mTrig));
    memset(mRelease, 0, sizeof(mRelease));
    memset(mRepeat, 0, sizeof(mRepeat));
    memset(mCount, 0, sizeof(mCount));
    memset(mAnalog, 0, sizeof(mAnalog));
    memset(mPrevAnalog, 0, sizeof(mPrevAnalog));
    memset(mAnalogButton, 0, sizeof(mAnalogButton));
    memset(mRumble, 0, sizeof(mRumble));
    memset(mConnected, 0, sizeof(mConnected));
    m40D0[0] = 1;
    m40D0[1] = 1;
    m40D0[2] = 1;
    m40D0[3] = 1;
    memset(m40E0, 0, sizeof(m40E0));
    memset(mStatus, 0, sizeof(mStatus));
    EnableAimingAll_unk();
    KPADStatus_unk* p = mStatus[0];
    for (int i = 0; i < 4; i++, p += 16) {
        KPADRead(i, p, 16);
    }
}


#define WPAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WPAD_MAX(a, b) ((a) > (b) ? (a) : (b))

// inferred: dead zone of a stick axis (name invented; the original repeats it for the four stick axes)
static inline void DeadZone_unk(float& x) {
    float v = atn::Abs_unk(x) - 0.1f;
    if (0.0f > v) {
        v = 0.0f;
    }
    float sign = x > 0.0f ? 1.0f : -1.0f;
    x = sign * (v / 0.9f);
}

// inferred: reads the status of the four remotes (an inline in the original: its counter and pointer
// take the registers of the original only this way)
static inline void ReadAll_unk(WPad_unk* w) {
    for (int i = 0; i < 4; i++) {
        KPADRead(i, w->mStatus[i], 16);
    }
}

void WPad_unk::fn_800DDD18() {
    bool connected[4];
    connected[0] = this->mConnected[0];
    connected[1] = this->mConnected[1];
    connected[2] = this->mConnected[2];
    connected[3] = this->mConnected[3];
    memset(this->mTrig, 0, sizeof(this->mTrig));
    memset(this->mRelease, 0, sizeof(this->mRelease));
    memset(this->mRepeat, 0, sizeof(this->mRepeat));
    memcpy(this->mPrevAnalog, this->mAnalog, sizeof(this->mAnalog));
    ReadAll_unk(this);
    for (int port = 0; port < 4; port++) {
        this->mFlags[port] &= ~1;
        if (!connected[port] && this->mStatus[port]->mErr == 0) {
            if (port == 0) {
                for (int i = 0; i < 25; i++) {
                    this->Release_unk(port, i);
                }
                for (int i = 0; i < 11; i++) {
                    this->mAnalog[port][i] = 0.0f;
                }
                for (int i = 0; i < 20; i++) {
                    this->mAnalogButton[port][i] = 0.0f;
                }
            }
            continue;
        }
        KPADStatus_unk* status = this->mStatus[port];
        if (status->mDevType == 2) {
            this->mFlags[port] |= 1;
            this->mAnalog[port][0] = status->mEx.mCl.mLStick[0];
            this->mAnalog[port][1] = status->mEx.mCl.mLStick[1];
            this->mAnalog[port][2] = status->mEx.mCl.mRStick[0];
            this->mAnalog[port][3] = status->mEx.mCl.mRStick[1];
            this->mAnalog[port][4] = 0.0f;
            this->mAnalog[port][5] = 0.0f;
            this->mAnalog[port][6] = 0.0f;
            this->mAnalog[port][7] = 0.0f;
            this->mAnalog[port][8] = 0.0f;
            this->mAnalog[port][9] = 0.0f;
            for (int i = 0; i < 20; i++) {
                unsigned int mask;
                switch (i) {
                case 0:
                    mask = 0x2;
                    break;
                case 1:
                    mask = 0x8000;
                    break;
                case 2:
                    mask = 0x4000;
                    break;
                case 3:
                    mask = 0x1;
                    break;
                case 4:
                    mask = 0x8;
                    break;
                case 8:
                    mask = 0x400;
                    break;
                case 9:
                    mask = 0x1000;
                    break;
                case 10:
                    mask = 0x40;
                    break;
                case 11:
                    mask = 0x10;
                    break;
                case 12:
                    mask = 0x20;
                    break;
                case 13:
                    mask = 0x80;
                    break;
                case 15:
                    mask = 0x800;
                    break;
                case 16:
                    mask = 0x2000;
                    break;
                case 17:
                    mask = 0x200;
                    break;
                case 18:
                    mask = 0x80;
                    break;
                case 19:
                    mask = 0x4;
                    break;
                default:
                    continue;
                }
                if (i == 15) {
                    if ((status->mEx.mCl.mHold & mask) == mask || (status->mHold & (1 << i)) == (1 << i)) {
                        this->Press_unk(port, i);
                    } else {
                        this->Release_unk(port, i);
                    }
                } else if ((status->mEx.mCl.mHold & mask) == mask) {
                    this->Press_unk(port, i);
                } else {
                    this->Release_unk(port, i);
                }
            }
            this->mAnalogButton[port][16] = (this->mHold[port] & 0x10000) == 0x10000 ? 1.0f : 0.0f;
            this->mAnalogButton[port][17] = (this->mHold[port] & 0x20000) == 0x20000 ? 1.0f : 0.0f;
            this->mAnalogButton[port][18] = (this->mHold[port] & 0x40000) == 0x40000 ? 1.0f : 0.0f;
            this->mAnalogButton[port][19] = (this->mHold[port] & 0x80000) == 0x80000 ? 1.0f : 0.0f;
            if (this->mAnalogButton[port][16] > 0.5f) {
                this->Press_unk(port, 16);
                this->Press_unk(port, 14);
            } else {
                this->Release_unk(port, 16);
                this->Release_unk(port, 14);
            }
            if (this->mAnalogButton[port][17] > 0.5f) {
                this->Press_unk(port, 17);
            } else {
                this->Release_unk(port, 17);
            }
        } else {
            this->mFlags[port] &= ~2;
            if (status->mDevType == 1) {
                this->mAnalog[port][0] = status->mEx.mFs.mStick[0];
                this->mAnalog[port][1] = status->mEx.mFs.mStick[1];
                this->mAnalog[port][7] = status->mEx.mFs.mAcc[0];
                this->mAnalog[port][8] = status->mEx.mFs.mAcc[1];
                this->mAnalog[port][9] = status->mEx.mFs.mAcc[2];
            } else {
                this->mAnalog[port][0] = 0.0f;
                this->mAnalog[port][1] = 0.0f;
                this->mAnalog[port][7] = 0.0f;
                this->mAnalog[port][8] = 0.0f;
                this->mAnalog[port][9] = 0.0f;
            }
            this->mAnalog[port][2] = 0.0f;
            this->mAnalog[port][3] = 0.0f;
            this->mAnalog[port][4] = status->mAcc[0];
            this->mAnalog[port][5] = status->mAcc[1];
            this->mAnalog[port][6] = status->mAcc[2];
            if (status->mDevType == 1 || this->m40E0[port] == 0) {
                for (int i = 0; i < 20; i++) {
                    unsigned int bit = 1 << i;
                    if (i >= 16) {
                        this->Release_unk(port, i);
                    } else if ((status->mHold & bit) == bit) {
                        this->Press_unk(port, i);
                    } else {
                        this->Release_unk(port, i);
                    }
                }
            } else if ((status->mHold & 0x8000) == 0x8000) {
                this->Press_unk(port, 15);
            } else {
                this->Release_unk(port, 15);
            }
            this->mAnalogButton[port][9] = (this->mHold[port] & 0x200) == 0x200 ? 1.0f : 0.0f;
            this->mAnalogButton[port][8] = (this->mHold[port] & 0x100) == 0x100 ? 1.0f : 0.0f;
        }
        DeadZone_unk(this->mAnalog[port][0]);
        DeadZone_unk(this->mAnalog[port][1]);
        DeadZone_unk(this->mAnalog[port][2]);
        DeadZone_unk(this->mAnalog[port][3]);
        fn_800DEB04(port, 0, 20, 21);
        fn_800DEB04(port, 1, 22, 23);
        if (status[port].mDpdValid >= 2) {
            float width = lbl_8087EEE0->mWidth;
            float height = lbl_8087EEE0->mHeight;
            this->mPointer[port].x = WPAD_MAX(0.0f, WPAD_MIN(width, width * (1.1f * status->mPos[0] + 1.0f) * 0.5f));
            this->mPointer[port].y = WPAD_MAX(0.0f, WPAD_MIN(height, height * (1.1f * status->mPos[1] + 1.0f) * 0.5f));
        } else {
            this->mPointer[port].x = -999.0f;
        }
        if (this->mRumble[port] > 0 && --this->mRumble[port] <= 0) {
            WPADControlMotor(port, 0);
        }
    }
    for (int i = 0; i < 4; i++) {
        if (this->m40D0[i] == 0 && this->mConnected[i] != 0) {
            WPADDisconnect(i);
        }
    }
}

extern "C" {

// inferred: turns a stick axis into two direction buttons
void WPad_unk::fn_800DEB04(int port, int axis, int negative, int positive) {
    float v = this->mAnalog[port][axis];
    if (v < -0.5f) {
        if ((this->mHold[port] & negative) == negative || v < -0.8f) {
            this->Press_unk(port, negative);
            this->Release_unk(port, positive);
        } else {
            this->Release_unk(port, negative);
            this->Release_unk(port, positive);
        }
    } else if (v > 0.5f) {
        if ((this->mHold[port] & positive) == positive || v > 0.8f) {
            this->Release_unk(port, negative);
            this->Press_unk(port, positive);
        } else {
            this->Release_unk(port, negative);
            this->Release_unk(port, positive);
        }
    } else {
        this->Release_unk(port, negative);
        this->Release_unk(port, positive);
    }
}

// inferred: button triggered
int WPad_unk::fn_800DEEDC(int port, int button) {
    return (this->mTrig[port] & (1 << button)) == (1 << button);
}

// inferred: button released
int WPad_unk::fn_800DEF04(int port, int button) {
    return (this->mRelease[port] & (1 << button)) == (1 << button);
}

// inferred: button repeated
int WPad_unk::fn_800DEF2C(int port, int button) {
    return (this->mRepeat[port] & (1 << button)) == (1 << button);
}

// inferred: button held
int WPad_unk::fn_800DEF54(int port, int button) {
    return (this->mHold[port] & (1 << button)) == (1 << button);
}

// inferred: analog value of a button
float WPad_unk::fn_800DEF7C(int port, int button) {
    return this->mAnalogButton[port][button];
}

// inferred: stick axis
float WPad_unk::fn_800DEF94(int port, int axis) {
    return this->mAnalog[port][axis];
}

// inferred: 2D vector kept in memory (name invented)
struct StickVec_unk {
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    float x, y;
};

// inferred: stick flicked past `threshold` (axes 0-3; 0-1 left stick, 2-3 right stick)
int WPad_unk::fn_800DEFAC(int port, int axis, float threshold) {
    if (0 <= axis && axis <= 3) {
        float scale = 3.0f;
        StickVec_unk cur;
        StickVec_unk prev;
        if ((unsigned int)axis <= 1) {
            cur.Set(scale * this->mAnalog[port][0], scale * this->mAnalog[port][1]);
            prev.Set(scale * this->mPrevAnalog[port][0], scale * this->mPrevAnalog[port][1]);
        } else {
            cur.Set(scale * this->mAnalog[port][2], scale * this->mAnalog[port][3]);
            prev.Set(scale * this->mPrevAnalog[port][2], scale * this->mPrevAnalog[port][3]);
        }
        StickVec_unk d;
        d.y = cur.y - prev.y;
        d.x = cur.x - prev.x;
        if ((float)sqrt(d.x * d.x + d.y * d.y) > threshold) {
            return 1;
        }
    } else {
        float v = this->mAnalog[port][axis];
        if ((float)__fabs((double)v) > threshold && v * this->mPrevAnalog[port][axis] < 0.0f) {
            return 1;
        }
    }
    return 0;
}

// inferred: enables the pointer
void WPad_unk::fn_800DF0F0(int enable) {
    this->mPointerEnabled = enable;
    if (enable != 0) {
        for (int i = 0; i < 4; i++) {
            KPADEnableDPD(i);
        }
    } else {
        for (int i = 0; i < 4; i++) {
            KPADDisableDPD(i);
        }
    }
}

// inferred: pointer position on the screen
atn::Vector2_unk WPad_unk::fn_800DF154(int port) {
    return this->mPointer[port];
}

// inferred: sets the pointer sensitivity
void WPad_unk::fn_800DF16C(int sensitivity) {
    if (this->mSensitivity != sensitivity) {
        this->mSensitivity = sensitivity;
        for (int i = 0; i < 4; i++) {
            WPADResetAutoSleepTimeCount(i);
        }
        WPADSetAutoSleepTime(this->mSensitivity);
    }
}

// inferred: battery level of the first remote (4 when it is not connected)
int WPad_unk::fn_800DF1D0() {
    if (this->mConnected[0] == 0 && this->mStatus[0][0].mErr == 0) {
        return 4;
    }
    unsigned char info[0x18];
    if (WPADGetInfo(0, info) == 0) {
        return info[0x14];
    }
    return 4;
}

} // extern "C"
