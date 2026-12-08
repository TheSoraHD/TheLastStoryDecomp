#include "atn/RenderSetting_unk.h"
#include "game/GameConfig_unk.h"
#include "game/SetConfig.h"
#include "atn/Memory.h"
#include "atn/SoundManager.h"
#include "string.h"

extern "C" unsigned char SCGetSoundMode();

extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" GameConfig_unk* lbl_8087F0A8;

SetConfig* SetConfig::sInstance;

SetConfig::~SetConfig() {
    if (sInstance != 0) {
        sInstance = 0;
    }
}

inline void SetConfig::Init_unk() {
    mControl.m00 = 0;
    mControl.mAttackType = 0;
    mControl.mDiveType = 0;
    mControl.mInTacviewType = 0;
    mControl.mGatheringType = 0;
    memset(mControl.m14, 0, sizeof(mControl.m14));
    mCamera.mAttackTurnSpeed = 1.0f;
    mCamera.mTurnSpeed = 1.0f;
    mCamera.mRollbackSpeed = 0.8f;
    mCamera.mCameraRotSpeed = 1.0f;
    mCamera.mRotDelay = 31.0f;
    mCamera.m10 = 16;
    mBattleUI.mBattleDrawHateLine = 2;
    mBattleUI.mDrawEnemyHP = 1;
    mBattleUI.mDrawEnemyPopup = 1;
    mBattleUI.mDrawFriendPopup = 1;
    memset(mBattleUI.m10, 0, sizeof(mBattleUI.m10));
    mDialog.mShowDialog = 1;
    mDialog.mShowTutorial = 1;
    mDialog.mEventSkipType = 1;
    mDialog.mEventCameraControl = 0;
    memset(mDialog.m10, 0, sizeof(mDialog.m10));
    mSound.mSoundType = 1;
    mSound.mBgmVolume = 1.0f;
    mSound.mSeVolume = 1.0f;
    mSound.mVoiceVolume = 1.0f;
    unsigned char mode = SCGetSoundMode();
    if (mode == 0) {
        mSound.mSoundType = 2;
    } else if (mode == 2) {
        mSound.mSoundType = 0;
    } else {
        mSound.mSoundType = 1;
    }
    if (lbl_8087EFE8 != 0) {
        lbl_8087EFE8->fn_800D0240(0, mSound.mBgmVolume, 0);
        lbl_8087EFE8->fn_800D0240(1, mSound.mSeVolume, 0);
        lbl_8087EFE8->fn_800D0240(2, mSound.mVoiceVolume, 0);
        switch (mSound.mSoundType) {
        case 0:
            lbl_8087EFE8->mOutputMode = 2;
            break;
        case 2:
            lbl_8087EFE8->mOutputMode = 3;
            break;
        default:
            lbl_8087EFE8->mOutputMode = 0;
            break;
        }
    }
    mA4 = 0;
    if (lbl_8087EFA8 != 0) {
        lbl_8087EFA8->m034 = mA4 + 10;
    }
}

inline SetConfig::SetConfig()
    : mSwingReplay(1), mPlayerHpBarShow(0), mAutoSave(1), mTacviewHint(1), mDrawHateLine(1), mCampVariation(0),
      mWindKey(1), mA4(0) {
    mShakeType = lbl_8087F0A8->mPlayer.m244;
    Init_unk();
}

void SetConfig::fn_8057E8C4() {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) SetConfig();
    }
}

void SetConfig::fn_8057EAF0() {
    atn::MindowsFolder* root = mMenu.Load("SetConfig");
    atn::MindowsFolder* group = root->fn_8008937C("Controller");
    group->fn_800874C8("AttackType", &mControl.mAttackType, 0, 2, 1, 0, 0);
    group->fn_800874C8("DiveType", &mControl.mDiveType, 0, 2, 1, 0, 0);
    group->fn_800874C8("InTacviewType", &mControl.mInTacviewType, 0, 2, 1, 0, 0);
    group->fn_800874C8("GatheringType", &mControl.mGatheringType, 0, 2, 1, 0, 0);
    group = root->fn_8008937C("Camera");
    group->fn_8008771C("RollbackSpeed", &mCamera.mRollbackSpeed, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_8008771C("CameraRotSpeed", &mCamera.mCameraRotSpeed, 0.0f, 2.0f, 0.1f, 0, 0);
    group->fn_8008771C("TurnSpeed", &mCamera.mTurnSpeed, 0.2f, 1.5f, 0.1f, 0, 0);
    group->fn_8008771C("AttackTurnSpeed", &mCamera.mAttackTurnSpeed, 0.2f, 1.5f, 0.1f, 0, 0);
    group->fn_8008771C("RotDelay", &mCamera.mRotDelay, 1.0f, 60.0f, 1.0f, 0, 0);
    group = root->fn_8008937C("BattleUI");
    group->fn_800874C8("DrawHateLine", &mBattleUI.mBattleDrawHateLine, 0, 4, 1, 0, 0);
    group->fn_80087994("DrawEnemyHP", &mBattleUI.mDrawEnemyHP, 0, 0);
    group->fn_80087994("DrawEnemyPopup", &mBattleUI.mDrawEnemyPopup, 0, 0);
    group->fn_80087994("DrawFriendPopup", &mBattleUI.mDrawFriendPopup, 0, 0);
    group = root->fn_8008937C("EventUI");
    group->fn_80087994("ShowDialog", &mDialog.mShowDialog, 0, 0);
    group->fn_80087994("ShowTutorial", &mDialog.mShowTutorial, 0, 0);
    group->fn_800874C8("EventSkipType", &mDialog.mEventSkipType, 0, 3, 1, 0, 0);
    group->fn_80087994("EventCameraControl", &mDialog.mEventCameraControl, 0, 0);
    group = root->fn_8008937C("Sound");
    group->fn_800874C8("SoundType", &mSound.mSoundType, 0, 3, 1, 0, 0);
    group->fn_8008771C("BGM Volume", &mSound.mBgmVolume, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_8008771C("SE Volume", &mSound.mSeVolume, 0.0f, 1.0f, 0.1f, 0, 0);
    group->fn_8008771C("Voice Volume", &mSound.mVoiceVolume, 0.0f, 1.0f, 0.1f, 0, 0);
    root->fn_800874C8("WindKey", &mWindKey, 0, 2, 1, 0, 0);
    root->fn_80087994("PlayerHpBarShow", &mPlayerHpBarShow, 0, 0);
    root->fn_80087994("DrawHateLine", &mDrawHateLine, 0, 0);
    root->fn_80087994("autoSave", &mAutoSave, 0, 0);
    root->fn_800874C8("CampVariation", &mCampVariation, 0, 1, 1, 0, 0);
    root->fn_80087994("TacviewHint", &mTacviewHint, 0, 0);
    root->fn_800874C8("shakeType", &mShakeType, 0, 1, 1, 0, 0);
    root->fn_80087994("SwingReplay", &mSwingReplay, 0, 0);
}

// inferred: same code as Init_unk; the out-of-line copy reads the BGM volume before the null check
void SetConfig::fn_8057EF40() {
    mControl.m00 = 0;
    mControl.mAttackType = 0;
    mControl.mDiveType = 0;
    mControl.mInTacviewType = 0;
    mControl.mGatheringType = 0;
    memset(mControl.m14, 0, sizeof(mControl.m14));
    mCamera.mAttackTurnSpeed = 1.0f;
    mCamera.mTurnSpeed = 1.0f;
    mCamera.mRollbackSpeed = 0.8f;
    mCamera.mCameraRotSpeed = 1.0f;
    mCamera.mRotDelay = 31.0f;
    mCamera.m10 = 16;
    mBattleUI.mBattleDrawHateLine = 2;
    mBattleUI.mDrawEnemyHP = 1;
    mBattleUI.mDrawEnemyPopup = 1;
    mBattleUI.mDrawFriendPopup = 1;
    memset(mBattleUI.m10, 0, sizeof(mBattleUI.m10));
    mDialog.mShowDialog = 1;
    mDialog.mShowTutorial = 1;
    mDialog.mEventSkipType = 1;
    mDialog.mEventCameraControl = 0;
    memset(mDialog.m10, 0, sizeof(mDialog.m10));
    mSound.mSoundType = 1;
    mSound.mBgmVolume = 1.0f;
    mSound.mSeVolume = 1.0f;
    mSound.mVoiceVolume = 1.0f;
    unsigned char mode = SCGetSoundMode();
    if (mode == 0) {
        mSound.mSoundType = 2;
    } else if (mode == 2) {
        mSound.mSoundType = 0;
    } else {
        mSound.mSoundType = 1;
    }
    float bgmVolume = mSound.mBgmVolume;
    if (lbl_8087EFE8 != 0) {
        lbl_8087EFE8->fn_800D0240(0, bgmVolume, 0);
        lbl_8087EFE8->fn_800D0240(1, mSound.mSeVolume, 0);
        lbl_8087EFE8->fn_800D0240(2, mSound.mVoiceVolume, 0);
        switch (mSound.mSoundType) {
        case 0:
            lbl_8087EFE8->mOutputMode = 2;
            break;
        case 2:
            lbl_8087EFE8->mOutputMode = 3;
            break;
        default:
            lbl_8087EFE8->mOutputMode = 0;
            break;
        }
    }
    mA4 = 0;
    if (lbl_8087EFA8 != 0) {
        lbl_8087EFA8->m034 = mA4 + 10;
    }
}


void SetConfig::fn_8057F0F8() {
    unsigned char mode = SCGetSoundMode();
    if (mode == 0) {
        mSound.mSoundType = 2;
    } else if (mode == 2) {
        mSound.mSoundType = 0;
    } else {
        mSound.mSoundType = 1;
    }
}

void SetConfig::fn_8057F154(int soundType) {
    mSound.mSoundType = soundType;
    if (soundType == 2) {
        lbl_8087EFE8->mOutputMode = 3;
    } else if (soundType == 0) {
        lbl_8087EFE8->mOutputMode = 2;
    } else {
        lbl_8087EFE8->mOutputMode = 0;
    }
}

void SetConfig::fn_8057F198(int value) {
    mA4 = value;
    if (lbl_8087EFA8 != 0) {
        lbl_8087EFA8->m034 = value + 10;
    }
}

void SetConfig::fn_8057F1B4(const SoundSettings_unk* settings) {
    mSound.mSoundType = settings->mSoundType;
    mSound.mBgmVolume = settings->mBgmVolume;
    mSound.mSeVolume = settings->mSeVolume;
    mSound.mVoiceVolume = settings->mVoiceVolume;
    if (lbl_8087EFE8 != 0) {
        lbl_8087EFE8->fn_800D0240(0, mSound.mBgmVolume, 0);
        lbl_8087EFE8->fn_800D0240(1, mSound.mSeVolume, 0);
        lbl_8087EFE8->fn_800D0240(2, mSound.mVoiceVolume, 0);
        switch (mSound.mSoundType) {
        case 0:
            lbl_8087EFE8->mOutputMode = 2;
            break;
        case 2:
            lbl_8087EFE8->mOutputMode = 3;
            break;
        default:
            lbl_8087EFE8->mOutputMode = 0;
            break;
        }
    }
}
