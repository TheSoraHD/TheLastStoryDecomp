#ifndef GAME_GIMMICKCOMMON_H
#define GAME_GIMMICKCOMMON_H

namespace atn {
class MindowsFolder;
}

#include "atn/Csv.h"
#include "atn/static_string_fwd.h"
#include "atn/FixedArray.h"
#include "atn/SoundRef.h"
#include "atn/GXDecl.h"
#include "atn/LH_Binary.h"
#include "atn/Model_unk.h"
#include "atn/Task.h"
#include "game/GimmickManager.h"
#include "game/ResHandle.h"
#include "math/Vec.h"

class CharaTask;

class GimmickCommon;


// inferred: motion command of a gimmick (0x28 bytes): a line "MOTCMD" of the gimmick binary
// (game/GimmickStateCommand.cpp). Fires an effect, sound, camera shake or explosion when the motion
// reaches a frame. Names invented.
struct GimmickMotionCmd_unk {
    GimmickMotionCmd_unk() : mMotion(-1), mFrame(-1), mType(-1), mIndex(-1), mOffset(0.0f, 0.0f, 0.0f), mScale(1.0f), mNode(0), mDone(0) {}
    int mMotion;          // inferred: motion id (fn_802180A8)
    int mFrame;
    int mType;            // inferred: index in the command names ("EFF_PLAY".."EXPLODE")
    int mIndex;           // inferred: resource index of its type
    atn::Vector3 mOffset; // 0x10
    float mScale;         // 0x1C
    int mNode;            // 0x20: inferred: node name hash (fn_800DC6B4)
    int mDone;            // 0x24
};

namespace atn {
struct EffFile;
}
namespace atn {
class ColliBase;
class EfpFile;
class SoundRef;
}

// inferred: 0x34-byte member of GimmickCommon at 0xB0: motion commands of the gimmick and their
// resources (effects, sounds); its members are in game/GimmickStateCommand.cpp
struct GimmickCommonB0_unk {
    GimmickCommonB0_unk();  // 0x803EF608
    ~GimmickCommonB0_unk(); // 0x803EF64C
    void fn_803EF780(void* data, int size); // inferred: reads the gimmick binary
    int fn_803F06B0();                      // inferred: nonzero while busy
    void fn_803F0764(GimmickCommon* gimmick);
    void fn_803F10AC(int arg);
    void fn_803F11F8(atn::MindowsFolder* menu);           // inferred: debug menu

    atn::SimpleArray<GimmickMotionCmd_unk> mCmds;  // 0x00
    atn::SimpleArray<atn::EffFile> mEff;          // 0x08: "EFF_PLAY"
    atn::SimpleArray<atn::EfpFile> mEfp;     // 0x10: "EFP_PLAY", "EFP_LOOP"
    atn::SimpleArray<atn::SoundRef> mSounds;       // 0x18: "SE_LOOP"
    atn::SimpleArray<atn::static_string<32> > mNames;   // 0x20: "SE_PLAY", "SE_LOOP", "EXPLODE"
    int mMotion;   // 0x28: inferred: motion of the last update
    int mEnabled;  // 0x2C
    int mSoundOn;  // 0x30
};

// inferred: state command task created for some gimmick types (GimmickStateCommand.cpp): plays the
// sounds of the gimmick sound table (gmk::SeTable) when the state of the gimmick changes
class GimmickStateCommand : public atn::Task {
public:
    static GimmickStateCommand* fn_803F1310(GimmickCommon* gimmick); // inferred: creates the task of a gimmick (0 for none)
    // inferred: one sound being played (names invented)
    struct Entry_unk {
        Entry_unk() : mTable(0), mFrame(0), mDone(0) {}
        const gmk::SeTable* mTable;
        int mFrame;
        int mDone;
        atn::SoundRef mSound;
    };
    GimmickStateCommand(GimmickCommon* gimmick);
    virtual ~GimmickStateCommand();
    virtual void vf10();
    void fn_803F1A38(int arg);

    GimmickCommon* mGimmick; // 0x48
    int mState;              // 0x4C: inferred: state of the gimmick seen last
    int m50;
    int m54;
    int m58;                 // inferred: frames to wait
    // inferred: one more destructor level than atn::FixedArray_unk (as LogList_unk in
    // game/LogMessageTask.h); name invented
    struct EntryList_unk : public atn::FixedArray_unk<Entry_unk, 16> {};
    EntryList_unk mEntries; // 0x5C
};

// inferred: description of a placed gimmick (passed to the second factory, 0x803EC374): the record gs::Gimmick of the scene
struct GimmickDesc_unk {
    unsigned char m00[0x04];
    atn::Vector3 mPos; // 0x04
    unsigned char m10[0x14 - 0x10];
    float mRotY;       // 0x14: inferred (gmk::SkeltonsMirror)
    int mId;           // 0x18
    int mArg;          // 0x1C
    int m20;           // inferred: kind (gmk::TodomeCountUp: 0 player, 1 npc, 2 enemy, 3 ally)
    int m24;           // inferred: character id (gmk::TodomeCountUp)
    int m28;
    int m2C;           // inferred: frames (gmk::ReinforcePoint)
    int m30;           // inferred: appearance kind (gmk::ReinforcePoint)
    int m34;           // inferred: frames (gmk::ReinforcePoint)
    int m38;           // inferred: id of a route place or character (gmk::ReinforcePoint)
    unsigned char m3C[0x40 - 0x3C];
    float m40;         // inferred: gmk::ShakeCamera shake_x
    float m44;         // inferred: gmk::ShakeCamera shake_y
    float m48;         // inferred: gmk::FlyObjManager: vertical component of the direction
    unsigned char m4C[0x7C - 0x4C];
    int m7C;           // inferred: flag read by gmk::SkeltonsMirror::vf60
};

// inferred: UV scroll entries used by GimmickCommon::fn_803EDB18
struct GimmickUvEntry_unk {
    const char* mName;
    float m04;
    float m08;
    float m0C;
};
struct GimmickUvTable_unk {
    unsigned char m00[0x28];
    int mCount;                  // 0x28
    GimmickUvEntry_unk* mEntries; // 0x2C
};

// inferred: message passed to GimmickCommon::vf40 (same layout as chr::BreakMsg_unk)
struct GimmickMsg_unk {
    GimmickMsg_unk(int type) : mType(type), m04(0), m08(0), m0C(0), m10(0), mVec(0.0f, 0.0f, 0.0f) {}
    GimmickMsg_unk() : mType(0), m04(0), m08(0), m0C(0), m10(0), mVec(0.0f, 0.0f, 0.0f) {}
    int mType;
    int m04;
    int m08;
    int m0C;
    CharaTask* m10; // inferred: character that sends the message
    atn::Vector3 mVec;
};

// inferred: message passed to GimmickCommon::vf44 (0x30 bytes, cleared with memset; type 3 when a
// character steps on gmk::LandMine)
struct GimmickHitMsg_unk {
    int mType;
    int m04;
    int m08;
    int m0C;
    atn::Vector3 mPos; // 0x10: inferred: hit position (gmk::FlyObjManager)
    atn::Vector3 mDir; // 0x1C: inferred: push direction (gmk::Brazier)
    CharaTask* mSender; // 0x28: inferred: sender (game/EnemyQuarkSecond)
    struct HitInfo_unk* mSkill; // 0x2C: inferred: skill of the hit (gmk/SparkCube, gmk/MotionObject; the bullet
                                // of a shot for gmk/WaitObject)
};

// Base of the gimmicks (gmk::*). The name is in the DOL (vtable 0x8078C9D0, RTTI bases
// atn::TaskBase, atn::Task). Virtual methods are named by vtable offset.
class GimmickCommon : public atn::Task {
public:
    int fn_804635A4();        // codegen: id (out of line in game/LastCocoonQuadruped.cpp)
    CharaTask* fn_804635AC(); // inferred: m4C as a character (game/LastCocoonQuadruped.cpp)
    GimmickCommon* fn_802797D4() { return m5C; } // inferred: weak copy 0x802797D4
    atn::Vector3* fn_802797A0() { return &m6C; } // inferred: weak copy 0x802797A0
    int fn_80279798() { return m50; } // inferred: weak copy 0x80279798
    GimmickCommon(atn::Task* parent, int id, int arg); // 0x803EC568
    virtual ~GimmickCommon();                          // 0x803EC69C
    virtual int vf0C() { return 1; }
    virtual void vf10() {}
    virtual void vf14() {}
    virtual int vf1C();   // 0x803ECB7C
    virtual void vf20();  // 0x803ECBCC
    virtual void vf24();  // 0x803ECBD0
    virtual void Start() { vf2C(); }
    virtual void vf2C();  // 0x803ECB84
    virtual void vf30() {
        mA0 = IsFlag_unk(4);
        mFlags |= 4;
    }
    virtual void vf34() {
        if (mA0 == 0) {
            mFlags &= ~4;
        }
    }
    // Trivial inline virtuals: the weak copies of several of them were kept in the first object
    // that used them (only gimmick vtables point to them), so they live far from this file.
    virtual atn::Model* vf38() { return 0; } // 0x80012A14: inferred: main model
    virtual void vf3C(atn::Scene* scene) {} // inferred: scene of the gimmick (gmk::Chain stores it as the model scene)
    virtual int vf40(GimmickMsg_unk* msg) { return 0; } // 0x80012714: inferred: receives a message
    virtual int vf44(GimmickHitMsg_unk* msg) { return 0; } // 0x800FA4F4
    virtual int vf48(const atn::Vector3* pos, const atn::Vector3* dir, int flag); // 0x803EDE34
    virtual void vf4C(CharaTask* chara); // 0x803EDF1C: codegen: one argument (Cannonball and MotionObject use it as a CharaTask*); out of line: BattleCharaTask calls it and keeps no copy
    // inferred: collision of the gimmick (an atn::ColliSphere for most: callers read the radius at
    // 0x48, Em204BigMulue casts it to ColliSphere)
    virtual const atn::ColliBase* vf50() const { return 0; } // 0x802AEABC
    virtual atn::Vector3 vf54() const { return m6C; } // 0x800EB488: inferred: position
    virtual float vf58() const { return 0.0f; }  // 0x800FA4EC
    virtual int vf5C() const { return 0; }       // 0x80017944
    virtual int vf60() { return 0; }       // 0x801B7794
    virtual int vf64(int arg) { return 0; } // 0x803A04B8
    // 0x800E2FDC: inferred: two arguments (gmk::Item passes desc->m20 and 0; gmk::DropItem stores the first)
    virtual void vf68(int arg1, int arg2) {}
    virtual void vf6C(atn::MindowsFolder* menu);  // 0x803ED92C: inferred: debug menu
    virtual void vf70(int state);   // 0x803EDAF0

    void fn_803EC758(char* name);                       // inferred: "gmXXX_XXX_XXXX"
    void fn_803EC7A0(atn::Model* model, atn::CsvTab* csv); // inferred: render flags
    int fn_803EC91C();                                  // inferred: loading, nonzero while busy
    void fn_803ECBD4(atn::Model* model, int callback);   // inferred: places the model
    void fn_803ED0D4(atn::Model* model, int callback);
    void fn_803ED5D0(atn::Model* model);
    void fn_803ED610(atn::Model* model);                 // inferred: debug draw
    void fn_803ED774(atn::Model* model);                 // inferred: debug draw
    void fn_803ED8D8(GimmickCommon* gimmick);           // inferred: appends to the m5C list
    void fn_803ED8F4(GimmickCommon* gimmick);           // inferred: removes from the m5C list
    void fn_803EDB0C(atn::Texture* owner, GimmickUvTable_unk* table);
    void fn_803EDB18(atn::Model* model);                 // inferred: UV scroll
    void fn_803EDCF4();                                 // inferred: debug draw
    // codegen: accessors of m54 and m9C; copies at 0x8013A184/0x8013A18C in game/CharaTask (called on
    // CharaTask::m1208), called out of line by gmk::Cannonball::vf10; names keep the addresses
    int fn_8013A184();
    int fn_8013A18C();

    int mId;           // 0x48: inferred: ids below 1000 are scaled by 1000
    int m4C;
    int m50;           // inferred: mId / 1000 (type)
    int m54;           // inferred: state
    int m58;
    GimmickCommon* m5C; // inferred: next gimmick in a list
    atn::LH_Binary mBinary; // 0x60
    int m68;           // inferred: loading step
    atn::Vector3 m6C;  // inferred: position (vf54 returns it)
    atn::Vector3 m78;  // inferred: rotation
    atn::Vector3 m84;  // inferred: rotation offset
    atn::Vector3 m90;  // inferred: scale (1, 1, 1)
    int m9C;           // inferred: shown
    int mA0;
    int mA4;
    atn::Texture* mA8;
    GimmickUvTable_unk* mAC;
    GimmickCommonB0_unk mB0;
    GimmickStateCommand* mE4;
    int mE8;
    int mEC;
    ResHandle mF0; // inferred: debug menu group
};

// inferred: fades the alpha of a model material (used by gmk::MotionObject and others)
struct GimmickMaterialFade_unk {
    // inferred: weak copy 0x803F3334 (gmk::FragileObject); also emitted by gmk::SparkCube
    GimmickMaterialFade_unk()
        : mMaterial(0), mStart(0), mLength(0), mFrom(1.0f), mTo(1.0f), mMode(-1), mReverse(0) {}
    void fn_803EBC44(atn::CsvTab* csv, atn::Model* model);
    void fn_803EBD6C(atn::Model* model, const char* name, int start, int length, float to);
    void fn_803EBE74(atn::Model* model);

    Material_unk* mMaterial;
    int mStart;
    int mLength;
    float mFrom;
    float mTo;
    int mMode;
    int mReverse;
};

// inferred: motion switch by frame (used by gmk::MotionObject and others)
struct GimmickMotionSwitch_unk {
    // inferred: weak copy 0x803F3360 (gmk::FragileObject)
    GimmickMotionSwitch_unk() : mHash(0), mFrame(-1) {}
    // inferred: the callers pass the model too (r5), unused
    void fn_803EC0A4(atn::CsvTab* csv, atn::Model* model);
    void fn_803EC0F8(atn::Model* model);

    int mHash;
    int mFrame;
};

extern "C" GimmickCommon* fn_803EC16C(atn::Task* parent, int id, int arg); // inferred: creates a gimmick
extern "C" GimmickCommon* fn_803EC374(atn::Task* parent, GimmickDesc_unk* desc); // inferred: creates a gimmick of the scene

#endif
