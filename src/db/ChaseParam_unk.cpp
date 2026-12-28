#include "atn/Csv.h"
#include "atn/LoadManager.h"
#include "atn/FileList.h"
#include "game/GameConfig_unk.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_800DC12C(const char* s);   // inferred: string to int

// inferred: resource manager (lbl_8087F518): loads a whole file
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;

// inferred: chase parameters of the global object lbl_8087F0A8 (only the members set here;
// names from the CSV keys)
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: reads the next field of a row into a parameter (names invented): the address of the parameter is loaded
// before the calls, as an argument
static inline void ReadFloat_unk(atn::Csv& csv, float& value) { value = fn_800DC288(csv.fn_8005B9CC()); }
static inline void ReadInt_unk(atn::Csv& csv, int& value) { value = fn_800DC12C(csv.fn_8005B9CC()); }

#define DEG_TO_RAD 0.017453292f

// inferred: loads /boot/chase_param.csv (one "key,value" row per parameter)
extern "C" void fn_8020A90C() {
    unsigned long size = 0;
    void* data = lbl_8087F518->fn_8046DC5C("/boot/chase_param.csv", &size, 0x20);
    atn::Csv csv((const char*)data, size);
    while (csv.fn_8005BBF8() != 0) {
        const char* name = csv.fn_8005B9CC();
        if (strcmp(name, "visSearchDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mVisSearchDistance);
        } else if (strcmp(name, "visChaseDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mVisChaseDistance);
        } else if (strcmp(name, "visAngle") == 0) {
            lbl_8087F0A8->m4DC.mVisAngle = DEG_TO_RAD * fn_800DC288(csv.fn_8005B9CC());
        }
        if (strcmp(name, "hearWalk") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mHearWalk);
        }
        if (strcmp(name, "hearRun") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mHearRun);
        } else if (strcmp(name, "catchDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mCatchDistance);
        } else if (strcmp(name, "scanRate") == 0) {
            lbl_8087F0A8->m4DC.mScanRate = DEG_TO_RAD * fn_800DC288(csv.fn_8005B9CC());
        } else if (strcmp(name, "walkSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mWalkSpeed);
        } else if (strcmp(name, "runSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mRunSpeed);
        } else if (strcmp(name, "lostSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mLostSpeed);
        } else if (strcmp(name, "returnSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mReturnSpeed);
        } else if (strcmp(name, "chaseDelay") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mChaseDelay);
        } else if (strcmp(name, "loseTime") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mLoseTime);
        } else if (strcmp(name, "findTime") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mFindTime);
        } else if (strcmp(name, "waitTime") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mWaitTime);
        } else if (strcmp(name, "catchDelay") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mCatchDelay);
        } else if (strcmp(name, "catchDamage") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m4DC.mCatchDamage);
        } else if (strcmp(name, "releaseSwingCount") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mReleaseSwingCount);
        } else if (strcmp(name, "capturedTime") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m4DC.mCapturedTime);
        } else if (strcmp(name, "chWalkSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChWalkSpeed);
        } else if (strcmp(name, "chMinSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChMinSpeed);
        } else if (strcmp(name, "chMaxSpeed") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChMaxSpeed);
        } else if (strcmp(name, "chRunToWalkFrames") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m53C.mChRunToWalkFrames);
        } else if (strcmp(name, "chRunToWalkDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChRunToWalkDistance);
        } else if (strcmp(name, "chSeeRunDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChSeeRunDistance);
        } else if (strcmp(name, "chMinRunDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChMinRunDistance);
        } else if (strcmp(name, "chRunStopDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChRunStopDistance);
        } else if (strcmp(name, "chCatchDistance") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChCatchDistance);
        } else if (strcmp(name, "chCatchRest") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m53C.mChCatchRest);
        } else if (strcmp(name, "chAcceleration") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChAcceleration);
        } else if (strcmp(name, "chDeceleration") == 0) {
            ReadFloat_unk(csv, lbl_8087F0A8->m53C.mChDeceleration);
        } else if (strcmp(name, "chDecelerationFrames") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m53C.mChDecelerationFrames);
        } else if (strcmp(name, "chRunnerHit") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m53C.mChRunnerHit);
        } else if (strcmp(name, "chPlayerHit") == 0) {
            ReadInt_unk(csv, lbl_8087F0A8->m53C.mChPlayerHit);
        }
    }
    atn::FileFreeBuffer((char*)data, false);
}
