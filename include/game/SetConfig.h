#ifndef GAME_SETCONFIG_H
#define GAME_SETCONFIG_H

#include "game/ResHandle.h"

// inferred: sound part of the save data (GameSaveData_unk copies it from 0x68..0x74)
struct SoundSettings_unk {
    int mSoundType;     // 0x0
    float mBgmVolume;   // 0x4
    float mSeVolume;    // 0x8
    float mVoiceVolume; // 0xC
};

// inferred: control settings (debug menu group "Controller", 0x24..0x40); PlayerInput_unk and TutorialTask
// take them as a block (fn_80122280 returns its address); GameSaveSettings_unk::fn_803BD79C and
// GameSaveData_unk::fn_803BDEE4 copy it whole (member by member)
struct SetConfigControl_unk {
    int m00;            // 0x24
    int mAttackType;    // 0x28
    int mDiveType;      // 0x2C
    int mInTacviewType; // 0x30
    int mGatheringType; // 0x34
    unsigned char m14[8]; // 0x38
};

// inferred: camera settings (debug menu group "Camera", 0x40..0x58); copied whole by the save data;
// Event/Path.cpp and game/GameCamera_unk.cpp reach it through GetCameraConfig_unk (game/CameraConfig_unk.h)
struct CameraConfig_unk {
    // inferred: weak copies 0x801156CC, 0x801156E0 and 0x801156F8 (defined in game/CameraConfig_unk.h)
    int IsInvertX_unk();
    float GetRotScale_unk();
    int IsInvertY_unk();
    float mAttackTurnSpeed; // 0x40
    float mTurnSpeed;       // 0x44
    float mRollbackSpeed;   // 0x48
    float mCameraRotSpeed;  // 0x4C
    int m10;                // 0x50
    float mRotDelay;        // 0x54
};

// inferred: battle UI settings (debug menu group "BattleUI", 0x58..0x78); copied whole by the save data
struct SetConfigBattleUI_unk {
    int mBattleDrawHateLine; // 0x58
    int mDrawEnemyHP;        // 0x5C
    int mDrawEnemyPopup;     // 0x60
    int mDrawFriendPopup;    // 0x64
    unsigned char m10[0x10]; // 0x68
};

// inferred: dialog and event settings (debug menu group "EventUI", 0x78..0x94; fn_801237E8 returns its
// address); copied whole by the save data
struct SetConfigDialog_unk {
    int mShowDialog;         // 0x78
    int mShowTutorial;       // 0x7C
    int mEventSkipType;      // 0x80
    int mEventCameraControl; // 0x84
    unsigned char m10[0xC];  // 0x88
};

// inferred from __vt__9SetConfig (0x80796790): the option settings (debug menu "SetConfig").
// The member names come from the debug menu labels registered in fn_8057EAF0.
class SetConfig {
public:
    int fn_8052C0E8() { return 0; } // inferred: weak copy 0x8052C0E8
    SetConfigControl_unk* fn_80122280(); // inferred: game/PlayerInput_unk.cpp
    int fn_801231B8();                   // inferred: attack type 0
    int fn_801231C8();                   // inferred: wind key
    int fn_801237E0();                   // inferred: swing replay
    SetConfigDialog_unk* fn_801237E8();
    static void fn_8057E8C4(); // inferred: creates the instance
    static SetConfig* sInstance;
    SetConfig();
    void fn_8057EAF0(); // inferred: registers the debug menu
    void fn_8057EF40(); // inferred: resets the settings to their defaults
    void Init_unk();    // inferred: inline body shared by the ctor and fn_8057EF40
    void fn_8057F0F8(); // inferred: sound type from the console sound mode
    void fn_8057F154(int soundType); // inferred: sets the sound type and the output mode
    void fn_8057F198(int value);     // inferred: sets mA4 (+10 into lbl_8087EFA8)
    void fn_8057F1B4(const SoundSettings_unk* settings); // inferred: loads the sound settings

    // inferred: weak copies in game/GameUI.cpp (0x803D6FE4, 0x803D703C, 0x803D7174); names invented
    int GetShakeType_unk() const { return mShakeType; }
    int GetPlayerHpBarShow_unk() const { return mPlayerHpBarShow; }
    int* GetBattleDraw_unk() { return &mBattleUI.mBattleDrawHateLine; }

    ResHandle mMenu;       // 0x00
    int mShakeType;        // 0x04
    int mSwingReplay;      // 0x08
    int mPlayerHpBarShow;  // 0x0C
    int mAutoSave;         // 0x10
    int mTacviewHint;      // 0x14
    int mDrawHateLine;     // 0x18 inferred: second flag registered under the same label
    int mCampVariation;    // 0x1C
    int mWindKey;          // 0x20
    SetConfigControl_unk mControl;   // 0x24
    CameraConfig_unk mCamera;     // 0x40
    SetConfigBattleUI_unk mBattleUI; // 0x58
    SetConfigDialog_unk mDialog;     // 0x78
    SoundSettings_unk mSound; // 0x94: inferred: copied as a whole by NewCampPartsOption::vf2C
    int mA4;

    virtual ~SetConfig(); // 0x8057E83C
};

// inferred: options of the player (name invented)
inline SetConfig* GetSetConfig_unk() {
    return SetConfig::sInstance;
}

#endif
